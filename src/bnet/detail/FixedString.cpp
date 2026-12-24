// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <algorithm>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include <vector>
#include <xutility>
#include <cstdarg>
#include <cstring>
#include <atomic>
#include <type_traits>
#include "BSSpinLock.h"
#include <cstdint>
#include <xmemory>
#include <memory>
#include <stdexcept>
#include "BSTArray.h"
#include <stddef.h>
#include <assert.h>
#include <bitset>
#include <cstddef>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <xmemory0>

// @f4 0x1425a9020
namespace ns_bnet_impl_detail_FixedString_ctor_2 {
// src: PC_PDB_2019 0x1425a9020
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_2(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_2

// @f4 0x1425a9110
namespace ns_bnet_impl_detail_FixedString_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor

// @f4 0x1425ab7e0
namespace ns_bnet_impl_detail_FixedString_Append_2 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_3(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_2(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_3(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_2

// @f4 0x1425ab850
namespace ns_bnet_impl_detail_FixedString_Append_3 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 39;
    }

    void bnet_impl_detail_FixedString_Append_3(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[40];
};

void FixedString::bnet_impl_detail_FixedString_Append_3(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_3

// @f4 0x1425ac8a0
namespace ns_bnet_impl_detail_FixedString_capacity_5 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr27(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x27;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_5

// @f4 0x1425ac900
namespace ns_bnet_impl_detail_FixedString_data_4 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_data_4(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_4

// @f4 0x1425ac960
namespace ns_bnet_impl_detail_FixedString_length {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    void* unk18;
};

void* bnet_impl_detail_FixedString_length(C* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length

// @f4 0x1425ac9c0
namespace ns_bnet_impl_detail_FixedString_size_void {
// Stand-in layout for the object this getter reads; fields named by offset.
struct Unk1425AC9C0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the object.
void* bnet_impl_detail_FixedString_size_void(Unk1425AC9C0* obj) {
    return obj->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_size_void

// @f4 0x1425af750
namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425af780
namespace ns_bnet_impl_detail_FixedString_dtor_2 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_2

// @f4 0x1425af7b0
namespace ns_bnet_impl_detail_FixedString_dtor_3 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_3

// @f4 0x1425df330
namespace ns_bnet_impl_detail_FixedString_dtor_4 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_4(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_4

// @f4 0x1425df360
namespace ns_bnet_impl_detail_FixedString_dtor_5 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_5(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_5

// @f4 0x1425df390
namespace ns_bnet_impl_detail_FixedString_dtor_6 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_6(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_6

// @f4 0x1425dfae0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer

// @f4 0x1425e27c0
namespace ns_bnet_impl_detail_FixedString_ctor_3 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 10, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_detail_FixedString_ctor_3

// @f4 0x1425e5c50
namespace ns_bnet_impl_detail_FixedString_format_3 {
void bnet_impl_detail_FixedString_vFormat_3(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_3(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_3(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_3

// @f4 0x1425e5c80
namespace ns_bnet_impl_detail_FixedString_reserve {
struct ByteBuffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* limit;

    size_t Capacity() const { return limit - begin; }
    size_t MaxSize() const { return std::allocator<uint8_t>().max_size(); }
};

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* format, ...);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(ByteBuffer* buffer, size_t capacity);

void bnet_impl_detail_FixedString_reserve(ByteBuffer* buffer, size_t requested)
{
    if (requested > 32)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);

        if (buffer->Capacity() < requested)
        {
            if (buffer->MaxSize() < requested)
                std::_Xlength_error("vector<T> too long");
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(buffer, requested);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve

// @f4 0x1425e5d90
namespace ns_bnet_impl_detail_FixedString_vFormat_3 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x20];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_3

// @f4 0x1425e8ce0
namespace ns_bnet_impl_detail_FixedString_ctor_4 {
// src: PC_PDB_2019 0x1425e8ce0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_4(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_4(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_4

// @f4 0x1425e9360
namespace ns_bnet_impl_detail_FixedString_dtor_7 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_7(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_7

// @f4 0x1425e97a0
namespace ns_bnet_impl_detail_FixedString_operator_assign {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_4(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_4(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign

// @f4 0x1425e9d50
namespace ns_bnet_impl_detail_FixedString_Append_4 {
struct FixedString;
struct LogSink;
extern LogSink* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char string_2710[];

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_5(FixedString* destination, const char* text, size_t length);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int severity, const char* category, const char* message, ...);

void bnet_impl_detail_FixedString_Append_4(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
    }
    else
    {
        size_t length = bnet_impl_StringUtil_CodePointLength_char(text);
        bnet_impl_detail_FixedString_Append_5(destination, text, length);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4

// @f4 0x1425e9dc0
namespace ns_bnet_impl_detail_FixedString_Append_5 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x100];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_5

// @f4 0x1425f35b0
namespace ns_bnet_impl_detail_FixedString_Append_6 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_6(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_6

// @f4 0x1425f3620
namespace ns_bnet_impl_detail_FixedString_Append_7 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_8(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_7(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_8(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_7

// @f4 0x1425f3690
namespace ns_bnet_impl_detail_FixedString_Append_8 {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char string_2710;

extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int aLevel, const char* aCategory, const char* aMessage);

struct FixedString {
    size_t reserved;
    size_t length;
    char buffer[0x100];
};

void bnet_impl_detail_FixedString_Append_8(FixedString* self, const char* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        if (self->length + count > 0x100) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
        }

        const size_t available = 0x100 - self->length;
        const size_t toCopy = std::min(available, count);
        memcpy(self->buffer + self->length, source, toCopy);
        self->length += toCopy;
        self->buffer[self->length] = 0;
    } else {
        if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_8

// @f4 0x1425f94d0
namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_ctor {
// src: PC_PDB_2019 0x1425f94d0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_9(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_9(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f9510
namespace ns_bnet_impl_detail_FixedString_ctor_8 {
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_4(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_8

// @f4 0x1425f9540
namespace ns_bnet_impl_detail_FixedString_ctor_9 {
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_5(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_5(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_9

// @f4 0x1425f9570
namespace ns_bnet_impl_detail_FixedString_ctor_10 {
void bnet_impl_detail_FixedString_Append_11(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_6(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_11(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_10

// @f4 0x1425f95a0
namespace ns_bnet_impl_detail_FixedString_ctor_11 {
// src: PC_PDB_2019 0x1425f95a0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_12(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_12(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_11

// @f4 0x1425f95e0
namespace ns_bnet_impl_detail_FixedString_ctor_12 {
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_7(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_7(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_12

// @f4 0x1425f9e50
namespace ns_bnet_impl_detail_FixedString_operator_assign_2 {
struct bnet_impl_detail_FixedString_operator_assign;
void bnet_impl_detail_FixedString_Append_7(bnet_impl_detail_FixedString_operator_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign();
};

bnet_impl_detail_FixedString_operator_assign::bnet_impl_detail_FixedString_operator_assign() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_7(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_2

// @f4 0x1425f9e80
namespace ns_bnet_impl_detail_FixedString_operator_assign_3 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_3(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_3(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_3

// @f4 0x1425f9ef0
namespace ns_bnet_impl_detail_FixedString_operator_assign_4 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_2(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_2(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_4

// @f4 0x1425fa380
namespace ns_bnet_impl_detail_FixedString_Append_9 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_10(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_9(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_10(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_9

// @f4 0x1425fa3f0
namespace ns_bnet_impl_detail_FixedString_Append_10 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 3;
    }

    void bnet_impl_detail_FixedString_Append_10(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4];
};

void FixedString::bnet_impl_detail_FixedString_Append_10(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_10

// @f4 0x1425fa5e0
namespace ns_bnet_impl_detail_FixedString_Append_11 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct FixedString_1425fa5e0 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x25];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_1425fa5e0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x24)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x24) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_11

// @f4 0x1425fa6f0
namespace ns_bnet_impl_detail_FixedString_Append_12 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_13(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_12(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_13(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_12

// @f4 0x1425fa760
namespace ns_bnet_impl_detail_FixedString_Append_13 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 64;
    }

    void bnet_impl_detail_FixedString_Append_13(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[65];
};

void FixedString::bnet_impl_detail_FixedString_Append_13(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_13

// @f4 0x1425fc1b0
namespace ns_bnet_impl_detail_FixedString_operator_assign_5 {
extern "C" void bnet_impl_detail_FixedString_Append_14(void* dst, const char* src, void* ptr);

struct _Base_1425fc1b0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425fc1b0 : _Base_1425fc1b0 {
    char buf[8];

    _MoveObj_1425fc1b0* MoveConstruct(_MoveObj_1425fc1b0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_14, and clearing source.
// src: reasoned name
_MoveObj_1425fc1b0* _MoveObj_1425fc1b0::MoveConstruct(_MoveObj_1425fc1b0* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_5

// @f4 0x1425fc510
namespace ns_bnet_impl_detail_FixedString_Append_14 {
// src: PC_PDB_2019 0x1425fc510 -- bnet::FixedString append
// (name inferred from the "Appending FixedString with nullptr" literal)

extern "C" {
    extern void* const bnet_Logger_s_logFct;
    extern int bnet_Logger_s_minSeverity;
    extern int bnet_Logger_s_maxDetail;
    extern char const string_2710[];
}

namespace bnet {

class BdkMemoryLogT;

enum LoggerSeverity {
    LoggerSeverity_Info = 0,
    LoggerSeverity_Warning = 4,
};

class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity severity, char const* format, ...);
};

} // namespace bnet

struct FixedString_1425fc510 {
    uint64_t m_pad00;
    size_t   m_length;
    char     m_data[0x200];
};

void bnet_impl_detail_FixedString_Append_14(FixedString_1425fc510* self, char const* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        size_t room = 0x1ff - self->m_length;
        size_t n = std::min(room, count);
        memcpy(self->m_data + self->m_length, source, n);
        self->m_length += n;
        self->m_data[self->m_length] = 0;
    } else {
        if (!count)
            return;
        if (bnet_Logger_s_logFct && (int)bnet_Logger_s_minSeverity <= 4 && (int)bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>(
                bnet::LoggerSeverity_Warning, string_2710,
                "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_14

// @f4 0x1425fcbf0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_3 {
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_3()
{
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_3

// @f4 0x1425fe640
namespace ns_bnet_impl_detail_FixedString_ctor_13 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, int Capacity, int Grow, int Terminate, class Allocator>
class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[Capacity];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
    void copyFrom(const FixedString& other) { Append(other.data(), other.size()); }
private:
    void Append(const C*, size_t);
};
} } }

class InlineStringViewCopy32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringViewCopy32(const InlineStringViewCopy32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringViewCopy32::InlineStringViewCopy32(const InlineStringViewCopy32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_13

// @f4 0x1425fe6a0
namespace ns_bnet_impl_detail_FixedString_ctor_14 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineStringValue40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_3(const char*, size_t);
    InlineStringValue40(const InlineStringValue40& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue40::InlineStringValue40(const InlineStringValue40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_3(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_14

// @f4 0x1425fe700
namespace ns_bnet_impl_detail_FixedString_ctor_15 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineStringValue2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_15(const char*, size_t);
    InlineStringValue2000(const InlineStringValue2000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2000::InlineStringValue2000(const InlineStringValue2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_15(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_15

// @f4 0x1425ff280
namespace ns_bnet_impl_detail_FixedString_operator_assign_6 {
// A text buffer with 32 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[32];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_3(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_3(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_6

// @f4 0x1425ff2d0
namespace ns_bnet_impl_detail_FixedString_operator_assign_7 {
void bnet_impl_detail_FixedString_Append_14(void*, void*, void*);

void* bnet_impl_detail_FixedString_operator_assign_4(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_14(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_7

// @f4 0x1425ff300
namespace ns_bnet_impl_detail_FixedString_operator_assign_8 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_3(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_5(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_5(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_3(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_8

// @f4 0x1425ff350
namespace ns_bnet_impl_detail_FixedString_operator_assign_9 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_BSModsManager_10(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_6(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_6(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_BSModsManager_10(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_9

// @f4 0x1425ff3a0
namespace ns_bnet_impl_detail_FixedString_operator_assign_10 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_15(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_7(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_7(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_15(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_10

// @f4 0x1425ffab0
namespace ns_bnet_impl_detail_FixedString_Append_15 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1999;
    }

    void bnet_impl_detail_FixedString_Append_15(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[2000];
};

void FixedString::bnet_impl_detail_FixedString_Append_15(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_15

// @f4 0x142606de0
namespace ns_bnet_impl_detail_FixedString_dtor_10 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_10(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_10

// @f4 0x142606e90
namespace ns_bnet_impl_detail_FixedString_operator_assign_11 {
// A text buffer with 1800 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1800];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_18(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_8(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_8(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_18(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_11

// @f4 0x142606f30
namespace ns_bnet_impl_detail_FixedString_operator_add_assign {
void bnet_impl_detail_FixedString_Append_16(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign(void* apThis)
{
	bnet_impl_detail_FixedString_Append_16(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign

// @f4 0x142607250
namespace ns_bnet_impl_detail_FixedString_Append_16 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_17(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_16(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_17(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_16

// @f4 0x1426072c0
namespace ns_bnet_impl_detail_FixedString_Append_17 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4095;
    }

    void bnet_impl_detail_FixedString_Append_17(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4096];
};

void FixedString::bnet_impl_detail_FixedString_Append_17(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_17

// @f4 0x1426074b0
namespace ns_bnet_impl_detail_FixedString_Append_18 {
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;
void* bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char*, const char*);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void*, uint64_t);

struct FixedString
{
    char* m_first;
    char* m_last;
    char* m_end;
    uint64_t m_size;
    char m_buffer[1800];

    uint64_t MaxLength() const
    {
        uint64_t cap = m_end - m_first;
        return cap != 0 ? cap - 1 : 1799;
    }

    void Append(const char* str, uint64_t len);
};

void FixedString::Append(const char* str, uint64_t len)
{
    if (str != 0)
    {
        if (len != 0)
        {
            bool usingDynamic = (m_end - m_first) != 0;
            uint64_t newSize = m_size + len;
            if (usingDynamic || newSize > MaxLength())
            {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newSize + 1);
                if (!usingDynamic)
                {
                    memcpy(m_first, m_buffer, m_size + 1);
                    m_buffer[0] = 0;
                }
                memcpy(m_first + m_size, str, len);
                m_first[newSize] = 0;
                m_size = newSize;
            }
            else
            {
                uint64_t toCopy = (std::min)(MaxLength() - m_size, len);
                memcpy(m_buffer + m_size, str, toCopy);
                m_size += toCopy;
                m_buffer[m_size] = 0;
            }
        }
    }
    else if (len != 0)
    {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_18

// @f4 0x14260a950
namespace ns_bnet_impl_detail_FixedString_ctor_16 {
extern "C" void bnet_impl_detail_FixedString_Append_14(void* dst, const char* src, void* ptr);

struct _Base_14260a950 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_14260a950 : _Base_14260a950 {
    char buf[8];

    _MoveObj_14260a950* MoveConstruct(_MoveObj_14260a950* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_14, and clearing source.
// src: reasoned name
_MoveObj_14260a950* _MoveObj_14260a950::MoveConstruct(_MoveObj_14260a950* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_14(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_16

// @f4 0x14260a9b0
namespace ns_bnet_impl_detail_FixedString_ctor_17 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

class FixedStringMove;
extern void bnet_impl_detail_FixedString_Append_20(FixedStringMove* self, const char* s, size_t n);

class FixedStringMove {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove(FixedStringMove&& other);
    FixedStringMove() : heap(), len(0) {}
};

// bnet_impl_detail_FixedString_ctor_8 is the move constructor of the 32-character fixed string.
FixedStringMove::FixedStringMove(FixedStringMove&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_20(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_17

// @f4 0x14260aa60
namespace ns_bnet_impl_detail_FixedString_ctor_18 {
// src: PC_PDB_2019 0x14260aa60
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_15(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_15(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_18

// @f4 0x14260aaa0
namespace ns_bnet_impl_detail_FixedString_ctor_19 {
// src: PC_PDB_2019 0x14260aaa0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_21(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_21(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_19

// @f4 0x14260aae0
namespace ns_bnet_impl_detail_FixedString_ctor_20 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_23(void* self, const wchar_t* str, size_t len);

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

struct FixedStringW48 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[48];

    FixedStringW48(FixedStringW48&& other);
};

FixedStringW48::FixedStringW48(FixedStringW48&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_23(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_20

// @f4 0x14260ab70
namespace ns_bnet_impl_detail_FixedString_ctor_21 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct WideFixedString;
void bnet_impl_detail_FixedString_Append_22(WideFixedString* self, const wchar_t* ptr);

struct WideFixedString
{
    WideFixedString(const wchar_t* ptr);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

WideFixedString::WideFixedString(const wchar_t* ptr) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_22(this, ptr);
}

}   // namespace ns_bnet_impl_detail_FixedString_ctor_21

// @f4 0x14260ac20
namespace ns_bnet_impl_detail_FixedString_ctor_22 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_25(void* self, const wchar_t* str, size_t len);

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

struct FixedStringW4048 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[4048];

    FixedStringW4048(FixedStringW4048&& other);
};

FixedStringW4048::FixedStringW4048(FixedStringW4048&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_25(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_22

// @f4 0x14260b980
namespace ns_bnet_impl_detail_FixedString_dtor_11 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_11(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_11

// @f4 0x14260b9b0
namespace ns_bnet_impl_detail_FixedString_dtor_12 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_12(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_12

// @f4 0x14260b9e0
namespace ns_bnet_impl_detail_FixedString_dtor_13 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_13(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_13

// @f4 0x14260ba10
namespace ns_bnet_impl_detail_FixedString_dtor_14 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_14(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_14

// @f4 0x14260ba40
namespace ns_bnet_impl_detail_FixedString_dtor_15 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_15(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_15

// @f4 0x14260ba70
namespace ns_bnet_impl_detail_FixedString_dtor_16 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_16(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_16

// @f4 0x14260baa0
namespace ns_bnet_impl_detail_FixedString_dtor_17 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_17(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_17

// @f4 0x14260bad0
namespace ns_bnet_impl_detail_FixedString_dtor_18 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_18(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_18

// @f4 0x14260c350
namespace ns_bnet_impl_detail_FixedString_operator_assign_12 {
struct FixedString48;
void bnet_impl_detail_FixedString_Append_23(FixedString48*,const wchar_t*,size_t);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString* bnet_impl_detail_FixedString_operator_assign_9(WideString* self, WideString* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(self, other);
        self->m_length = other->m_length;
    } else {
        bnet_impl_detail_FixedString_Append_23((FixedString48*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_12

// @f4 0x14260c3c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_13 {
struct FixedString4048;
void bnet_impl_detail_FixedString_Append_25(FixedString4048*,const wchar_t*,size_t);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void*, void*);

// Wide string with heap range plus a large inline buffer
struct WideString {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString* bnet_impl_detail_FixedString_operator_assign_10(WideString* self, WideString* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(self, other);
        self->m_length = other->m_length;
    } else {
        bnet_impl_detail_FixedString_Append_25((FixedString4048*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_13

// @f4 0x14260c700
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_2 {
void bnet_impl_detail_FixedString_Append_24(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_2(void* apThis)
{
	bnet_impl_detail_FixedString_Append_24(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_2

// @f4 0x14260caf0
namespace ns_bnet_impl_detail_FixedString_Append_19 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_14(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_19(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_14(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_19

// @f4 0x14260cb60
namespace ns_bnet_impl_detail_FixedString_Append_20 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1499;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1500];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_20

// @f4 0x14260cd50
namespace ns_bnet_impl_detail_FixedString_Append_21 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 149;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[150];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_21

// @f4 0x14260cf40
namespace ns_bnet_impl_detail_FixedString_Append_22 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_23(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_22(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_23(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_22

// @f4 0x14260cfb0
namespace ns_bnet_impl_detail_FixedString_Append_23 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t string_2710;
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 48 characters in place; longer contents move to a heap block.
struct FixedString48
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x30];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x30 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString48* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_23(FixedString48* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, string_2732);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_23

// @f4 0x14260d1c0
namespace ns_bnet_impl_detail_FixedString_Append_24 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_25(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_24(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_25(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_24

// @f4 0x14260d230
namespace ns_bnet_impl_detail_FixedString_Append_25 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t string_2710;
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// A wide string with room for 4048 characters in place; longer contents move to a heap block.
struct FixedString4048
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0xfd0];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0xfd0 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString48 layout, whose header
// fields this string shares.
struct FixedString48;
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString48* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_25(FixedString4048* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString4048::ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(reinterpret_cast<FixedString48*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString4048::ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, string_2732);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString4048::ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_25

// @f4 0x14260ea70
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled {
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled()
{
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled

// @f4 0x14260ea80
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_2 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_2()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_2

// @f4 0x14260ea90
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_3 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_3()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_3

// @f4 0x14260ead0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4 {
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4()
{
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4

// @f4 0x14260eae0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_5 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_5() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_5() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_5

// @f4 0x14260eaf0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_6 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_6() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_6() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_6

// @f4 0x14260eb00
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_7 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_7() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_7() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_7

// @f4 0x14260eb10
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_8 {
// bnet_impl_detail_FixedString_IsUsingDynamicBuffer_8: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_8() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_8() const
{
    return size() > 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_8

// @f4 0x14260eb20
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_9 {
// bnet_impl_detail_FixedString_IsUsingDynamicBuffer_9: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_9() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_9() const
{
    return size() > 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_9

// @f4 0x14260eb30
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_10 {
char bnet_impl_detail_FixedString_IsUsingDynamicBuffer_10(__int64* pField0) {
    __int64* pField10 = pField0 + 2;
    __int64 half = (*pField10 - *pField0) >> 1;
    return half > 0 || half < 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_10

// @f4 0x14260eb40
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_11 {
// bnet_impl_detail_FixedString_IsUsingDynamicBuffer_11: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_11() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_11() const
{
    return size() > 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_11

// @f4 0x14260fc00
namespace ns_bnet_impl_detail_FixedString_append_26 {
void bnet_impl_detail_FixedString_Append_19(void* apThis);

void* bnet_impl_detail_FixedString_append_26(void* apThis)
{
	bnet_impl_detail_FixedString_Append_19(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_26

// @f4 0x14260fc20
namespace ns_bnet_impl_detail_FixedString_append_27 {
void bnet_impl_detail_FixedString_Append_14(void* apThis);

void* bnet_impl_detail_FixedString_append_27(void* apThis)
{
	bnet_impl_detail_FixedString_Append_14(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_27

// @f4 0x142610940
namespace ns_bnet_impl_detail_FixedString_resize_2 {
// bnet_impl_detail_FixedString_resize_2: 154 bytes.  // src: reasoned (DynFixedString family; sibling 0x1426123e0)
// Resize a fixed-capacity (0x28) string to n bytes.

typedef struct {
    void*  m_p;
    size_t m_len;
    char   m_buf[0x28];
} D;

void bnet_impl_detail_FixedString_resize_2(D* self, size_t n)
{
    size_t cap = 0x28;
    const size_t& clamped = std::min(n, cap);
    if (clamped > cap) {
        memcpy(0, self->m_buf, self->m_len + 1);
    } else if (clamped > self->m_len) {
        memset(self->m_buf + self->m_len, 0, clamped - self->m_len + 1);
    } else {
        self->m_buf[clamped] = 0;
    }

    self->m_len = clamped;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_2

// @f4 0x1426109e0
namespace ns_bnet_impl_detail_FixedString_resize_3 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_2(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_2(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};

struct FixedWideString : WideVector
{
    size_t m_size;
    wchar_t m_buffer[2000];

    void bnet_impl_detail_FixedString_resize_3(size_t a_newSize);
};

void FixedWideString::bnet_impl_detail_FixedString_resize_3(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 1999)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_3

// @f4 0x142610a90
namespace ns_bnet_impl_detail_FixedString_resize_4 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_2(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_2(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};

struct FixedWideString : WideVector
{
    size_t m_size;
    wchar_t m_buffer[150];

    void bnet_impl_detail_FixedString_resize_4(size_t a_newSize);
};

void FixedWideString::bnet_impl_detail_FixedString_resize_4(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 149)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_4

// @f4 0x142612080
namespace ns_bnet_impl_detail_FixedString_dtor_19 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_19(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_19

// @f4 0x1426120b0
namespace ns_bnet_impl_detail_FixedString_dtor_20 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_20(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_20

// @f4 0x1426123e0
namespace ns_bnet_impl_detail_FixedString_Append_28 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x10];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_28

// @f4 0x142612520
namespace ns_bnet_impl_detail_FixedString_Append_29 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 79;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[80];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_29

// @f4 0x142618a60
namespace ns_bnet_impl_detail_FixedString_c_str_5 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_5(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_5

// @f4 0x142618a70
namespace ns_bnet_impl_detail_FixedString_c_str_6 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_6(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_6

// @f4 0x142618a80
namespace ns_bnet_impl_detail_FixedString_data_5 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_data_5(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_5

// @f4 0x142618a90
namespace ns_bnet_impl_detail_FixedString_format_4 {
void bnet_impl_detail_FixedString_vFormat_4(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_4(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_4(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_4

// @f4 0x142618ac0
namespace ns_bnet_impl_detail_FixedString_reserve_2 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x41.
void bnet_impl_detail_FixedString_reserve_2(Bytes* bytes, size_t count)
{
    if (count > 0x41) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_2

// @f4 0x142618c40
namespace ns_bnet_impl_detail_FixedString_vFormat_4 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x41];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x40);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_2(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_2(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_4

// @f4 0x14261adf0
namespace ns_bnet_impl_detail_FixedString_ctor_25 {
// src: PC_PDB_2019 0x142594330 (Append) -- copy constructor of the bnet fixed string: clears, then appends the source text.
namespace bnet { namespace _impl {
template <class T> class StdAllocator;
namespace _detail {
template <class T, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);
    const T* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
private:
    void Append(const T* text, unsigned __int64 length);
    std::vector<T> m_heap;
    volatile unsigned __int64 m_length;
    T m_inline[N];
};

template <class T, int N, int A, int B, class Alloc>
FixedString<T, N, A, B, Alloc>::FixedString(const FixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}

template FixedString<char, 10, 1, 1, StdAllocator<char> >::FixedString(const FixedString<char, 10, 1, 1, StdAllocator<char> >&);
} } }
}   // namespace ns_bnet_impl_detail_FixedString_ctor_25

// @f4 0x14261ae50
namespace ns_bnet_impl_detail_FixedString_ctor_26 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_26

// @f4 0x14261bf60
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_3 {
void bnet_impl_detail_FixedString_Append_BSModsManager_11(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_3(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_11(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_3

// @f4 0x14261e8a0
namespace ns_bnet_impl_detail_FixedString_append_30 {
void bnet_impl_detail_FixedString_Append_BSModsManager_12(void* apThis);

void* bnet_impl_detail_FixedString_append_30(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_12(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_30

// @f4 0x14261f1a0
namespace ns_bnet_impl_detail_FixedString_ctor_27 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct Obj
{
    Obj();
    void bnet_impl_detail_FixedString_Append_31();

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

Obj::Obj() : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_31();
}

}   // namespace ns_bnet_impl_detail_FixedString_ctor_27

// @f4 0x14261f3e0
namespace ns_bnet_impl_detail_FixedString_dtor_21 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

struct BufferRange
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void bnet_impl_detail_FixedString_dtor_21();
};

void BufferRange::bnet_impl_detail_FixedString_dtor_21()
{
    if (begin)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(begin);
        begin = 0;
        end = 0;
        allocationEnd = 0;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_21

// @f4 0x14261f610
namespace ns_bnet_impl_detail_FixedString_Append_31 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t string_2710;
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 256 characters in place; longer contents move to a heap block.
struct FixedString256
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x100];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x100 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString256* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_31(FixedString256* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, string_2732);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_31

// @f4 0x142621fd0
namespace ns_bnet_impl_detail_FixedString_dtor_22 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_22(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_22

// @f4 0x142622000
namespace ns_bnet_impl_detail_FixedString_dtor_23 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_23(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_23

// @f4 0x142622030
namespace ns_bnet_impl_detail_FixedString_dtor_24 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_24(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_24

// @f4 0x142622060
namespace ns_bnet_impl_detail_FixedString_dtor_25 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_25(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_25

// @f4 0x142622090
namespace ns_bnet_impl_detail_FixedString_dtor_26 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_26(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_26

// @f4 0x142626f90
namespace ns_bnet_impl_detail_FixedString_append_32 {
void bnet_impl_detail_FixedString_Append_BSModsManager_10(void* apThis);

void* bnet_impl_detail_FixedString_append_32(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_10(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_32

// @f4 0x142627be0
namespace ns_bnet_impl_detail_FixedString_ctor_28 {
// src: PC_PDB_2019 0x142627be0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_33(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_33(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_28

// @f4 0x142627f00
namespace ns_bnet_impl_detail_FixedString_dtor_27 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_27(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_27

// @f4 0x1426280a0
namespace ns_bnet_impl_detail_FixedString_operator_assign_14 {
void bnet_impl_detail_FixedString_Append_22(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* bnet_impl_detail_FixedString_operator_assign_11(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    bnet_impl_detail_FixedString_Append_22(self);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_14

// @f4 0x142628390
namespace ns_bnet_impl_detail_FixedString_Append_33 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4047;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4048];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_33

// @f4 0x142628750
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_5 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_5()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_5

// @f4 0x142628770
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_12 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_12() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_12() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_12

// @f4 0x142628780
namespace ns_bnet_impl_detail_FixedString_Reset {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset

// @f4 0x142628b80
namespace ns_bnet_impl_detail_FixedString_c_str_7 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_7(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_7

// @f4 0x142628b90
namespace ns_bnet_impl_detail_FixedString_capacity_6 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrFCF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xfcf;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_6

// @f4 0x142628bb0
namespace ns_bnet_impl_detail_FixedString_data_6 {
struct SmallBuffer
{
    uint16_t* begin;
    void* unk08;
    uint16_t* end;
    void* unk18;
    uint16_t inlineData[8];
};

uint16_t* bnet_impl_detail_FixedString_data_6(SmallBuffer* container)
{
    uint16_t* begin = container->begin;
    uint16_t* end = container->end;
    if ((size_t)(end - begin) > 0)
        return begin;
    return container->inlineData;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_6

// @f4 0x142628be0
namespace ns_bnet_impl_detail_FixedString_length_2 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* bnet_impl_detail_FixedString_length_2(OwnedBlockE* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_2

// @f4 0x142628c30
namespace ns_bnet_impl_detail_FixedString_resize_6 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_2(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_2(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};

struct FixedWideString : WideVector
{
    size_t m_size;
    wchar_t m_buffer[4048];

    void bnet_impl_detail_FixedString_resize_6(size_t a_newSize);
};

void FixedWideString::bnet_impl_detail_FixedString_resize_6(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 4047)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_6

// @f4 0x14262a0b0
namespace ns_bnet_impl_detail_FixedString_Reset_2 {
struct Cls {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_impl_detail_FixedString_Reset_2(Cls* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* v = self->unk00;
    self->unk08 = v;
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_2

// @f4 0x14262b1a0
namespace ns_bnet_impl_detail_FixedString_append_34 {
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_3(void* apThis);

void* bnet_impl_detail_FixedString_append_34(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSBNetAccountManager_3(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_34

// @f4 0x14262b1c0
namespace ns_bnet_impl_detail_FixedString_append_35 {
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(void* apThis);

void* bnet_impl_detail_FixedString_append_35(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_35

// @f4 0x14262b1f0
namespace ns_bnet_impl_detail_FixedString_format_5 {
void bnet_impl_detail_FixedString_vFormat_5(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_5(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_5(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_5

// @f4 0x14262b240
namespace ns_bnet_impl_detail_FixedString_reserve_3 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x80.
void bnet_impl_detail_FixedString_reserve_3(Bytes* bytes, size_t count)
{
    if (count > 0x80) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_3

// @f4 0x14262b370
namespace ns_bnet_impl_detail_FixedString_vFormat_5 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x80];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_3(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_3(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_5

// @f4 0x14262bc20
namespace ns_bnet_impl_detail_FixedString_ctor_29 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_29

// @f4 0x14262d310
namespace ns_bnet_impl_detail_FixedString_append_36 {
void bnet_impl_detail_FixedString_Append_BSModsManager_2(void* apThis);

void* bnet_impl_detail_FixedString_append_36(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_2(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_36

// @f4 0x14262fb30
namespace ns_bnet_impl_detail_FixedString_operator_assign_15 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_BSModsManager_10(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_12(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_BSModsManager_10(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_15

// @f4 0x142631d70
namespace ns_bnet_impl_detail_FixedString_operator_assign_16 {
struct InlineBuffer;

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(InlineBuffer* destination, InlineBuffer* source);
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(InlineBuffer* destination, const char* data, size_t size);

struct InlineBuffer
{
    char* allocationBegin;
    char* cursor;
    char* allocationEnd;
    size_t size;
    char inlineData[32];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        cursor = allocationBegin;
    }

    InlineBuffer* bnet_impl_detail_FixedString_operator_assign_13(InlineBuffer& source);
};

InlineBuffer* InlineBuffer::bnet_impl_detail_FixedString_operator_assign_13(InlineBuffer& source)
{
    Clear();
    if (source.allocationEnd - source.allocationBegin != 0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(this, &source);
        size = source.size;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(this, source.inlineData, source.size);
    }
    source.Clear();
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_16

// @f4 0x142632b50
namespace ns_bnet_impl_detail_FixedString_append_37 {
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(void* apThis);

void* bnet_impl_detail_FixedString_append_37(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_37

// @f4 0x142633900
namespace ns_bnet_impl_detail_FixedString_ctor_30 {
// src: PC_PDB_2019 0x142633900
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_BSModsManager_12(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_BSModsManager_12(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_30

// @f4 0x1426356c0
namespace ns_bnet_impl_detail_FixedString_ctor_31 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_31

// @f4 0x142635b00
namespace ns_bnet_impl_detail_FixedString_operator_assign_17 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_BSModsManager_12(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_14(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_BSModsManager_12(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_17

// @f4 0x1426387f0
namespace ns_bnet_impl_detail_FixedString_dtor_28 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_28(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_28

// @f4 0x142638820
namespace ns_bnet_impl_detail_FixedString_dtor_29 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_29(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_29

// @f4 0x142638b60
namespace ns_bnet_impl_detail_FixedString_operator_assign_18 {
// Appends text to the object's fixed string after clearing its cached state.
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_3(void* fixedString, const char* text);

struct AppendState {
    void* volatile value;
    void* volatile cachedValue;
    void* reserved10;
    void* tracker;
    bool volatile dirty;
};

AppendState* bnet_impl_detail_FixedString_operator_assign_15(AppendState* self, const char* text) {
    self->tracker = 0;
    self->dirty = false;
    self->cachedValue = self->value;
    bnet_impl_detail_FixedString_Append_BSBNetAccountManager_3(self, text);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_18

// @f4 0x14263b5e0
namespace ns_bnet_impl_detail_FixedString_operator_assign_19 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_BSModsManager_2(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_16(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_BSModsManager_2(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_19

// @f4 0x14263b690
namespace ns_bnet_impl_detail_FixedString_operator_lt {
int bnet_impl_StringUtil_Compare_char_char_u_int64(const char* a, const char* b, size_t n);

// bnet fixed-capacity string: heap vector when grown, inline buffer otherwise (see work/0x14261ad70)
struct FixedString
{
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;   // 0x00
    size_t m_length;            // 0x18
    char m_buffer[1];           // 0x20
};

// operator<: compares the strings including the terminator.
bool bnet_impl_detail_FixedString_operator_lt(const FixedString& a, const FixedString& b)
{
    return bnet_impl_StringUtil_Compare_char_char_u_int64(a.c_str(), b.c_str(), std::min(a.length() + 1, b.length() + 1)) < 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_lt

// @f4 0x14263d000
namespace ns_bnet_impl_detail_FixedString_ctor_32 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<500,...>, named in the RTTI of its siblings):
// copy constructor. Starts empty, then assigns the other string's text (heap vector or 499-character inline buffer).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<500, true, true, bnet::_impl::StdAllocator<char> > FixedString500;

// Assigns count characters to the string (unbound member of the template).
void bnet_impl_detail_FixedString_Append_38(FixedString500* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other);
        const char* c_str() const { return m_heap.capacity() != 0 ? m_heap.data() : m_local; }
        size_t length() const { return m_length; }

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<500, true, true, StdAllocator<char> >::FixedString(const FixedString& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        bnet_impl_detail_FixedString_Append_38(this, other.c_str(), other.length());
    }
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_32

// @f4 0x14263d370
namespace ns_bnet_impl_detail_FixedString_dtor_30 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_30(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_30

// @f4 0x14263d5d0
namespace ns_bnet_impl_detail_FixedString_Append_38 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 499;
    }

    void bnet_impl_detail_FixedString_Append_38(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[500];
};

void FixedString::bnet_impl_detail_FixedString_Append_38(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_38

// @f4 0x14263e790
namespace ns_bnet_impl_detail_FixedString_operator_assign_20 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_BSModsManager_2(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_BSModsManager_2(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_20

// @f4 0x14263e7e0
namespace ns_bnet_impl_detail_FixedString_operator_assign_21 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_BSModsManager_6(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_BSModsManager_6(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_21

// @f4 0x14263e830
namespace ns_bnet_impl_detail_FixedString_operator_assign_22 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_39(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_39(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_22

// @f4 0x14263ebe0
namespace ns_bnet_impl_detail_FixedString_Append_39 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 32;
    }

    void bnet_impl_detail_FixedString_Append_39(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[33];
};

void FixedString::bnet_impl_detail_FixedString_Append_39(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_39

// @f4 0x14263f4f0
namespace ns_bnet_impl_detail_FixedString_capacity_7 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr20(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x20;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_7

// @f4 0x14263f520
namespace ns_bnet_impl_detail_FixedString_length_3 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockF {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* bnet_impl_detail_FixedString_length_3(OwnedBlockF* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_3

// @f4 0x142644300
namespace ns_bnet_impl_detail_FixedString_operator_assign_23 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_41(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_17(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_41(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_23

// @f4 0x142644370
namespace ns_bnet_impl_detail_FixedString_operator_assign_24 {
// A text buffer with 2048 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2048];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_41(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_18(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_18(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_41(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_24

// @f4 0x1426443c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_25 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_40(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_40(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_25

// @f4 0x1426443f0
namespace ns_bnet_impl_detail_FixedString_operator_assign_26 {
struct FixedString128;
struct FixedString48;
void bnet_impl_detail_FixedString_Append_42(FixedString128*, const wchar_t*, size_t);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString* bnet_impl_detail_FixedString_operator_assign_19(WideString* self, WideString* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(self, other);
        self->m_length = other->m_length;
    } else {
        bnet_impl_detail_FixedString_Append_42(reinterpret_cast<FixedString128*>((FixedString48*)self), other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_26

// @f4 0x142644460
namespace ns_bnet_impl_detail_FixedString_operator_assign_27 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& bnet_impl_detail_FixedString_operator_assign_20(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_42(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_impl_detail_FixedString_operator_assign_20(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_42(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_27

// @f4 0x142644c70
namespace ns_bnet_impl_detail_FixedString_operator_eq {
// src: PDB 1.10.155 - bnet::_impl::_detail::FixedString<char,2048,1,1,bnet::_impl::StdAllocator<char> >
struct CharBuffer
{
    char* m_begin;        // 0x00
    char* m_end;          // 0x08
    char* m_capacityEnd;  // 0x10

    __int64 capacity() const { return m_capacityEnd - m_begin; }
};

struct FixedString
{
    CharBuffer m_dynamicBuffer;  // 0x00
    unsigned __int64 m_length;   // 0x18
    char m_buffer[2048];         // 0x20

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }

    bool operator==(const FixedString& other) const;
};

extern "C"
{
    int bnet_impl_StringUtil_Compare_char_char_u_int64(const char* a, const char* b, size_t count);
}

// src: PDB 1.10.155 - FixedString<char,2048,1,1,StdAllocator<char> >::operator==
bool FixedString::operator==(const FixedString& other) const
{
    if (m_length == other.m_length)
    {
        if (bnet_impl_StringUtil_Compare_char_char_u_int64(c_str(), other.c_str(), (std::min)(m_length + 1, other.m_length + 1)) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq

// @f4 0x142644ce0
namespace ns_bnet_impl_detail_FixedString_operator_eq_2 {
// src: reasoned name unknown; kept as the placeholder.
// Equality of two wide strings with small-buffer storage: same length, then the same characters.

int bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(const wchar_t* left, const wchar_t* right, size_t count);

struct WideString
{
    wchar_t* heapBegin;
    void* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t local[1];

    const wchar_t* Data() const
    {
        const wchar_t* data = heapBegin;
        if ((size_t)(heapEnd - heapBegin) <= 0)
            data = local;
        return data;
    }

    bool bnet_impl_detail_FixedString_operator_eq_2(const WideString& other) const;
};

bool WideString::bnet_impl_detail_FixedString_operator_eq_2(const WideString& other) const
{
    if (length == other.length && bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(Data(), other.Data(), std::min(length + 1, other.length + 1)) == 0)
        return true;
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_2

// @f4 0x142644df0
namespace ns_bnet_impl_detail_FixedString_Append_40 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_41(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_40(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_41(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_40

// @f4 0x142644e60
namespace ns_bnet_impl_detail_FixedString_Append_41 {
// A string whose content stays in an inline buffer until it outgrows it; longer
// text moves into a heap block described by its begin, end and capacity pointers.
// src: STRING "Appending FixedString with nullptr"
class FixedString
{
public:
    void Append(const char* src, size_t len);

    // Characters that fit without touching the heap block.
    size_t MaxLength() const
    {
        size_t capacity = m_pHeapCapacity - m_pHeapBegin;
        return capacity != 0 ? capacity - 1 : kInlineCapacity;
    }

private:
    enum { kInlineCapacity = 0x7FF };

    char* m_pHeapBegin;    // 0x00
    char* m_pHeapEnd;      // 0x08
    char* m_pHeapCapacity; // 0x10
    size_t m_uiLength;     // 0x18
    char m_inline[0x800];  // 0x20
};

// Reports a formatting problem through the engine's warning channel.
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* category, const char* message);
// Grows the heap block so that it can hold newSize characters and a terminator.
void std_vector_char_bnet_impl_StdAllocator_char_resize(FixedString* string, size_t newSize);

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];

static __forceinline void Warn(const char* message)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, message);
}

void FixedString::Append(const char* src, size_t len)
{
    if (src == NULL || len == 0) {
        if (len != 0)
            Warn("Appending FixedString with nullptr");
        return;
    }

    size_t newLength = m_uiLength + len;
    bool onHeap = m_pHeapCapacity - m_pHeapBegin != 0;

    if (onHeap || newLength > MaxLength()) {
        std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLength + 1);
        if (!onHeap) {
            Warn(string_2732);
            memcpy(m_pHeapBegin, m_inline, m_uiLength + 1);
            m_inline[0] = 0;
        }
        memcpy(m_pHeapBegin + m_uiLength, src, len);
        m_pHeapBegin[newLength] = 0;
        m_uiLength = newLength;
        return;
    }
    if (MaxLength() < newLength)
        Warn("Source is bigger than available space on buffer");
    size_t count = std::min(MaxLength() - m_uiLength, len);
    memcpy(m_inline + m_uiLength, src, count);
    m_uiLength += count;
    m_inline[m_uiLength] = 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_41

// @f4 0x142645050
namespace ns_bnet_impl_detail_FixedString_Append_42 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t string_2710;
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 128 characters in place; longer contents move to a heap block.
struct FixedString128
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x80];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x80 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString128* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_42(FixedString128* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, string_2732);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_42

// @f4 0x142645c90
namespace ns_bnet_impl_detail_FixedString_resize_7 {
struct WideBuffer;
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(WideBuffer* buffer, size_t capacity);

struct WideBuffer
{
    wchar_t* heapBegin;
    wchar_t* heapEnd;
    wchar_t* heapCapacity;
    size_t length;
    wchar_t inlineText[128];

    void bnet_impl_detail_FixedString_resize_7(size_t newLength);
};

void WideBuffer::bnet_impl_detail_FixedString_resize_7(size_t newLength)
{
    if (static_cast<size_t>(heapCapacity - heapBegin) > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(this, newLength + 1);
        length = newLength;
    }
    else if (newLength > 127)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(this, newLength + 1);
        memcpy(heapBegin, inlineText, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(inlineText + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        inlineText[newLength] = L'\0';
        length = newLength;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_7

// @f4 0x142646640
namespace ns_bnet_impl_detail_FixedString_operator_assign_28 {
struct bnet_impl_detail_FixedString_operator_assign_21;
void bnet_impl_detail_FixedString_Append_6(bnet_impl_detail_FixedString_operator_assign_21* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_21
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_21();
};

bnet_impl_detail_FixedString_operator_assign_21::bnet_impl_detail_FixedString_operator_assign_21() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_6(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_28

// @f4 0x1426466b0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_4 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_BSModsManager_4(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Append(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Append(const BnetBuffer& o) { size_t n = o.size; bnet_impl_detail_FixedString_Append_BSModsManager_4(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_4

// @f4 0x1426466e0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_5 {
void bnet_impl_detail_FixedString_Append_BSModsManager_3(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_4(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_3(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_5

// @f4 0x142647f90
namespace ns_bnet_impl_detail_FixedString_ctor_36 {
// src: PC_PDB_2019 0x142647f90
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_43(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_43(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_36

// @f4 0x142647fd0
namespace ns_bnet_impl_detail_FixedString_ctor_37 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

class bnet_impl_detail_FixedString_ctor_15;
void bnet_impl_detail_FixedString_Append_44(bnet_impl_detail_FixedString_ctor_15* self, const wchar_t* text);

class bnet_impl_detail_FixedString_ctor_15
{
public:
    bnet_impl_detail_FixedString_ctor_15(const wchar_t* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

bnet_impl_detail_FixedString_ctor_15::bnet_impl_detail_FixedString_ctor_15(const wchar_t* text) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_44(this, text);
}

}   // namespace ns_bnet_impl_detail_FixedString_ctor_37

// @f4 0x142648020
namespace ns_bnet_impl_detail_FixedString_ctor_38 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (bnet_impl_detail_FixedString_Append_45) is not in the symbol map, so the buffer size is unknown.
class FixedWString
{
public:
    FixedWString(const FixedWString& that);

private:
    void bnet_impl_detail_FixedString_Append_45(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString::FixedWString(const FixedWString& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_45(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_38

// @f4 0x1426483a0
namespace ns_bnet_impl_detail_FixedString_dtor_31 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_31(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_31

// @f4 0x1426483d0
namespace ns_bnet_impl_detail_FixedString_operator_assign_29 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& bnet_impl_detail_FixedString_operator_assign_22(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_45(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_impl_detail_FixedString_operator_assign_22(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_45(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_29

// @f4 0x1426485a0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_6 {
void bnet_impl_detail_FixedString_Append_44(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_5(void* apThis)
{
	bnet_impl_detail_FixedString_Append_44(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_6

// @f4 0x1426485c0
namespace ns_bnet_impl_detail_FixedString_Append_43 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 48;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[49];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_43

// @f4 0x1426487b0
namespace ns_bnet_impl_detail_FixedString_Append_44 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_31(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_44(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_31(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_44

// @f4 0x142648820
namespace ns_bnet_impl_detail_FixedString_Append_45 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t string_2710;
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// A wide string with room for 49 characters in place; longer contents move to a heap block.
struct FixedString49
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x31];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x31 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString128 layout, whose header
// fields this string shares.
struct FixedString128;
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString128* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_45(FixedString49* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString49::ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(reinterpret_cast<FixedString128*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString49::ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, string_2732);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString49::ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_45

// @f4 0x142648dd0
namespace ns_bnet_impl_detail_FixedString_capacity_8 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr30(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x30;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_8

// @f4 0x142648df0
namespace ns_bnet_impl_detail_FixedString_capacity_9 {
// Reasoned: the last index of a 16-bit array (begin at 0x00, end at 0x10), or 0x30 when empty.
struct bnet_impl_detail_FixedString_capacity_5_Array
{
    int64_t bnet_impl_detail_FixedString_capacity_5() const;

    uint16_t* begin; // 0x00
    uint64_t  unk08;
    uint16_t* end;   // 0x10
};

int64_t bnet_impl_detail_FixedString_capacity_5_Array::bnet_impl_detail_FixedString_capacity_5() const
{
    int64_t count = end - begin;
    if (count)
        return count - 1;
    return 0x30;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_9

// @f4 0x1426501b0
namespace ns_bnet_impl_detail_FixedString_ctor_39 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_46(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_46(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_39

// @f4 0x142650980
namespace ns_bnet_impl_detail_FixedString_Append_46 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1099;
    }

    void bnet_impl_detail_FixedString_Append_46(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1100];
};

void FixedString::bnet_impl_detail_FixedString_Append_46(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_46

// @f4 0x1426511c0
namespace ns_bnet_impl_detail_FixedString_append_47 {
void bnet_impl_detail_FixedString_Append_46(void* apThis);

void* bnet_impl_detail_FixedString_append_47(void* apThis)
{
	bnet_impl_detail_FixedString_Append_46(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_47

// @f4 0x142652260
namespace ns_bnet_impl_detail_FixedString_ctor_40 {
struct bnet_impl_detail_FixedString_ctor_17;
void bnet_impl_detail_FixedString_Append_19(bnet_impl_detail_FixedString_ctor_17* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_17
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_17();
};

bnet_impl_detail_FixedString_ctor_17::bnet_impl_detail_FixedString_ctor_17() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_19(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_40

// @f4 0x14265d440
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_7 {
extern void bnet_impl_detail_FixedString_Append_BSModsManager_9(void* string, const char* suffix);
// src: reasoned name; callee diagnostic identifies FixedString append operation.
void* AppendFixedStringAndReturn(void* string, const char* suffix)
{
    bnet_impl_detail_FixedString_Append_BSModsManager_9(string, suffix);
    return string;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_7

// @f4 0x142664da0
namespace ns_bnet_impl_detail_FixedString_ctor_41 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Storage
{
    Storage() { memset(this, 0, offsetof(Storage, local) + sizeof(local)); current = begin; }
    ~Storage()
    {
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    size_t length;      // 0x18
    char local[1];      // 0x20
};

struct DynFixedString_142665bb0 : Storage
{
    DynFixedString_142665bb0(const DynFixedString_142665bb0& other);
    void Append(const char* text, size_t length);

    size_t size() const { return length; }
    size_t capacity() const { return limit - begin; }
    const char& operator[](size_t pos) const { return begin[pos]; }
    const char* c_str() const { return capacity() ? &(*this)[0] : local; }
};

DynFixedString_142665bb0::DynFixedString_142665bb0(const DynFixedString_142665bb0& other)
{
    length = 0;
    local[0] = 0;
    current = begin;
    Append(other.c_str(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_41

// @f4 0x1426653a0
namespace ns_bnet_impl_detail_FixedString_dtor_32 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_32(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_32

// @f4 0x1426656c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_30 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_48(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_23(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_23(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_48(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_30

// @f4 0x142665bb0
namespace ns_bnet_impl_detail_FixedString_Append_48 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142665bb0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString_142665bb0* self, size_t needed);

void DynFixedString_142665bb0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_48

// @f4 0x142666530
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_13 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_13() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_13() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_13

// @f4 0x142666560
namespace ns_bnet_impl_detail_FixedString_Reset_3 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_3(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_3

// @f4 0x142666b70
namespace ns_bnet_impl_detail_FixedString_append_49 {
void bnet_impl_detail_FixedString_Append_3(void* apThis);

void* bnet_impl_detail_FixedString_append_49(void* apThis)
{
	bnet_impl_detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_49

// @f4 0x142666b90
namespace ns_bnet_impl_detail_FixedString_append_50 {
void bnet_impl_detail_FixedString_Append_48(void* apThis);

void* bnet_impl_detail_FixedString_append_50(void* apThis)
{
	bnet_impl_detail_FixedString_Append_48(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_50

// @f4 0x142667990
namespace ns_bnet_impl_detail_FixedString_ctor_42 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_15(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_15(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_42

// @f4 0x142667f40
namespace ns_bnet_impl_detail_FixedString_operator_assign_31 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_15(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_24(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_15(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_31

// @f4 0x1426685c0
namespace ns_bnet_impl_detail_FixedString_append_51 {
void bnet_impl_detail_FixedString_Append_15(void* apThis);

void* bnet_impl_detail_FixedString_append_51(void* apThis)
{
	bnet_impl_detail_FixedString_Append_15(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_51

// @f4 0x142670430
namespace ns_bnet_impl_detail_FixedString_ctor_43 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_39) is not in the symbol map, so the buffer size is unknown.
class FixedString_142670430
{
public:
    FixedString_142670430(const FixedString_142670430& that);

private:
    void bnet_impl_detail_FixedString_Append_39(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_142670430::FixedString_142670430(const FixedString_142670430& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_39(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_43

// @f4 0x1426704d0
namespace ns_bnet_impl_detail_FixedString_ctor_44 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString200 {
    StringHeapStorage heap;
    size_t length;
    char local[200];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_52(const char*, size_t);
    InlineString200(const InlineString200& other);
};

// src: reasoned from inline character capacity and string append
InlineString200::InlineString200(const InlineString200& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_52(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_44

// @f4 0x1426715f0
namespace ns_bnet_impl_detail_FixedString_Append_52 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 199;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[200];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_52

// @f4 0x142671c60
namespace ns_bnet_impl_detail_FixedString_Reset_4 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_4(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_4

// @f4 0x142672ca0
namespace ns_bnet_impl_detail_FixedString_dtor_33 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_33(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_33

// @f4 0x1426732c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_32 {
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(void*, void*, void*);

void* bnet_impl_detail_FixedString_operator_assign_25(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_32

// @f4 0x1426732f0
namespace ns_bnet_impl_detail_FixedString_operator_assign_33 {
// A text buffer with 50 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[50];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_53(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_26(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_26(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_53(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_33

// @f4 0x142673340
namespace ns_bnet_impl_detail_FixedString_operator_assign_34 {
// A text buffer with 80 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[80];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_29(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_27(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_27(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_29(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_34

// @f4 0x142673390
namespace ns_bnet_impl_detail_FixedString_operator_assign_35 {
// A text buffer with 200 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[200];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_52(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_28(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_28(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_52(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_35

// @f4 0x142673c00
namespace ns_bnet_impl_detail_FixedString_Append_53 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x32];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x31);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_53

// @f4 0x142674230
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_14 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_14() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_14() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_14

// @f4 0x142674240
namespace ns_bnet_impl_detail_FixedString_Reset_5 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_5(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_5

// @f4 0x142674470
namespace ns_bnet_impl_detail_FixedString_c_str_8 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_8(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_8

// @f4 0x142674480
namespace ns_bnet_impl_detail_FixedString_capacity_10 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr31(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x31;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_10

// @f4 0x1426744b0
namespace ns_bnet_impl_detail_FixedString_length_4 {
// bnet_impl_detail_FixedString_length_4: 8-byte field getter at offset 0x18.
// src: reasoned â€” plain qword getter shape.
struct Self {
    long long f00, f08, f10;
    long long value;
};

long long bnet_impl_detail_FixedString_length_4(Self* self) {
    return self->value;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_4

// @f4 0x142674b10
namespace ns_bnet_impl_detail_FixedString_ctor_45 {
// src: PC_PDB_2019 0x142674b10
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_16(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_16(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_45

// @f4 0x1426751f0
namespace ns_bnet_impl_detail_FixedString_dtor_34 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_34(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_34

// @f4 0x142675280
namespace ns_bnet_impl_detail_FixedString_operator_assign_36 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_16(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_16(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_36

// @f4 0x1426752b0
namespace ns_bnet_impl_detail_FixedString_operator_assign_37 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_54(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_54(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_37

// @f4 0x1426752e0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_8 {
void bnet_impl_detail_FixedString_Append_54(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_6(void* apThis)
{
	bnet_impl_detail_FixedString_Append_54(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_8

// @f4 0x142675510
namespace ns_bnet_impl_detail_FixedString_Append_54 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_18(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_54(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_18(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_54

// @f4 0x142675580
namespace ns_bnet_impl_detail_FixedString_Append_55 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 3999;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4000];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_55

// @f4 0x142675d80
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_15 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_15() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_15() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_15

// @f4 0x142676610
namespace ns_bnet_impl_detail_FixedString_append_56 {
void bnet_impl_detail_FixedString_Append_18(void* apThis);

void* bnet_impl_detail_FixedString_append_56(void* apThis)
{
	bnet_impl_detail_FixedString_Append_18(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_56

// @f4 0x142676630
namespace ns_bnet_impl_detail_FixedString_append_57 {
void bnet_impl_detail_FixedString_Append_55(void* apThis);

void* bnet_impl_detail_FixedString_append_57(void* apThis)
{
	bnet_impl_detail_FixedString_Append_55(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_57

// @f4 0x142676720
namespace ns_bnet_impl_detail_FixedString_format_6 {
void bnet_impl_detail_FixedString_vFormat_6(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_6(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_6(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_6

// @f4 0x142676900
namespace ns_bnet_impl_detail_FixedString_reserve_4 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, const char* tag);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(void* buf, uint64_t cap);
}

struct _142676900_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 0x708 bytes.
// src: PC_PDB_2019 0x142676900
void ReserveWithLog(_142676900_Buf* s, uint64_t count) {
    if (count <= 0x708) return;
    if ((s->end - s->first) != 0 && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(s, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_4

// @f4 0x142676a10
namespace ns_bnet_impl_detail_FixedString_vFormat_6 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x708];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x707);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_4(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_4(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_6

// @f4 0x142677380
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_16 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_16() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_16() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_16

// @f4 0x142677390
namespace ns_bnet_impl_detail_FixedString_Reset_6 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_6(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_6

// @f4 0x1426773b0
namespace ns_bnet_impl_detail_FixedString_c_str_9 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_9(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_9

// @f4 0x1426773c0
namespace ns_bnet_impl_detail_FixedString_capacity_11 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr13(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x13;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_11

// @f4 0x1426773e0
namespace ns_bnet_impl_detail_FixedString_data_7 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_data_7(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_7

// @f4 0x1426773f0
namespace ns_bnet_impl_detail_FixedString_format_7 {
void bnet_impl_detail_FixedString_vFormat_7(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_7(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_7(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_7

// @f4 0x142677420
namespace ns_bnet_impl_detail_FixedString_reserve_5 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x14.
void bnet_impl_detail_FixedString_reserve_5(Bytes* bytes, size_t count)
{
    if (count > 0x14) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_5

// @f4 0x1426774b0
namespace ns_bnet_impl_detail_FixedString_vFormat_7 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x14];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x13);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_5(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_5(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_7

// @f4 0x14267dbb0
namespace ns_bnet_impl_detail_FixedString_ctor_46 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_59(void* self, const wchar_t* str, size_t len);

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

struct FixedStringW2000 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[2000];

    FixedStringW2000(FixedStringW2000&& other);
};

FixedStringW2000::FixedStringW2000(FixedStringW2000&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_59(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_46

// @f4 0x14267dc40
namespace ns_bnet_impl_detail_FixedString_ctor_47 {

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct GrowingBuffer
{
    GrowingBuffer() : first(0), last(0), end(0) {}
    ~GrowingBuffer();

    void* first;
    void* last;
    void* end;
};

struct Buf;
void bnet_impl_detail_FixedString_Append_58(Buf* state, void* arg);

struct Buf
{
    __forceinline Buf(void* arg) : unk18(0), unk20(0)
    {
        buffer.last = buffer.first;
        bnet_impl_detail_FixedString_Append_58(this, arg);
    }

    GrowingBuffer buffer;
    void* unk18;
    unsigned short unk20;
};

Buf* bnet_impl_detail_FixedString_ctor_20(Buf* state, void* arg)
{
    state->Buf::Buf(arg);
    return state;
}

}   // namespace ns_bnet_impl_detail_FixedString_ctor_47

// @f4 0x14267e470
namespace ns_bnet_impl_detail_FixedString_operator_assign_38 {
void bnet_impl_detail_FixedString_Append_24(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* bnet_impl_detail_FixedString_operator_assign_29(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    bnet_impl_detail_FixedString_Append_24(self);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_38

// @f4 0x14267e6d0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_9 {
namespace bnet {
namespace _impl {
namespace _detail {

// Callee bnet_impl_detail_FixedString_Append_59 logs "Appending FixedString with nullptr" with inline capacity 2000 wchar_t elements.
struct FixedStringW2000 {
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    void bnet_impl_detail_FixedString_Append_59(const wchar_t* data, size_t count);

    size_t Capacity() const {
        return end - begin;
    }

    size_t Length() const {
        return len;
    }

    const wchar_t* Data() const {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& operator+=(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::operator+=(const FixedStringW2000& other) {
    bnet_impl_detail_FixedString_Append_59(other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_9

// @f4 0x14267eea0
namespace ns_bnet_impl_detail_FixedString_Append_58 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_59(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_58(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_59(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_58

// @f4 0x14267ef10
namespace ns_bnet_impl_detail_FixedString_Append_59 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t string_2710;
extern const char string_2732[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 2000 characters in place; longer contents move to a heap block.
struct FixedString2000
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x7d0];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x7d0 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString2000* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_59(FixedString2000* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, string_2732);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_59

// @f4 0x142681880
namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor {
void bnet_impl_detail_FixedString_Append_60(void*, void*, void*);

void* bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_60(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426818b0
namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64 {
struct bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64;
void bnet_impl_detail_FixedString_Append_60(bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64();
};

bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64::bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_60(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_char_u_int64

// @f4 0x1426818f0
namespace ns_bnet_impl_detail_FixedString_ctor_48 {
// src: PC_PDB_2019 0x1426818f0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_48

// @f4 0x142681930
namespace ns_bnet_impl_detail_FixedString_ctor_49 {
// src: PC_PDB_2019 0x142681930
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_BSModsManager_10(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_BSModsManager_10(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_49

// @f4 0x142681de0
namespace ns_bnet_impl_detail_FixedString_dtor_35 {
typedef void (*FreeFunction)(void* memory);

extern FreeFunction bnet_impl_detail_ToValue_ctor_helper_address;  // installed memory release hook

// Vector-like buffer: begin, end and capacity end.
struct Buffer
{
    void* first;
    void* last;    // 0x08
    void* end;     // 0x10

    void bnet_impl_detail_FixedString_dtor_35();
};

// Releases the storage through the installed hook and empties the buffer.
void Buffer::bnet_impl_detail_FixedString_dtor_35()
{
    if (first)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_35

// @f4 0x142681ff0
namespace ns_bnet_impl_detail_FixedString_operator_assign_39 {
extern "C" void bnet_impl_detail_FixedString_Append_60(void* dst, const char* src, void* ptr);

struct _Base_142681ff0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_142681ff0 : _Base_142681ff0 {
    char buf[8];

    _MoveObj_142681ff0* MoveConstruct(_MoveObj_142681ff0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_60, and clearing source.
// src: reasoned name
_MoveObj_142681ff0* _MoveObj_142681ff0::MoveConstruct(_MoveObj_142681ff0* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_60(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_39

// @f4 0x142682040
namespace ns_bnet_impl_detail_FixedString_operator_assign_40 {
struct bnet_impl_detail_FixedString_operator_assign_30;
void bnet_impl_detail_FixedString_Append_19(bnet_impl_detail_FixedString_operator_assign_30* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_30
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_30();
};

bnet_impl_detail_FixedString_operator_assign_30::bnet_impl_detail_FixedString_operator_assign_30() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_19(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_40

// @f4 0x142682310
namespace ns_bnet_impl_detail_FixedString_Append_60 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct FixedString_142682310 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x4];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_142682310::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x3)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x3) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_60

// @f4 0x142682e70
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_17 {
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_17()
{
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_17

// @f4 0x142683c60
namespace ns_bnet_impl_detail_FixedString_reserve_6 {
// Global state consulted before the notice is emitted.  src: executable data symbols
extern void*  bnet_Logger_s_logFct;
extern int    bnet_Logger_s_minSeverity;
extern int    bnet_Logger_s_maxDetail;
extern char   string_2710;
extern char   string_2732;
extern char   string_2957;

// Stand-in for the owning object; this arrives in rcx.  src: calling convention
struct LogTarget {
    void bnet_impl_detail_FixedString_reserve_6(uint64_t count);
};

// Emits the notice.  src: callee named in the pack
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* fmt, const void* arg);

void LogTarget::bnet_impl_detail_FixedString_reserve_6(uint64_t count)
{
    if (count <= 4)
        return;
    int level = bnet_Logger_s_minSeverity;
    if (bnet_Logger_s_logFct == 0)
        return;
    if (level <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, &string_2732);
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, &string_2957);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_6

// @f4 0x142683cf0
namespace ns_bnet_impl_detail_FixedString_reserve_7 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x40.
void bnet_impl_detail_FixedString_reserve_7(Bytes* bytes, size_t count)
{
    if (count > 0x40) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_7

// @f4 0x142684060
namespace ns_bnet_impl_detail_FixedString_ctor_50 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& right);
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString
{
    void Append(const char* text, size_t length);

    DynFixedString() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString(DynFixedString&& other);

    void Clear() throw()
    {
        count = 0;
        buf[0] = 0;
        buffer.last = buffer.first;
    }

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142684060 (stand-in name)
DynFixedString::DynFixedString(DynFixedString&& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    if (other.buffer.end - other.buffer.first != 0)
    {
        buffer = (std::vector<char, bnet::_impl::StdAllocator<char> >&&)other.buffer;
        count = other.count;
    }
    else
    {
        Append(other.buf, other.count);
    }
    other.Clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_50

// @f4 0x1426840f0
namespace ns_bnet_impl_detail_FixedString_ctor_51 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class DynFixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[4000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue4000 : public DynFixedString {
public:
    InlineStringValue4000(const InlineStringValue4000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue4000::InlineStringValue4000(const InlineStringValue4000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_51

// @f4 0x142684150
namespace ns_bnet_impl_detail_FixedString_ctor_52 {
// src: PC_PDB_2019 0x142684150
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_61(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_61(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_52

// @f4 0x142684440
namespace ns_bnet_impl_detail_FixedString_operator_assign_41 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_62(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_31(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_62(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_41

// @f4 0x1426844b0
namespace ns_bnet_impl_detail_FixedString_operator_assign_42 {
// A text buffer with 4000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[4000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_62(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_32(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_32(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_62(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_42

// @f4 0x142684600
namespace ns_bnet_impl_detail_FixedString_Append_61 {
struct FixedString;
struct Logger;
extern Logger* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t severity, const char* channel, const char* message, ...);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_62(FixedString* destination, const char* text, size_t length);

void bnet_impl_detail_FixedString_Append_61(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        {
            return bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
    else
    {
        bnet_impl_detail_FixedString_Append_62(destination, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_61

// @f4 0x142684670
namespace ns_bnet_impl_detail_FixedString_Append_62 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xfa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf9f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_62

// @f4 0x1426849b0
namespace ns_bnet_impl_detail_FixedString_append_63 {
void bnet_impl_detail_FixedString_Append_61(void* apThis);

void* bnet_impl_detail_FixedString_append_63(void* apThis)
{
	bnet_impl_detail_FixedString_Append_61(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_63

// @f4 0x1426849d0
namespace ns_bnet_impl_detail_FixedString_append_64 {
void bnet_impl_detail_FixedString_Append_62(void* apThis);

void* bnet_impl_detail_FixedString_append_64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_62(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_64

// @f4 0x142686120
namespace ns_bnet_impl_detail_FixedString_dtor_36 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_36(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_36

// @f4 0x1426867f0
namespace ns_bnet_impl_detail_FixedString_Reset_7 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_7(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_7

// @f4 0x1426885f0
namespace ns_bnet_impl_detail_FixedString_ctor_53 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

class FixedStringMove;
extern void bnet_impl_detail_FixedString_Append_66(FixedStringMove* self, const char* s, size_t n);

class FixedStringMove {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove(FixedStringMove&& other);
    FixedStringMove() : heap(), len(0) {}
};

// bnet_impl_detail_FixedString_ctor_22 is the move constructor of the 32-character fixed string.
FixedStringMove::FixedStringMove(FixedStringMove&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_66(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_53

// @f4 0x142688680
namespace ns_bnet_impl_detail_FixedString_ctor_54 {
// src: PC_PDB_2019 0x142688680
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_65(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_65(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_54

// @f4 0x142688c40
namespace ns_bnet_impl_detail_FixedString_dtor_37 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_37(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_37

// @f4 0x142688fb0
namespace ns_bnet_impl_detail_FixedString_operator_assign_43 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_66(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_33(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_66(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_43

// @f4 0x1426891b0
namespace ns_bnet_impl_detail_FixedString_Append_65 {
struct LogChannel;
struct Logger;
struct StringBuilder;

extern Logger* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern LogChannel string_2710;

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, LogChannel* channel, const char* message);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_66(StringBuilder* builder, const char* text, size_t length);

// Appends a C string; a null string is reported as a warning instead.
void bnet_impl_detail_FixedString_Append_65(StringBuilder* builder, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, &string_2710, "Appending FixedString with nullptr");
        return;
    }
    bnet_impl_detail_FixedString_Append_66(builder, text, bnet_impl_StringUtil_CodePointLength_char(text));
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_65

// @f4 0x142689220
namespace ns_bnet_impl_detail_FixedString_Append_66 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x20];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_66

// @f4 0x14268cb40
namespace ns_bnet_impl_detail_FixedString_Reset_8 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_8(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_8

// @f4 0x14268e750
namespace ns_bnet_impl_detail_FixedString_ctor_55 {
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector();

    void Clear() {
        pLast = pFirst;
    }

    size_t Capacity() const {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

struct FixedString {
    CharVector kHeap;
    size_t uiLength;
    char cInlineBuf[16];

    const char* CStr() const {
        if (kHeap.Capacity() != 0) {
            return kHeap.pFirst;
        }
        return cInlineBuf;
    }

    void bnet_impl_detail_FixedString_Append_67(const char* apStr, size_t auiLen);
    FixedString(const FixedString& arOther);
};

// src: reasoned name (bnet FixedString copy constructor)
FixedString::FixedString(const FixedString& arOther) : kHeap(), uiLength(0) {
    cInlineBuf[0] = 0;
    kHeap.Clear();
    size_t uiLen = arOther.uiLength;
    bnet_impl_detail_FixedString_Append_67(arOther.CStr(), uiLen);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_55

// @f4 0x14268e7b0
namespace ns_bnet_impl_detail_FixedString_ctor_56 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class DynFixedString_142691140 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[1000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue1000 : public DynFixedString_142691140 {
public:
    InlineStringValue1000(const InlineStringValue1000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1000::InlineStringValue1000(const InlineStringValue1000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_56

// @f4 0x14268fa80
namespace ns_bnet_impl_detail_FixedString_operator_assign_44 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_28(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_28(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_44

// @f4 0x14268fad0
namespace ns_bnet_impl_detail_FixedString_operator_assign_45 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_67(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_67(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_45

// @f4 0x14268fb20
namespace ns_bnet_impl_detail_FixedString_operator_assign_46 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_68(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_68(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_46

// @f4 0x142690f50
namespace ns_bnet_impl_detail_FixedString_Append_67 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 299;
    }

    void bnet_impl_detail_FixedString_Append_67(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[300];
};

void FixedString::bnet_impl_detail_FixedString_Append_67(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_67

// @f4 0x142691140
namespace ns_bnet_impl_detail_FixedString_Append_68 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x3e8];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3e7);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_68

// @f4 0x1426917a0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_18 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_18() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_18() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_18

// @f4 0x1426917b0
namespace ns_bnet_impl_detail_FixedString_Reset_9 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_9(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_9

// @f4 0x142694bc0
namespace ns_bnet_impl_detail_FixedString_format_8 {
void bnet_impl_detail_FixedString_vFormat_8(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_8(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_8(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_8

// @f4 0x142694f10
namespace ns_bnet_impl_detail_FixedString_vFormat_8 {
int bnet_impl_StringUtil_vsnprintf(char* buffer, uint64_t size, const char* format, void* args);

class FormatBuffer
{
public:
    int bnet_impl_detail_FixedString_vFormat_8(const char* format, void* args);

    uint64_t unknown00;     // 0x00
    uint64_t length;        // 0x08
    char text[0x200];       // 0x10
};

int FormatBuffer::bnet_impl_detail_FixedString_vFormat_8(const char* format, void* args)
{
    int count = bnet_impl_StringUtil_vsnprintf(0, 0, format, args);
    if (count < 0)
        return count;
    count = bnet_impl_StringUtil_vsnprintf(text, sizeof(text), format, args);
    if (count >= 0)
    {
        uint64_t written = count;
        if (written <= 0x1ff)
        {
            length = written;
            return count;
        }
    }
    length = 0x1ff;
    return -1;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_8

// @f4 0x142695920
namespace ns_bnet_impl_detail_FixedString_dtor_38 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_38(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_38

// @f4 0x1426965e0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_19 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_19() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_19() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_19

// @f4 0x1426965f0
namespace ns_bnet_impl_detail_FixedString_Reset_10 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_10(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_10

// @f4 0x142696bb0
namespace ns_bnet_impl_detail_FixedString_append_69 {
void bnet_impl_detail_FixedString_Append_BSModsManager_8(void* apThis);

void* bnet_impl_detail_FixedString_append_69(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_8(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_69

// @f4 0x142696df0
namespace ns_bnet_impl_detail_FixedString_format_9 {
void bnet_impl_detail_FixedString_vFormat_9(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_9(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_9(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_9

// @f4 0x142697000
namespace ns_bnet_impl_detail_FixedString_reserve_8 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x10.
void bnet_impl_detail_FixedString_reserve_8(Bytes* bytes, size_t count)
{
    if (count > 0x10) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_8

// @f4 0x1426971c0
namespace ns_bnet_impl_detail_FixedString_vFormat_9 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x10];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_8(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_8(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_9

// @f4 0x142698970
namespace ns_bnet_impl_detail_FixedString_format_10 {
void bnet_impl_detail_FixedString_vFormat_10(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_10(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_10(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_10

// @f4 0x1426989a0
namespace ns_bnet_impl_detail_FixedString_reserve_9 {
uint64_t std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(uint64_t, uint64_t);
uint64_t bnet_Logger_Log_bnet_BdkMemoryLogT(uint32_t, uint64_t, uint64_t);

extern uint64_t bnet_Logger_s_logFct;
extern unsigned char string_117[];
extern uint32_t bnet_Logger_s_minSeverity;
extern uint32_t bnet_Logger_s_maxDetail;
extern unsigned char string_2732[];
extern unsigned char string_2710[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint64_t field10;
};

void bnet_impl_detail_FixedString_reserve_9(const ObservedLayout1* typed1, uint64_t arg2)
{
    if (!(arg2 <= 0xfd0)) {
        const uint64_t value231 = bnet_Logger_s_logFct;
        if (!(value231 == 0)) {
            const uint32_t value391 = bnet_Logger_s_minSeverity;
            if (!(static_cast<int32_t>(value391) > static_cast<int32_t>(4))) {
                const uint32_t value481 = bnet_Logger_s_maxDetail;
                if (!(static_cast<int32_t>(value481) < static_cast<int32_t>(0))) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, reinterpret_cast<uintptr_t>(string_2710), reinterpret_cast<uintptr_t>(string_2732));
                }
            }
        }
        const uint64_t value811 = typed1->field10;
        const uint64_t value851 = typed1->field0;
        if (!(static_cast<uint64_t>((static_cast<int64_t>((value811 - value851)) >> 1)) >= arg2)) {
            if (!(arg2 <= 0x7fffffffffffffffULL)) {
                std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(string_117)));
            } else {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(reinterpret_cast<uintptr_t>(typed1), arg2);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_9

// @f4 0x142698a80
namespace ns_bnet_impl_detail_FixedString_vFormat_10 {
// Formats into a caller buffer of count characters (count 0 only measures).
int bnet_impl_StringUtil_vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list args);

struct WideFixedString
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
    size_t length;
    wchar_t local[0xfd0];

    size_t Capacity() const { return end - first; }
    size_t MaxLength() const { return Capacity() != 0 ? Capacity() - 1 : 0xfcf; }
    wchar_t* Data() { return Capacity() != 0 ? first : local; }

    void bnet_impl_detail_FixedString_reserve_9(size_t count);
    int bnet_impl_detail_FixedString_vFormat_10(const wchar_t* format, va_list args);
};

int WideFixedString::bnet_impl_detail_FixedString_vFormat_10(const wchar_t* format, va_list args)
{
    int result = bnet_impl_StringUtil_vsnwprintf(0, 0, format, args);
    if (result >= 0)
    {
        size_t required = result;
        if (required > MaxLength())
        {
            bnet_impl_detail_FixedString_reserve_9(required + 1);
        }
        result = bnet_impl_StringUtil_vsnwprintf(Data(), MaxLength() + 1, format, args);
        if (result >= 0 && static_cast<size_t>(result) <= MaxLength())
        {
            length = result;
        }
        else
        {
            length = MaxLength();
            result = -1;
        }
    }
    return result;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_10

// @f4 0x14269a390
namespace ns_bnet_impl_detail_FixedString_ctor_57 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_57

// @f4 0x14269a420
namespace ns_bnet_impl_detail_FixedString_ctor_58 {
// src: PC_PDB_2019 0x14269a420
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_BSModsManager_3(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_BSModsManager_3(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_58

// @f4 0x14269ada0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_10 {
namespace bnet
{
namespace _impl
{
namespace _detail
{

// Callee bnet_impl_detail_FixedString_Append_25 logs "Appending FixedString with nullptr"
// and appends count wchar_t elements from data to this string.
extern "C" void bnet_impl_detail_FixedString_Append_25(struct FixedStringW2000* apString, const wchar_t* apData, size_t uiCount);

struct FixedStringW2000
{
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    size_t Capacity() const
    {
        return end - begin;
    }

    size_t Length() const
    {
        return len;
    }

    const wchar_t* Data() const
    {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& bnet_impl_detail_FixedString_operator_add_assign_7(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::bnet_impl_detail_FixedString_operator_add_assign_7(const FixedStringW2000& other)
{
    bnet_impl_detail_FixedString_Append_25(this, other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_10

// @f4 0x14269c1f0
namespace ns_bnet_impl_detail_FixedString_append_70 {
void bnet_impl_detail_FixedString_Append_BSModsManager_3(void* apThis);

void* bnet_impl_detail_FixedString_append_70(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_3(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_70

// @f4 0x14269c210
namespace ns_bnet_impl_detail_FixedString_append_71 {
void bnet_impl_detail_FixedString_Append_BSModsManager_4(void* apThis);

void* bnet_impl_detail_FixedString_append_71(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_4(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_71

// @f4 0x14269c230
namespace ns_bnet_impl_detail_FixedString_append_72 {
void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(void* apThis);

void* bnet_impl_detail_FixedString_append_72(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_72

// @f4 0x14269e2e0
namespace ns_bnet_impl_detail_FixedString_ctor_59 {
// src: PC_PDB_2019 0x14269e2e0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_BSModsManager_4(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_BSModsManager_4(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_59

// @f4 0x14269e9f0
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_6 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_6()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_6

// @f4 0x14269eca0
namespace ns_bnet_impl_detail_FixedString_resize_10 {
// A wide string kept in a fixed inline buffer until it outgrows it, then in a heap vector.  src: reasoned name
class DynFixedWString {
public:
    enum { kInlineCapacity = 256 };

    void Resize(size_t length);

    std::vector<wchar_t> heap;
    size_t currentLength;
    wchar_t inlineBuffer[kInlineCapacity];
};

// Resizes the heap buffer (std::vector<wchar_t>::resize).
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(std::vector<wchar_t>* buffer, size_t count);

// Sets the length, moving the text to the heap once it no longer fits inline.  src: reasoned name
void DynFixedWString::Resize(size_t length)
{
    if (heap.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(&heap, length + 1);
    } else if (length > kInlineCapacity - 1) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(&heap, length + 1);
        memcpy(&heap[0], inlineBuffer, currentLength + 1);
    } else if (length > currentLength) {
        memset(&inlineBuffer[currentLength], 0, length - currentLength + 1);
    } else {
        inlineBuffer[length] = 0;
    }
    currentLength = length;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_10

// @f4 0x14269f300
namespace ns_bnet_impl_detail_FixedString_Append_73 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 999;
    }

    void bnet_impl_detail_FixedString_Append_73(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1000];
};

void FixedString::bnet_impl_detail_FixedString_Append_73(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_73

// @f4 0x1426a06b0
namespace ns_bnet_impl_detail_FixedString_append_74 {
void bnet_impl_detail_FixedString_Append_73(void* apThis);

void* bnet_impl_detail_FixedString_append_74(void* apThis)
{
	bnet_impl_detail_FixedString_Append_73(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_74

// @f4 0x1426a8dc0
namespace ns_bnet_impl_detail_FixedString_ctor_60 {
// src: PC_PDB_2019 0x1426a8dc0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_75(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_75(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_60

// @f4 0x1426a8e00
namespace ns_bnet_impl_detail_FixedString_ctor_61 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_67(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_67(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_61

// @f4 0x1426a8e90
namespace ns_bnet_impl_detail_FixedString_ctor_62 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<20,...>, named in the RTTI of its siblings):
// move constructor. A string longer than the 19-character inline buffer lives in the vector and is moved over;
// a short one is copied out of the inline buffer. The source is left empty.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > FixedString20;

// Assigns count characters to the string (unbound member of the template).
void bnet_impl_detail_FixedString_Append_76(FixedString20* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(FixedString&& other);

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<20, true, true, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        if (other.m_heap.capacity() != 0)
        {
            m_heap = std::move(other.m_heap);
            m_length = other.m_length;
        }
        else
        {
            bnet_impl_detail_FixedString_Append_76(this, other.m_local, other.m_length);
        }
        other.m_length = 0;
        other.m_local[0] = 0;
        other.m_heap.clear();
    }
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_62

// @f4 0x1426a8f20
namespace ns_bnet_impl_detail_FixedString_ctor_63 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

struct DynFixedString { void Append(const char* s, size_t n); };

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        reinterpret_cast<DynFixedString*>(this)->Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_63

// @f4 0x1426a8fb0
namespace ns_bnet_impl_detail_FixedString_ctor_64 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString
{
public:
    DynFixedString(const DynFixedString& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString::DynFixedString(const DynFixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_64

// @f4 0x1426a9010
namespace ns_bnet_impl_detail_FixedString_ctor_65 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_39(void* self, const char* s, size_t n);

struct FixedString_1426a9010 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a9010(FixedString_1426a9010&& other);
};

FixedString_1426a9010::FixedString_1426a9010(FixedString_1426a9010&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_39(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_65

// @f4 0x1426a90a0
namespace ns_bnet_impl_detail_FixedString_ctor_66 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_3(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_3(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_66

// @f4 0x1426a9130
namespace ns_bnet_impl_detail_FixedString_ctor_67 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_77(void* self, const char* s, size_t n);

struct FixedString_1426a9130 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a9130(FixedString_1426a9130&& other);
};

FixedString_1426a9130::FixedString_1426a9130(FixedString_1426a9130&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_77(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_67

// @f4 0x1426a91c0
namespace ns_bnet_impl_detail_FixedString_ctor_68 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_78(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_78(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_68

// @f4 0x1426aa750
namespace ns_bnet_impl_detail_FixedString_operator_assign_47 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_67(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_34(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_67(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_47

// @f4 0x1426aa7c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_48 {
// Heap storage: a vector of characters (first, last, end of allocation).
struct CharVector {
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    CharVector* std_vector_char_bnet_impl_StdAllocator_char_operator_assign(CharVector* other);
};

// Text buffer that keeps short contents inline and moves to the heap vector when they grow.
struct InlineTextBuffer {
    CharVector heap;
    size_t length;
    char local[0x48];

    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void bnet_impl_detail_FixedString_Append_77(const char* text, size_t count);
    InlineTextBuffer* bnet_impl_detail_FixedString_operator_assign_35(InlineTextBuffer* other);
};

InlineTextBuffer* InlineTextBuffer::bnet_impl_detail_FixedString_operator_assign_35(InlineTextBuffer* other) {
    Clear();
    if (other->heap.Capacity() != 0) {
        heap.std_vector_char_bnet_impl_StdAllocator_char_operator_assign(&other->heap);
        length = other->length;
    } else {
        bnet_impl_detail_FixedString_Append_77(other->local, other->length);
    }
    other->Clear();
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_48

// @f4 0x1426ac650
namespace ns_bnet_impl_detail_FixedString_Append_75 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 15;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_75

// @f4 0x1426ac840
namespace ns_bnet_impl_detail_FixedString_Append_76 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 19;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[20];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_76

// @f4 0x1426aca30
namespace ns_bnet_impl_detail_FixedString_Append_77 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 69;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[70];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_77

// @f4 0x1426acc20
namespace ns_bnet_impl_detail_FixedString_Append_78 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 13;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[14];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_78

// @f4 0x1426b0ab0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_20 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_20() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_20() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_20

// @f4 0x1426b0bb0
namespace ns_bnet_impl_detail_FixedString_Reset_11 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_11(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_11

// @f4 0x1426b0bd0
namespace ns_bnet_impl_detail_FixedString_Reset_12 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_12(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_12

// @f4 0x1426b2380
namespace ns_bnet_impl_detail_FixedString_append_79 {
void bnet_impl_detail_FixedString_Append_76(void* apThis);

void* bnet_impl_detail_FixedString_append_79(void* apThis)
{
	bnet_impl_detail_FixedString_Append_76(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_79

// @f4 0x1426b23a0
namespace ns_bnet_impl_detail_FixedString_append_80 {
void bnet_impl_detail_FixedString_Append_BSModsManager_6(void* apThis);

void* bnet_impl_detail_FixedString_append_80(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSModsManager_6(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_80

// @f4 0x1426b23c0
namespace ns_bnet_impl_detail_FixedString_append_81 {
void bnet_impl_detail_FixedString_Append_39(void* apThis);

void* bnet_impl_detail_FixedString_append_81(void* apThis)
{
	bnet_impl_detail_FixedString_Append_39(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_81

// @f4 0x1426b23e0
namespace ns_bnet_impl_detail_FixedString_append_82 {
void bnet_impl_detail_FixedString_Append_13(void* apThis);

void* bnet_impl_detail_FixedString_append_82(void* apThis)
{
	bnet_impl_detail_FixedString_Append_13(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_82

// @f4 0x1426b2400
namespace ns_bnet_impl_detail_FixedString_append_83 {
void bnet_impl_detail_FixedString_Append_78(void* apThis);

void* bnet_impl_detail_FixedString_append_83(void* apThis)
{
	bnet_impl_detail_FixedString_Append_78(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_83

// @f4 0x1426b2660
namespace ns_bnet_impl_detail_FixedString_c_str_10 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_10(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_10

// @f4 0x1426b2670
namespace ns_bnet_impl_detail_FixedString_capacity_12 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr45(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x45;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_12

// @f4 0x1426b2690
namespace ns_bnet_impl_detail_FixedString_capacity_13 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrD(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xd;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_13

// @f4 0x1426b33f0
namespace ns_bnet_impl_detail_FixedString_format_11 {
void bnet_impl_detail_FixedString_vFormat_11(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_11(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_11(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_11

// @f4 0x1426b42d0
namespace ns_bnet_impl_detail_FixedString_reserve_10 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0xa.
void bnet_impl_detail_FixedString_reserve_10(Bytes* bytes, size_t count)
{
    if (count > 0xa) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_10

// @f4 0x1426b4b90
namespace ns_bnet_impl_detail_FixedString_vFormat_11 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_10(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_10(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_11

// @f4 0x1426b5790
namespace ns_bnet_impl_detail_FixedString_append_84 {
void bnet_impl_detail_FixedString_Append_38(void* apThis);

void* bnet_impl_detail_FixedString_append_84(void* apThis)
{
	bnet_impl_detail_FixedString_Append_38(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_84

// @f4 0x1426b6800
namespace ns_bnet_impl_detail_FixedString_ctor_69 {
void bnet_impl_detail_FixedString_Append_42(void* self);

struct Buffer
{
    void* first;
    void* last;
    void* end;
    Buffer() : first(0), last(0), end(0) {}
    ~Buffer();
};

struct Obj
{
    Buffer buffer;
    void* extra;
    short flags;
    Obj();
};

Obj::Obj() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    bnet_impl_detail_FixedString_Append_42(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_69

// @f4 0x1426b6b10
namespace ns_bnet_impl_detail_FixedString_dtor_39 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_39(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_39

// @f4 0x1426b8ea0
namespace ns_bnet_impl_detail_FixedString_append_wchar_t {
void bnet_impl_detail_FixedString_Append_58(void* apThis);

void* bnet_impl_detail_FixedString_append_wchar_t(void* apThis)
{
	bnet_impl_detail_FixedString_Append_58(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_wchar_t

// @f4 0x1426b8ec0
namespace ns_bnet_impl_detail_FixedString_append_wchar_t_u_int64 {
void bnet_impl_detail_FixedString_Append_59(void* apThis);

void* bnet_impl_detail_FixedString_append_wchar_t_u_int64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_59(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_wchar_t_u_int64

// @f4 0x1426b9090
namespace ns_bnet_impl_detail_FixedString_format_12 {
void bnet_impl_detail_FixedString_vFormat_12(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_12(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_12(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_12

// @f4 0x1426b92c0
namespace ns_bnet_impl_detail_FixedString_reserve_11 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, const char* tag);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(void* buf, uint64_t cap);
}

struct _1426b92c0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 160 bytes.
// src: reasoned name
void ReserveWithLog_1426b92c0(_1426b92c0_Buf* s, uint64_t count) {
    if (count <= 0xa0) return;
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(s, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_11

// @f4 0x1426b9350
namespace ns_bnet_impl_detail_FixedString_resize_11 {
// String with a 128-byte inline buffer; switches to the heap when it outgrows it.
class SmallString_1426b9350
{
public:
    void std_vector_char_bnet_impl_StdAllocator_char_resize(size_t capacity);    // makes room on the heap for capacity bytes
    void bnet_impl_detail_FixedString_resize_11(size_t length);

    char* data;             // 0x00
    void* pad08;
    char* localData;        // 0x10: points at buffer
    size_t length;          // 0x18
    char buffer[0x80];      // 0x20
};

// Resizes the string to length, zero-filling any growth inside the inline buffer.
void SmallString_1426b9350::bnet_impl_detail_FixedString_resize_11(size_t newLength)
{
    if (localData - data != 0)    // data has moved off the inline buffer
    {
        std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
    }
    else if (newLength > 0x7F)
    {
        std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
        memcpy(data, buffer, length + 1);
    }
    else if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
    }
    else
    {
        buffer[newLength] = 0;
    }
    length = newLength;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_11

// @f4 0x1426b9600
namespace ns_bnet_impl_detail_FixedString_vFormat_12 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9600 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_11(DynFixedString_1426b9600* self, size_t needed);

int DynFixedString_1426b9600::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_11(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_12

// @f4 0x1426b9880
namespace ns_bnet_impl_detail_FixedString_format_13 {
void bnet_impl_detail_FixedString_vFormat_13(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_13(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_13(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_13

// @f4 0x1426b98b0
namespace ns_bnet_impl_detail_FixedString_reserve_12 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, const char* tag);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(void* buf, uint64_t cap);
}

struct _1426b98b0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 40 bytes.
// src: reasoned name
void ReserveWithLog_1426b98b0(_1426b98b0_Buf* s, uint64_t count) {
    if (count <= 0x28) return;
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(s, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_12

// @f4 0x1426b9940
namespace ns_bnet_impl_detail_FixedString_vFormat_13 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9940 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x28];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x27);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_12(DynFixedString_1426b9940* self, size_t needed);

int DynFixedString_1426b9940::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_12(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_13

// @f4 0x1426bdd50
namespace ns_bnet_impl_detail_FixedString_assign {
struct BnetStringView { const char* data; size_t size; };
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_3(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer& Assign(const BnetStringView& v); };
BnetBuffer& BnetBuffer::Assign(const BnetStringView& v) { Clear(); bnet_impl_detail_FixedString_Append_3(this, v.data, v.size); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_assign

// @f4 0x1426bdd90
namespace ns_bnet_impl_detail_FixedString_assign_2 {
struct BnetStringView { const char* data; size_t size; };
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_BSModsManager_10(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer& Assign(const BnetStringView& v); };
BnetBuffer& BnetBuffer::Assign(const BnetStringView& v) { Clear(); bnet_impl_detail_FixedString_Append_BSModsManager_10(this, v.data, v.size); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_assign_2

// @f4 0x1426be830
namespace ns_bnet_impl_detail_FixedString_ctor_70 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineStringValue1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_85(const char*, size_t);
    InlineStringValue1800(const InlineStringValue1800& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1800::InlineStringValue1800(const InlineStringValue1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_85(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_70

// @f4 0x1426bf150
namespace ns_bnet_impl_detail_FixedString_operator_assign_49 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_46(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_36(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_46(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_49

// @f4 0x1426bf1c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_50 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_85(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_37(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_85(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_50

// @f4 0x1426bf740
namespace ns_bnet_impl_detail_FixedString_Append_85 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1799;
    }

    void bnet_impl_detail_FixedString_Append_85(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1800];
};

void FixedString::bnet_impl_detail_FixedString_Append_85(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_85

// @f4 0x1426c5b90
namespace ns_bnet_impl_detail_FixedString_format_14 {
void bnet_impl_detail_FixedString_vFormat_14(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_14(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_14(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_14

// @f4 0x1426c5bc0
namespace ns_bnet_impl_detail_FixedString_vFormat_14 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_7(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_7(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_14

// @f4 0x1426cc280
namespace ns_bnet_impl_detail_FixedString_append_86 {
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(void* apThis);

void* bnet_impl_detail_FixedString_append_86(void* apThis)
{
	bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_2(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_86

// @f4 0x1426cc2a0
namespace ns_bnet_impl_detail_FixedString_append_87 {
struct bnet_impl_detail_FixedString_append_87_Object;

void bnet_impl_detail_FixedString_Append_53(bnet_impl_detail_FixedString_append_87_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
bnet_impl_detail_FixedString_append_87_Object* bnet_impl_detail_FixedString_append_87(bnet_impl_detail_FixedString_append_87_Object* object)
{
    bnet_impl_detail_FixedString_Append_53(object);
    return object;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_87

// @f4 0x1426cc2c0
namespace ns_bnet_impl_detail_FixedString_append_88 {
void bnet_impl_detail_FixedString_Append_29(void* apThis);

void* bnet_impl_detail_FixedString_append_88(void* apThis)
{
	bnet_impl_detail_FixedString_Append_29(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_88

// @f4 0x1426cc2e0
namespace ns_bnet_impl_detail_FixedString_append_89 {
void bnet_impl_detail_FixedString_Append_52(void* apThis);

void* bnet_impl_detail_FixedString_append_89(void* apThis)
{
	bnet_impl_detail_FixedString_Append_52(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_89

// @f4 0x1426cd9b0
namespace ns_bnet_impl_detail_FixedString_ctor_71 {
// src: PC_PDB_2019 0x1426cd9b0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_90(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_90(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_71

// @f4 0x1426cdaa0
namespace ns_bnet_impl_detail_FixedString_Append_90 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x1770];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x176f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_90

// @f4 0x1426ceb50
namespace ns_bnet_impl_detail_FixedString_ctor_72 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_53) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426ceb50
{
public:
    FixedString_1426ceb50(const FixedString_1426ceb50& that);

private:
    void bnet_impl_detail_FixedString_Append_53(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426ceb50::FixedString_1426ceb50(const FixedString_1426ceb50& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_53(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_72

// @f4 0x1426cf640
namespace ns_bnet_impl_detail_FixedString_Append_91 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 36;
    }

    void bnet_impl_detail_FixedString_Append_91(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[37];
};

void FixedString::bnet_impl_detail_FixedString_Append_91(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_91

// @f4 0x1426cffd0
namespace ns_bnet_impl_detail_FixedString_append_92 {
void bnet_impl_detail_FixedString_Append_91(void* apThis);

void* bnet_impl_detail_FixedString_append_92(void* apThis)
{
	bnet_impl_detail_FixedString_Append_91(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_92

// @f4 0x1426d0030
namespace ns_bnet_impl_detail_FixedString_capacity_14 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr24(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x24;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_14

// @f4 0x1426d1a30
namespace ns_bnet_impl_detail_FixedString_ctor_73 {
// src: PC_PDB_2019 0x1426d1a30
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_3(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_3(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_73

// @f4 0x1426d2c00
namespace ns_bnet_impl_detail_FixedString_append_93 {
void bnet_impl_detail_FixedString_Append_67(void* apThis);

void* bnet_impl_detail_FixedString_append_93(void* apThis)
{
	bnet_impl_detail_FixedString_Append_67(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_93

// @f4 0x1426d7260
namespace ns_bnet_impl_detail_FixedString_append_94 {
void bnet_impl_detail_FixedString_Append_77(void* apThis);

void* bnet_impl_detail_FixedString_append_94(void* apThis)
{
	bnet_impl_detail_FixedString_Append_77(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_94

// @f4 0x1426d8830
namespace ns_bnet_impl_detail_FixedString_append_95 {
void bnet_impl_detail_FixedString_Append_28(void* apThis);

void* bnet_impl_detail_FixedString_append_95(void* apThis)
{
	bnet_impl_detail_FixedString_Append_28(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_95

// @f4 0x1426d8850
namespace ns_bnet_impl_detail_FixedString_append_96 {
void bnet_impl_detail_FixedString_Append_68(void* apThis);

void* bnet_impl_detail_FixedString_append_96(void* apThis)
{
	bnet_impl_detail_FixedString_Append_68(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_96

// @f4 0x1426d8880
namespace ns_bnet_impl_detail_FixedString_append_97 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_98(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Append(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Append(const BnetBuffer& o) { size_t n = o.size; bnet_impl_detail_FixedString_Append_98(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_append_97

// @f4 0x1426d88b0
namespace ns_bnet_impl_detail_FixedString_append_98 {
struct Source {
    char pad00[8];
    void* value;      // 08
    char member[1];   // 10
};
void bnet_impl_detail_FixedString_Append_98(void* result, void* member, void* value);

// Builds the result from the source's member at +0x10 and value at +8.
void* bnet_impl_detail_FixedString_append_97(void* result, Source* source)
{
    bnet_impl_detail_FixedString_Append_98(result, source->member, source->value);
    return result;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_98

// @f4 0x1426d88d0
namespace ns_bnet_impl_detail_FixedString_append_99 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_98(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Append(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Append(const BnetBuffer& o) { size_t n = o.size; bnet_impl_detail_FixedString_Append_98(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_append_99

// @f4 0x1426d8940
namespace ns_bnet_impl_detail_FixedString_operator_eq_3 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const uint16_t* text);
int bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool bnet_impl_detail_FixedString_operator_eq_3(const uint16_t* text) const;
};

bool WideTextBuffer::bnet_impl_detail_FixedString_operator_eq_3(const uint16_t* text) const
{
    return bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(GetText(), text, std::min(length + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1)) == 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_3

// @f4 0x1426d89b0
namespace ns_bnet_impl_detail_FixedString_operator_eq_4 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const uint16_t* text);
int bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool bnet_impl_detail_FixedString_operator_eq_4(const uint16_t* text) const;
};

bool WideTextBuffer::bnet_impl_detail_FixedString_operator_eq_4(const uint16_t* text) const
{
    return bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(GetText(), text, std::min(length + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1)) == 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_4

// @f4 0x1426d8a20
namespace ns_bnet_impl_detail_FixedString_Append_100 {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* category, const char* message);

struct String
{
    uint64_t unk00;
    uint64_t length;
    char buffer[0x1000];
};

static inline const uint64_t& MinValue(const uint64_t& left, const uint64_t& right)
{
    return (left < right) ? left : right;
}

void bnet_impl_detail_FixedString_Append_98(String* str, const char* source, uint64_t length)
{
    if (source)
    {
        if (length == 0)
            return;

        uint64_t count = MinValue(length, 0xfff - str->length);
        memcpy(str->buffer + str->length, source, count);
        str->length += count;
        str->buffer[str->length] = 0;
        return;
    }

    if (length != 0 && bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_100

// @f4 0x1426d8b70
namespace ns_bnet_impl_detail_FixedString_Compare {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* source);
void bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(wchar_t* destination, const wchar_t* source, size_t count);

void bnet_impl_detail_FixedString_Compare(WideStringBuffer* buffer, const wchar_t* source)
{
    return bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(buffer->data(), source, std::min(buffer->capacity + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(source) + 1));
}
}   // namespace ns_bnet_impl_detail_FixedString_Compare

// @f4 0x1426d8be0
namespace ns_bnet_impl_detail_FixedString_Compare_2 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* source);
void bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(wchar_t* destination, const wchar_t* source, size_t count);

void bnet_impl_detail_FixedString_Compare_2(WideStringBuffer* buffer, const wchar_t* source)
{
    return bnet_impl_StringUtil_Compare_wchar_t_wchar_t_u_int64(buffer->data(), source, std::min(buffer->capacity + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(source) + 1));
}
}   // namespace ns_bnet_impl_detail_FixedString_Compare_2

// @f4 0x1426d9870
namespace ns_bnet_impl_detail_FixedString_format_15 {
void bnet_impl_detail_FixedString_vFormat_15(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_15(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_15(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_15

// @f4 0x1426d98a0
namespace ns_bnet_impl_detail_FixedString_format_16 {
void bnet_impl_detail_FixedString_vFormat_16(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_16(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_16(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_16

// @f4 0x1426d98d0
namespace ns_bnet_impl_detail_FixedString_format_17 {
void bnet_impl_detail_FixedString_vFormat_17(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_17(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_17(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_17

// @f4 0x1426d9920
namespace ns_bnet_impl_detail_FixedString_reserve_13 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char string_2710[];
extern char string_2732[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x7d0.
void bnet_impl_detail_FixedString_reserve_13(Bytes* bytes, size_t count)
{
    if (count > 0x7d0) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_13

// @f4 0x1426d99c0
namespace ns_bnet_impl_detail_FixedString_reserve_14 {
// A growable byte buffer with its begin, end and capacity pointers.
// src: reasoned name
struct GrowableBuffer {
    char* m_begin;  // +0x00
    char* m_end;    // +0x08
    char* m_capacity;  // +0x10
};

// FixedString warning state.  src: reasoned name
extern "C" void* bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;

// Warning format and message.  src: string in the executable
extern "C" char string_2710[];
extern "C" char string_2732[];

// Reports a FixedString warning.  src: reasoned name
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t kind, const char* format, const char* message);

// Reallocates the buffer for the requested byte count.  src: reasoned name
extern "C" void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(GrowableBuffer* self, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the buffer so it can hold count bytes; small requests stay inline.
// src: reasoned name
void ReserveBuffer(GrowableBuffer* self, size_t count)
{
    if (count <= 0x800)
        return;

    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, string_2732);

    if ((size_t)(self->m_capacity - self->m_begin) < count) {
        if (count > (size_t)-1)
            std::_Xlength_error("vector<T> too long");
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(self, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_14

// @f4 0x1426d9aa0
namespace ns_bnet_impl_detail_FixedString_vFormat_15 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x7d0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7cf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_13(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_13(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_15

// @f4 0x1426d9b80
namespace ns_bnet_impl_detail_FixedString_vFormat_16 {
struct Range {
    uint64_t unk00;
    uint64_t value;
    uint64_t unk10;
};

int bnet_impl_StringUtil_vsnprintf(void* unused, int start, void* end, void* value);

int bnet_impl_detail_FixedString_vFormat_16(Range* range, void* end, void* value)
{
    int last = bnet_impl_StringUtil_vsnprintf(0, 0, end, value);
    if (last >= 0)
    {
        last = bnet_impl_StringUtil_vsnprintf(&range->unk10, 0x7d0, end, value);
        if (last >= 0 && (unsigned __int64)(__int64)last <= 0x7cf)
        {
            range->value = (__int64)last;
            return last;
        }
        range->value = 0x7cf;
        last = -1;
    }
    return last;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_16

// @f4 0x1426d9c00
namespace ns_bnet_impl_detail_FixedString_vFormat_17 {
int bnet_impl_StringUtil_vsnprintf(char* buffer, size_t size, const char* format, va_list arguments);

struct FormatBuffer
{
    char* begin;
    char* allocation;
    char* end;
    size_t length;
    char inlineBuffer[2048];

    size_t Capacity() const
    {
        const size_t bytes = end - begin;
        return bytes ? bytes - 1 : sizeof(inlineBuffer) - 1;
    }

    char* Data()
    {
        return (end - begin) != 0 ? begin : inlineBuffer;
    }

    void bnet_impl_detail_FixedString_reserve_14(size_t bytes);
    int bnet_impl_detail_FixedString_vFormat_17(const char* format, va_list arguments);
};

int FormatBuffer::bnet_impl_detail_FixedString_vFormat_17(const char* format, va_list arguments)
{
    int written = bnet_impl_StringUtil_vsnprintf(0, 0, format, arguments);
    if (written >= 0)
    {
        const size_t required = written;
        if (required > Capacity())
            bnet_impl_detail_FixedString_reserve_14(required + 1);

        written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, format, arguments);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity())
            length = written;
        else
        {
            length = Capacity();
            written = -1;
        }
    }
    return written;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_17

// @f4 0x1426dc1d0
namespace ns_bnet_impl_detail_FixedString_ctor_74 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_85(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_85(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_74

// @f4 0x1426dcc40
namespace ns_bnet_impl_detail_FixedString_append_101 {
void bnet_impl_detail_FixedString_Append_85(void* apThis);

void* bnet_impl_detail_FixedString_append_99(void* apThis)
{
	bnet_impl_detail_FixedString_Append_85(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_101
