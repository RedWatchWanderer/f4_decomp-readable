// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>

// @f4 0x141701a40
namespace ns_BSIRagdollDriverSingleton_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSIRagdollDriverSingleton_vftable[];

DispatchObject* BSIRagdollDriverSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIRagdollDriverSingleton_vftable;
    return self;
}
}   // namespace ns_BSIRagdollDriverSingleton_ctor

// @f4 0x141701a60
namespace ns_BSIRagdollDriverSingleton_dtor {
// src: RTTI
class BSIRagdollDriverSingleton
{
public:
    BSIRagdollDriverSingleton() {}
    virtual ~BSIRagdollDriverSingleton();

    void BSIRagdollDriverSingleton_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIRagdollDriverSingleton::BSIRagdollDriverSingleton_dtor()
{
    this->BSIRagdollDriverSingleton::BSIRagdollDriverSingleton();
}
}   // namespace ns_BSIRagdollDriverSingleton_dtor

// @f4 0x141701a80
namespace ns_hkMath_min2_int_int_hkbRagdollDriver {
// Returns the smaller of two signed integers.
int hkMath_min2_int_int_hkbRagdollDriver(int a_left, int a_right)
{
	return a_left < a_right ? a_left : a_right;
}
}   // namespace ns_hkMath_min2_int_int_hkbRagdollDriver

// @f4 0x141701a90
namespace ns_hkPointerMap_LoadCast_hkbRagdollDriver {
// src: reasoned; passes its argument back unchanged.
int hkPointerMap_LoadCast_hkbRagdollDriver(int value)
{
    return value;
}
}   // namespace ns_hkPointerMap_LoadCast_hkbRagdollDriver

// @f4 0x141701aa0
namespace ns_hkPointerMap_StoreCast_u_int {
int hkPointerMap_StoreCast_u_int(int value)
{
    return value;
}
}   // namespace ns_hkPointerMap_StoreCast_u_int

// @f4 0x141701ab0
namespace ns_hkPointerMap_StoreCast_hkReferencedObject {
// Returns its argument unchanged.
void* hkPointerMap_StoreCast_hkReferencedObject(void* object)
{
    return object;
}
}   // namespace ns_hkPointerMap_StoreCast_hkReferencedObject

// @f4 0x141701ac0
namespace ns_hkArrayUtil_destruct_hkaPoseMatchingUtility_CandidatePoseInfo {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkaPoseMatchingUtility_CandidatePoseInfo()
{
}
}   // namespace ns_hkArrayUtil_destruct_hkaPoseMatchingUtility_CandidatePoseInfo

// @f4 0x141701ad0
namespace ns_hkAllocate_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void* hkMemoryRouter_easyAlloc(void* allocator, unsigned int size);

// src: Windows import (TlsGetValue); hkMemoryRouter_easyAlloc for count 48-byte items on this thread allocator. Name unknown.
void* hkAllocate_hkQsTransformf(unsigned int count)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_easyAlloc(context->allocator, count * 48);
}
}   // namespace ns_hkAllocate_hkQsTransformf

// @f4 0x141701b00
namespace ns_hkAllocateChunk_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class Allocator {
public:
    virtual void Slot00();
    virtual void* Slot01(unsigned int size);
};

struct ThreadContext {
    char unk00[0x58];
    Allocator* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates count 48-byte items from this thread allocator (slot 1). Name unknown.
void* hkAllocateChunk_hkQsTransformf(unsigned int count)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->Slot01(count * 48);
}
}   // namespace ns_hkAllocateChunk_hkQsTransformf

// @f4 0x141701b30
namespace ns_hkAllocateStack_float {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint32_t Elem;

Elem* hkAllocateStack_float(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_float

// @f4 0x141701b80
namespace ns_hkAllocateStack_hkbRagdollDriver_KeyframeInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[6]; };

Elem* hkAllocateStack_hkbRagdollDriver_KeyframeInfo(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbRagdollDriver_KeyframeInfo

// @f4 0x141701bd0
namespace ns_hkAllocateStack_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[6]; };

Elem* hkAllocateStack_hkQsTransformf(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkQsTransformf

// @f4 0x141701c20
namespace ns_hkDeallocate_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkDeallocate_hkQsTransformf(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, p);
}
}   // namespace ns_hkDeallocate_hkQsTransformf

// @f4 0x141701c50
namespace ns_hkDeallocateChunk_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* block, unsigned int size);
};

