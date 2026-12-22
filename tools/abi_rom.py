#!/usr/bin/env python3
"""Register-level facts about the US (BK9E) ARM9 functions, read from the ROM.

For every function in the dsd symbol lists this disassembles the reachable code
(ARM or Thumb, as symbols.txt says), builds an instruction-level control-flow
graph and computes:

  * params: which of r0-r3 the function reads before writing them on some path
    (its real register parameters). A call reads what its callee reads, so the
    sets are solved over the whole program until nothing changes.
  * call sites: every direct call (bl/blx immediate, jumps to another function:
    tail calls, and `bx`/`blx` through a register holding a function's address
    from a literal), with a symbolic description of what r0-r3 hold at the call
    (`param1`, `const(0x5)`, `ret(func_02001234#2)`, `load(param0+0x18)`). Where
    paths disagree (a loop variable, an if's arms) the writes reaching the call are
    named instead: `reach(insn @addr)` for one instruction, `mixed(a | b)`, `?`
    beyond four.
  * returns: what r0 holds at each return.

Used by tools/abi_scan.py; tests in tests/test_abi_scan.py.
"""

from __future__ import annotations

import functools
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

RELOC_LINE = re.compile(r"^from:0x([0-9a-f]+) kind:(\S+) to:0x([0-9a-f]+) module:(\S+)", re.I)
FUNCTION_LINE = re.compile(r"^(\S+) kind:function\((arm|thumb),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", re.I)

REG_ALIASES = {"sb": 9, "sl": 10, "fp": 11, "ip": 12, "sp": 13, "lr": 14, "pc": 15}
ARG_REGS = (0, 1, 2, 3)
CALL_CLOBBERS = frozenset((0, 1, 2, 3, 12, 14))

# BIOS calls (swi number -> argument registers), from GBATEK.
SWI_ARGS = {0x00: 0, 0x03: 1, 0x04: 2, 0x05: 0, 0x06: 0, 0x09: 2, 0x0B: 3, 0x0C: 3, 0x0D: 1,
            0x0E: 3, 0x0F: 0, 0x10: 3, 0x11: 2, 0x12: 3, 0x13: 3, 0x14: 2, 0x15: 3}


def reg_number(name: str) -> int | None:
    if name in REG_ALIASES:
        return REG_ALIASES[name]
    if name.startswith("r") and name[1:].isdigit():
        return int(name[1:])
    return None


def module_names(spec: str) -> list[str]:
    """`main` -> ['arm9'], `overlay(5)` -> ['ov005'], `overlays(1,4)` -> ['ov001', 'ov004']."""
    if spec in ("main", "itcm", "dtcm"):
        return ["arm9" if spec == "main" else spec]
    m = re.fullmatch(r"overlays?\(([\d,]+)\)", spec)
    if not m:
        return []
    return [f"ov{int(i):03}" for i in m.group(1).split(",")]


@dataclass
class Function:
    module: str
    name: str
    address: int
    size: int
    mode: str


@dataclass
class Module:
    name: str
    base: int
    data: bytes
    functions: dict[int, Function] = field(default_factory=dict)
    relocs: dict[int, tuple[str, int, list[str]]] = field(default_factory=dict)

    def word(self, address: int) -> int | None:
        offset = address - self.base
        if 0 <= offset <= len(self.data) - 4:
            return int.from_bytes(self.data[offset:offset + 4], "little")
        return None


@dataclass
class Insn:
    address: int
    size: int
    mnemonic: str
    op_str: str
    reads: frozenset
    writes: frozenset
    conditional: bool
    succs: tuple = ()
    kind: str = "op"           # op, call, icall, tail, itail, ret, swi
    taken: list = field(default_factory=list)   # where it goes when it executes and transfers control
    control: bool = False      # executing it does not fall through
    cond: int = 15             # capstone condition code
    flags: bool = False        # writes the condition flags
    target: tuple | None = None  # (module, address) for call/tail
    detail: object = None


@dataclass
class CallSite:
    caller: tuple
    address: int
    target: tuple | None      # (module, address); None for indirect
    kind: str                  # call, tail, icall, itail
    values: list               # symbolic r0-r3 at the call
    r0_used_after: bool = False  # caller reads r0 after the call before writing it
    ordinal: int = 0           # k-th call to this target in the caller (address order, 1-based)


@dataclass
class Analysis:
    function: Function
    insns: dict[int, Insn]
    entry: int
    unresolved: list[int] = field(default_factory=list)
    calls: list[CallSite] = field(default_factory=list)
    return_r0: set = field(default_factory=set)
    spills: bool = False
    literal_functions: dict = field(default_factory=dict)  # `&name` (a literal's value) -> (module, address)
    states: dict | None = None


