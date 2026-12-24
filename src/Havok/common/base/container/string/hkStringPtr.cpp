// Functions of Havok/common/base/container/string/hkStringPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414b0100
namespace ns_hkStringPtr_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* hkStringPtr_ctor_void(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkStringPtr_ctor_void

// @f4 0x1414b0120
namespace ns_hkStringPtr_ctor_char {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void assign_hkStringPtr(Object*, unsigned __int64, unsigned int);

Object* hkStringPtr_ctor_char(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->u0 = 0;
	assign_hkStringPtr(apThis, auiArg1, (unsigned int)auiArg2 | 0xffffffff);
	return apThis;
}
}   // namespace ns_hkStringPtr_ctor_char

// @f4 0x1414b0150
namespace ns_hkStringPtr_ctor_char_int {
// src: reasoned layout: a pointer cleared before assign_hkStringPtr runs
struct Object {
    void* value;  // 00
};

void assign_hkStringPtr(void* object, void* a, int count);

// src: reasoned; clears the pointer, calls assign_hkStringPtr with the other arguments, returns the object. Name unknown.
Object* hkStringPtr_ctor_char_int(Object* object, void* a, int count)
{
    object->value = 0;
    assign_hkStringPtr(object, a, count);
    return object;
}
}   // namespace ns_hkStringPtr_ctor_char_int

// @f4 0x1414b0180
namespace ns_hkStringPtr_ctor_hkStringPtr {
extern "C" void* assign_hkStringPtr(uint64_t* counter, void* value, int count);

// Initializes a lock-tagged pointer holder to empty and installs the
// untagged pointer from the source holder.
uint64_t* hkStringPtr_ctor_hkStringPtr(uint64_t* counter, void** src)
{
    *counter = 0;
    void* value = *src;
    value = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(value) & ~static_cast<uintptr_t>(1));
    assign_hkStringPtr(counter, value, -1);
    return counter;
}
}   // namespace ns_hkStringPtr_ctor_hkStringPtr

// @f4 0x1414b01b0
namespace ns_hkStringPtr_ctor_hkFinishLoadedObjectFlag {
void* hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}
}   // namespace ns_hkStringPtr_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414b01c0
namespace ns_hkStringPtr_dtor {
void assign_hkStringPtr(void* a_object, int a_start, int a_count);

// Calls assign_hkStringPtr on the object with 0 and -1 (from the start, no limit).
void hkStringPtr_dtor(void* a_object)
{
	assign_hkStringPtr(a_object, 0, -1);
}
}   // namespace ns_hkStringPtr_dtor

// @f4 0x1414b01e0
namespace ns_hkStringPtr_operator_assign_char {
void assign_hkStringPtr(void* object, void* a, int count);

// src: reasoned; assign_hkStringPtr with count -1 (whole string), returns the object. Name unknown.
void* hkStringPtr_operator_assign_char(void* object, void* a)
{
    assign_hkStringPtr(object, a, -1);
    return object;
}
}   // namespace ns_hkStringPtr_operator_assign_char

