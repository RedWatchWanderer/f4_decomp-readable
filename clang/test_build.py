"""Regression tests for source adaptation in the Windows Clang build."""
import tempfile
import unittest
from pathlib import Path

import build


class StreamerKeys(unittest.TestCase):
    def test_key_lifetime(self):
        self.assertEqual(build.adapt('static const StreamRequestKey& GetKey(StreamRequest* apReq)'),
                         'static StreamRequestKey GetKey(StreamRequest* apReq)')


class NamespaceOperators(unittest.TestCase):
    def repair(self, op, body, native=False):
        signature, use = {
            'new': ('void* operator new(size_t size)', 'return new int;'),
            'delete': ('void operator delete(void* p)', 'delete p;'),
        }[op]
        source = f'namespace N {{\n{signature} {{ {body} }}\n{use}\n}}'
        message = f"'operator {op}' cannot be declared inside a namespace"
        return build.mend(source, 1, message, '1', native)

    def test_global_heap(self):
        self.assertIn('f4_new', self.repair('new', 'return AllocateDefaultAlignedBytes(size);'))
        self.assertIn('f4_delete', self.repair('delete', 'FreeDefaultAlignedAllocation(p);'))

    def test_custom_heap_or_size(self):
        self.assertIsNone(self.repair('new', 'return AllocateDefaultAlignedBytes(size + 8);'))
        self.assertIsNone(self.repair('delete', 'FreeDefaultAlignedAllocation(p); count++;'))
        self.assertIsNone(self.repair('delete', 'FreeDefaultAlignedAllocation(other);'))

    def test_windows_only(self):
        self.assertIsNone(self.repair('delete', 'FreeDefaultAlignedAllocation(p);', native=True))


class ArrayCounts(unittest.TestCase):
    def test_count_is_an_int(self):
        code = '  %1 = getelementptr inbounds i8, ptr %0, i64 -8\n  %2 = load i64, ptr %1, align 8\n  %delete.end = getelementptr inbounds %T, ptr %0, i64 %2\n'
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / 'u.ll'; f.write_bytes(code.encode()); build.mend_code(f, dict(functions=[], symbols={}), None); new = f.read_text()
        self.assertIn('load i32, ptr %1, align 4', new); self.assertIn('%2 = sext i32 %f4n.2 to i64', new)

    def test_any_byte_but_0_is_true(self):
        code = '  %1 = load i8, ptr %b, align 1, !range !10, !noundef !11\n  %loadedv = trunc i8 %1 to i1\n  %bf.cast = trunc i8 %bf.clear to i1\n'
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / 'u.ll'; f.write_bytes(code.encode()); build.mend_code(f, dict(functions=[], symbols={}), None); new = f.read_text()
        self.assertIn('  %1 = load i8, ptr %b, align 1\n  %loadedv = icmp ne i8 %1, 0\n  %bf.cast = trunc i8 %bf.clear to i1\n', new)


class Layouts(unittest.TestCase):
    def test_table_pointer_goes_to_a_base(self):
        fixed = build.based('struct A : P { int r; virtual void g(int); virtual ~A(); virtual void g(float) const; V v; };', ['A'])
        self.assertIn('struct __declspec(novtable) f4vf_A { virtual void g(float) const = 0; };', fixed)   # of two with one name the last has the first place
        self.assertIn('struct A : public f4vf_A, P {', fixed)
        self.assertEqual(build.based(fixed, ['A']), fixed)
        self.assertEqual(build.based('struct B { int r; };', ['A', 'B']), 'struct B { int r; };')

    def test_room_on_the_stack(self):
        fix = lambda x: build.LOCAL.sub(build.locals_, x)
        self.assertEqual(fix('  %a = alloca [48 x i8], align 1'), '  %a = alloca { [48 x i8], [32 x i8] }, align 16')
        self.assertEqual(fix('  %"b c" = alloca i8, align 1'), '  %"b c" = alloca { i8, [8 x i8] }, align 8')
        self.assertEqual(fix('  %c = alloca <4 x float>, align 16'), '  %c = alloca { <4 x float>, [8 x i8] }, align 16')
        self.assertEqual(fix('  %d = alloca i8, i64 %n, align 16'), '  %d = alloca i8, i64 %n, align 16')

    def test_call_on_a_member_goes_through_the_table(self):
        text = """// @f4 0x1
namespace ns_one { float one(A* a) { return (float)((B*)a->p)->owner.Get(1) + a->list[2].Get(3) + make(a).Get(4); } }
// @f4 0x2
namespace ns_two { float two(A* a) { return a->owner.Get(1) + static_cast<C&>(x).Get(2); } }
"""
        new = build.through(text, {"ns_one": ["Get"]})
        self.assertIn("(float)(&(((B*)a->p)->owner))->Get(1) + (&(a->list[2]))->Get(3) + make(a).Get(4)", new)
        self.assertIn("return a->owner.Get(1)", new)
        self.assertIn("(&(a->owner))->Get(1) + (&(static_cast<C&>(x)))->Get(2)", build.through(text, {"0x2": ["Get"]}))


if __name__ == '__main__':
    unittest.main()