# ---------------------------------------------------------------------------
# Loading


def load_modules() -> dict[str, Module]:
    import khrecoded as kh

    inv = kh.inventory()
    arm9 = kh.DSD_CONFIG.parent
    modules = {}
    for name, data in inv.items():
        if name == "arm7":
            continue
        config = arm9 if name == "arm9" else arm9 / name if name in ("itcm", "dtcm") else arm9 / "overlays" / name
        module = Module(name, data["base"], data["binary"].read_bytes())
        for line in (config / "symbols.txt").read_text(encoding="utf-8").splitlines():
            m = FUNCTION_LINE.match(line)
            if m and int(m.group(3), 16):
                address = int(m.group(4), 16)
                module.functions[address] = Function(name, m.group(1), address, int(m.group(3), 16), m.group(2))
        for line in (config / "relocs.txt").read_text(encoding="utf-8").splitlines():
            m = RELOC_LINE.match(line)
            if m:
                module.relocs[int(m.group(1), 16)] = (m.group(2), int(m.group(3), 16), module_names(m.group(4)))
        modules[name] = module
    return modules


# ---------------------------------------------------------------------------
# Disassembly and control flow


@functools.lru_cache(maxsize=2)
def _disassembler(mode: str):
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if mode == "thumb" else capstone.CS_MODE_ARM)
    md.detail = True
    return md


def _regs(insn, ids) -> frozenset:
    out = set()
    for reg in ids:
        number = reg_number(insn.reg_name(reg))
        if number is not None:
            out.add(number)
    return frozenset(out)


def _reg_list(insn) -> list[int]:
    import capstone.arm as A

    return [reg_number(insn.reg_name(op.reg)) for op in insn.operands if op.type == A.ARM_OP_REG]


