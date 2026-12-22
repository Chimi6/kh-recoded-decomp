#!/usr/bin/env python3
"""Find where the US C leans on the ARM calling convention instead of saying what the ROM does.

  python tools/abi_scan.py scan [--jobs N] [--out build/abi_scan/report.json]
  python tools/abi_scan.py show SYMBOL      one function: ROM params, return r0, call sites

Five kinds of site (the first four as the EU issues #3-#6 describe them):

  short     a call passes fewer argument words than its callee reads from r0-r3; the ROM
            hands over whatever the register held (traced: `param1`, `const(0x0)`,
            `ret(f@addr)`, `load(param0+0x18)`, ...; where a loop or a join loses the value,
            the writes that reach the call: `reach(ldrsh r1, [r0, #0x56] @20a2888)` for one
            instruction, `mixed(a | b)` for several). A register the caller passes on without
            declaring it is followed to the callers' callers (`chain`).
  void      a caller uses r0 after calling a function the C defines `void`
  struct    a function some units declare `T f(...)` (T a struct) and others `void f(T *, ...)`
  forward   an unprototyped forwarder `T f() { return g(); }`; also any definition that
            declares fewer parameter words than its ROM code reads (the arguments pass
            through it to a callee)
  noproto   every call through a declaration with no prototype (`extern T f();`) whose callee
            reads registers: `short` (also in the short list) or `complete` (all words passed)

The ROM side comes from tools/abi_rom.py (capstone, whole-program liveness of r0-r3).
The C side is read from clang's JSON AST of each matched unit (`clang` on PATH, or
$CLANG); only what the C says is taken from it: the calls, their argument counts and
the prototypes they are made through. C calls are paired with the ROM's calls to the
same address in order.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import abi_rom  # noqa: E402

CACHE = ROOT / "build" / "abi_scan"
CLANG_FLAGS = ["--target=armv5te-none-eabi", "-std=gnu99", "-fsigned-char", "-fsyntax-only",
               "-ferror-limit=0", "-w", "-Xclang", "-ast-dump=json"]
TWO_WORD = re.compile(r"\b(long long|double|[su]64|fx64|f64|u64|s64|vu64|vs64|OSTick|OSTime)\b")
SUMMARY_VERSION = b"2"  # bump when summarize_ast changes
STMT_POSITION = {"CompoundStmt", "LabelStmt", "CaseStmt", "DefaultStmt", "AttributedStmt"}


# ---------------------------------------------------------------------------
# C side: clang JSON AST -> summary


def clang() -> str:
    found = os.environ.get("CLANG") or shutil.which("clang")
    if not found:
        raise SystemExit("clang is needed (set CLANG or put it on PATH)")
    return found


def type_words(qual: str, desugared: str | None) -> int | None:
    """Argument words a C type takes in r0-r3 (None: a structure, size unknown here)."""
    text = desugared or qual
    if "*" in text or "(" in text or "[" in text:
        return 1
    if text.startswith("struct ") or text.startswith("union "):
        return None
    if TWO_WORD.search(text) or TWO_WORD.search(qual):
        return 2
    return 1


def is_record(ret: str, records) -> bool:
    if "*" in ret:
        return False
    ret = re.sub(r"\b(const|volatile)\b", "", ret).strip()
    return ret.startswith(("struct ", "union ")) or ret in records


def no_proto(qual: str) -> bool:
    return qual.rstrip().endswith("()")


def returns_void(qual: str) -> bool:
    return qual.startswith("void ") and not qual.startswith("void *")


def _walk_files(node, state):
    """Track the file clang's JSON is in: it names a file only where it changes."""
    if isinstance(node, dict):
        for key in ("loc", "range"):
            sub = node.get(key)
            if isinstance(sub, dict):
                for part in (sub, sub.get("spellingLoc"), sub.get("expansionLoc"), sub.get("begin"), sub.get("end")):
                    if isinstance(part, dict):
                        for inner in (part, part.get("spellingLoc"), part.get("expansionLoc")):
                            if isinstance(inner, dict) and "file" in inner:
                                state["file"] = inner["file"]


def _offset(loc: dict | None) -> int | None:
    if not isinstance(loc, dict):
        return None
    for part in (loc, loc.get("expansionLoc"), loc.get("spellingLoc")):
        if isinstance(part, dict) and "offset" in part:
            return part["offset"]
    return None