struct ThreadContext {
    char unk00[0x58];
    Allocator* allocator;  // 58
};

// src: Windows import (TlsGetValue); returns count 48-byte items to this thread allocator (slot 2). Name unknown.
void hkDeallocateChunk_hkQsTransformf(void* block, unsigned int count)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->Slot02(block, count * 48);
}
}   // namespace ns_hkDeallocateChunk_hkQsTransformf

// @f4 0x141701c90
namespace ns_hkDeallocateStack_float {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<float>(float* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(float)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_float

// @f4 0x141701d00
namespace ns_hkDeallocateStack_hkbRagdollDriver_KeyframeInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class ScrapHeap
{
public:
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* bottom;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

void hkDeallocateStack_hkbRagdollDriver_KeyframeInfo(void* block, int count)
{
    int size = (count * 48 + 127) & ~127;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int alignedSize = (size + 15) & ~15;
    if (size <= heap->maxSize && (char*)block + alignedSize == heap->top && heap->bottom != block)
    {
        heap->top = (char*)block;
        return;
    }
    hkLifoAllocator_slowBlockFree(heap, block, alignedSize);
}
}   // namespace ns_hkDeallocateStack_hkbRagdollDriver_KeyframeInfo

// @f4 0x141701d70
namespace ns_hkDeallocateStack_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkQsTransformf {
    uint8_t data[48];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkQsTransformf>(hkQsTransformf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkQsTransformf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkQsTransformf

// @f4 0x141701e50
namespace ns_hkLocalBuffer_int_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap
{
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

struct Allocation
{
    void* data;
    int count;
};

Allocation* hkLocalBuffer_int_ctor(Allocation* self, int n)
{
    ScratchHeap* heap = (ScratchHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (n * 4 + 0x7f) & ~0x7f;
    char* newCursor = heap->cursor + bytes;
    char* mem;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        mem = heap->cursor;
        heap->cursor = newCursor;
    }
    else
    {
        mem = (char*)hkLifoAllocator_allocateFromNewSlab(heap, bytes);
    }
    self->data = mem;
    self->count = n;
    return self;
}
}   // namespace ns_hkLocalBuffer_int_ctor

// @f4 0x141701eb0
namespace ns_hkLocalBuffer_float_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, uint32_t size);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLocalBuffer_int_ctor_Result {
    void* ptr;
    uint32_t size;
    uint32_t pad0c;
};

struct hkLocalBuffer_int_ctor_Tls {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t pad14;
    void* unk18;
    void* unk20;
};

extern "C" hkLocalBuffer_int_ctor_Result* hkLocalBuffer_float_ctor(hkLocalBuffer_int_ctor_Result* result, uint32_t size)
{
    hkLocalBuffer_int_ctor_Tls* tls = static_cast<hkLocalBuffer_int_ctor_Tls*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    uint32_t aligned = (size * 4 + 0x7f) & 0xffffff80;
    void* base = tls->unk18;
    void* newPtr = static_cast<uint8_t*>(base) + static_cast<int64_t>(static_cast<int32_t>(aligned));
    if (static_cast<int32_t>(aligned) <= static_cast<int32_t>(tls->unk10) && newPtr <= tls->unk20) {
        tls->unk18 = newPtr;
    } else {
        base = hkLifoAllocator_allocateFromNewSlab(tls, aligned);
    }
    result->ptr = base;
    result->size = size;
    return result;
}
}   // namespace ns_hkLocalBuffer_float_ctor

// @f4 0x141701f10
namespace ns_hkLocalBuffer_hkbRagdollDriver_KeyframeInfo_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

namespace hkbRagdollDriver
{
    struct KeyframeInfo
    {
        char data[48];
    };
}

// src: PC_PDB_2019 0x141701f10
template <>
hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbRagdollDriver::KeyframeInfo)) + 127) & ~127;
    m_data = reinterpret_cast<hkbRagdollDriver::KeyframeInfo*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbRagdollDriver_KeyframeInfo_ctor

// @f4 0x141701f80
namespace ns_hkLocalBuffer_hkQsTransformf_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkQsTransformf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkQsTransformf>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkQsTransformf>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hkQsTransformf_ctor

// @f4 0x141701ff0
namespace ns_hkLocalBuffer_hkVector4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkVector4f {
    uint8_t data[0x10];  // src: reasoned (the size the code uses)
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkVector4f>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkVector4f>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hkVector4f_ctor
