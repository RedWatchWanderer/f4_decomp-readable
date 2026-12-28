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


if __name__ == "__main__":
    unittest.main()