def summarize_ast(ast: dict, main_file: str) -> dict:
    functions = {}
    declarations = {}
    records = set()
    state = {"file": None}

    def callee_of(node):
        # CallExpr's first child: ImplicitCastExpr(FunctionToPointerDecay) -> DeclRefExpr
        while node and node.get("kind") in ("ImplicitCastExpr", "ParenExpr"):
            node = (node.get("inner") or [None])[0]
        if node and node.get("kind") == "DeclRefExpr":
            ref = node.get("referencedDecl", {})
            if ref.get("kind") == "FunctionDecl":
                return ref.get("name"), ref.get("type", {}).get("qualType", "")
        return None, None

    def visit(node, fn, used, out):
        if not isinstance(node, dict):
            return
        kind = node.get("kind")
        inner = node.get("inner") or []
        if kind == "CallExpr":
            name, qual = callee_of(inner[0] if inner else None)
            args = inner[1:]
            words = 0
            for arg in args:
                t = arg.get("type", {})
                w = type_words(t.get("qualType", ""), t.get("desugaredQualType"))
                words = None if w is None or words is None else words + w
            struct_ret = bool(qual) and is_record(qual.split("(")[0].strip(), records)
            if struct_ret and words is not None:
                words += 1  # mwcc passes the result's address in r0
            out.append({"callee": name, "proto": qual, "nargs": len(args), "words": words, "used": used,
                        "struct_ret": struct_ret,
                        "begin": _offset(node.get("range", {}).get("begin")),
                        "end": _offset(node.get("range", {}).get("end")),
                        "line": node.get("range", {}).get("begin", {}).get("line")
                        or node.get("loc", {}).get("line")})
            for child in inner:
                visit(child, fn, True, out)
            return
        if kind in STMT_POSITION:
            for child in inner:
                visit(child, fn, False, out)
            return
        if kind == "IfStmt":
            for i, child in enumerate(inner):
                visit(child, fn, i == 0, out)
            return
        if kind in ("WhileStmt", "SwitchStmt"):
            for i, child in enumerate(inner):
                visit(child, fn, i == 0, out)
            return
        if kind == "DoStmt":
            for i, child in enumerate(inner):
                visit(child, fn, i == len(inner) - 1, out)
            return
        if kind == "ForStmt":
            # init, condition variable, cond, inc, body (missing parts are {})
            for i, child in enumerate(inner):
                visit(child, fn, i == 2, out)
            return
        if kind == "CStyleCastExpr" and node.get("type", {}).get("qualType") == "void":
            for child in inner:
                visit(child, fn, False, out)
            return
        if kind == "BinaryOperator" and node.get("opcode") == ",":
            visit(inner[0], fn, False, out)
            visit(inner[1], fn, used, out)
            return
        for child in inner:
            visit(child, fn, True, out)

    def body_forwards(body) -> str | None:
        stmts = body.get("inner") or []
        if len(stmts) != 1:
            return None
        stmt = stmts[0]
        if stmt.get("kind") == "ReturnStmt":
            stmt = (stmt.get("inner") or [None])[0]
        while stmt and stmt.get("kind") in ("ImplicitCastExpr", "CStyleCastExpr", "ParenExpr"):
            stmt = (stmt.get("inner") or [None])[0]
        if stmt and stmt.get("kind") == "CallExpr" and len(stmt.get("inner") or []) == 1:
            return callee_of(stmt["inner"][0])[0]
        return None

    for decl in ast.get("inner", []):
        if decl.get("kind") == "TypedefDecl":
            t = decl.get("type", {})
            text = t.get("desugaredQualType") or t.get("qualType", "")
            if text.startswith(("struct ", "union ")) and "*" not in text and "(" not in text:
                records.add(decl.get("name"))
        _walk_files(decl, state)
        in_main = state["file"] in (None, main_file) and not decl.get("isImplicit")
        # Child nodes may name files too (macros from headers); walk them to keep the state right.
        def scan(n):
            if isinstance(n, dict):
                _walk_files(n, state)
                for c in n.get("inner") or []:
                    scan(c)
        before = state["file"]
        scan(decl)
        after = state["file"]
        state["file"] = after
        if decl.get("kind") != "FunctionDecl":
            continue
        name = decl.get("name")
        qual = decl.get("type", {}).get("qualType", "")
        if not in_main and before not in (None, main_file):
            # header prototype; kept for the struct-return comparison
            declarations.setdefault(name, qual)
            continue
        inner = decl.get("inner") or []
        body = next((c for c in inner if c.get("kind") == "CompoundStmt"), None)
        if body is None:
            declarations[name] = qual
            continue
        params = [c for c in inner if c.get("kind") == "ParmVarDecl"]
        words = 0
        for p in params:
            t = p.get("type", {})
            w = type_words(t.get("qualType", ""), t.get("desugaredQualType"))
            words = None if w is None or words is None else words + w
        if words is not None and is_record(qual.split("(")[0].strip(), records):
            words += 1
        calls: list = []
        visit(body, name, False, calls)
        functions[name] = {"type": qual, "params": [p.get("name") for p in params], "words": words,
                           "ptypes": [p.get("type", {}).get("qualType", "") for p in params],
                           "begin": _offset(decl.get("range", {}).get("begin")),
                           "variadic": bool(decl.get("variadic")), "no_proto": no_proto(qual) and not params,
                           "forwards": body_forwards(body), "calls": calls,
                           "line": decl.get("loc", {}).get("line")}
    return {"functions": functions, "declarations": declarations, "records": sorted(records)}


def unit_summary(source: str) -> dict:
    path = ROOT / source
    text = path.read_bytes()
    key = hashlib.sha256(text + b"\0" + include_digest().encode() + SUMMARY_VERSION).hexdigest()[:24]
    cached = CACHE / "ast" / f"{key}.json"
    if cached.exists():
        return json.loads(cached.read_text(encoding="utf-8"))
    command = [clang(), *CLANG_FLAGS, "-I", str(ROOT / "include"), "-x", "c", source]
    done = subprocess.run(command, cwd=ROOT, capture_output=True)
    try:
        ast = json.loads(done.stdout)
        summary = summarize_ast(ast, source)
        summary["error"] = None
    except json.JSONDecodeError:
        summary = {"functions": {}, "declarations": {}, "error": done.stderr.decode(errors="replace")[-400:]}
    cached.parent.mkdir(parents=True, exist_ok=True)
    cached.write_text(json.dumps(summary), encoding="utf-8")
    return summary


