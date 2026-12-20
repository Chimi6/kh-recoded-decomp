#!/usr/bin/env python3
"""Port verified EU (BK9P) C to the unmatched US (BK9E) twins.

The reverse of us_to_eu.py. US and EU functions are paired by their place in each
module (same order, same sizes). The EU source is flattened to one self-contained US
source (local headers inlined, unused declarations dropped, names moved to the US
convention), compiled with the pinned compilers and linked at the US address. It is
registered in matches.json only when every byte equals the US ROM.

    python tools/eu_to_us.py [--jobs N] [--dry-run] [--module ovNNN]
"""

from __future__ import annotations

import argparse
import difflib
import json
import os
import re
import sys
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compile_match as cm  # noqa: E402
import days_port as dp  # noqa: E402
import match_tool as mt  # noqa: E402
from dedupe_regions import module_functions  # noqa: E402

ROOT = cm.ROOT
EU = ROOT / "eu"
US_INCLUDE = ROOT / "include"
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+["<]([^">]+)[">][^\n]*$', re.M)
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
IDENT = re.compile(r"[A-Za-z_]\w*")
PLACEHOLDER = re.compile(r"^(?:func|data)_(?:ov\d{3}_)?[0-9a-f]{8}$")
EU_COMPILERS = {"dsi/1.1": "mwccarm-4.0-1018", "dsi/1.3p1": "mwccarm-4.0-1036", "2.0/sp2p4": "mwccarm-3.0-139",
                "2.0/sp2p3": "mwccarm-3.0-138", "dsi/1.1p1": "mwccarm-4.0-1024"}


# --------------------------------------------------------------------------- pairing

def eu_sources() -> dict[str, list[Path]]:
    found = defaultdict(list)
    for top in ("src", "libs"):
        for path in (EU / top).rglob("*.c"):
            found[path.stem].append(path)
    return found


def pairs(only: str | None) -> tuple[list[tuple], dict[tuple[str, int], tuple[str, int]]]:
    """Unmatched US functions with a C twin, and every paired EU name by US module and address."""
    done = {(m["module"], m["symbol"]) for name in ("matches.json", "asm_matches.json")
            for m in json.loads((ROOT / name).read_text(encoding="utf-8"))["matches"]}
    us_modules = module_functions(ROOT / "config" / "bk9e" / "arm9")
    eu_modules = module_functions(EU / "config" / "arm9")
    sources = eu_sources()
    work, twins = [], {}
    for module, us_rows in us_modules.items():
        eu_rows = eu_modules.get(module, [])
        matcher = difflib.SequenceMatcher(None, [r[1] for r in us_rows], [r[1] for r in eu_rows], autojunk=False)
        for tag, a0, a1, b0, b1 in matcher.get_opcodes():
            if a1 - a0 != b1 - b0:
                continue
            for us, eu in zip(us_rows[a0:a1], eu_rows[b0:b1]):
                twins[(module, us[0])] = (eu[2], eu[0])
                if (module, us[2]) in done or (only and module != only):
                    continue
                folder = f"overlays/{module}/" if module.startswith("ov") else ""
                found = [p for p in sources.get(eu[2], ()) if folder in p.as_posix()] or sources.get(eu[2], [])
                if len(found) == 1:
                    work.append((module, us, eu, found[0]))
    return work, twins


# --------------------------------------------------------------------------- flattening

def resolve(name: str, parent: Path) -> Path:
    for base in (parent, EU, EU / "include", ROOT):
        if (base / name).is_file():
            return (base / name).resolve()
    raise RuntimeError(f"header not found: {name}")


def flatten(path: Path, seen: set[Path], shared: list[str]) -> str:
    """The source with local headers inlined; headers the US tree already has stay includes."""
    if path in seen:
        return ""
    seen.add(path)
    text = COMMENT.sub(lambda m: " " if "\n" not in m.group(0) else "\n", path.read_text(encoding="utf-8"))
    guard = re.search(r"^\s*#\s*ifndef\s+(\w+)\s*\n\s*#\s*define\s+\1\b[^\n]*\n(.*)\n\s*#\s*endif\s*$", text, re.S)
    if guard:
        text = guard.group(2)

    def replace(match: re.Match) -> str:
        name = match.group(1).removeprefix("../include/")
        if (US_INCLUDE / name).is_file() and not (path.parent / name).is_file():
            if name not in shared:
                shared.append(name)
            return ""
        return flatten(resolve(name, path.parent), seen, shared)

    wrapped = re.search(r'#\s*include\s+"src/[^"]+\.c"', text)
    defines = re.findall(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\w+)[ \t]*$", text, re.M) if wrapped else []
    if wrapped:
        text = re.sub(r"^[ \t]*#[ \t]*define[ \t]+\w+[ \t]+\w+[ \t]*\n", "", text, flags=re.M)
    text = INCLUDE.sub(replace, text)
    return rename(text, dict(defines))


def rename(text: str, names: dict[str, str]) -> str:
    return IDENT.sub(lambda m: names.get(m.group(0), m.group(0)), text) if names else text


def chunks(text: str) -> list[str]:
    """Top-level declarations, definitions and preprocessor directives."""
    out, start, depth, i, body = [], 0, 0, 0, False
    while i < len(text):
        char = text[i]
        if depth == 0 and char == "#" and not text[start:i].strip():
            end = i
            while True:
                end = text.find("\n", end)
                if end < 0:
                    end = len(text)
                    break
                if text[end - 1] != "\\":
                    break
                end += 1
            out.append(text[start:end].strip())
            start = i = end
            continue
        if char in "\"'":
            i += 1
            while text[i] != char:
                i += 2 if text[i] == "\\" else 1
        elif char in "({":
            if depth == 0 and char == "{":
                body = text[start:i].rstrip().endswith(")")
            depth += 1
        elif char in ")}":
            depth -= 1
            if depth == 0 and char == "}" and body:
                out.append(text[start:i + 1].strip())
                start = i + 1
        elif char == ";" and depth == 0:
            out.append(text[start:i + 1].strip())
            start = i + 1
        i += 1
    if text[start:].strip():
        out.append(text[start:].strip())
    return [c for c in out if c]


def declared(chunk: str) -> set[str]:
    """Names a chunk introduces; empty for chunks that are always kept."""
    if chunk.startswith("#"):
        define = re.match(r"#\s*define\s+(\w+)", chunk)
        return {define.group(1)} if define else set()
    names = set(re.findall(r"^(?:typedef\s+)?(?:struct|union|enum)\s+(\w+)", chunk))
    if re.match(r"(?:typedef\s+)?enum\b", chunk):
        names |= set(re.findall(r"[{,]\s*(\w+)", chunk))
    flat = re.sub(r"\{.*\}", " ", chunk, flags=re.S)
    if chunk.startswith("typedef"):
        pointer = re.search(r"\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\])?\s*\)\s*\(", flat)
        last = re.search(r"(\w+)\s*(?:\[[^;]*\])?\s*;\s*$", flat)
        names |= {m.group(1) for m in (pointer, last) if m}
    else:
        head = re.sub(r"=.*", "", flat, flags=re.S)
        function = re.search(r"(\w+)\s*\(", head)
        names |= {function.group(1)} if function else set()
        names |= set(re.findall(r"(\w+)\s*(?:\[[^\]]*\]\s*)*(?=[;,]|$)", head.strip()))
    return names


def extern_data(text: str) -> str:
    """Declare the data an EU source defines: the US build owns it in data_matches.json."""
    out = []
    for part in chunks(text):
        head = re.sub(r"=.*", "", part, flags=re.S).rstrip("; \n")
        if (part[:1] not in "#" and not re.match(r"(?:extern|typedef|struct\s+\w+\s*\{|enum|union)\b", part)
                and "(" not in re.sub(r"__attribute__\s*\(\(.*?\)\)\)?", "", head) and part.endswith(";")):
            head = re.sub(r"\s*__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", "", head)
            part = "extern " + re.sub(r"^static\s+", "", head) + ";"
        out.append(part)
    return "\n".join(out)


def header_text(name: str, root: Path, seen: set[str]) -> str:
    """A shared header with its own includes expanded, without guards or comments."""
    if name in seen or not (root / name).is_file():
        return ""
    seen.add(name)
    text = COMMENT.sub(" ", (root / name).read_text(encoding="utf-8"))
    text = INCLUDE.sub(lambda m: header_text(m.group(1), root, seen), text)
    return re.sub(r"^[ \t]*#[ \t]*(?:ifndef|ifdef|if|else|endif|define[ \t]+\w+_H_?)\b[^\n]*$", "", text, flags=re.M)


def merge_shared(body: str, shared: list[str]) -> str:
    """Add what the EU copy of a shared header has and the US copy lacks; drop what the US copy already has."""
    seen: set[str] = set()
    have = {n for name in shared for c in chunks(header_text(name, US_INCLUDE, seen)) for n in declared(c)}
    seen = set()
    extra = [c for name in shared for c in chunks(header_text(name, EU, seen))
             if declared(c) and not declared(c) & have]
    own = [c for c in chunks(body) if not declared(c) or not declared(c) <= have]
    return "\n".join(extra + own)


def prune(text: str, function: str) -> str:
    """Keep only what the function needs."""
    parts = chunks(text)
    asserts = {m.group(1) for p in parts if (m := re.match(r"#\s*define\s+(\w+)\([^)]*\)\s*\\?\s*typedef char", p))}
    parts = [p for p in parts if not p.startswith("#undef") and (m := re.match(r"\w+", p)) is None
             or p[:1] != "#" and m.group(0) not in asserts or p.startswith("#define")
             or p.startswith("#pragma")]
    names = [declared(p) for p in parts]
    keep = {i for i, (p, n) in enumerate(zip(parts, names)) if function in n or not n}
    used: set[str] = set()
    while True:
        for i in keep:
            used |= set(IDENT.findall(parts[i]))
        grown = keep | {i for i, n in enumerate(names) if n & used}
        if grown == keep:
            break
        keep = grown
    out = []
    for i in sorted(keep):
        same_kind = out and (parts[i].startswith("extern") and out[-1].startswith("extern")
                             or parts[i].startswith("#define") and out[-1].startswith("#define"))
        out += ([] if same_kind or not out else [""]) + [parts[i]]
    return re.sub(r"\n[ \t]*\n(?:[ \t]*\n)+", "\n\n", re.sub(r"[ \t]+$", "", "\n".join(out), flags=re.M)) + "\n"


# --------------------------------------------------------------------------- porting

def stem(name: str, eu_address: int | None) -> str:
    """An EU name without its own address suffix."""
    suffix = re.fullmatch(r"(.+?)(?:_ov\d{3})?_([0-9a-f]{8})", name)
    return suffix.group(1) if suffix and (eu_address is None or int(suffix.group(2), 16) == eu_address & ~1) else name


class Names:
    """US spelling for every external the ported sources use."""

    def __init__(self, twins: dict):
        self.twins = twins
        self.by_address: dict[int, list[tuple[str, str]]] = defaultdict(list)
        matched = {(m["module"], m["symbol"]): m["source_symbol"]
                   for m in json.loads((ROOT / "matches.json").read_text(encoding="utf-8"))["matches"]}
        for module, data in mt.inventory().items():
            if module == "arm7":
                continue
            for symbol, info in data["symbols"].items():
                self.by_address[info["address"]].append((module, matched.get((module, symbol), symbol)))
        self.data: dict[tuple[str, int], str] = {}
        for path in (ROOT / "config" / "bk9e" / "arm9").rglob("symbols.txt"):
            module = "arm9" if path.parent.name == "arm9" else path.parent.name
            for line in path.read_text(encoding="utf-8").splitlines():
                found = re.match(r"(\S+) kind:(?!function)\S+ addr:0x([0-9a-f]+)", line)
                if found:
                    self.data.setdefault((module, int(found.group(2), 16)), found.group(1))

    def spell(self, eu_name: str, value: int, owners: list[str]) -> str:
        if eu_name in mt.RUNTIME_HELPERS and mt.RUNTIME_HELPERS[eu_name] == value & ~1:
            return eu_name
        address = value & ~1
        options = [(m, n) for m, n in self.by_address.get(address, ()) if m in owners]
        base = stem(eu_name, None)
        if options:
            return options[0][1] if not PLACEHOLDER.match(options[0][1]) or PLACEHOLDER.match(eu_name) or base == "func" \
                else f"{base}_{address:08x}"
        if PLACEHOLDER.match(eu_name) or base in ("data", "func"):
            for owner in owners:
                if (owner, value) in self.data:
                    return self.data[(owner, value)]
            prefix = f"data_{owners[0]}" if owners and owners[0].startswith("ov") else "data"
            return f"{prefix}_{value:08x}"
        return f"{base}_{value:08x}"


def owners_of(module: str, start: int, stop: int) -> dict[int, list[str]]:
    """Relocation offset -> US modules that may own the target."""
    out = {}
    for line in (mt.config_dir(module) / "relocs.txt").read_text(encoding="utf-8").splitlines():
        found = mt.RELOC_LINE.match(line)
        if found and start <= int(found.group(1), 16) < stop:
            overlays = re.fullmatch(r"overlays?\(([0-9,]+)\)", found.group(4))
            out[int(found.group(1), 16) - start] = (
                [f"ov{int(n):03}" for n in overlays.group(1).split(",")] if overlays
                else ["arm9" if found.group(4) == "main" else found.group(4)])
    return out


def compile_text(text: str, source_symbol: str, compiler: str, mode: str, area: Path) -> dict:
    import subprocess

    config = cm.compiler_config()
    variant = config["variants"][compiler]
    source, obj = area / f"{source_symbol}.c", area / f"{source_symbol}.o"
    source.write_text(text, encoding="utf-8")
    obj.unlink(missing_ok=True)
    flags = [*config["flags"], *variant.get("extra_flags", []), "-i", str(US_INCLUDE)] + (["-thumb"] if mode == "thumb" else [])
    done = subprocess.run([*cm.launcher(), str(ROOT / variant["executable"]), *flags, "-o", str(obj), str(source)],
                          cwd=ROOT, capture_output=True, text=True,
                          env=dict(os.environ, LM_LICENSE_FILE=str(ROOT / config["license"])))
    if done.returncode or not obj.exists():
        raise RuntimeError("compile: " + (done.stdout + done.stderr).strip()[-600:])
    found = [f for f in dp.read_functions(obj.read_bytes()) if f["name"] == source_symbol]
    if len(found) != 1:
        raise RuntimeError("compile: function not emitted")
    return found[0]


def self_contained(path: Path, function: str) -> str:
    """The source with the EU headers inlined too, for code that depends on the EU integer types."""
    shared: list[str] = []
    body = flatten(path, set(), shared)
    seen: set[str] = set()
    return prune("\n".join([header_text(name, EU, seen) for name in shared] + [body]), function)


def port(job, names: Names, selected: dict, temp: Path) -> dict:
    """The first spelling of the integer types that matches: US headers, plain int, then EU headers."""
    first = None
    for style in ("us", "us extern", "int", "int extern", "eu", "eu extern"):
        found = port_style(job, names, selected, temp, style)
        if found["status"] == "ok":
            return found
        first = first or found
    return first


def port_style(job, names: Names, selected: dict, temp: Path, style: str) -> dict:
    module, (address, size, symbol), (eu_address, eu_size, eu_name), path = job
    result = {"module": module, "symbol": symbol, "eu": eu_name, "size": size, "eu_source": path.relative_to(ROOT).as_posix()}
    mode = mt.inventory()[module]["modes"][symbol]
    target = mt.target_bytes(module, symbol)[2]
    area = temp / f"{module}_{symbol}_{style.replace(" ", "_")}"
    area.mkdir(parents=True)
    try:
        shared: list[str] = []
        body = flatten(path, set(), shared)
        includes = "".join(f'#include "{name}"\n' for name in shared)
        text = includes + "\n" + prune(merge_shared(body, shared), eu_name)
        if style.startswith("int"):
            text = rename(text, {"u32": "unsigned int", "s32": "int"})
        elif style.startswith("eu"):
            text = self_contained(path, eu_name)
        if style.endswith("extern"):
            text = extern_data(text)
    except (RuntimeError, IndexError) as error:
        return {**result, "status": "flatten", "detail": str(error)}
    wanted = EU_COMPILERS.get(selected.get(path.relative_to(EU).as_posix(), "2.0/sp2p4"))
    best = None
    for compiler in dict.fromkeys(["mwccarm-4.0-1036", wanted, *cm.compiler_config()["variants"]]):
        if compiler is None:
            continue
        try:
            compiled = compile_text(text, eu_name, compiler, mode, area)
        except RuntimeError as error:
            best = best or ("compile", str(error), compiler)
            continue
        code = bytes.fromhex(compiled["hex"])
        if len(code) != size or compiled["mode"] != mode:
            if not best or best[0] == "compile":
                best = ("size", f"{len(code)} vs {size}", compiler)
            continue
        bindings, why = dp.try_candidate(compiled, {"bytes": target, "address": address})
        if bindings is None:
            masked = {i for offset, *_ in compiled["relocs"] for i in range(offset, offset + 4)}
            wrong = sum(code[i] != target[i] for i in range(size) if i not in masked)
            if not best or best[0] in ("compile", "size") or (best[0] == "bytes" and wrong < int(best[1])):
                best = (why, str(wrong), compiler)
            continue
        owners = owners_of(module, address, address + size)
        places = {name: owners.get(offset, ["arm9"]) for offset, _, name, *_ in compiled["relocs"]}
        source_symbol = symbol if PLACEHOLDER.match(eu_name) else f"{stem(eu_name, None)}_{address:08x}"
        written = set(IDENT.findall(text))  # helpers the compiler adds keep their own names
        spelled = {name: names.spell(name, value, places[name]) if name in written else name
                   for name, value in bindings.items()}
        spelled[eu_name] = source_symbol
        if len(set(spelled.values())) != len(spelled):
            return {**result, "status": "names", "detail": json.dumps(spelled), "compiler": compiler}
        final = rename(text, spelled)
        entry = {"module": module, "symbol": symbol, "name": eu_name if PLACEHOLDER.match(eu_name) else stem(eu_name, None),
                 "source_symbol": source_symbol, "compiler": compiler, "mode": mode,
                 "bindings": {spelled[n]: hex(v) for n, v in bindings.items()}}
        callees = []
        # A callee that pairs with a different EU function means the twin is wrong.
        for name, value in bindings.items():
            known = [names.twins[(owner, value & ~1)][0] for owner in places[name] if (owner, value & ~1) in names.twins]
            if known and all(stem(twin, None) != stem(name, None) for twin in known):
                callees.append(f"{name} != {'/'.join(known)}")
        try:
            again = compile_text(final, source_symbol, compiler, mode, area)
            linked = cm.link_function((area / f"{source_symbol}.o").read_bytes(), source_symbol, address,
                                      {n: int(v, 16) for n, v in entry["bindings"].items()})
        except RuntimeError as error:
            return {**result, "status": "renamed", "detail": str(error), "compiler": compiler}
        if linked != target or not again:
            return {**result, "status": "renamed", "detail": "bytes", "compiler": compiler}
        return {**result, "status": "ok", "entry": entry, "text": final, "callees": callees, "style": style, "compiler": compiler}
    return {**result, "status": best[0], "detail": best[1], "compiler": best[2], "text": text}


def domains() -> dict[tuple[str, str], str]:
    catalog = json.loads((ROOT / "config" / "bk9e" / "organization.json").read_text(encoding="utf-8"))
    return {(module["module"], symbol): area["id"] for system in catalog["systems"] for module in system["modules"]
            for area in module["subsections"] for symbol in area["symbols"]}


def description(result: dict) -> str:
    """The comment the EU source carries above the function, if any."""
    text = (ROOT / result["eu_source"]).read_text(encoding="utf-8")
    found = re.search(r"/\*((?:(?!\*/).)*)\*/\s*\n[^\n;{}#/]*\b" + re.escape(result["eu"]) + r"\s*\([^;{]*\)\s*\{", text, re.S)
    comment = " ".join(re.sub(r"^\s*\*", "", found.group(1), flags=re.M).split()) if found else ""
    same = f"Same function as the verified EU match {result['eu']}"
    return f"{same}. {comment}" if comment else f"{same}; purpose not reviewed beyond that match."


def register(results: list[dict]) -> int:
    """Write the sources and append to matches.json what the normal verifier also accepts."""
    path = ROOT / "matches.json"
    manifest = json.loads(path.read_text(encoding="utf-8"))
    areas, added = domains(), 0
    for result in results:
        entry = result["entry"]
        domain = areas.get((entry["module"], entry["symbol"]), "unclassified_helpers")
        source = ROOT / "src" / entry["module"] / domain / f"{entry['source_symbol']}.c"
        if source.exists():
            print(f"skipped, source exists: {source.relative_to(ROOT).as_posix()}")
            continue
        target = mt.target_bytes(entry["module"], entry["symbol"])
        record = {"module": entry["module"], "symbol": entry["symbol"], "name": entry["name"], "language": "c",
                  "source": source.relative_to(ROOT).as_posix(), "source_symbol": entry["source_symbol"],
                  "compiler": entry["compiler"], "mode": entry["mode"], "bindings": entry["bindings"],
                  "behavior": description(result),
                  "evidence": f"Same code as verified EU {entry['module']}:{result['eu']} with the US calls and globals; "
                              f"rebuilt C matches all {result['size']} bytes.",
                  "uncertainty": "Ported from the EU decomp; names come from the EU source.", "domain": domain,
                  "origin": "ported from the verified EU (BK9P) C", "understanding": "unknown"}
        source.parent.mkdir(parents=True, exist_ok=True)
        source.write_text(result["text"], encoding="utf-8", newline="\n")
        with tempfile.TemporaryDirectory(dir=ROOT / "build") as temp:
            try:
                problems = mt.style_problems(result["text"])
                if problems:
                    raise RuntimeError("; ".join(problems))
                cm.compile_entry(record, target[1]["address"], Path(temp) / "out.bin")
                if (Path(temp) / "out.bin").read_bytes() != target[2]:
                    raise RuntimeError("bytes differ")
            except RuntimeError as error:
                source.unlink()
                print(f"rejected {entry['module']}:{entry['symbol']}: {error}")
                continue
        manifest["matches"].append(record)
        added += 1
    path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8", newline="\n")
    return added


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--jobs", type=int, default=8)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--module")
    args = parser.parse_args()
    work, twins = pairs(args.module)
    selected = json.loads((EU / "config" / "arm9" / "file_compilers.json").read_text(encoding="utf-8"))
    names = Names(twins)
    print(f"{len(work)} unmatched US functions with an EU C twin ({sum(w[1][1] for w in work):,} bytes)", flush=True)
    with tempfile.TemporaryDirectory(prefix="eu-to-us-", dir=ROOT / "build") as temp, \
            ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(lambda job: port(job, names, selected, Path(temp)), work))
    (ROOT / "build" / "eu_to_us.json").write_text(json.dumps(results, indent=1) + "\n", encoding="utf-8")
    ported = [r for r in results if r["status"] == "ok"]
    print(dict(Counter(r["status"] for r in results)), f"-> {len(ported)} match ({sum(r['size'] for r in ported):,} bytes)")
    if not args.dry_run:
        print(f"registered {register(ported)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