class Program:
    def __init__(self, modules: dict[str, Module]):
        self.modules = modules
        self.analyses: dict[tuple, Analysis] = {}
        self.params: dict[tuple, frozenset] = {}
        # A call into an address several overlays share (relocation `overlays(a,b)`) may reach any of them.
        self.alternatives: dict[tuple, set] = {}

    # -- lookup ------------------------------------------------------------
    def function_at(self, module: str, address: int) -> Function | None:
        mod = self.modules.get(module)
        return mod.functions.get(address & ~1) if mod else None

    def resolve_target(self, module: str, site: int, address: int) -> tuple | None:
        """The (module, address) a call or literal at `site` refers to."""
        address &= ~1
        reloc = self.modules[module].relocs.get(site)
        candidates = reloc[2] if reloc else []
        if reloc:
            address = reloc[1] & ~1
        found = [(name, address) for name in candidates if self.function_at(name, address)]
        if found:
            self.alternatives[found[0]] = self.alternatives.get(found[0], set()) | set(found)
            return found[0]
        for name in [module, "arm9", "itcm", "dtcm"]:
            if self.function_at(name, address):
                return (name, address)
        return None

    # -- decoding ----------------------------------------------------------
    def decode(self, fn: Function) -> Analysis:
        import capstone.arm as A

        mod = self.modules[fn.module]
        md = _disassembler(fn.mode)
        start, stop = fn.address, fn.address + fn.size
        insns: dict[int, Insn] = {}
        unresolved = []
        work = [start]
        while work:
            address = work.pop()
            if address in insns or not start <= address < stop:
                continue
            offset = address - mod.base
            raw = next(md.disasm(mod.data[offset:offset + 4], address), None)
            if raw is None:
                continue
            reads, writes = raw.regs_access()
            reads, writes = set(_regs(raw, reads)), set(_regs(raw, writes))
            reads.discard(15)
            if raw.mnemonic.startswith("mrc"):
                reads, writes = set(), set(_reg_list(raw)) - {15}  # capstone lists mrc's destination as read
            conditional = raw.cc not in (A.ARM_CC_AL, A.ARM_CC_INVALID)
            nxt = address + raw.size
            mnem = raw.mnemonic
            insn = Insn(address, raw.size, mnem, raw.op_str, frozenset(), frozenset(), conditional)
            insn.cond = raw.cc if conditional else 15
            insn.flags = bool(raw.update_flags) or raw.mnemonic.startswith(("cmp", "cmn", "tst", "teq")) \
                or "cpsr" in [raw.reg_name(r) for r in raw.regs_access()[1]]
            succs: list[int] = []
            base = mnem[:-2] if conditional and len(mnem) > 2 else mnem
            ops = raw.operands
            if base in ("push", "stmdb", "stmfd") and (base == "push" or (ops and ops[0].type == A.ARM_OP_REG
                                                                         and reg_number(raw.reg_name(ops[0].reg)) == 13)):
                low = {r for r in _reg_list(raw)[(0 if base == "push" else 1):] if r in ARG_REGS}
                if low == {3}:
                    reads.discard(3)   # mwcc pushes r3 only to keep the stack 8-byte aligned
            if base in ("bl", "blx") and ops and ops[0].type == A.ARM_OP_IMM:
                insn.kind = "call"
                insn.target = self.resolve_target(fn.module, address, ops[0].imm)
                writes |= CALL_CLOBBERS
                succs.append(nxt)
            elif base == "blx":
                insn.kind = "icall"
                writes |= CALL_CLOBBERS
                succs.append(nxt)
            elif base in ("svc", "swi"):
                insn.kind = "swi"
                number = ops[0].imm if ops else 0
                number = number >> 16 if fn.mode == "arm" and number > 0xFF else number
                reads |= set(range(SWI_ARGS.get(number, 4)))
                writes |= {0, 1, 3}
                succs.append(nxt)
            elif base == "b" and ops and ops[0].type == A.ARM_OP_IMM:
                target = ops[0].imm
                insn.control = True
                if start <= target < stop:
                    insn.taken = [target]
                else:
                    insn.kind = "tail"
                    insn.target = self.resolve_target(fn.module, address, target)
            elif base == "bx":
                insn.control = True
                reg = _reg_list(raw)[0]
                if reg == 14:
                    insn.kind = "ret"
                else:
                    origin = self._origin(insns, address, reg, fn, mod)
                    if origin == "pop":
                        insn.kind = "ret"
                    elif isinstance(origin, tuple):
                        insn.kind = "tail"
                        insn.target = origin
                    else:
                        insn.kind = "itail"
            elif 15 in writes:
                insn.control = True
                if base in ("pop", "ldm", "ldmia", "ldmfd") or (base == "ldr" and ops and ops[1].type == A.ARM_OP_MEM
                                                               and reg_number(raw.reg_name(ops[1].mem.base)) == 13):
                    insn.kind = "ret"
                elif base in ("mov", "sub", "subs") and _reg_list(raw)[1:2] == [14]:
                    insn.kind = "ret"
                elif base == "add" and fn.mode == "arm" and ops[1].type == A.ARM_OP_REG and \
                        reg_number(raw.reg_name(ops[1].reg)) == 15 and len(ops) == 3 and ops[2].type == A.ARM_OP_REG:
                    # addls pc, pc, rN, lsl #2: a table of branches follows the default branch.
                    count = self._switch_count(insns, address, reg_number(raw.reg_name(ops[2].reg)))
                    if count is None:
                        unresolved.append(address)
                        insn.kind = "itail"
                    else:
                        insn.taken = [address + 8 + 4 * i for i in range(count)]
                elif base == "add" and fn.mode == "thumb" and len(ops) == 2:
                    targets = self._thumb_switch(insns, address, mod, start, stop)
                    if targets is None:
                        unresolved.append(address)
                        insn.kind = "itail"
                    else:
                        insn.taken = targets
                elif base == "ldr" and ops[1].type == A.ARM_OP_MEM and reg_number(raw.reg_name(ops[1].mem.base)) == 15:
                    literal = ((address + 4) & ~3 if fn.mode == "thumb" else address + 8) + ops[1].mem.disp
                    insn.kind = "tail"
                    insn.target = self.resolve_target(fn.module, literal, mod.word(literal) or 0)
                else:
                    unresolved.append(address)
                    insn.kind = "itail"
            succs = list(insn.taken) + ([nxt] if not insn.control or conditional else [])
            writes.discard(15)
            insn.reads, insn.writes, insn.succs = frozenset(reads), frozenset(writes), tuple(succs)
            insn.detail = raw
            insns[address] = insn
            work.extend(s for s in succs if s not in insns)
        analysis = Analysis(fn, insns, start, unresolved)
        first = insns.get(start)
        if first is not None and first.detail.mnemonic in ("push", "stmdb", "stmfd"):
            regs = _reg_list(first.detail)[(0 if first.detail.mnemonic == "push" else 1):]
            # `push {r0-r3}` (or {r1-r3}...) first: the arguments are spilled for va_list-style access
            analysis.spills = len(regs) >= 2 and set(regs) <= set(ARG_REGS)
            if analysis.spills:
                # The spill is not a use: how many of the words are arguments only the callers know
                # (a variadic function such as OS_SPrintf or WMi_CheckStateEx reads them from the stack).
                first.reads = first.reads - set(ARG_REGS)
        return analysis

    def _origin(self, insns, address, reg, fn, mod):
        """Where the register a `bx` jumps through came from: a function (tail call), `pop` or None."""
        import capstone.arm as A

        back = sorted((a for a in insns if a < address), reverse=True)[:6]
        for a in back:
            raw = insns[a].detail
            if reg not in insns[a].writes:
                continue
            base = raw.mnemonic
            if base in ("pop", "ldm", "ldmia", "ldmfd"):
                return "pop"
            if base == "ldr" and raw.operands[1].type == A.ARM_OP_MEM and \
                    reg_number(raw.reg_name(raw.operands[1].mem.base)) == 15:
                literal = ((a + 4) & ~3 if fn.mode == "thumb" else a + 8) + raw.operands[1].mem.disp
                word = mod.word(literal)
                if word is not None:
                    return self.resolve_target(fn.module, literal, word)
            if base == "ldr" and raw.operands[1].type == A.ARM_OP_MEM and \
                    reg_number(raw.reg_name(raw.operands[1].mem.base)) == 13:
                return "pop"
            return None
        return None

    def _switch_count(self, insns, address, reg):
        import capstone.arm as A

        for a in sorted((a for a in insns if a < address), reverse=True)[:10]:
            raw = insns[a].detail
            if raw.mnemonic == "cmp" and _reg_list(raw)[:1] == [reg] and raw.operands[1].type == A.ARM_OP_IMM:
                return raw.operands[1].imm + 1
        return None

    def _thumb_switch(self, insns, address, mod, start, stop):
        """mwcc Thumb switch: `cmp rN, #k; bhi; add rN, rN; add rN, pc; ldrh rN, [rN, #d]; lsl; asr; add pc, rN`."""
        import capstone.arm as A

        back = sorted((a for a in insns if a < address), reverse=True)
        count = table = disp = None
        for a in back[:8]:
            raw = insns[a].detail
            ops = raw.operands
            if raw.mnemonic in ("add", "adds") and len(ops) == 2 and ops[1].type == A.ARM_OP_REG and \
                    reg_number(raw.reg_name(ops[1].reg)) == 15 and table is None:
                table = a + 4  # Thumb `add rN, pc` reads pc unaligned
            elif raw.mnemonic == "ldrh" and ops[1].type == A.ARM_OP_MEM and disp is None:
                disp = ops[1].mem.disp
            elif raw.mnemonic in ("cmp", "cmps") and ops[1].type == A.ARM_OP_IMM:
                count = ops[1].imm + 1
                break
        if table is None or disp is None:
            return None
        first = table + disp
        if count is None:
            # Bounds checked some other way: the table runs up to the first case it names.
            count, lowest = 0, stop
            while first + 2 * count < lowest and count < 256:
                offset = first + 2 * count - mod.base
                target = address + 4 + int.from_bytes(mod.data[offset:offset + 2], "little", signed=True)
                if not start <= target < stop or target & 1:
                    break
                lowest = min(lowest, target)
                count += 1
            if not count:
                return None
        targets = []
        for i in range(count):
            offset = first + 2 * i - mod.base
            value = int.from_bytes(mod.data[offset:offset + 2], "little", signed=True)
            target = address + 4 + value
            if not start <= target < stop:
                return None
            targets.append(target)
        return targets

    # -- liveness of r0-r3 ----------------------------------------------------
    def _uses(self, insn: Insn) -> frozenset:
        if insn.kind in ("call", "tail"):
            callee = self.callee_params(insn.target)
            return (insn.reads - set(ARG_REGS)) | callee
        if insn.kind == "ret":
            return insn.reads - set(ARG_REGS)
        return insn.reads

    def callee_params(self, target: tuple | None) -> frozenset:
        """Registers a callee reads; for a shared overlay address, only those every candidate reads."""
        if target is None:
            return frozenset()
        result = None
        for key in self.alternatives.get(target, {target}):
            params = self.params.get(key, frozenset())
            result = params if result is None else result & params
        return result or frozenset()

    def live_in(self, analysis: Analysis) -> frozenset:
        insns = analysis.insns
        graph = expanded(analysis)
        order = sorted(graph, key=lambda n: n[0], reverse=True)
        live_point: dict[tuple, frozenset] = {}
        live: dict[tuple, frozenset] = {n: frozenset() for n in graph}
        changed = True
        while changed:
            changed = False
            for node in order:
                insn = insns[node[0]]
                out = frozenset().union(*(live_point.get(p, frozenset()) for p in graph[node]))
                if node[2]:
                    new = (self._uses(insn) | (out - insn.writes)) & frozenset(range(16))
                else:
                    new = out
                if new != live[node]:
                    live[node] = new
                    point = node[:2]
                    live_point[point] = live_point.get(point, frozenset()) | new
                    changed = True
        by_address: dict[int, frozenset] = {}
        for (address, _), regs in live_point.items():
            by_address[address] = by_address.get(address, frozenset()) | regs
        analysis.live = by_address
        return by_address.get(analysis.entry, frozenset()) & frozenset(ARG_REGS)

    def solve(self, keys=None) -> None:
        keys = list(keys or self.analyses)
        for key in keys:
            self.params.setdefault(key, frozenset())
        callers: dict[tuple, set] = {}
        for key in keys:
            for insn in self.analyses[key].insns.values():
                if insn.target:
                    for alt in self.alternatives.get(insn.target, {insn.target}):
                        callers.setdefault(alt, set()).add(key)
        work = list(keys)
        queued = set(work)
        while work:
            key = work.pop()
            queued.discard(key)
            params = self.live_in(self.analyses[key])
            if params != self.params[key]:
                self.params[key] = params
                for caller in callers.get(key, ()):
                    if caller not in queued:
                        queued.add(caller)
                        work.append(caller)

    def build(self) -> None:
        for mod in self.modules.values():
            for fn in mod.functions.values():
                self.analyses[(mod.name, fn.address)] = self.decode(fn)
        self.solve()
        for analysis in self.analyses.values():
            Symbolic(self, analysis).run()
        changed = self.resolve_indirect()
        if changed:
            # the calls now known read their callees' parameters: solve again and redo the values
            self.solve()
            for analysis in self.analyses.values():
                analysis.calls, analysis.return_r0 = [], set()
                Symbolic(self, analysis).run()

    def resolve_indirect(self) -> set:
        """`ldr r3, =f; bx r3` (a long tail call) and `blx r3` with r3 = &f: calls of f. The forward pass
        names the register's value; returns the functions changed."""
        changed = set()
        for key, analysis in self.analyses.items():
            for address, insn in analysis.insns.items():
                if insn.kind not in ("icall", "itail") or insn.detail is None:
                    continue
                regs = _reg_list(insn.detail)
                state = (analysis.states or {}).get(address)
                if not regs or regs[0] is None or state is None:
                    continue
                target = analysis.literal_functions.get(state[0][regs[0]])
                if target is None:
                    continue
                insn.kind = "call" if insn.kind == "icall" else "tail"
                insn.target = target
                changed.add(key)
        return changed

    def name(self, key: tuple | None) -> str:
        if key is None:
            return "?"
        fn = self.function_at(*key)
        return fn.name if fn else f"{key[0]}:{key[1]:#x}"


