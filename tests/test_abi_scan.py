"""ROM-free checks for the calling-convention scan (tools/abi_rom.py, tools/abi_scan.py)."""
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import abi_rom  # noqa: E402
import abi_scan  # noqa: E402

BASE = 0x02000000

try:
    import capstone  # noqa: F401
    HAVE_CAPSTONE = True
except ImportError:
    HAVE_CAPSTONE = False


def thumb_bl(at: int, target: int) -> bytes:
    offset = target - (at + 4)
    return struct.pack("<HH", 0xF000 | ((offset >> 12) & 0x7FF), 0xF800 | ((offset >> 1) & 0x7FF))


def program(code: bytes, functions: list[tuple[str, int, int, str]]) -> abi_rom.Program:
    module = abi_rom.Module("arm9", BASE, code)
    for name, address, size, mode in functions:
        module.functions[address] = abi_rom.Function("arm9", name, address, size, mode)
    p = abi_rom.Program({"arm9": module})
    p.build()
    return p


@unittest.skipUnless(HAVE_CAPSTONE, "capstone not installed")
class RomAnalysisTests(unittest.TestCase):
    def test_parameters_pass_through_a_short_call(self):
        # callee: adds r0, r1, #0; bx lr            (reads r1)
        callee = struct.pack("<HH", 0x1C08, 0x4770)
        # caller: push {r3, lr}; movs r0, #5; bl callee; pop {r3, pc}
        caller_at = BASE + 4
        caller = struct.pack("<HH", 0xB508, 0x2005) + thumb_bl(caller_at + 4, BASE) + struct.pack("<H", 0xBD08)
        p = program(callee + caller, [("callee", BASE, 4, "thumb"), ("caller", caller_at, len(caller), "thumb")])
        self.assertEqual(p.params[("arm9", BASE)], frozenset({1}))
        # r1 is never written by the caller, so it is the caller's own parameter (and r3's push is alignment)
        self.assertEqual(p.params[("arm9", caller_at)], frozenset({1}))
        (call,) = p.analyses[("arm9", caller_at)].calls
        self.assertEqual(call.target, ("arm9", BASE))
        self.assertEqual(call.values[:2], ["const(0x5)", "param1"])
        self.assertEqual(p.analyses[("arm9", BASE)].return_r0, {"param1"})

    def test_predicated_load_and_store_do_not_read_the_register(self):
        # cmp r0, #0; ldrne r1, [r0]; strne r1, [r0, #4]; bx lr
        code = struct.pack("<IIII", 0xE3500000, 0x15901000, 0x15801004, 0xE12FFF1E)
        p = program(code, [("f", BASE, len(code), "arm")])
        self.assertEqual(p.params[("arm9", BASE)], frozenset({0}))

    def test_result_of_a_call_used_by_the_caller(self):
        # callee: bx lr (void, leaves r0 alone); caller: push {r3, lr}; bl callee; adds r0, #1; pop {r3, pc}
        callee = struct.pack("<H", 0x4770) + b"\0\0"
        caller_at = BASE + 4
        caller = struct.pack("<H", 0xB508) + thumb_bl(caller_at + 2, BASE) + struct.pack("<HH", 0x3001, 0xBD08)
        p = program(callee + caller, [("callee", BASE, 2, "thumb"), ("caller", caller_at, len(caller), "thumb")])
        (call,) = p.analyses[("arm9", caller_at)].calls
        self.assertTrue(call.r0_used_after)
        self.assertEqual(p.params[("arm9", caller_at)], frozenset())

    def test_a_value_loaded_for_a_loop_test_reaches_the_call(self):
        # The chain walk of ov017/ov020: the next index is loaded for the `< 0` test and left in r1
        # for the getter; on the second trip round the loop the symbolic value is lost (`?`), but one
        # instruction wrote r1 on every path.
        callee = struct.pack("<HH", 0x1C08, 0x4770)            # adds r0, r1, #0; bx lr
        at = BASE + 4
        caller = struct.pack("<HHHHH", 0xB510, 0x8A01, 0x2900, 0xD003, 0x6840)  # push; ldrh r1,[r0,#0x10]; cmp; beq; ldr r0,[r0,#4]
        caller += thumb_bl(at + 10, BASE) + struct.pack("<HH", 0xE7F8, 0xBD10)  # bl; b loop; pop
        p = program(callee + caller, [("callee", BASE, 4, "thumb"), ("caller", at, len(caller), "thumb")])
        (call,) = p.analyses[("arm9", at)].calls
        self.assertEqual(call.values[1], f"reach(ldrh r1, [r0, #0x10] @{at + 2:x})")
        self.assertEqual(call.values[0], f"reach(ldr r0, [r0, #4] @{at + 8:x})")
        self.assertEqual(abi_scan.value_class(call.values[1], ["entry"]), "value")

    def test_a_register_passed_on_undeclared_is_followed_to_the_callers(self):
        # leaf reads r1; middle passes its r1 on (undeclared in its C); top calls middle with r1 = 7
        leaf = struct.pack("<HH", 0x1C08, 0x4770)              # adds r0, r1, #0; bx lr
        middle_at = BASE + 4
        middle = struct.pack("<H", 0xB508) + thumb_bl(middle_at + 2, BASE) + struct.pack("<H", 0xBD08)
        top_at = middle_at + len(middle)
        top = struct.pack("<HH", 0xB508, 0x2107) + thumb_bl(top_at + 4, middle_at) + struct.pack("<H", 0xBD08)
        p = program(leaf + middle + top, [("leaf", BASE, 4, "thumb"), ("middle", middle_at, len(middle), "thumb"),
                                          ("top", top_at, len(top), "thumb")])
        by_key = {("arm9", middle_at): ({}, {"params": ["a"]}), ("arm9", top_at): ({}, {"params": []})}
        leaves = abi_scan.chain_values(p, by_key, abi_scan.rom_callers(p), ("arm9", middle_at), 1)
        self.assertEqual([(leaf["caller"], leaf["value"], leaf["class"]) for leaf in leaves],
                         [("top", "const(0x7)", "value")])


