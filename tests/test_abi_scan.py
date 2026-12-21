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


class CSideTests(unittest.TestCase):
    def test_value_classes_and_literals(self):
        self.assertEqual(abi_scan.value_class("param1", ["a", "b"]), "value")
        self.assertEqual(abi_scan.value_class("param2", ["a", "b"]), "garbage")
        self.assertEqual(abi_scan.value_class("clobber(f@2000)", ["a"]), "garbage")
        self.assertEqual(abi_scan.value_class("ret(f@2000)", ["a"]), "value")
        self.assertEqual(abi_scan.value_class("?", ["a"]), "garbage")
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