# ---------------------------------------------------------------------------
# Symbolic values at call sites

TOP = "?"
ENTRY_DEF = -1                     # the register's value on entry (not written on that path)
ENTRY = frozenset((ENTRY_DEF,))


def _join(a, b):
    return a if a == b else TOP


class Symbolic:
    """Forward propagation of symbolic register values (and spilled stack words)."""

    MAX_LEN = 80

    def __init__(self, program: Program, analysis: Analysis):
        self.p = program
        self.a = analysis
        self.mod = program.modules[analysis.function.module]
        self.thumb = analysis.function.mode == "thumb"
        self.call_count: dict = {}

    def initial(self):
        regs = [f"param{i}" if i < 4 else f"entry_r{i}" for i in range(16)]
        # registers, sp delta, stack slots ((offset, expr), ...), the writes of r0-r3 that reach here
        return (tuple(regs), 0, (), (ENTRY,) * 4)

    def reaching(self, reg: int, defs: frozenset) -> str:
        """What a register holds where its symbolic value is lost (`?`: a loop, or paths that disagree),
        from the instructions that wrote it: `reach(ldrsh r1, [r4, #0x56] @20a51ea)` when every write
        reaching the point is the same instruction (or copies of it), `?` otherwise."""
        if not defs:
            return TOP

        def one(address):
            if address == ENTRY_DEF:
                return f"entry r{reg}"
            insn = self.a.insns[address]
            if insn.kind in ("call", "icall", "swi"):
                what = "ret" if reg == 0 else f"ret{reg}" if reg == 1 else "clobber"
                return f"{what} {self.p.name(insn.target) if insn.kind == 'call' else insn.kind} @{insn.address:x}"
            return f"{insn.mnemonic} {insn.op_str} @{insn.address:x}"

        texts = {(self.a.insns[a].mnemonic, self.a.insns[a].op_str) for a in defs if a != ENTRY_DEF}
        if ENTRY_DEF not in defs and len(texts) == 1:
            return f"reach({one(min(defs))})"
        # several writes reach the call: `mixed(...)`, listed for review, not counted as meant
        return "mixed(" + " | ".join(one(a) for a in sorted(defs)) + ")" if len(defs) <= 4 else TOP

    def run(self):
        insns = self.a.insns
        graph = expanded(self.a)
        nodes_at: dict[tuple, list] = {}
        for node in graph:
            nodes_at.setdefault(node[:2], []).append(node)
        start = (self.a.entry, None)
        points: dict[tuple, tuple] = {start: self.initial()}
        work = [start]
        visits: dict[tuple, int] = {}
        while work:
            point = work.pop()
            visits[point] = visits.get(point, 0) + 1
            if visits[point] > 50:
                continue
            state = points[point]
            for node in nodes_at.get(point, ()):
                out = self.step(insns[node[0]], state) if node[2] else state
                for succ in graph[node]:
                    old = points.get(succ)
                    new = out if old is None else self.join(old, out)
                    if new != old:
                        points[succ] = new
                        work.append(succ)
        states: dict[int, tuple] = {}
        for (address, known), state in points.items():
            if any(n[2] for n in nodes_at.get((address, known), ())):
                states[address] = state if address not in states else self.join(states[address], state)
        # call sites (in address order) and returns
        counts: dict = {}
        live = getattr(self.a, "live", {})
        for address in sorted(insns):
            insn = insns[address]
            state = states.get(address)
            if state is None:
                continue
            if insn.kind in ("call", "tail", "icall", "itail"):
                counts[insn.target] = counts.get(insn.target, 0) + 1
                values = [v if v != TOP else self.reaching(r, state[3][r]) for r, v in enumerate(state[0][:4])]
                after = False
                if insn.kind in ("call", "icall"):
                    nxt = address + insn.size
                    after = 0 in live.get(nxt, frozenset())
                self.a.calls.append(CallSite((self.a.function.module, self.a.function.address), address,
                                             insn.target, insn.kind, values, after, counts[insn.target]))
            if insn.kind == "ret":
                self.a.return_r0.add(state[0][0])
            if insn.kind == "tail" and insn.target:
                self.a.return_r0.add(f"tail({self.p.name(insn.target)})")
        self.a.states = states

    def join(self, a, b):
        regs = tuple(_join(x, y) for x, y in zip(a[0], b[0]))
        sp = a[1] if a[1] == b[1] else None
        slots = tuple(sorted(set(a[2]) & set(b[2]))) if sp is not None else ()
        return (regs, sp, slots, tuple(x | y for x, y in zip(a[3], b[3])))

    def short(self, text: str) -> str:
        return text if len(text) <= self.MAX_LEN else "expr"

    def literal(self, address: int, disp: int) -> int:
        return ((address + 4) & ~3 if self.thumb else address + 8) + disp

    def describe_word(self, site: int, word: int) -> str:
        reloc = self.mod.relocs.get(site)
        if reloc:
            for name in reloc[2]:
                fn = self.p.function_at(name, reloc[1])
                if fn:
                    self.a.literal_functions.setdefault(f"&{fn.name}", (name, fn.address))
                    return f"&{fn.name}"
            return f"&{reloc[1]:#x}"
        return f"const({word:#x})"

    def step(self, insn: Insn, state):
        import capstone.arm as A

        regs, sp, slots, defs = list(state[0]), state[1], dict(state[2]), list(state[3])
        raw = insn.detail
        mnem = raw.mnemonic
        base = mnem[:-2] if insn.conditional and len(mnem) > 2 else mnem
        base = base[:-1] if base.endswith("s") and base not in ("bls", "cmps") and len(base) > 2 and \
            base[:-1] in ("mov", "add", "sub", "lsl", "lsr", "asr", "and", "orr", "eor", "mvn", "neg", "mul", "bic",
                          "rsb", "adc", "sbc", "ror") else base
        ops = raw.operands

        def val(op):
            if op.type == A.ARM_OP_IMM:
                return f"const({op.imm & 0xffffffff:#x})"
            if op.type == A.ARM_OP_REG:
                r = reg_number(raw.reg_name(op.reg))
                v = regs[r] if r is not None and r != 15 else f"pc"
                if op.shift.type and op.shift.value:
                    v = f"shift({v},{op.shift.value})"
                return v
            return TOP

        def mem_addr(op):
            b = reg_number(raw.reg_name(op.mem.base))
            disp = op.mem.disp
            if op.mem.index:
                return None, f"{regs[b]}+{regs[reg_number(raw.reg_name(op.mem.index))]}"
            return b, (f"{regs[b]}+{disp:#x}" if disp else regs[b])

        result: dict[int, str] = {}
        if insn.kind in ("call", "icall", "swi"):
            name = self.p.name(insn.target) if insn.kind == "call" else ("indirect" if insn.kind == "icall" else "swi")
            key = insn.target
            self.call_count[key] = self.call_count.get(key, 0) + 1
            tag = f"{name}@{insn.address:x}"
            for r in insn.writes:
                result[r] = f"ret({tag})" if r == 0 else f"ret{r}({tag})" if r == 1 else f"clobber({tag})"
        elif base in ("mov", "mvn") and len(ops) == 2:
            v = val(ops[1])
            result[reg_number(raw.reg_name(ops[0].reg))] = v if base == "mov" else self.short(f"not({v})")
        elif base == "ldr" and len(ops) == 2 and ops[1].type == A.ARM_OP_MEM:
            dst = reg_number(raw.reg_name(ops[0].reg))
            b, text = mem_addr(ops[1])
            if b == 15:
                site = self.literal(insn.address, ops[1].mem.disp)
                word = self.mod.word(site)
                result[dst] = self.describe_word(site, word) if word is not None else TOP
            elif b == 13 and sp is not None and not ops[1].mem.index:
                off = sp + ops[1].mem.disp
                if off >= 0:
                    result[dst] = f"stackarg{4 + off // 4}"
                else:
                    result[dst] = slots.get(off, f"local({off})")
            else:
                result[dst] = self.short(f"load({text})")
        elif base in ("ldrh", "ldrsh", "ldrb", "ldrsb") and len(ops) == 2 and ops[1].type == A.ARM_OP_MEM:
            dst = reg_number(raw.reg_name(ops[0].reg))
            _, text = mem_addr(ops[1])
            result[dst] = self.short(f"{base}({text})")
        elif base == "str" and len(ops) == 2 and ops[1].type == A.ARM_OP_MEM and sp is not None and \
                reg_number(raw.reg_name(ops[1].mem.base)) == 13 and not ops[1].mem.index:
            slots[sp + ops[1].mem.disp] = regs[reg_number(raw.reg_name(ops[0].reg))]
        elif base in ("add", "sub") and len(ops) >= 2:
            dst = reg_number(raw.reg_name(ops[0].reg))
            srcs = ops[1:] if len(ops) == 3 else ops[:2]
            if dst == 13 and len(srcs) == 2 and srcs[1].type == A.ARM_OP_IMM and sp is not None:
                sp = sp + srcs[1].imm if base == "add" else sp - srcs[1].imm
            elif len(srcs) == 2 and srcs[0].type == A.ARM_OP_REG and reg_number(raw.reg_name(srcs[0].reg)) == 13 \
                    and srcs[1].type == A.ARM_OP_IMM and sp is not None:
                result[dst] = f"&local({sp + srcs[1].imm})" if sp + srcs[1].imm < 0 else f"&stackarg({sp + srcs[1].imm})"
            elif len(srcs) == 2 and srcs[0].type == A.ARM_OP_REG and reg_number(raw.reg_name(srcs[0].reg)) == 15:
                pc = (insn.address + 4) & ~3 if self.thumb else insn.address + 8
                if srcs[1].type == A.ARM_OP_IMM:
                    result[dst] = f"const({pc + srcs[1].imm:#x})"
                else:
                    result[dst] = TOP
            elif len(srcs) == 2 and srcs[1].type == A.ARM_OP_IMM and srcs[1].imm == 0:
                result[dst] = val(srcs[0])
            else:
                a, b = val(srcs[0]), val(srcs[1]) if len(srcs) > 1 else TOP
                result[dst] = self.short(f"{base}({a}, {b})")
        elif base in ("push", "stmdb", "stmfd") and sp is not None and \
                (base == "push" or reg_number(raw.reg_name(ops[0].reg)) == 13):
            regs_list = _reg_list(raw)[(0 if base == "push" else 1):]
            sp -= 4 * len(regs_list)
            for i, r in enumerate(sorted(regs_list)):
                slots[sp + 4 * i] = regs[r]
        elif base in ("pop", "ldm", "ldmia", "ldmfd") and sp is not None and \
                (base == "pop" or (reg_number(raw.reg_name(ops[0].reg)) == 13 and raw.writeback)):
            regs_list = _reg_list(raw)[(0 if base == "pop" else 1):]
            for i, r in enumerate(sorted(regs_list)):
                result[r] = slots.get(sp + 4 * i, TOP)
            sp += 4 * len(regs_list)
        for r in insn.writes:
            if r not in result and r != 13:
                if r is not None:
                    result[r] = self.short(f"{base}@{insn.address:x}")
            if r == 13 and base not in ("add", "sub", "push", "pop", "stmdb", "stmfd", "ldm", "ldmia", "ldmfd"):
                sp = None
        for r, v in result.items():
            if r is None or r == 15:
                continue
            regs[r] = v  # only executed instructions are stepped (see expanded())
            if r < 4:
                defs[r] = frozenset((insn.address,))
        if sp is None:
            slots = {}
        return (tuple(regs), sp, tuple(sorted(slots.items())), tuple(defs))


