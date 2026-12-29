"""Regression tests for source adaptation in the Windows Clang build."""
import tempfile
import unittest
from pathlib import Path

import build
import bools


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

    def test_a_bool_is_a_byte(self):
        code = 'define dso_local noundef zeroext i1 @f(ptr %a, i1 noundef zeroext %x) {\nentry:\n  %0 = load i8, ptr %a, align 1, !range !10, !noundef !11\n  %loadedv = trunc i8 %0 to i1\n' \
               '  %storedv = zext i1 %loadedv to i8\n  store i8 %storedv, ptr %a, align 1\n  %call = call noundef zeroext i1 @g(i1 noundef zeroext %x, i1 noundef zeroext true)\n  br i1 %call, label %t, label %e\nt:\n  ret i1 %call\ne:\n  ret i1 false\n}\n'
        new = bools.fix(code)
        for x in ('zeroext i8 @f(ptr %a, i8 noundef zeroext %f4b.x)', 'entry:\n  %x = icmp ne i8 %f4b.x, 0\n  %0 = load i8, ptr %a, align 1\n  %loadedv = icmp ne i8 %0, 0', '%storedv = or i8 %0, 0',
                  '%f4b.call = call noundef zeroext i8 @g(i8 noundef zeroext %f4b.x, i8 noundef zeroext 1)\n  %call = icmp ne i8 %f4b.call, 0\n  br i1 %call', 'ret i8 %f4b.call', 'ret i8 0'): self.assertIn(x, new)


class Layouts(unittest.TestCase):
    def test_an_array_is_not_taken_to_be_aligned(self):
        code = build.unaligned('@a = external dso_local thread_local global [24 x i8], align 16\n@m = external global <4 x float>, align 16\n'
                               '  %1 = call align 16 ptr @llvm.threadlocal.address.p0(ptr align 16 @a)\n  store i8 3, ptr @a, align 16\n'
                               '  store i32 3, ptr getelementptr inbounds ([24 x i8], ptr @a, i64 0, i64 16), align 16\n'
                               '  store <4 x float> %2, ptr @m, align 16\n')
        self.assertEqual(code.count('align 16'), 2); self.assertEqual(code.count('align 8'), 5)

    def test_a_constructor_is_not_preceded_by_zeroing(self):
        zero = '  call void @llvm.memset.p0.i64(ptr align 8 %3, i8 0, i64 40, i1 false)\n'
        make = '  %4 = call noundef ptr @"??0V@@QEAA@XZ"(ptr noundef nonnull align 8 dereferenceable(40) %3) #11\n'
        self.assertEqual(build.ZERO.sub('', zero + make), make)
        for other in (make.replace('%3', '%5'), make.replace('??0V@@QEAA@XZ', 'f'), make.replace('V@@QEAA@XZ"(', 'V@@QEAA@H@Z"(ptr %1, ')):
            self.assertEqual(build.ZERO.sub('', zero + other), zero + other)

    def test_an_empty_destructor_sets_the_table(self):
        self.assertEqual(build.adapt('virtual ~A() {}'), 'virtual ~A() { (void)0; }')
        self.assertEqual(build.adapt('A::~A() throw() { }'), 'A::~A() throw() { (void)0; }')
        self.assertEqual(build.adapt('a = ~f() + g; if (x) {}'), 'a = ~f() + g; if (x) {}')

    def test_fast_comparisons_with_what_is_no_number(self):
        def one(kind, of='float'): return build.ORDER.sub(lambda m: m.group(1) + build.UNORDERED[m.group(2)], '  %%3 = fcmp %s %s %%1, %%2' % (kind, of)).split()[3]
        self.assertEqual([one(x) for x in ('olt', 'ole', 'oeq', 'une', 'ogt', 'oge')], ['ult', 'ule', 'ueq', 'one', 'ogt', 'oge'])
        self.assertEqual(one('olt', '<4 x float>'), 'olt'); self.assertNotIn('/fp:fast', build.windows_flags(['/O2', '/fp:fast']))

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