_include_digest = None


def include_digest() -> str:
    global _include_digest
    if _include_digest is None:
        h = hashlib.sha256()
        for path in sorted((ROOT / "include").rglob("*.h")):
            h.update(path.as_posix().encode())
            h.update(path.read_bytes())
        _include_digest = h.hexdigest()
    return _include_digest


# ---------------------------------------------------------------------------
# The scan


def eu_shared_sources() -> set[str]:
    """US sources that EU wrappers include (shared bodies: editing them changes the EU build)."""
    shared = set()
    for path in (ROOT / "eu").rglob("*.c"):
        try:
            text = path.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        shared.update(re.findall(r'#include\s+"(src/[^"]+)"', text))
    return shared


def matched_units() -> list[dict]:
    return json.loads((ROOT / "matches.json").read_text(encoding="utf-8"))["matches"]


def describe(value: str, caller_params: list[str] | None) -> str:
    m = re.fullmatch(r"param(\d)", value)
    if m and caller_params is not None:
        i = int(m.group(1))
        return f"{value} ({caller_params[i]})" if i < len(caller_params) else f"{value} (undeclared)"
    return value


def value_class(value: str, caller_params: list[str] | None) -> str:
    """`value` when the register holds something the caller meant (a parameter it declares, a
    constant, an address, a load, the previous call's result); `garbage` when it is left over
    (clobbered by a call, a call's r1, an undeclared parameter, paths that disagree)."""
    if value.startswith("reach("):
        # one instruction wrote it on every path (a loop's load, a value loaded for a test): meant,
        # unless that instruction is a call and the register is not its result
        return "garbage" if value.startswith(("reach(ret1 ", "reach(clobber ")) else "value"
    if value.startswith("mixed("):
        # several writes reach the call (a loop variable, both arms of an if): meant when every one is
        # an ordinary instruction, a call's result or the caller's own declared parameter
        for part in value[6:-1].split(" | "):
            m = re.fullmatch(r"entry r(\d)", part)
            if m and (caller_params is None or int(m.group(1)) >= len(caller_params)):
                return "garbage"
            if part.startswith(("clobber ", "ret1 ")):
                return "garbage"
        return "value"
    m = re.fullmatch(r"param(\d)", value)
    if m:
        return "value" if caller_params is not None and int(m.group(1)) < len(caller_params) else "garbage"
    if value == abi_rom.TOP or value.startswith(("clobber(", "ret1(", "ret2(", "ret3(", "entry_r", "expr")):
        return "garbage"
    if "?" in value or re.search(r"\b\w+@[0-9a-f]+$", value) and not value.startswith("ret("):
        return "garbage"
    return "value"


