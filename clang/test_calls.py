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


if __name__ == "__main__":
    unittest.main()
