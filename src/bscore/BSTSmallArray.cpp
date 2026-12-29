// Functions of bscore/BSTSmallArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>
#include <new>
#include <random>

// @f4 0x141b119a0
namespace ns_BSTSmallArrayHeapAllocatorCore_Allocate {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        void* pHeapBuffer;
        char cInternalBuffer[8];
    } Buffer;
};

// src: PC_PDB_2019 0x141b119a0
bool BSTSmallArrayHeapAllocatorCore::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    bool bResult = true;
    if (auiMinNewSize * auiElemSize <= auiActualInternalBufferSize)
    {
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
    }
    else
    {
        unsigned int uiNewSize = (16 + auiElemSize - 1) / auiElemSize;
        if (auiMinNewSize > uiNewSize)
            uiNewSize = auiMinNewSize;
        const unsigned int uiBytes = uiNewSize * auiElemSize;
        void* pBuffer = MemoryManager::Instance().Allocate(uiBytes, 0, false);
        Buffer.pHeapBuffer = pBuffer;
        if (pBuffer)
        {
            uiAllocSize = uiNewSize;
            uiUsingInternalBuffer = 0;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Allocate

// @f4 0x141b11a60
namespace ns_BSTSmallArrayHeapAllocatorCore_Reallocate {
void ourFree(void* memory);

// src: PC_PDB_2019 (BSCore/BSTSmallArray.cpp)
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSizeInItems, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char cInternal[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 0x141b11a60
bool BSTSmallArrayHeapAllocatorCore::Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    if (!uiAllocSize)
        return Allocate(auiMinNewSizeInItems, auiElemSize, auiActualInternalBufferSize);

    char* pOldBuffer = reinterpret_cast<char*>(&Buffer);
    if (!uiUsingInternalBuffer)
        pOldBuffer = static_cast<char*>(Buffer.pExternal);

    char* pNewBuffer;
    if (auiMinNewSizeInItems * auiElemSize <= auiActualInternalBufferSize)
    {
        pNewBuffer = reinterpret_cast<char*>(&Buffer);
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
        uiUsingInternalBuffer = 1;
    }
    else
    {
        unsigned int uiNewSize = (auiElemSize + 15) / auiElemSize;
        unsigned int uiMinSize = auiMinNewSizeInItems > uiNewSize ? auiMinNewSizeInItems : uiNewSize;
        uiNewSize = uiMinSize > uiAllocSize * 2 ? uiMinSize : uiAllocSize * 2;
        pNewBuffer = static_cast<char*>(MemoryManager::Instance().Allocate(uiNewSize * auiElemSize, 0, false));
        if (!pNewBuffer)
            return false;
        uiAllocSize = uiNewSize;
        uiUsingInternalBuffer = 0;
    }

    if (auiFrontCopyCount && pOldBuffer != pNewBuffer)
    {
        unsigned int uiFrontBytes = auiElemSize * auiFrontCopyCount;
        memmove_s(pNewBuffer, uiFrontBytes, pOldBuffer, uiFrontBytes);
    }
    if (auiBackCopyCount && (pOldBuffer != pNewBuffer || auiShiftCount))
    {
        unsigned int uiBackBytes = auiElemSize * auiBackCopyCount;
        memmove_s(pNewBuffer + auiElemSize * (auiFrontCopyCount + auiShiftCount), uiBackBytes,
                  pOldBuffer + auiElemSize * auiFrontCopyCount, uiBackBytes);
    }

    // Q14: split the external-pointer update across both free/no-free paths with explicit returns
    char* pInternalBuffer = reinterpret_cast<char*>(&Buffer);
    if (pOldBuffer != pInternalBuffer)
    {
        ourFree(pOldBuffer);
        if (pNewBuffer != pInternalBuffer)
        {
            Buffer.pExternal = pNewBuffer;
            return true;
        }
        return true;
    }
    else if (pNewBuffer != pInternalBuffer)
    {
        Buffer.pExternal = pNewBuffer;
        return true;
    }
    return true;
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Reallocate

// @f4 0x141b11be0
namespace ns_BSTSmallArrayHeapAllocatorCore_Deallocate {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* apThis)
{
	if (!(apThis->u0 & 0x80000000))
	{
	unsigned __int64 v0 = apThis->u8;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u0 = 0x80000000;
	return;
	}
	apThis->u0 = 0x80000000;
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Deallocate

// @f4 0x141b11c50
namespace ns_BSTSmallArrayHeapAllocatorCore_Adopt {
struct InlineBuffer;

void ourFree_BGSProcedureRange(void* data);
void BSTSmallArrayHeapAllocatorCore_Reallocate(InlineBuffer* buffer, uint32_t count, size_t size, uint32_t alignment,
                   uint32_t options, uint32_t stride, uint32_t inlineCapacity);
void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineBuffer* buffer);

struct InlineBuffer
{
    static const uint32_t usingInlineStorage = 0x80000000u;

    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint64_t inlineStorage;
    };

    void* Data() { return (capacityAndFlags & usingInlineStorage) ? &inlineStorage : allocation; }

    void BSTSmallArrayHeapAllocatorCore_Adopt(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity);
};

void InlineBuffer::BSTSmallArrayHeapAllocatorCore_Adopt(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity)
{
    if (!(source.capacityAndFlags & usingInlineStorage) && count * stride > inlineCapacity)
    {
        if (!(capacityAndFlags & usingInlineStorage))
            ourFree_BGSProcedureRange(allocation);
        capacityAndFlags = source.capacityAndFlags & ~usingInlineStorage;
        allocation = source.allocation;
        source.capacityAndFlags = usingInlineStorage;
    }
    else
    {
        BSTSmallArrayHeapAllocatorCore_Reallocate(this, count, 0, 0, 0, stride, inlineCapacity);
        memcpy(Data(), source.Data(), count * stride);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&source);
    }
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Adopt

// @f4 0x141b12450
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_float_BSTSmallArrayHeapAllocator_12_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_ctor

// @f4 0x141b124a0
namespace ns_BSTSmallArray_float_3_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_float_3_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_float_3_ctor

// @f4 0x141b124e0
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor {
// BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor

// @f4 0x141b12530
namespace ns_BSTSmallArray_float_3_dtor {
// BSTSmallArray_float_3_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_float_3_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_float_3_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_float_3_dtor

// @f4 0x141b12590
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_12 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_12(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_12

// @f4 0x141b125e0
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_Add {
// BSTArray_float_BSTSmallArrayHeapAllocator_12_Add: BSTSmallArray<uint32_t, 3>::push_back: makes room for one more element
// (inline buffer or heap block) and copies the value in. Returns the new index.

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t Capacity() const { return capacityAndFlag & 0x7fffffff; }
    void* Buffer() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(storage.local) : storage.heap; }

    uint32_t capacityAndFlag;
    unsigned char pad04[0x4];
    union
    {
        void* heap;
        unsigned char local[N];
    } storage;
};

struct SmallUIntArray
{
    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_12_Add(const uint32_t& a_value);

    BSTSmallArrayHeapAllocator<12> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::BSTArray_float_BSTSmallArrayHeapAllocator_12_Add(const uint32_t& a_value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.Capacity(), sizeof(uint32_t));
    new (static_cast<uint32_t*>(allocator.Buffer()) + index) uint32_t(a_value);
    return index;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_Add

// @f4 0x141b12650
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_AddN {
// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    void* data;
    uint32_t localTail;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTSmallArray of 4-byte items with 12 bytes of inline storage.
class BSTSmallArrayU32 : public BSTSmallArrayHeapAllocator<12>, public BSTArrayBase {
public:
    uint32_t Append(const uint32_t* items, uint32_t count);
};

void BSTArray_float_BSTSmallArrayHeapAllocator_12_ConstructItems_float(BSTSmallArrayU32* array, uint32_t index, uint32_t count, const uint32_t* items);

// Reasoned name: grows the array by count items, copies them in at the end and returns the index of the first one,
// or -1 if the block could not grow.
uint32_t BSTSmallArrayU32::Append(const uint32_t* items, uint32_t count)
{
    uint32_t index = size;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, capacity & 0x7FFFFFFF, index + count, sizeof(uint32_t)))
        return (uint32_t)-1;
    BSTArray_float_BSTSmallArrayHeapAllocator_12_ConstructItems_float(this, size, count, items);
    size += count;
    return index;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_AddN

// @f4 0x141b126f0
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x18)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_AddUninitialized

// @f4 0x141b12730
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 12); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Allocate

// @f4 0x141b12740
namespace ns_BSTSmallArrayHeapAllocator_12_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_12_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xc);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_12_Allocate

// @f4 0x141b12750
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_Clear {
// BSTArray_float_BSTSmallArrayHeapAllocator_12_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_12_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_12_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_Clear

// @f4 0x141b12790
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_12_Deallocate

// @f4 0x141b127a0
namespace ns_BSTSmallArrayHeapAllocator_12_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_12_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_12_Deallocate

// @f4 0x141b127b0
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_float_BSTSmallArrayHeapAllocator_12_DestructItems()
{
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_DestructItems

// @f4 0x141b12860
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_InsertUninitialized {
// Grows the array at self + 0x18 by one item.  src: traced callee
extern "C" void BSTArrayBase_InsertUninitialized(void* base, void* functor, void* data, uint32_t size, uint32_t a2, uint32_t itemSize);

// The small-buffer allocator; only its address is used here.  src: RTTI (template argument $0M = 12)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* m_pData;
};

// Appends one item to the small array.  src: reasoned name
void BSTArray_float_BSTSmallArrayHeapAllocator_12_InsertUninitialized(char* self, uint32_t aiIndex)
{
    uint32_t flags = *(uint32_t*)self;
    uint32_t size = flags & 0x7fffffffu;
    void* data = (flags & 0x80000000u) ? self + 8 : *(void**)(self + 8);

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor((BSTSmallArrayHeapAllocator<12>*)self);

    BSTArrayBase_InsertUninitialized(self + 0x18, &functor, data, size, aiIndex, 4);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_InsertUninitialized

// @f4 0x141b128b0
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_MoveItems {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        float Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    char pad[0x8];
    BSTArrayBase Base;
};

// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::MoveItems  // src: PDB 1.10.155
void BSTArray_float_BSTSmallArrayHeapAllocator_12_MoveItems(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    pThis->Base.MoveItems(pBuffer, aiDestIndex, aiSrcIndex, aiCount, 4u);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_MoveItems

// @f4 0x141b12980
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_Remove {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x4);
    entries->size -= count;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_Remove

// @f4 0x141b12a00
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_RemoveFast {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        float Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    char pad[0x8];
    BSTArrayBase Base;
};

// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::RemoveFast  // src: PDB 1.10.155
void BSTArray_float_BSTSmallArrayHeapAllocator_12_RemoveFast(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_RemoveFast

// @f4 0x141b12a70
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_SetAllocSize {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<float, BSTSmallArrayHeapAllocator<12>>
struct FloatArraySmall12 : BSTSmallArrayHeapAllocator<12>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void FloatArraySmall12::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(float) */);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_SetAllocSize
