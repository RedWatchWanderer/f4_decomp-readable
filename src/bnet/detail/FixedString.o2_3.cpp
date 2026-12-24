// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611c50
namespace ns_bnet_impl_detail_FixedString_ctor_23 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class DynFixedString_1426123e0 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[16];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue16 : public DynFixedString_1426123e0 {
public:
    InlineStringValue16(const InlineStringValue16& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue16::InlineStringValue16(const InlineStringValue16& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_23

// @f4 0x142611cb0
namespace ns_bnet_impl_detail_FixedString_ctor_24 {
// Copy constructor (append function bnet_impl_detail_FixedString_Append_29 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_142612520
{
public:
    DynFixedString_142612520(const DynFixedString_142612520& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void bnet_impl_detail_FixedString_Append_29(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_142612520::DynFixedString_142612520(const DynFixedString_142612520& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    bnet_impl_detail_FixedString_Append_29(other.c_str(), length);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_24
