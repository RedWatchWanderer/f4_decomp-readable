"""Regression tests for source adaptation in the Windows Clang build."""
import unittest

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


if __name__ == '__main__':
    unittest.main()