def scan(jobs: int, out: Path) -> dict:
    program = abi_rom.cached_program()
    matches = matched_units()
    with ThreadPoolExecutor(jobs) as pool:
        summaries = dict(zip((m["source"] for m in matches), pool.map(unit_summary, (m["source"] for m in matches))))
    shared = eu_shared_sources()

    # Who defines what: (module, address) -> match entry and its C definition.
    by_key = {}
    for m in matches:
        fn = program.modules[m["module"]]
        sym = next((f for f in fn.functions.values() if f.name == m["symbol"]), None)
        if sym is None:
            continue
        key = (m["module"], sym.address)
        definition = summaries[m["source"]]["functions"].get(m["source_symbol"])
        by_key[key] = (m, definition)

    sites = {"short": [], "void": [], "struct": [], "forward": [], "noproto": []}
    unpaired = []
    parse_errors = [m["source"] for m in matches if summaries[m["source"]].get("error")]

    for key, (m, definition) in sorted(by_key.items()):
        if definition is None:
            continue
        analysis = program.analyses[key]
        rom_params = program.params.get(key, frozenset())
        rom_words = max(rom_params) + 1 if rom_params else 0
        base = {"caller": m["source_symbol"], "symbol": m["symbol"], "module": m["module"], "source": m["source"],
                "shared_with_eu": m["source"] in shared}
        if definition["words"] is not None and rom_words > definition["words"] and not definition["variadic"] \
                and not analysis.spills:
            sites["forward"].append({**base, "kind": "undeclared-params", "c_words": definition["words"],
                                     "rom_words": rom_words, "no_proto": definition["no_proto"],
                                     "forwards": definition["forwards"]})
        elif definition["no_proto"] and definition["forwards"]:
            sites["forward"].append({**base, "kind": "no-proto-forwarder", "c_words": 0, "rom_words": rom_words,
                                     "no_proto": True, "forwards": definition["forwards"]})

        bindings = {name: int(v, 16) & ~1 for name, v in m.get("bindings", {}).items()}
        rom_calls: dict[int, list] = {}
        for call in analysis.calls:
            if call.target:
                rom_calls.setdefault(call.target[1], []).append(call)
        c_calls: dict[int, list] = {}
        for call in definition["calls"]:
            if call["callee"] in bindings:
                c_calls.setdefault(bindings[call["callee"]], []).append(call)
        for address, calls in c_calls.items():
            roms = rom_calls.get(address, [])
            if not roms:
                continue
            paired = len(roms) == len(calls)
            target = roms[0].target
            named = re.search(r"(?:^|_)ov(\d{3})_", calls[0]["callee"] or "")
            for alt in program.alternatives.get(target, ()):
                if named and alt[0] == f"ov{named.group(1)}":
                    target = alt  # an address several overlays share: the one the C names
            callee_params = program.callee_params(target)
            callee_words = max(callee_params) + 1 if callee_params else 0
            callee_def = by_key.get(target, (None, None))[1]
            for i, call in enumerate(calls):
                group = [roms[i]] if paired else roms
                variadic = "..." in call["proto"] or (callee_def or {}).get("variadic") \
                    or program.analyses[target].spills
                if call["words"] is not None and callee_words > call["words"] and not variadic:
                    missing = {}
                    meaningful = call["words"]
                    for reg in range(call["words"], callee_words):
                        if reg not in callee_params:
                            continue  # not read by the callee (it sets it itself before use)
                        values = sorted({r.values[reg] for r in group})
                        missing[f"r{reg}"] = [describe(v, definition["params"]) for v in values]
                        if all(value_class(v, definition["params"]) == "value" for v in values):
                            meaningful = reg + 1
                    sites["short"].append({**base, "callee": call["callee"], "callee_symbol": program.name(target),
                                           "line": call["line"], "c_words": call["words"],
                                           "callee_words": callee_words, "proto": call["proto"],
                                           "rom_sites": [hex(r.address) for r in group], "paired": paired,
                                           "missing": missing, "pass_words": meaningful,
                                           "begin": call["begin"], "end": call["end"], "nargs": call["nargs"],
                                           "struct_ret": call.get("struct_ret", False),
                                           "callee_ptypes": (callee_def or {}).get("ptypes"),
                                           "callee_pnames": (callee_def or {}).get("params"),
                                           "caller_params": definition["params"],
                                           "caller_ptypes": definition.get("ptypes"),
                                           "actionable": meaningful > call["words"]})
                if no_proto(call["proto"]) and callee_params and not variadic:
                    # through a declaration with no prototype: the C says nothing of what the callee takes
                    sites["noproto"].append({**base, "callee": call["callee"], "callee_symbol": program.name(target),
                                             "line": call["line"], "c_words": call["words"],
                                             "callee_words": callee_words,
                                             "status": "short" if call["words"] is not None
                                             and call["words"] < callee_words else "complete"})
                if call["used"] and callee_def is not None and returns_void(callee_def["type"]) \
                        and any(r.r0_used_after for r in group):
                    callee_analysis = program.analyses[target]
                    sites["void"].append({**base, "callee": call["callee"], "callee_symbol": program.name(target),
                                          "callee_source": by_key[target][0]["source"], "line": call["line"],
                                          "proto": call["proto"], "callee_return_r0": sorted(callee_analysis.return_r0),
                                          "rom_sites": [hex(r.address) for r in group]})
            if not paired:
                unpaired.append({"caller": m["source_symbol"], "callee": calls[0]["callee"],
                                 "c": len(calls), "rom": len(roms)})

    # Registers a caller passes on without declaring them: follow them up to the callers' callers.
    callers = rom_callers(program)
    for site in sites["short"]:
        undeclared = {reg: v for reg, vs in site["missing"].items() for v in vs if v.endswith("(undeclared)")}
        if undeclared:
            key = next(k for k, (m, _) in by_key.items() if m["source_symbol"] == site["caller"]
                       and m["source"] == site["source"])
            site["chain"] = {reg: chain_values(program, by_key, callers, key, int(v[5])) for reg, v in undeclared.items()}
    for site in sites["forward"]:
        key = next(k for k, (m, _) in by_key.items() if m["source_symbol"] == site["caller"] and m["source"] == site["source"])
        site["chain"] = {f"r{reg}": chain_values(program, by_key, callers, key, reg)
                         for reg in range(site["c_words"], site["rom_words"]) if reg in program.params.get(key, ())}
    for site in sites["short"] + sites["forward"]:
        if site.get("chain"):
            site["chain_actionable"] = all(leaf["class"] == "value" for leaves in site["chain"].values()
                                           for leaf in leaves) and all(site["chain"].values())

    # struct returns declared both ways, across units
    forms: dict[tuple, dict] = {}
    records = set()
    for summary in summaries.values():
        records.update(summary.get("records", ()))
    for m in matches:
        s = summaries[m["source"]]
        bindings = {name: int(v, 16) & ~1 for name, v in m.get("bindings", {}).items()}
        for fn in s["functions"].values():
            for call in fn["calls"]:
                if call["callee"] in bindings and call["proto"]:
                    forms.setdefault(bindings[call["callee"]], {}).setdefault(
                        struct_form(call["proto"], records), set()).add(m["source"])
        definition = s["functions"].get(m["source_symbol"])
        sym = next((f for f in program.modules[m["module"]].functions.values() if f.name == m["symbol"]), None)
        if definition and sym:
            forms.setdefault(sym.address, {}).setdefault(struct_form(definition["type"], records), set()).add(
                m["source"] + " (definition)")
    for address, by_form in sorted(forms.items()):
        kinds = {k for k in by_form if k in ("value", "pointer")}
        if kinds == {"value", "pointer"}:
            sites["struct"].append({"address": hex(address),
                                    "value": sorted(by_form["value"]), "pointer": sorted(by_form["pointer"])})

    report = {"counts": {k: len(v) for k, v in sites.items()}, "sites": sites,
              "unpaired": unpaired, "parse_errors": parse_errors,
              "unresolved_rom_functions": [program.name(k) for k, a in program.analyses.items() if a.unresolved]}
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=1), encoding="utf-8")
    return report