// @f4 0x1414b0210
namespace ns_hkStringPtr_operator_assign_hkStringPtr {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void assign_hkStringPtr(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkStringPtr_operator_assign_hkStringPtr(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	assign_hkStringPtr(auiArg0, apArg1->u0 & 0xfffffffffffffffe, (unsigned int)auiArg2 | 0xffffffff);
	return auiArg0;
}
}   // namespace ns_hkStringPtr_operator_assign_hkStringPtr

// @f4 0x1414b0240
namespace ns_hkStringPtr_getLength {
void* hkString_strLen(void* object);

// src: reasoned layout: a tagged pointer (bit 0 is a flag)
struct Tagged {
    unsigned long long bits;  // 00
};

// src: reasoned; hkString_strLen on the untagged pointer, or null. Name unknown.
void* hkStringPtr_getLength(const Tagged* tagged)
{
    void* p = (void*)(tagged->bits & ~1ull);
    if (p) {
        return hkString_strLen(p);
    }
    return 0;
}
}   // namespace ns_hkStringPtr_getLength

// @f4 0x1414b03b0
namespace ns_hkStringPtr_set {
void assign_hkStringPtr();

void hkStringPtr_set(void)
{
    assign_hkStringPtr();
    return;
}
}   // namespace ns_hkStringPtr_set

// @f4 0x1414b03c0
namespace ns_hkStringPtr_setPointerAligned {
// Reference-counted pointer slot: bit 0 of the stored word marks a threaded reference.
struct RefPtrSlot {
    uintptr_t value;
};

// Releases the slot's current reference (delta -1) before the slot is overwritten.
void assign_hkStringPtr(RefPtrSlot* slot, void* value, int delta);

// Assigns a new reference to the slot, dropping the previous one.
void hkStringPtr_setPointerAligned(RefPtrSlot* slot, uintptr_t value)
{
    if ((slot->value & ~(uintptr_t)1) == value)
        return;
    assign_hkStringPtr(slot, 0, -1);
    slot->value = value;
}
}   // namespace ns_hkStringPtr_setPointerAligned

// @f4 0x1414b0400
namespace ns_strDup {
extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern void* hkMemoryRouter_easyAlloc(void* allocator, int size);
extern void hkString_strCpy(char* dst, const char* src);
extern int hkString_strLen(const char* src);

struct StrDupTlsData
{
    uint8_t pad00[0x58];
    void* allocator;
};

// src: PC_PDB_2019 0x1414b0400
char* strDup(const char* src)
{
    char* dst;
    int length;

    length = hkString_strLen(src);
    dst = (char*)hkMemoryRouter_easyAlloc(((StrDupTlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->allocator, length + 1);
    hkString_strCpy(dst, src);
    return dst;
}
}   // namespace ns_strDup

// @f4 0x1414b0450
namespace ns_strNdup {
int hkString_strLen(void* source);
void* hkMemoryRouter_easyAlloc(void* threadContext, uint32_t size);
void hkString_strNcpy(void* destination, void* source, int count);

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* unk58;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

char* strNdup_hkStringPtr(void* source, int maxLength)
{
    int length = hkString_strLen(source);
    int copyLength = length;
    if (length > maxLength)
        copyLength = maxLength;

    ThreadContext* threadContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    char* buffer = (char*)hkMemoryRouter_easyAlloc(threadContext->unk58, copyLength + 1);

    hkString_strNcpy(buffer, source, copyLength);
    buffer[copyLength] = 0;
    return buffer;
}
}   // namespace ns_strNdup

// @f4 0x1414b04c0
namespace ns_assign {
char* strDup(const char* src);
// This file's own strNdup, whose decorated name is not in the symbol map.
char* strNdup_hkStringPtr(const char* src, int maxlen);

// The low bit of a string pointer marks a string the pointer owns.
enum
{
    OWNED_FLAG = 1
};

// src: PC_PDB_2019 0x1414b04c0
// Points ptr at a copy of src, freeing the string it owned before.
void assign(const char*& ptr, const char* src, int len)
{
    if (reinterpret_cast<const char*>(reinterpret_cast<hkUlong>(ptr) & ~static_cast<hkUlong>(OWNED_FLAG)) != src)
    {
        if (reinterpret_cast<hkUlong>(ptr) & OWNED_FLAG)
        {
            hkDeallocate<char>(const_cast<char*>(ptr) - 1);
        }
        if (src)
        {
            ptr = (len == -1 ? strDup(src) : strNdup_hkStringPtr(src, len)) + 1;
        }
        else
        {
            ptr = 0;
        }
    }
}
}   // namespace ns_assign

// @f4 0x1414b0560
namespace ns_hkAllocate_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: reasoned; the per-thread context keeps its allocator at +0x58
struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void hkMemoryRouter_easyAlloc(void* allocator, unsigned int value);

// src: Windows import (TlsGetValue); hkMemoryRouter_easyAlloc on this thread context +0x58 allocator with the value. Name unknown.
void hkAllocate_char(unsigned int value)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    hkMemoryRouter_easyAlloc(context->allocator, value);
}
}   // namespace ns_hkAllocate_char

// @f4 0x1414b05f0
namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkStringPtr {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_char_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkStringPtr

// @f4 0x1414b0660
namespace ns_hkInplaceArray_char_255_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkInplaceArray_char_255_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkInplaceArray_char_255_hkContainerHeapAllocator_dtor

// @f4 0x1414b06c0
namespace ns_hkArrayBase_char_clearAndDeallocate_hkStringPtr {
// A handle holding a heap block: a data pointer, a word at +8 cleared on release,
// and a flags word whose sign bit marks the block as already released.
// The allocator's fifth virtual slot frees the block given the pointer and a
// 30-bit size (the top two bits are status flags).  // src: reasoned name
struct ReleaseAllocator {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void release(void* ptr, uint32_t count) = 0;
};

struct ReleaseHandle {
    void* data;
    uint32_t word;
    int32_t flags;
};

void releaseHandle(ReleaseHandle* self, ReleaseAllocator* alloc)
{
    int32_t flags = self->flags;
    ReleaseAllocator* a = alloc;
    ReleaseHandle* h = self;
    self->word = 0;
    if (flags >= 0) {
        void* p = self->data;
        flags &= 0x3fffffff;
        a->release(p, (uint32_t)flags);
        h->data = nullptr;
        h->flags = 0x80000000;
    } else {
        self->data = nullptr;
        self->flags = 0x80000000;
    }
}
}   // namespace ns_hkArrayBase_char_clearAndDeallocate_hkStringPtr

// @f4 0x1414b0720
namespace ns_hkArrayBase_char_reserve_hkStringPtr {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_char_reserve_hkStringPtr(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_char_reserve_hkStringPtr

// @f4 0x1414b0790
namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkStringPtr {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkStringPtr(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkStringPtr

// @f4 0x1414b0800
namespace ns_hkArray_char_hkContainerHeapAllocator_reserve {
// A buffer whose storage is (re)allocated through the shared allocator functor.
// The two flag bits at the top of capacityFlags are separate from the count.
struct GrowableBuffer
{
    void* data;             // +0x00
    uint32_t count;         // +0x08
    uint32_t capacityFlags; // +0x0c
};

extern void* hkContainerHeapAllocator_s_alloc;

// Grows the buffer's storage to at least `capacity` elements.
void hkArrayUtil_reserve(uint32_t* result, void* allocator, GrowableBuffer* buffer, int capacity, uint32_t itemSize);

uint32_t* hkArray_char_hkContainerHeapAllocator_reserve(GrowableBuffer* buffer, uint32_t* result, int count)
{
    int capacity = (int)(buffer->capacityFlags & 0x3fffffff);
    if (capacity < count)
    {
        capacity += capacity;
        if (count < capacity)
            count = capacity;

        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, buffer, count, 1);
        return result;
    }

    *result = 0;
    return result;
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_reserve
