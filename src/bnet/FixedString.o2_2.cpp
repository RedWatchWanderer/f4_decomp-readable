// Functions of bnet/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611b90
namespace ns_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_ctor {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0(const DynFixedString_1426123e0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1426123e0::DynFixedString_1426123e0(const DynFixedString_1426123e0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace ns_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x142611bf0
namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString80 {
    StringHeapStorage heap;
    size_t length;
    char local[80];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_29(const char*, size_t);
    InlineString80(const InlineString80& other);
};

// src: reasoned from inline character capacity and string append
InlineString80::InlineString80(const InlineString80& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_29(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_ctor