def rom_callers(program) -> dict[tuple, list]:
    """(module, address) -> [(caller key, CallSite)], every candidate of a shared overlay address."""
    out: dict[tuple, list] = {}
    for key, analysis in program.analyses.items():
        for call in analysis.calls:
            if call.target and call.kind in ("call", "tail"):
                for alt in program.alternatives.get(call.target, {call.target}):
                    out.setdefault(alt, []).append((key, call))
    return out


def chain_values(program, by_key, callers, key, reg: int, depth: int = 0, seen=None) -> list[dict]:
    """What every ROM caller of `key` holds in `reg` at its call; a caller that holds its own register
    `reg` there without declaring it is followed to its callers in turn (a forwarding chain)."""
    seen = set() if seen is None else seen
    if (key, reg) in seen or depth > 6:
        return [{"caller": program.name(key), "value": "cycle", "class": "garbage"}]
    seen.add((key, reg))
    leaves = []
    for caller, call in callers.get(key, ()):
        value = call.values[reg]
        _, definition = by_key.get(caller, (None, None))
        params = definition["params"] if definition else None
        m = re.fullmatch(r"param(\d)", value)
        if m and (params is None or int(m.group(1)) >= len(params)):
            sub = chain_values(program, by_key, callers, caller, int(m.group(1)), depth + 1, seen)
            leaves.extend(sub or [{"caller": program.name(caller), "value": value + " (no callers)",
                                   "class": "garbage"}])
            continue
        leaves.append({"caller": program.name(caller), "site": hex(call.address),
                       "value": describe(value, params), "class": value_class(value, params) if params is not None
                       else ("garbage" if value_class(value, ["x"] * 4) == "garbage" else "value")})
    return leaves


def struct_form(qual: str, records: set) -> str:
    """`value` for `T f(...)` with T a structure, `pointer` for `void f(T *, ...)`, else `other`."""
    ret, _, params = qual.partition("(")
    ret = ret.strip()
    if ret.startswith(("struct ", "union ")) and "*" not in ret:
        return "value"
    if ret in records:
        return "value"
    if ret == "void" and params.split(",")[0].strip().endswith("*"):
        return "pointer"
    return "other"


# ---------------------------------------------------------------------------
# Verification of edited sources


def eu_wrappers() -> dict[str, list[Path]]:
    """US source -> the EU wrappers that include it."""
    result: dict[str, list[Path]] = {}
    for path in (ROOT / "eu").rglob("*.c"):
        text = path.read_text(encoding="utf-8", errors="replace")
        for inc in re.findall(r'#include\s+"(src/[^"]+)"', text):
            result.setdefault(inc, []).append(path)
    return result


def eu_object(wrapper: Path, mode: str, out: Path) -> bytes:
    """Compile an EU wrapper as eu/tools/_run_mwcc.py does; returns its code and relocations."""
    import compile_match as cm

    compilers = json.loads((ROOT / "eu/config/arm9/file_compilers.json").read_text(encoding="utf-8"))
    selected = compilers.get(wrapper.relative_to(ROOT / "eu").as_posix(), "2.0/sp2p4")
    if not selected.startswith(("dsi/", "2.0/", "1.2/")):
        raise RuntimeError(f"{wrapper}: built with {selected}, not checked here")
    exe = ROOT / ".tools/mwccarm/mwccarm" / selected / "mwccarm.exe"
    flags = ["-O4,p", "-proc", "arm946e", "-interworking", "-lang", "c99", "-enum", "int", "-char", "signed",
             "-inline", "on,noauto", "-Cpp_exceptions", "off", "-gccext,on", "-i", str(ROOT), "-i", str(ROOT / "include")]
    if selected == "2.0/sp2p3":
        flags += ["-fp", "soft", "-ipa", "file"]
    if mode == "thumb":
        flags.append("-thumb")
    env = dict(os.environ, LM_LICENSE_FILE=str(ROOT / ".tools/mwccarm/mwccarm/license.dat"))
    done = subprocess.run([*cm.launcher(), str(exe), "-c", *flags, "-o", str(out), str(wrapper)],
                          cwd=ROOT, env=env, capture_output=True, text=True)
    if done.returncode:
        raise RuntimeError(f"{wrapper}: {done.stdout}{done.stderr}"[-600:])
    return object_digest(out)