# ---------------------------------------------------------------------------
# Conditional execution: a graph over (address, known condition, executes)

_IMPLIES = {1: {14: True, 10: True, 13: False, 9: False},   # EQ: LE, LS hold; GT, HI fail
            13: {2: True, 1: False}, 9: {2: True, 1: False}}  # GT, HI: NE holds


def inverse(cond: int) -> int:
    return cond + 1 if cond % 2 else cond - 1


def truth(cond: int, known: int | None) -> bool | None:
    if cond in (15, 0):
        return True
    if known is None:
        return None
    if cond == known:
        return True
    if cond == inverse(known):
        return False
    return _IMPLIES.get(known, {}).get(cond)


def expanded(analysis: Analysis) -> dict[tuple, list]:
    """Nodes (address, known, executes) -> successor points (address, known).

    `known` is a condition the flags are known to satisfy on this path (None: nothing known),
    so that `ldrne r1, ...; ...; bne x` style code is followed as the ARM does: an instruction
    whose condition is known true executes, known false is skipped, otherwise both."""
    cached = getattr(analysis, "_graph", None)
    if cached is not None:
        return cached
    insns = analysis.insns
    graph: dict[tuple, list] = {}
    seen = set()
    work = [(analysis.entry, None)]
    while work:
        point = work.pop()
        if point in seen or point[0] not in insns:
            continue
        seen.add(point)
        address, known = point
        insn = insns[address]
        nxt = address + insn.size
        t = truth(insn.cond, known) if insn.conditional else True
        outcomes = [True] if t is True else [False] if t is False else [True, False]
        for executes in outcomes:
            if executes:
                if insn.flags or insn.kind in ("call", "icall", "swi"):
                    after = None
                else:
                    after = insn.cond if insn.conditional else known
                succs = [(target, after) for target in insn.taken]
                if not insn.control:
                    succs.append((nxt, after))
            else:
                succs = [(nxt, inverse(insn.cond) if t is None else known)]
            succs = [s for s in succs if s[0] in insns]
            graph[(address, known, executes)] = succs
            work.extend(succs)
    analysis._graph = graph
    return graph


def cached_program(cache_dir: Path | None = None) -> Program:
    """A built Program, kept in build/abi_scan/ until the symbols, relocations or this file change."""
    import hashlib
    import pickle

    import khrecoded as kh

    cache_dir = cache_dir or ROOT / "build" / "abi_scan"
    h = hashlib.sha256(Path(__file__).read_bytes())
    for path in sorted(kh.DSD_CONFIG.parent.rglob("*.txt")):
        h.update(path.read_bytes())
    path = cache_dir / f"rom-{h.hexdigest()[:16]}.pickle"
    if path.exists():
        with path.open("rb") as f:
            return pickle.load(f)
    program = Program(load_modules())
    program.build()
    for analysis in program.analyses.values():
        for insn in analysis.insns.values():
            insn.detail = None
        analysis.states = None
        analysis._graph = None
    cache_dir.mkdir(parents=True, exist_ok=True)
    for old in cache_dir.glob("rom-*.pickle"):
        old.unlink()
    with path.open("wb") as f:
        pickle.dump(program, f, protocol=pickle.HIGHEST_PROTOCOL)
    return program
