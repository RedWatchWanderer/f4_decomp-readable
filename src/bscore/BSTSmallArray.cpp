// Functions of bscore/BSTSmallArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>
#include <new>
#include <random>

// @f4 0x141b119a0  bscore/BSTSmallArray.cpp:22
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

// @f4 0x141b11a60  bscore/BSTSmallArray.cpp:69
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

    char* poldBuffer = reinterpret_cast<char*>(&Buffer);
    if (!uiUsingInternalBuffer)
        poldBuffer = static_cast<char*>(Buffer.pExternal);

    char* pnewBuffer;
    if (auiMinNewSizeInItems * auiElemSize <= auiActualInternalBufferSize)
    {
        pnewBuffer = reinterpret_cast<char*>(&Buffer);
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
        uiUsingInternalBuffer = 1;
    }
    else
    {
        unsigned int uiNewSize = (auiElemSize + 15) / auiElemSize;
        unsigned int uiMinSize = auiMinNewSizeInItems > uiNewSize ? auiMinNewSizeInItems : uiNewSize;
        uiNewSize = uiMinSize > uiAllocSize * 2 ? uiMinSize : uiAllocSize * 2;
        pnewBuffer = static_cast<char*>(MemoryManager::Instance().Allocate(uiNewSize * auiElemSize, 0, false));
        if (!pnewBuffer)
            return false;
        uiAllocSize = uiNewSize;
        uiUsingInternalBuffer = 0;
    }

    if (auiFrontCopyCount && poldBuffer != pnewBuffer)
    {
        unsigned int uiFrontBytes = auiElemSize * auiFrontCopyCount;
        memmove_s(pnewBuffer, uiFrontBytes, poldBuffer, uiFrontBytes);
    }
    if (auiBackCopyCount && (poldBuffer != pnewBuffer || auiShiftCount))
    {
        unsigned int uiBackBytes = auiElemSize * auiBackCopyCount;
        memmove_s(pnewBuffer + auiElemSize * (auiFrontCopyCount + auiShiftCount), uiBackBytes,
                  poldBuffer + auiElemSize * auiFrontCopyCount, uiBackBytes);
    }

    // Q14: split the external-pointer update across both free/no-free paths with explicit returns
    char* pInternalBuffer = reinterpret_cast<char*>(&Buffer);
    if (poldBuffer != pInternalBuffer)
    {
        ourFree(poldBuffer);
        if (pnewBuffer != pInternalBuffer)
        {
            Buffer.pExternal = pnewBuffer;
            return true;
        }
        return true;
    }
    else if (pnewBuffer != pInternalBuffer)
    {
        Buffer.pExternal = pnewBuffer;
        return true;
    }
    return true;
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Reallocate

// @f4 0x141b11be0  bscore/BSTSmallArray.cpp:157
namespace ns_BSTSmallArrayHeapAllocatorCore_Deallocate {
struct BSTSmallArrayHeapAllocatorCore;

struct BSTSmallArrayHeapAllocatorCore
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 Buffer;
    void Deallocate();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmallArrayHeapAllocatorCore::Deallocate()
{
	if (!(u0 & 0x80000000))
	{
	unsigned __int64 v0 = Buffer;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	u0 = 0x80000000;
	return;
	}
	u0 = 0x80000000;
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Deallocate

// @f4 0x141b11c50  bscore/BSTSmallArray.cpp:176
namespace ns_BSTSmallArrayHeapAllocatorCore_Adopt {
struct BSTSmallArrayHeapAllocatorCore;

void ourFree_BGSProcedureRange(void* data);
void BSTSmallArrayHeapAllocatorCore_Reallocate(BSTSmallArrayHeapAllocatorCore* buffer, uint32_t count, size_t size, uint32_t alignment,
                   uint32_t options, uint32_t stride, uint32_t inlineCapacity);
void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* buffer);

struct BSTSmallArrayHeapAllocatorCore
{
    static const uint32_t usingInlineStorage = 0x80000000u;

    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint64_t Buffer;
    };

    void* Data() { return (capacityAndFlags & usingInlineStorage) ? &Buffer : allocation; }

    void BSTSmallArrayHeapAllocatorCore_Adopt(BSTSmallArrayHeapAllocatorCore& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity);
};

void BSTSmallArrayHeapAllocatorCore::BSTSmallArrayHeapAllocatorCore_Adopt(BSTSmallArrayHeapAllocatorCore& arOther, uint32_t auiOtherItemCount, uint32_t auiElemSize, uint32_t auiActualInternalBufferSize)
{
    if (!(arOther.capacityAndFlags & usingInlineStorage) && auiOtherItemCount * auiElemSize > auiActualInternalBufferSize)
    {
        if (!(capacityAndFlags & usingInlineStorage))
            ourFree_BGSProcedureRange(allocation);
        capacityAndFlags = arOther.capacityAndFlags & ~usingInlineStorage;
        allocation = arOther.allocation;
        arOther.capacityAndFlags = usingInlineStorage;
    }
    else
    {
        BSTSmallArrayHeapAllocatorCore_Reallocate(this, auiOtherItemCount, 0, 0, 0, auiElemSize, auiActualInternalBufferSize);
        memcpy(Data(), arOther.Data(), auiOtherItemCount * auiElemSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&arOther);
    }
}
}   // namespace ns_BSTSmallArrayHeapAllocatorCore_Adopt

// @f4 0x141b124a0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_float_3_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}

// @f4 0x141b124e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor {
// BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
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

struct BSTArray_float_BSTSmallArrayHeapAllocator_12 {
    void BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 18
};

void BSTArray_float_BSTSmallArrayHeapAllocator_12::BSTArray_float_BSTSmallArrayHeapAllocator_12_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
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
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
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

struct BSTSmallArray_float_3 {
    void BSTSmallArray_float_3_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 18
};

void BSTSmallArray_float_3::BSTSmallArray_float_3_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_float_3_dtor

// @f4 0x141b12590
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

// @f4 0x141b12650  bscore/BSTArray.inl:714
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
uint32_t BSTSmallArrayU32::Append(const uint32_t* aValue, uint32_t aiHowMany)
{
    uint32_t ipreviousSize = size;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, capacity & 0x7FFFFFFF, ipreviousSize + aiHowMany, sizeof(uint32_t)))
        return (uint32_t)-1;
    BSTArray_float_BSTSmallArrayHeapAllocator_12_ConstructItems_float(this, size, aiHowMany, aValue);
    size += aiHowMany;
    return ipreviousSize;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_12_AddN
