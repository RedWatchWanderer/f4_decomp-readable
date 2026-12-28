"""Regression tests for argument repair in the Windows Clang build."""
import unittest

import calls


class ArgumentRepair(unittest.TestCase):
    def test_explicit_register_bank_wins(self):
        unit = {"functions": [{"address": "1", "symbol": "caller"}],
                "symbols": {"test_type": "2"}}
        for kind, other in (("ptr", "1f"), ("double", "1")):
            with self.subTest(kind=kind):
                ir = f"""define void @caller(ptr %vm) {{
  %value = load {kind}, ptr %vm
  call void @test_type(ptr %vm, {kind} %value)
  ret void
}}"""
                facts = {"needs": {"2": {"0": 8, "1": 8, "1f": 8}},
                         "calls": {"1": {"2": {other: ["in", other]}}},
                         "results": {}}
                self.assertIn(f"call void @test_type(ptr %vm, {kind} %value)",
                              calls.fix(ir, unit, facts))

    def test_narrow_result_fills_the_register(self):
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {}}
        ir = """define zeroext i1 @own(ptr %p) {
  %value = icmp eq ptr %p, null
  ret i1 %value
}"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {"1": ["ret", 4, None]}})
        self.assertRegex(fixed, r"define i64 @own")
        self.assertRegex(fixed, r"zext i1 %value to i64\n  ret i64")

    def test_call_through_a_table_gets_its_argument(self):
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {}}
        ir = """define i32 @own(ptr %this) {
  %vtable = load ptr, ptr %this, align 8
  %vfn = getelementptr inbounds ptr, ptr %vtable, i64 4
  %f = load ptr, ptr %vfn, align 8
  %r = call i32 %f(ptr %this)
  ret i32 %r
}"""
        facts = {"needs": {}, "calls": {}, "results": {}, "tables": {"1": {"32": {"1": ["load", ["add", ["in", "0"], 96], 4]}}}}
        fixed = calls.fix(ir, unit, facts)
        self.assertRegex(fixed, r"call i32 %f\(ptr %this, i64 %f4v\d+\)")
        self.assertIn("load i32, ptr", fixed)
        facts["tables"]["1"] = {"40": {"1": ["const", 7]}, "48": {"1": ["const", 7]}}   # other places: nothing to do
        self.assertIn("call i32 %f(ptr %this)", calls.fix(ir, unit, facts))

    def test_body_nobody_compared_is_left_out(self):
        """A function that the game calls at an address of its own is declared, whatever body the source gives it."""
        unit = {"functions": [{"address": "1", "symbol": "own"}], "symbols": {"?get@@YAPEAXPEAX@Z": "0x2"}}
        ir = """define ptr @own(ptr %p) {
  %r = call ptr @"?get@@YAPEAXPEAX@Z"(ptr %p)
  ret ptr %r
}
define linkonce_odr dso_local noundef ptr @"?get@@YAPEAXPEAX@Z"(ptr noundef %p) #0 comdat personality ptr @own {
  ret ptr %p
}
define linkonce_odr ptr @other(ptr %p) {
  ret ptr %p
}
attributes #0 = { nounwind }"""
        fixed = calls.fix(ir, unit, {"needs": {}, "calls": {}, "results": {}})
        self.assertIn('declare dso_local noundef ptr @"?get@@YAPEAXPEAX@Z"(ptr noundef %p) #0\n', fixed)
        self.assertIn("define linkonce_odr ptr @other", fixed)


if __name__ == "__main__":
    unittest.main()