def object_digest(path: Path) -> bytes:
    """Code, data and relocations of an object (no names of temporary files)."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection

    h = hashlib.sha256()
    with path.open("rb") as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name(".symtab")
        for section in elf.iter_sections():
            if section.name.startswith((".text", ".data", ".rodata", ".bss", ".init", ".sdata")):
                h.update(section.name.encode() + section.data())
            if isinstance(section, RelocationSection):
                h.update(section.name.encode())
                for rel in section.iter_relocations():
                    sym = symtab.get_symbol(rel["r_info_sym"]).name if symtab else ""
                    h.update(f"{rel['r_offset']}:{rel['r_info_type']}:{sym}:{rel['r_addend'] if rel.is_RELA() else 0};".encode())
    return h.digest()


def cmd_verify(files: list[str], jobs: int, eu: bool) -> int:
    """Rebuild the US matches whose source is in `files` and compare with the ROM; with --eu,
    also compile every EU wrapper of those files at HEAD and now and compare the objects."""
    import tempfile

    import compile_match as cm
    import match_tool as mt

    wanted = {Path(f).as_posix() for f in files}
    entries = [m for m in matched_units() if m["source"] in wanted]
    mt.inventory()

    def check(entry):
        name, info, target = mt.target_bytes(entry["module"], entry["symbol"])
        with tempfile.TemporaryDirectory(prefix="abi-", dir=ROOT / "build") as temp:
            try:
                cm.compile_entry(entry, info["address"], Path(temp) / "o.bin")
                return None if (Path(temp) / "o.bin").read_bytes() == target else "bytes differ"
            except (RuntimeError, OSError) as error:
                return str(error).strip()[-300:] or "error"

    with ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(check, entries))
    bad = [(e, r) for e, r in zip(entries, results) if r]
    print(f"US: {len(entries) - len(bad)} of {len(entries)} matches verified")
    for e, r in bad:
        print(f"  BROKEN {e['source']}: {r}")
    missing = wanted - {e["source"] for e in entries}
    for f in sorted(missing):
        print(f"  (not a match source: {f})")
    eu_bad = 0
    if eu:
        wrappers = eu_wrappers()
        modes = {m["source"]: m["mode"] for m in matched_units()}
        for f in sorted(wanted):
            ws = wrappers.get(f, [])
            if not ws:
                continue
            current = (ROOT / f).read_bytes()
            head = subprocess.run(["git", "show", f"HEAD:{f}"], cwd=ROOT, capture_output=True).stdout
            with tempfile.TemporaryDirectory(prefix="abi-eu-", dir=ROOT / "build") as temp:
                try:
                    (ROOT / f).write_bytes(head)
                    before = [eu_object(w, modes.get(f, "arm"), Path(temp) / f"b{i}.o") for i, w in enumerate(ws)]
                finally:
                    (ROOT / f).write_bytes(current)
                try:
                    after = [eu_object(w, modes.get(f, "arm"), Path(temp) / f"a{i}.o") for i, w in enumerate(ws)]
                except RuntimeError as error:
                    print(f"  EU BROKEN {f}: {error}")
                    eu_bad += 1
                    continue
            for w, b, a in zip(ws, before, after):
                if a != b:
                    eu_bad += 1
                    print(f"  EU CHANGED {w.relative_to(ROOT)} (includes {f})")
        print(f"EU: {eu_bad} wrapper objects changed or broken")
    return 1 if bad or eu_bad else 0


# ---------------------------------------------------------------------------
# Mechanical fixes for short calls


def c_literal(value: str) -> str | None:
    m = re.fullmatch(r"const\((0x[0-9a-f]+)\)", value)
    if not m:
        return None
    number = int(m.group(1), 16)
    if number >= 0x80000000:
        return str(number - (1 << 32))
    return str(number) if number < 0x100 else hex(number)


SCALAR = re.compile(r"(unsigned |signed )?(int|char|short|long)|[su](8|16|32)|BOOL|fx(16|32)")


def site_arguments(site: dict) -> list[tuple[str, str, str]] | None:
    """(type, name, expression) for each argument a short call should add, or None if not mechanical."""
    offset = 1 if site.get("struct_ret") else 0
    out = []
    for reg in range(site["c_words"], site["pass_words"]):
        values = site["missing"].get(f"r{reg}")
        if not values or len(values) != 1:
            return None
        value = values[0]
        index = reg - offset
        ptypes, pnames = site.get("callee_ptypes") or [], site.get("callee_pnames") or []
        m = re.fullmatch(r"param(\d) \((\w+)\)", value)
        if m:
            expression = m.group(2)
            caller_index = int(m.group(1))
            fallback_type = (site.get("caller_ptypes") or [])[caller_index] if caller_index < len(
                site.get("caller_ptypes") or []) else "u32"
        else:
            expression = c_literal(value)
            fallback_type = "int"
            if expression is None:
                return None
        if m:
            ctype = fallback_type  # the caller's own parameter, passed as it is (no conversion)
        else:
            ctype = ptypes[index] if index < len(ptypes) and SCALAR.fullmatch(ptypes[index]) else fallback_type
        name = pnames[index] if index < len(pnames) and pnames[index] else f"arg{index}"
        out.append((ctype, name, expression))
    return out


def apply_short_fixes(unit: str, sites: list[dict]) -> str | None:
    """Edit one unit's calls and the declarations they go through; returns the new text or None."""
    path = ROOT / unit
    text = path.read_text(encoding="utf-8")
    raw = text.encode("utf-8")
    edits = []
    added: dict[str, tuple[int, list]] = {}
    for site in sites:
        args = site_arguments(site)
        if not args or site.get("begin") is None or site.get("end") is None:
            return None
        end = site["end"]
        if raw[end:end + 1] != b")":
            return None
        expressions = ", ".join(a[2] for a in args)
        insert = (", " if site["nargs"] else "") + expressions
        edits.append((end, insert))
        previous = added.get(site["callee"])
        if previous and (previous[0] != site["nargs"] or [a[0] for a in previous[1]] != [a[0] for a in args]):
            return None
        added[site["callee"]] = (site["nargs"], args, site)
    for end, insert in sorted(edits, reverse=True):
        raw = raw[:end] + insert.encode() + raw[end:]
    text = raw.decode("utf-8")
    first_body = re.search(r"\)\s*\{", text)
    limit = first_body.start() if first_body else len(text)
    for callee, (nargs, args, site) in added.items():
        pattern = re.compile(r"(?m)^([ \t]*(?:extern\s+)?[^\n;{}=()]*?\b" + re.escape(callee) + r"\s*\()([^()]*)(\)\s*;)")
        m = pattern.search(text, 0, limit) or pattern.search(text)
        if not m or "=" in m.group(1):
            return None
        params = [p.strip() for p in m.group(2).split(",")] if m.group(2).strip() not in ("", "void") else []
        if len(params) != nargs:
            if params or nargs:
                return None
        ptypes = site.get("callee_ptypes") or []
        pnames = site.get("callee_pnames") or []
        new_params = params + [f"{t} {n}" if not t.endswith("*") else f"{t}{n}" for t, n, _ in args]
        text = text[:m.start(2)] + ", ".join(new_params) + text[m.end(2):]
    return text