class CSideTests(unittest.TestCase):
    def test_value_classes_and_literals(self):
        self.assertEqual(abi_scan.value_class("param1", ["a", "b"]), "value")
        self.assertEqual(abi_scan.value_class("param2", ["a", "b"]), "garbage")
        self.assertEqual(abi_scan.value_class("clobber(f@2000)", ["a"]), "garbage")
        self.assertEqual(abi_scan.value_class("ret(f@2000)", ["a"]), "value")
        self.assertEqual(abi_scan.value_class("?", ["a"]), "garbage")
        self.assertEqual(abi_scan.value_class("reach(ldrsh r1, [r0, #0x56] @20a2888)", ["a"]), "value")
        self.assertEqual(abi_scan.value_class("reach(clobber f @2000)", ["a"]), "garbage")
        self.assertEqual(abi_scan.value_class("mixed(ldr r0, [r0, #4] @1000 | ret f @1004)", []), "value")
        self.assertEqual(abi_scan.value_class("mixed(entry r2 | mov r2, r0 @1000)", ["a"]), "garbage")
        self.assertEqual(abi_scan.value_class("mixed(entry r0 | mov r0, r4 @1000)", ["a"]), "value")
        self.assertEqual(abi_scan.c_literal("const(0x8)"), "8")
        self.assertEqual(abi_scan.c_literal("const(0xffffffff)"), "-1")
        self.assertEqual(abi_scan.c_literal("const(0x1234)"), "0x1234")

    def test_site_arguments_pass_the_callers_parameter_as_declared(self):
        site = {"c_words": 0, "pass_words": 2, "missing": {"r0": ["param0 (owner)"], "r1": ["const(0x4)"]},
                "callee_ptypes": ["Owner *", "u16"], "callee_pnames": ["owner", "kind"],
                "caller_ptypes": ["u32"], "struct_ret": False}
        self.assertEqual(abi_scan.site_arguments(site), [("u32", "owner", "owner"), ("u16", "kind", "4")])
        site["missing"]["r1"] = ["?"]
        self.assertIsNone(abi_scan.site_arguments(site))

    @unittest.skipUnless(shutil.which("clang"), "clang not installed")
    def test_summary_of_calls_from_clang(self):
        source = (
            "typedef struct { int x, y, z; } Vec;\n"
            "extern int g();\n"
            "extern void h(int a);\n"
            "extern Vec v(int a);\n"
            "int f(int a, int b) { int r; h(a); r = g(); (void)g(); v(b); return r; }\n"
            "int fwd() { return g(); }\n"
        )
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "unit.c"
            path.write_text(source)
            done = subprocess.run(["clang", *abi_scan.CLANG_FLAGS, str(path)], capture_output=True, check=True)
            import json
            summary = abi_scan.summarize_ast(json.loads(done.stdout), str(path))
        f = summary["functions"]["f"]
        self.assertEqual(f["params"], ["a", "b"])
        calls = [(c["callee"], c["words"], c["used"]) for c in f["calls"]]
        # v returns a structure: its result address is one more argument word
        self.assertEqual(calls, [("h", 1, False), ("g", 0, True), ("g", 0, False), ("v", 2, False)])
        self.assertTrue(summary["functions"]["fwd"]["no_proto"])
        self.assertEqual(summary["functions"]["fwd"]["forwards"], "g")


if __name__ == "__main__":
    unittest.main()
