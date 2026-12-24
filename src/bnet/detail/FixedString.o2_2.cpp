// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <stdint.h>
#include <winhttp.h>
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include <thr/xtimec.h>
#include <random>
#include <stdexcept>
#include <stdlib.h>
#include <stdio.h>

// @f4 0x1425f0a70
namespace ns_bnet_impl_detail_FixedString_ctor_5 {
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_5

// @f4 0x1425f0aa0
namespace ns_bnet_impl_detail_FixedString_ctor_6 {
struct bnet_impl_detail_FixedString_ctor_2;
void bnet_impl_detail_FixedString_Append_6(bnet_impl_detail_FixedString_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_2();
};

bnet_impl_detail_FixedString_ctor_2::bnet_impl_detail_FixedString_ctor_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_6(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_6

// @f4 0x1425f0ad0
namespace ns_bnet_impl_detail_FixedString_ctor_7 {
struct bnet_impl_detail_FixedString_ctor_3;
void bnet_impl_detail_FixedString_Append_7(bnet_impl_detail_FixedString_ctor_3* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_3
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_3();
};

bnet_impl_detail_FixedString_ctor_3::bnet_impl_detail_FixedString_ctor_3() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_7(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_7

// @f4 0x1425f1d60
namespace ns_bnet_impl_detail_FixedString_dtor_8 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_8(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_8

// @f4 0x1425f1d90
namespace ns_bnet_impl_detail_FixedString_dtor_9 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_9(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_9

// @f4 0x1425f4aa0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_2 {
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_2()
{
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_2

// @f4 0x142620160
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_4 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_4()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_4

// @f4 0x142620b30
namespace ns_bnet_impl_detail_FixedString_resize_5 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
extern "C" void* memset(void* dst, int value, size_t n);

namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void resize(size_t newSize);
    size_t capacity() const { return end - first; }

    T* first;           // 0x00
    T* last;            // 0x08
    T* end;             // 0x10
};
}

// A byte string that keeps its first 0xff characters in an inline buffer until it outgrows it.
class SmallString
{
public:
    void bnet_impl_detail_FixedString_resize_5(size_t length);

    std::vector<char, bnet::_impl::StdAllocator<char> > heap;   // 0x00
    size_t length;                                              // 0x18
    char buffer[0x100];                                         // 0x20
};

void SmallString::bnet_impl_detail_FixedString_resize_5(size_t newLength)
{
    if (heap.capacity())
    {
        heap.resize(newLength + 1);
        length = newLength;
        return;
    }
    if (newLength > 0xff)
    {
        heap.resize(newLength + 1);
        memcpy(heap.first, buffer, length + 1);
        length = newLength;
        return;
    }
    if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
        length = newLength;
        return;
    }
    buffer[newLength] = 0;
    length = newLength;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_5

// @f4 0x1426439f0
namespace ns_bnet_impl_detail_FixedString_ctor_33 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_41) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426439f0
{
public:
    FixedString_1426439f0(const FixedString_1426439f0& that);

private:
    void bnet_impl_detail_FixedString_Append_41(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426439f0::FixedString_1426439f0(const FixedString_1426439f0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_41(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_33

// @f4 0x142643a70
namespace ns_bnet_impl_detail_FixedString_ctor_34 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_42(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW128 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[128];

    FixedStringW128(FixedStringW128&& other);
};

FixedStringW128::FixedStringW128(FixedStringW128&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_42(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_34

// @f4 0x142643b00
namespace ns_bnet_impl_detail_FixedString_ctor_35 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (bnet_impl_detail_FixedString_Append_42) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142643b00
{
public:
    FixedWString_142643b00(const FixedWString_142643b00& that);

private:
    void bnet_impl_detail_FixedString_Append_42(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142643b00::FixedWString_142643b00(const FixedWString_142643b00& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_42(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_35

// @f4 0x14267ff70
namespace ns_bnet_impl_detail_FixedString_resize_9 {
// Heap storage used once the text outgrows the inline buffer.
struct ByteVector
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    void std_vector_char_bnet_impl_StdAllocator_char_resize(size_t count);
};

// Text buffer with 1500 inline bytes and a heap fallback.
struct InlineTextBuffer
{
    ByteVector heap;
    size_t length;
    char local[1500];

    void bnet_impl_detail_FixedString_resize_9(size_t newLength);
};

// Sets the text length, zero-filling new bytes and moving to the heap when the inline buffer is too small.
void InlineTextBuffer::bnet_impl_detail_FixedString_resize_9(size_t newLength)
{
    if (heap.Capacity() != 0)
    {
        heap.std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
        length = newLength;
    }
    else if (newLength > sizeof(local) - 1)
    {
        heap.std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
        memcpy(heap.first, local, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(local + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        local[newLength] = 0;
        length = newLength;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_9