def cmd_fix_short(report_path: Path, jobs: int, dry: bool, only: str | None) -> int:
    report = json.loads(report_path.read_text(encoding="utf-8"))
    by_unit: dict[str, list] = {}
    for site in report["sites"]["short"]:
        if site.get("actionable") and (only is None or only in site["source"]):
            by_unit.setdefault(site["source"], []).append(site)
    fixed, skipped, failed = [], [], []
    for unit, sites in sorted(by_unit.items()):
        new = apply_short_fixes(unit, sites)
        if new is None:
            skipped.append(unit)
            continue
        if dry:
            print(f"would fix {unit}: " + "; ".join(f"{s['callee']}+{s['pass_words'] - s['c_words']}" for s in sites))
            continue
        path = ROOT / unit
        old = path.read_bytes()
        path.write_text(new, encoding="utf-8")
        shared = any(s["shared_with_eu"] for s in sites)
        status = cmd_verify([unit], jobs, shared)
        if status:
            path.write_bytes(old)
            failed.append(unit)
        else:
            fixed.append(unit)
    print(f"fixed {len(fixed)} units, failed (reverted) {len(failed)}, not mechanical {len(skipped)}")
    for u in failed:
        print("  FAILED", u)
    for u in skipped:
        print("  MANUAL", u)
    return 0


# ---------------------------------------------------------------------------
# Structure results declared in the other form: portable blocks (the form EU #4 settled on)

PORTABLE_NOTE = ("/* {name} is defined in the {form} form. CodeWarrior passes the result's address in r0 either way,\n"
                 "   and this unit's form gives the ROM's code; other compilers declare the defining form and call it through\n"
                 "   {helper}. */\n")


def _named_params(params: str) -> list[tuple[str, str]] | None:
    """[(declaration with a name, name)] for a C parameter list; None if it is not simple."""
    params = params.strip()
    if params in ("", "void"):
        return []
    out = []
    for i, part in enumerate(p.strip() for p in params.split(",")):
        if "(" in part or part == "...":
            return None
        m = re.fullmatch(r"(.*?[\s*])([A-Za-z_]\w*)", part)
        if m and m.group(1).strip() and m.group(2) not in ("int", "u32", "s32", "fx32", "u16", "s16", "u8", "s8",
                                                           "BOOL", "char", "short", "long", "unsigned", "signed"):
            out.append((part, m.group(2)))
        else:
            out.append((f"{part} a{i}" if not part.endswith("*") else f"{part}a{i}", f"a{i}"))
    return out


def portable_struct_block(unit_text: str, name: str, defined_form: str) -> str | None:
    """Rewrite one unit so that its declaration of `name` sits in a portable block; None if not simple."""
    decls = list(re.finditer(r"(?m)^extern\s+([^;()]*?)\b" + re.escape(name) + r"\s*\(([^()]*)\)\s*;[ \t]*\n", unit_text))
    if len(decls) != 1 or "__MWERKS__" in unit_text and name + "Value" in unit_text:
        return None
    decl = decls[0]
    ret, params = decl.group(1).strip(), decl.group(2)
    named = _named_params(params)
    if named is None:
        return None
    if defined_form == "pointer":
        # this unit says `T f(P)`; the definition is `void f(T *out, P)`
        helper = name + "Value"
        other_params = ", ".join([f"{ret} *out"] + [d for d, _ in named])
        inline = (f"static inline {ret} {helper}({', '.join(d for d, _ in named) or 'void'})\n{{\n    {ret} out;\n\n"
                  f"    {name}({', '.join(['&out'] + [n for _, n in named])});\n    return out;\n}}\n")
        other = f"extern void {name}({other_params});\n"
    else:
        # this unit says `void f(T *out, P)`; the definition is `T f(P)`
        if ret != "void" or not named or "*" not in named[0][0]:
            return None
        first = named[0][0]
        struct = re.sub(r"\*\s*" + re.escape(named[0][1]) + r"$", "", first).strip()
        struct = re.sub(r"^const\s+", "", struct)
        helper = name + "Into"
        rest = named[1:]
        other = f"extern {struct} {name}({', '.join(d for d, _ in rest) or 'void'});\n"
        inline = (f"static inline void {helper}({', '.join(d for d, _ in named)})\n{{\n"
                  f"    *{named[0][1]} = {name}({', '.join(n for _, n in rest)});\n}}\n")
    note = PORTABLE_NOTE.format(name=name, form=defined_form, helper=helper)
    block = (note + "#if defined(__MWERKS__)\n" + decl.group(0) + f"#define {helper} {name}\n#else\n" + other + inline
             + "#endif\n")
    head, tail = unit_text[:decl.start()], unit_text[decl.end():]
    tail = re.sub(r"\b" + re.escape(name) + r"(\s*\()", helper + r"\1", tail)
    return head + block + tail


def clang_errors(unit: str) -> int:
    """Errors clang (not CodeWarrior: the other branch of portable blocks) finds in a unit."""
    flags = [f for f in CLANG_FLAGS if f not in ("-Xclang", "-ast-dump=json")]
    done = subprocess.run([clang(), *flags, "-I", str(ROOT / "include"), "-x", "c", unit], cwd=ROOT,
                          capture_output=True, text=True)
    return done.stderr.count("error:")


def cmd_fix_struct(report_path: Path, jobs: int) -> int:
    report = json.loads(report_path.read_text(encoding="utf-8"))
    matches = {m["source"]: m for m in matched_units()}
    fixed, failed = [], []
    for site in report["sites"]["struct"]:
        defined = "value" if any(v.endswith("(definition)") for v in site["value"]) else "pointer"
        units = site["pointer"] if defined == "value" else site["value"]
        definition = next(v for v in site["value"] + site["pointer"] if v.endswith("(definition)"))
        def_entry = matches[definition.replace(" (definition)", "")]
        address = int(site["address"], 16)
        for unit in units:
            entry = matches.get(unit)
            if entry is None:
                continue
            names = [n for n, v in entry.get("bindings", {}).items() if int(v, 16) & ~1 == address]
            path = ROOT / unit
            old = path.read_text(encoding="utf-8")
            new = old
            for name in names:
                new = portable_struct_block(new, name, defined) or new
            if new == old:
                failed.append((unit, "not simple"))
                continue
            before = clang_errors(unit)
            path.write_text(new, encoding="utf-8")
            after = clang_errors(unit)
            status = 1 if after > before else cmd_verify([unit], jobs, True)
            if status:
                path.write_text(old, encoding="utf-8")
                failed.append((unit, "clang errors in the other branch" if after > before else "verify"))
            else:
                fixed.append((unit, names))
    print(f"portable blocks in {len(fixed)} units; {len(failed)} left")
    for unit, why in failed:
        print("  LEFT", unit, str(why)[:200].replace("\n", " "))
    return 0


def cmd_show(symbol: str) -> None:
    program = abi_rom.cached_program()
    for key, analysis in program.analyses.items():
        if analysis.function.name == symbol or f"{analysis.function.address:08x}" == symbol.lower()[-8:]:
            print(f"{key[0]}:{analysis.function.name} {analysis.function.mode} params r{sorted(program.params[key])}"
                  f" return r0 {sorted(analysis.return_r0)}")
            for call in analysis.calls:
                print(f"  {call.address:#x} {call.kind:5} {program.name(call.target):40} {call.values}"
                      f"{' r0 used after' if call.r0_used_after else ''}")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    s = sub.add_parser("scan")
    s.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    s.add_argument("--out", type=Path, default=CACHE / "report.json")
    sh = sub.add_parser("show")
    sh.add_argument("symbol")
    v = sub.add_parser("verify")
    v.add_argument("files", nargs="+")
    v.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    v.add_argument("--eu", action="store_true")
    fx = sub.add_parser("fix-short", help="pass the caller's parameter or a constant where the ROM does")
    fx.add_argument("--report", type=Path, default=CACHE / "report.json")
    fx.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    fx.add_argument("--dry-run", action="store_true")
    fx.add_argument("--only", help="only units whose path contains this")
    fs = sub.add_parser("fix-struct", help="portable blocks for structure results declared in the other form")
    fs.add_argument("--report", type=Path, default=CACHE / "report.json")
    fs.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    args = parser.parse_args()
    if args.command == "fix-struct":
        return cmd_fix_struct(args.report, args.jobs)
    if args.command == "fix-short":
        return cmd_fix_short(args.report, args.jobs, args.dry_run, args.only)
    if args.command == "verify":
        return cmd_verify(args.files, args.jobs, args.eu)
    if args.command == "scan":
        report = scan(args.jobs, args.out)
        print(json.dumps(report["counts"]), f"unpaired groups {len(report['unpaired'])}",
              f"parse errors {len(report['parse_errors'])}", f"-> {args.out}")
    else:
        cmd_show(args.symbol)
    return 0


if __name__ == "__main__":
    sys.exit(main())
