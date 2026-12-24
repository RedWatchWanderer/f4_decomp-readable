// Functions of bscore/CompactingStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x141b180c0
namespace ns_CompactingStore_Store_NewStoreBlock {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

enum
{
    MEM_COMMIT = 0x1000,
    PAGE_READWRITE = 0x04,
};

namespace CompactingStore
{
    struct FreeBlock;
    struct BlockHeader;

    // The handle record of one stored allocation; free records are chained through the same slot.
    struct StoreBlock
    {
        union
        {
            void* pAddress;
            StoreBlock* pNext;
        };
        volatile unsigned int uiAccessFlags;
    };

    struct BSNonReentrantSpinLock
    {
        volatile long iLock;
    };

    class Store
    {
    public:
        StoreBlock* NewStoreBlock();


        void* pVTable;
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
    };

    // src: PC_PDB_2019 0x141b180c0
    // Takes a block record from the free list, or carves one from the record area that grows down from the
    // top of the store, committing another 64 KB page of it when it runs out.
    StoreBlock* Store::NewStoreBlock()
    {
        StoreBlock* pBlock = pFreeStoreBlockList;
        if (pBlock)
        {
            pFreeStoreBlockList = pBlock->pNext;
        }
        else if (pNextStoreBlock > pStoreBlockMin)
        {
            pBlock = pNextStoreBlock;
            pNextStoreBlock = pBlock - 1;
        }
        else
        {
            char* pCommit = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStoreBlockMin) - 0x10000) & 0xFFFF0000u);
            if (pCommit >= pAllocEnd && VirtualAlloc(pCommit, 0x10000, MEM_COMMIT, PAGE_READWRITE))
            {
                pStoreBlockMin -= pStoreBlockMin - reinterpret_cast<StoreBlock*>(pCommit);
                pBlock = pNextStoreBlock;
                pNextStoreBlock = pBlock - 1;
            }
        }
        if (pBlock)
            pBlock->pNext = 0;
        return pBlock;
    }
}
}   // namespace ns_CompactingStore_Store_NewStoreBlock

// @f4 0x141b181b0
namespace ns_CompactingStore_Store_AddPages {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long type, unsigned long protect);

namespace CompactingStore {

struct BlockHeader
{
    uint64_t uiSizeAndFlags;        // 0x00
};

struct FreeBlock : BlockHeader
{
    FreeBlock* pLeft;               // 0x08
    FreeBlock* pRight;              // 0x10
};

struct StoreBlock;

class Store
{
public:
    FreeBlock* AddPages(uint64_t auiAmount);

    virtual void Slot0();
    char pad08[8];
    void* pAllocBase;               // 0x10
    void* pAllocEndMin;             // 0x18
    void* pAllocEnd;                // 0x20
    void* pStoreEnd;                // 0x28
    BlockHeader* pLastBlock;        // 0x30
    char pad38[0x258 - 0x38];
    StoreBlock* pStoreBlockMin;     // 0x258
    char pad260[0x288 - 0x260];
    uint64_t uiFree;                // 0x288

private:
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize);
};

// src: PC_PDB_2019 0x141b181b0
FreeBlock* Store::AddPages(uint64_t auiAmount)
{
    FreeBlock* result = 0;
    BlockHeader* last = pLastBlock;
    bool lastIsFree = last && !(last->uiSizeAndFlags & 1);
    char* allocEnd = (char*)pAllocEnd;
    char* start = lastIsFree ? (char*)last : allocEnd;
    uint64_t limit = (uint64_t)pStoreBlockMin & 0xffff0000;
    char* newEnd = (char*)(((uint64_t)(start + auiAmount + 0x10017)) & 0xffff0000);
    uint64_t size = newEnd - allocEnd;
    if ((uint64_t)newEnd <= limit)
    {
        if (VirtualAlloc(allocEnd, size, 0x1000, 4))
        {
            BlockHeader* block = (BlockHeader*)start;
            if (lastIsFree)
                RemoveFreeBlock(block, block->uiSizeAndFlags);
            else
                pLastBlock = block;
            pAllocEnd = newEnd;
            block->uiSizeAndFlags = (uint32_t)(newEnd - start);
            result = (FreeBlock*)block;
            uiFree += size;
        }
    }
    return result;
}

}
}   // namespace ns_CompactingStore_Store_AddPages

// @f4 0x141b18290
namespace ns_CompactingStore_Store_DeallocateBlock {
struct BlockHeader
{
    union {
        uint32_t size;
        uint64_t aligned;
    };
    BlockHeader* prev;
    BlockHeader* next;
};

struct Handle
{
    uint8_t* userData;
    uint32_t marker;
    uint32_t unk0c;
};

struct Manager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BlockHeader* freeLists[66];
    BlockHeader* overflowList;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    Handle* pendingHead;
    uint64_t unk270;
    uint64_t availableBytes;
    uint32_t activeCount;
    uint32_t unk284;
    uint64_t allocatedBytes;
    uint32_t freeCount;
    uint32_t lastCounter;
};

void CompactingStore_Store_MergeFrom(Manager* manager);
void CompactingStore_Store_TryDecommit(Manager* manager);

void CompactingStore_Store_DeallocateBlock(Manager* manager, void* unused1, void* unused2, Handle* handle)
{
    if (!handle)
        return;

    uint8_t* userData = handle->userData;
    BlockHeader* header = (BlockHeader*)((uint64_t*)userData - 2);
    uint32_t size = header->size & 0xfffffffc;
    uint32_t units = (uint32_t)(((uint64_t)size + 7) / 8);
    header->aligned = size;
    manager->allocatedBytes += size;
    uint32_t index = units - 1;

    BlockHeader** bucket;
    if (index < 66)
        bucket = &manager->freeLists[index];
    else
        bucket = &manager->overflowList;

    if (*bucket) {
        header->next = *bucket;
        header->prev = (*bucket)->prev;
        (*bucket)->prev->next = header;
        (*bucket)->prev = header;
    } else {
        header->prev = header;
        header->next = header;
    }
    *bucket = header;

    ++manager->freeCount;
    manager->availableBytes -= size;
    --manager->activeCount;
    CompactingStore_Store_MergeFrom(manager);
    CompactingStore_Store_TryDecommit(manager);

    handle->marker = 0xffffffff;
    handle->userData = (uint8_t*)manager->pendingHead;
    manager->pendingHead = handle;
    manager->lastCounter = 0;
}
}   // namespace ns_CompactingStore_Store_DeallocateBlock

// @f4 0x141b18380
namespace ns_CompactingStore_Store_RemoveFreeBlock {
// src: reasoned
namespace CompactingStore {
struct FreeBlock {
    unsigned __int64 uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;
};
struct BlockHeader { unsigned __int64 uiSize; };
class Store {
public:
    char pad0[56];
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    char pad1[56];
    unsigned int uiNumFreeBlocks;
    void RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize);
};
}

void CompactingStore::Store::RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize) {
    FreeBlock* pBlock = (FreeBlock*)apFreeBlock;
    unsigned int idx = (unsigned int)((auiSize + 7) >> 3) - 1;
    FreeBlock** ppHead;
    if (idx < 66)
        ppHead = &pSmallFreeA[idx];
    else
        ppHead = &pCurrentFree;
    if (pBlock->pNext == pBlock) {
        *ppHead = 0;
    } else {
        pBlock->pNext->pPrev = pBlock->pPrev;
        pBlock->pPrev->pNext = pBlock->pNext;
        if (*ppHead == pBlock)
            *ppHead = pBlock->pNext;
        pBlock->pNext = (FreeBlock*)0xdecafbad;
        pBlock->pPrev = (FreeBlock*)0xdecafbad;
    }
    --uiNumFreeBlocks;
    if (pBlock == pNextMerge)
        pNextMerge = pCurrentFree;
}
}   // namespace ns_CompactingStore_Store_RemoveFreeBlock

// @f4 0x141b18410
namespace ns_CompactingStore_Store_InsertFreeBlock {
struct FreeNode {
    void* unk0;
    FreeNode* prev;
    FreeNode* next;
};

struct FreeBins {
    char unk0[0x38];
    FreeNode* bins[0x42];
    FreeNode* largeBin;
    char unk250[0x40];
    unsigned int count;
};

void __fastcall fn_141b18410(FreeBins* self, FreeNode* node, unsigned long long size) {
    unsigned long long idx = (size + 7) >> 3;
    unsigned int b = (unsigned int)idx - 1;
    FreeNode** headPtr = (b < 0x42) ? &self->bins[b] : &self->largeBin;
    FreeNode* head = *headPtr;
    if (head) {
        node->next = head;
        node->prev = (*headPtr)->prev;
        (*headPtr)->prev->next = node;
        (*headPtr)->prev = node;
        *headPtr = node;
        ++self->count;
    } else {
        node->prev = node;
        node->next = node;
        *headPtr = node;
        ++self->count;
    }
}
}   // namespace ns_CompactingStore_Store_InsertFreeBlock

// @f4 0x141b18620
namespace ns_CompactingStore_Store_EndBatchDeallocate {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

void CompactingStore_Store_ProcessBatchDeallocate(void* store);

struct Store {
    char unk000[0x298];
    unsigned long tlsIndex;  // 298
};

// src: Windows import (TlsSetValue); CompactingStore_Store_ProcessBatchDeallocate, then clears this thread slot. Name unknown.
int CompactingStore_Store_EndBatchDeallocate(Store* store)
{
    CompactingStore_Store_ProcessBatchDeallocate(store);
    return TlsSetValue(store->tlsIndex, 0);
}
}   // namespace ns_CompactingStore_Store_EndBatchDeallocate

// @f4 0x141b18670
namespace ns_CompactingStore_Store_GetBestScoredBlockFromList {
namespace CompactingStore
{
    struct FreeBlock
    {
        unsigned __int64 uiSize;
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Store
    {
    public:
        FreeBlock* GetBestScoredBlockFromList(
            FreeBlock* apList,
            unsigned int auiSize,
            unsigned int auiAlignment,
            unsigned int auiAlignPadMask,
            unsigned int auiAlignMask,
            unsigned __int64& aruiResultAddr,
            unsigned __int64& aruiEndAddr,
            unsigned __int64& aruiTrailerAddr,
            unsigned __int64& aruiLeaderSize,
            unsigned __int64& aruiBlockToUseSize);
    };
}

// src: PC_PDB_2019 0x141b18670
CompactingStore::FreeBlock* CompactingStore::Store::GetBestScoredBlockFromList(
    CompactingStore::FreeBlock* apList,
    unsigned int auiSize,
    unsigned int auiAlignment,
    unsigned int auiAlignPadMask,
    unsigned int auiAlignMask,
    unsigned __int64& aruiResultAddr,
    unsigned __int64& aruiEndAddr,
    unsigned __int64& aruiTrailerAddr,
    unsigned __int64& aruiLeaderSize,
    unsigned __int64& aruiBlockToUseSize)
{
    FreeBlock* best = 0;

    if (apList != 0)
    {
        unsigned __int64 bestStart = 0, bestLeader = 0, bestAligned = 0, bestEnd = 0, bestScore = 0;
        unsigned int score = auiSize;
        unsigned __int64 maxScore = 0xffffffff;

        FreeBlock* node = apList;
        do
        {
            unsigned __int64 start = node->uiSize;
            unsigned int aligned = ((unsigned int)node + (auiAlignPadMask + 0x10)) & auiAlignMask;
            unsigned __int64 blockEnd = start + (unsigned __int64)node;
            aligned -= 0x10;
            unsigned __int64 leader = (unsigned __int64)aligned - (unsigned __int64)node;
            if (leader - 1 <= 0x17)
            {
                aligned += auiAlignment;
                leader += auiAlignment;
            }
            score += aligned;
            if (score <= blockEnd && (leader - score + blockEnd) < maxScore)
            {
                best = node;
                bestStart = start;
                bestLeader = leader;
                bestAligned = aligned;
                bestEnd = blockEnd;
                bestScore = score;
            }
            node = node->pRight;
            score = auiSize;
        } while (node != apList);

        aruiBlockToUseSize = bestStart;
        aruiLeaderSize = bestLeader;
        aruiResultAddr = bestAligned;
        aruiEndAddr = bestEnd;
        aruiTrailerAddr = bestScore;
    }

    return best;
}
}   // namespace ns_CompactingStore_Store_GetBestScoredBlockFromList

// @f4 0x141b187a0
namespace ns_CompactingStore_Store_MergeFrom {
namespace CompactingStore {
struct BlockHeader;
struct StoreBlock;
struct FreeBlock {
    size_t uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;

    FreeBlock* Advance(size_t count) {
        return reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(this) + count);
    }
};
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};
class Store : public IMemoryStoreBase {
    void* Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    FreeBlock* pAllocEnd;
    void* pStoreEnd;
    FreeBlock* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned CurrentThread;
    unsigned __int64 uiAllocated;
    unsigned uiNumAllocatedBlocks;
    unsigned __int64 uiFree;
    unsigned uiNumFreeBlocks;

    __forceinline FreeBlock*& FreeList(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? pSmallFreeA[index] : pCurrentFree;
    }
    __forceinline void RemoveFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (block->pNext == block)
            head = 0;
        else {
            block->pNext->pPrev = block->pPrev;
            block->pPrev->pNext = block->pNext;
            if (head == block)
                head = block->pNext;
            block->pPrev = block->pNext = reinterpret_cast<FreeBlock*>(0xdecafbadU);
        }
        if (block == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }
    __forceinline void AddFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (head) {
            block->pNext = head;
            block->pPrev = head->pPrev;
            head->pPrev->pNext = block;
            head->pPrev = block;
        } else {
            block->pNext = block->pPrev = block;
        }
        head = block;
        ++uiNumFreeBlocks;
    }
    size_t MergeFrom(FreeBlock* apFreeBlock);
};

// src: PC_PDB_2019 0x141b187a0
size_t Store::MergeFrom(FreeBlock* apFreeBlock)
{
    size_t size = apFreeBlock->uiSize;
    FreeBlock* last = apFreeBlock;
    FreeBlock* adjacent = apFreeBlock->Advance(size);
    size_t length;
    if (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1)) {
        RemoveFree(apFreeBlock, size);
        do {
            last = adjacent;
            RemoveFree(adjacent, length);
            size += length;
            adjacent = adjacent->Advance(length);
        } while (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1));
        apFreeBlock->uiSize = size;
        AddFree(apFreeBlock, size);
    }
    if (last == pLastBlock)
        pLastBlock = apFreeBlock;
    return size;
}
}
}   // namespace ns_CompactingStore_Store_MergeFrom

// @f4 0x141b18980
namespace ns_CompactingStore_Store_PushFree {
class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore
{
struct BlockHeader
{
    uint64_t uiUnknown00;  // meaning unknown
};

struct FreeBlock : public BlockHeader
{
    FreeBlock* pLeft;
    FreeBlock* pRight;
};

// the block's owner, held through the handle: the data pointer, then flags
// (bits 23..30 alignment mask, bit 31 locked while the data moves)
struct StoreBlock
{
    void* pUnknown00;  // meaning unknown
    unsigned int uiUnknown08;  // meaning unknown
};

// Allocated block header (reasoned name), followed by its payload.
struct AllocatedBlock : public BlockHeader
{
    StoreBlock* pUnknown08;  // meaning unknown
};

// kept in the last qword of a block flagged 2
class MoveCallback
{
public:
    virtual void UnknownVirtual00(void* apDest, void* apSource, uint64_t auiSize);
};

// @f4-second-body 0x141b19660
inline void ExecuteMove(void* apDest, void* apSource, uint64_t auiHeader)
{
    size_t uiDataSize = (auiHeader & ~3u) - sizeof(AllocatedBlock);
    if (auiHeader & 2)
    {
        size_t uiMoveSize = uiDataSize - sizeof(MoveCallback*);
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSource + uiMoveSize);
        pCallback->UnknownVirtual00(apDest, apSource, uiMoveSize);
        *(MoveCallback**)((char*)apDest + uiMoveSize) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiDataSize, apSource, uiDataSize);
    }
}

// src: PC_PDB_2019 (CompactingStore::Store)
class Store : public IMemoryStoreBase
{
private:
    // @f4-second-body 0x141b18380
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (pBlock->pRight == pBlock)
        {
            rpList = 0;
        }
        else
        {
            pBlock->pRight->pLeft = pBlock->pLeft;
            pBlock->pLeft->pRight = pBlock->pRight;
            if (rpList == pBlock)
                rpList = pBlock->pRight;
            pBlock->pRight = (FreeBlock*)0xdecafbad;
            pBlock->pLeft = (FreeBlock*)0xdecafbad;
        }
        if (apBlock == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }

    // @f4-second-body 0x141b18410
    void InsertFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (rpList)
        {
            pBlock->pRight = rpList;
            pBlock->pLeft = rpList->pLeft;
            rpList->pLeft->pRight = pBlock;
            rpList->pLeft = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
        else
        {
            pBlock->pLeft = pBlock;
            pBlock->pRight = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
    }

    uint64_t PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad);

public:
    BSNonReentrantSpinLock Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    BlockHeader* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned int CurrentThread;
    uint64_t uiAllocated;
    unsigned int uiNumAllocatedBlocks;
    uint64_t uiFree;
    unsigned int uiNumFreeBlocks;
};

// src: PC_PDB_2019 0x141b18980
uint64_t Store::PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad)
{
    FreeBlock* pBlock = arpFreeBlock;
    uint64_t uiSize = pBlock->uiUnknown00;
    unsigned int uiPasses = abAllowAlignPad + 1;
    uint64_t uiHeader = 0;
    bool bAlignPad = false;
    for (;;)
    {
        BlockHeader* pNext = (BlockHeader*)((char*)pBlock + uiSize);
        bool bContinue;
        if (pNext < pAllocEnd)
        {
            do
            {
                bContinue = false;
                uiHeader = pNext->uiUnknown00;
                if (uiHeader & 1)
                {
                    StoreBlock* pStoreBlock = static_cast<AllocatedBlock*>(pNext)->pUnknown08;
                    uint64_t uiRemaining = uiSize;
                    unsigned int uiFlags = pStoreBlock->uiUnknown08 & 0x7f800000;
                    unsigned int uiAlignMask = uiFlags >> 23;
                    unsigned int uiAlign = uiAlignMask + 1;
                    AllocatedBlock* pNewHeader = (AllocatedBlock*)(((uint64_t)pBlock + sizeof(AllocatedBlock) + uiAlignMask) & (0 - uiAlign)) - 1;
                    uint64_t uiNewSize = (char*)pNewHeader - (char*)pBlock;
                    bool bFits;
                    if (bAlignPad)
                    {
                        if (uiNewSize == 0)
                        {
                            bFits = true;
                        }
                        else
                        {
                            if (uiNewSize < sizeof(FreeBlock))
                            {
                                uiNewSize += uiAlign;
                                pNewHeader = (AllocatedBlock*)((char*)pNewHeader + uiAlign);
                            }
                            uiRemaining -= uiNewSize;
                            bFits = uiRemaining <= uiSize && uiRemaining >= sizeof(FreeBlock);
                        }
                    }
                    else
                    {
                        bFits = uiNewSize == 0;
                    }
                    if (bFits && _InterlockedCompareExchange((long*)&pStoreBlock->uiUnknown08, uiFlags | 0x80000000, uiFlags) == (long)uiFlags)
                    {
                        FreeBlock* pNewBlock = 0;
                        char* pNewData = (char*)pNewHeader + sizeof(AllocatedBlock);
                        RemoveFreeBlock(pBlock, uiSize);
                        if (uiNewSize)
                        {
                            pBlock->uiUnknown00 = uiNewSize;
                            InsertFreeBlock(pBlock, uiNewSize);
                            pNewBlock = pBlock;
                            uiSize = uiRemaining;
                        }
                        _mm_mfence();
                        ExecuteMove(pNewData, static_cast<AllocatedBlock*>(pNext) + 1, uiHeader);
                        uint64_t uiBlockSize = uiHeader & ~3u;
                        pNewHeader->pUnknown08 = pStoreBlock;
                        pNewHeader->uiUnknown00 = uiHeader;
                        pStoreBlock->pUnknown00 = pNewData;
                        pBlock = (FreeBlock*)((char*)pNewHeader + uiBlockSize);
                        pBlock->uiUnknown00 = uiSize;
                        InsertFreeBlock(pBlock, uiSize);
                        _mm_mfence();
                        pStoreBlock->uiUnknown08 = uiFlags;
                        if (pNext == pLastBlock)
                            pLastBlock = pBlock;
                        if (uiNewSize > uiSize)
                        {
                            pBlock = pNewBlock;
                            pNext = pNewHeader;
                        }
                        else
                        {
                            bContinue = true;
                            pNext = (BlockHeader*)((char*)pBlock + uiSize);
                            uiHeader = 0;
                        }
                    }
                }
            } while (pNext < pAllocEnd && bContinue);
        }
        if (--uiPasses == 0 || !(uiHeader & 1))
            break;
        bAlignPad = true;
    }
    arpFreeBlock = pBlock;
    return uiHeader;
}
} // namespace CompactingStore
}   // namespace ns_CompactingStore_Store_PushFree

// @f4 0x141b18cd0
namespace ns_CompactingStore_Store_UpdateFree {
namespace CompactingStore
{
    const unsigned int BLOCK_ALLOCATED = 1;
    const unsigned int BLOCK_HAS_MOVER = 2;
    const unsigned int BLOCK_SIZE_MASK = 0xFFFFFFFC;
    const unsigned int ACCESS_ALIGN_MASK = 0x7F800000;
    const unsigned int ACCESS_ALIGN_SHIFT = 23;
    const unsigned int ACCESS_LOCKED = 0x80000000;

    struct StoreBlock
    {
        void* pAddress;
        volatile unsigned int uiAccessFlags;
    };

    struct BlockHeader
    {
        unsigned __int64 uiSize;
    };

    struct AllocatedBlock : public BlockHeader
    {
        StoreBlock* pOwner;
    };

    struct FreeBlock : public BlockHeader
    {
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Mover
    {
    public:
        virtual void Move(void* apDest, const void* apSource, unsigned __int64 auiSize) = 0;
    };

    class Store
    {
    public:
        unsigned __int64 UpdateFree(FreeBlock*& arpFreeBlock);

    private:
        void RemoveFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        void InsertFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        unsigned __int64 PushFree(FreeBlock*& arpFreeBlock, bool abMerge);

        void* pVTable;
        void* Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
    };

    static __forceinline BlockHeader* NextBlock(BlockHeader* apBlock, unsigned __int64 auiHeader)
    {
        return reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(apBlock) + (auiHeader & BLOCK_SIZE_MASK));
    }

    // src: PC_PDB_2019 0x141b18cd0
    unsigned __int64 Store::UpdateFree(FreeBlock*& arpFreeBlock)
    {
        FreeBlock* pFree = arpFreeBlock;
        unsigned int uiFreeSize = static_cast<unsigned int>(pFree->uiSize & BLOCK_SIZE_MASK);
        BlockHeader* pNext = reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(pFree) + uiFreeSize);
        BlockHeader* pBlock = NextBlock(pNext, pNext->uiSize);
        BlockHeader* pFound = 0;
        unsigned __int64 uiFoundSize = 0;

        if (pBlock < pAllocEnd)
        {
            do
            {
                unsigned __int64 uiHeader = pBlock->uiSize;
                if (uiHeader & BLOCK_ALLOCATED)
                {
                    StoreBlock* pOwner = static_cast<AllocatedBlock*>(pBlock)->pOwner;
                    unsigned int uiAccess = pOwner->uiAccessFlags & ACCESS_ALIGN_MASK;
                    unsigned int uiAlign = uiAccess >> ACCESS_ALIGN_SHIFT;
                    AllocatedBlock* pMoved = reinterpret_cast<AllocatedBlock*>(
                        ((reinterpret_cast<unsigned __int64>(reinterpret_cast<AllocatedBlock*>(pFree) + 1) + uiAlign) &
                         (0xFFFFFFFF - uiAlign)) -
                        sizeof(AllocatedBlock));
                    if (pMoved == static_cast<BlockHeader*>(pFree))
                    {
                        unsigned int uiRemaining = uiFreeSize - (static_cast<unsigned int>(uiHeader) & BLOCK_SIZE_MASK);
                        if (uiRemaining <= uiFreeSize && (uiRemaining == 0 || uiRemaining >= sizeof(FreeBlock)) &&
                            static_cast<unsigned int>(_InterlockedCompareExchange(
                                reinterpret_cast<long*>(const_cast<unsigned int*>(&pOwner->uiAccessFlags)),
                                static_cast<long>(uiAccess | ACCESS_LOCKED), static_cast<long>(uiAccess))) == uiAccess)
                        {
                            void* pDest = pMoved + 1;
                            RemoveFreeBlock(pFree, uiFreeSize);
                            uiFreeSize = uiRemaining;
                            _mm_mfence();

                            unsigned __int64 uiBlockSize = uiHeader & BLOCK_SIZE_MASK;
                            unsigned __int64 uiDataSize = uiBlockSize - sizeof(AllocatedBlock);
                            if (uiHeader & BLOCK_HAS_MOVER)
                            {
                                unsigned __int64 uiMoveSize = uiDataSize - sizeof(Mover*);
                                void* pSource = static_cast<AllocatedBlock*>(pBlock) + 1;
                                Mover* pMover = *reinterpret_cast<Mover**>(static_cast<char*>(pSource) + uiMoveSize);
                                pMover->Move(pDest, pSource, uiMoveSize);
                                *reinterpret_cast<Mover**>(static_cast<char*>(pDest) + uiMoveSize) = pMover;
                            }
                            else
                            {
                                memmove_s(pDest, uiDataSize, static_cast<AllocatedBlock*>(pBlock) + 1, uiDataSize);
                            }
                            pMoved->uiSize = uiHeader;
                            pMoved->pOwner = pOwner;
                            pOwner->pAddress = pDest;

                            pBlock->uiSize = uiBlockSize;
                            InsertFreeBlock(pBlock, uiBlockSize);
                            _mm_mfence();
                            pOwner->uiAccessFlags = uiAccess;

                            if (uiRemaining)
                            {
                                pFree = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pMoved) + uiBlockSize);
                                pFree->uiSize = uiRemaining;
                                InsertFreeBlock(pFree, uiRemaining);
                                FreeBlock* ppushFree = pFree;
                                unsigned __int64 uiPushSize = PushFree(ppushFree, false);
                                if (ppushFree != pFree)
                                {
                                    pFound = ppushFree;
                                    uiFoundSize = uiPushSize;
                                    pFree = 0;
                                }
                            }
                            else
                            {
                                pFree = 0;
                            }
                            if (pBlock < pFound)
                            {
                                pFound = pBlock;
                                uiFoundSize = uiBlockSize;
                            }
                        }
                    }
                }
                else if (!pFound)
                {
                    pFound = pBlock;
                    uiFoundSize = uiHeader;
                }
                pBlock = NextBlock(pBlock, uiHeader);
            } while (pFree && pBlock < pAllocEnd);

            if (!uiFreeSize)
            {
                while (!pFound && pBlock < pAllocEnd)
                {
                    unsigned __int64 uiHeader = pBlock->uiSize;
                    if (!(uiHeader & BLOCK_ALLOCATED))
                    {
                        pFound = pBlock;
                        uiFoundSize = uiHeader;
                    }
                    else
                    {
                        pBlock = NextBlock(pBlock, uiHeader);
                    }
                }
            }
        }
        arpFreeBlock = static_cast<FreeBlock*>(pFound);
        return uiFoundSize;
    }
}
}   // namespace ns_CompactingStore_Store_UpdateFree

// @f4 0x141b18f80
namespace ns_CompactingStore_Store_MergeBlockList {
struct HeapBlock {
    size_t size;
    HeapBlock *previous;
    HeapBlock *next;

    HeapBlock *advance(size_t count) {
        return reinterpret_cast<HeapBlock *>(reinterpret_cast<char *>(this) + count);
    }
};
struct CompactHeap {
    void *heapInfo[4];
    HeapBlock *end;
    void *storage;
    HeapBlock *last;
    HeapBlock *bins[66];
    HeapBlock *large;
    HeapBlock *cursor;
    size_t stats[7];
    unsigned freeCount;

    HeapBlock *&bin(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? bins[index] : large;
    }
    void remove(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (block->next == block)
            head = 0;
        else {
            block->next->previous = block->previous;
            block->previous->next = block->next;
            if (head == block)
                head = block->next;
            block->previous = block->next = reinterpret_cast<HeapBlock *>(0xdecafbadU);
        }
        if (block == cursor)
            cursor = large;
        --freeCount;
    }
    void insert(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (head) {
            block->next = head;
            block->previous = head->previous;
            head->previous->next = block;
            head->previous = block;
        } else {
            block->next = block->previous = block;
        }
        head = block;
        ++freeCount;
    }
    size_t coalesce(HeapBlock *block, HeapBlock *&last) {
        size_t size = block->size;
        last = block;
        HeapBlock *adjacent = block->advance(size);
        size_t length;
        if (adjacent < end && !((length = adjacent->size) & 1)) {
            remove(block, size);
            do {
                last = adjacent;
                remove(adjacent, length);
                size += length;
                adjacent = adjacent->advance(length);
            } while (adjacent < end && !((length = adjacent->size) & 1));
            block->size = size;
            insert(block, size);
        }
        return size;
    }
};

HeapBlock *CompactingStore_Store_MergeBlockList(CompactHeap *heap, HeapBlock *&head, HeapBlock *limit) {
    HeapBlock *result = limit;
    HeapBlock *start = head;
    HeapBlock *block = start;
    while (block) {
        if (block < limit)
            result = block;
        const size_t originalSize = block->size;
        HeapBlock *nextInBin = block->next;
        HeapBlock *last;
        size_t size = heap->coalesce(block, last);
        if (last == heap->last)
            heap->last = block;
        if (size > originalSize) {
            start = block = head;
        } else {
            if (nextInBin == start)
                break;
            block = nextInBin;
        }
    }
    return result;
}
}   // namespace ns_CompactingStore_Store_MergeBlockList

// @f4 0x141b192e0
namespace ns_CompactingStore_Store_QBlockIsValid {
unsigned char CompactingStore_Store_QBlockIsValid(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned char v1020;
    unsigned char v1021;
    unsigned char t1;
    unsigned char t5;
    unsigned char t13;
    unsigned char t23;
    unsigned char t25;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    t1 = (unsigned char)((unsigned char)(v1002) & (unsigned char)1);
    if (t1 != (unsigned char)0) {
        if ((unsigned __int64)((__int64)(a1)) < (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 16)) goto L141b193b5;
        v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        if ((unsigned __int64)((__int64)(a1)) > (unsigned __int64)(v1003)) goto L141b193b5;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 600));
        v1006 = (unsigned int)((unsigned char)(v1004));
        v1007 = (unsigned char)((unsigned char)(v1006) - (unsigned char)(v1005));
        t5 = (unsigned char)(v1007 & (unsigned char)15);
        if (t5 != (unsigned char)0) goto L141b193b5;
        if ((unsigned __int64)(v1004) < (unsigned __int64)(v1005)) goto L141b193b5;
        if ((unsigned __int64)(v1004) >= (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 40)) goto L141b193b5;
        v1008 = (__int64)(*(__int64*)((char*)(v1004)));
        v1009 = (__int64)(v1008 - (__int64)16);
        if (v1009 != (__int64)(a1)) goto L141b193b5;
        v1010 = (unsigned int)((int)(-4));
        v1011 = (__int64)(v1002 & v1010);
        v1012 = (__int64)(v1011 + (__int64)(a1));
        if ((unsigned __int64)(v1012) > (unsigned __int64)(v1003)) goto L141b193b5;
    } else {
        v1013 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
        if ((unsigned __int64)((__int64)(a1)) < (unsigned __int64)(v1013)) goto L141b193b5;
        v1014 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        if ((unsigned __int64)((__int64)(a1)) > (unsigned __int64)(v1014)) goto L141b193b5;
        t13 = (unsigned char)((unsigned char)(v1002) & (unsigned char)3);
        if (t13 != (unsigned char)0) goto L141b193b5;
        if ((unsigned __int64)(v1002) < (unsigned __int64)24) goto L141b193b5;
        if ((unsigned __int64)(v1002) > (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 648)) goto L141b193b5;
        v1015 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
        if ((unsigned __int64)(v1015) < (unsigned __int64)(v1013)) goto L141b193b5;
        if ((unsigned __int64)(v1015) > (unsigned __int64)(v1014)) goto L141b193b5;
        v1016 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
        if ((unsigned __int64)(v1016) < (unsigned __int64)(v1013)) goto L141b193b5;
        if ((unsigned __int64)(v1016) > (unsigned __int64)(v1014)) goto L141b193b5;
        if ((__int64)*(__int64*)((char*)(v1015) + 8) != (__int64)(a1)) goto L141b193b5;
        if ((__int64)*(__int64*)((char*)(v1016) + 16) != (__int64)(a1)) goto L141b193b5;
        t23 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1016)) & (unsigned char)1);
        if (t23 != (unsigned char)0) goto L141b193b5;
        t25 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1015)) & (unsigned char)1);
        if (t25 != (unsigned char)0) goto L141b193b5;
        v1017 = (unsigned int)((int)(-4));
        v1018 = (__int64)(v1002 & v1017);
        v1019 = (__int64)(v1018 + (__int64)(a1));
        if ((unsigned __int64)(v1019) > (unsigned __int64)(v1014)) goto L141b193b5;
    }
    v1020 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1020);
    L141b193b5:;
    v1021 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1021);
}
}   // namespace ns_CompactingStore_Store_QBlockIsValid

// @f4 0x141b193c0
namespace ns_CompactingStore_Store_QNextBlockIsValid {
// src: reasoned (a heap block: its size in the header word, the low two bits are flags)
struct Block
{
    uint32_t sizeAndFlags; // 0x00
};

// src: reasoned
struct Heap
{
    bool CompactingStore_Store_QNextBlockIsValid(Block* block);
    bool CompactingStore_Store_QBlockIsValid(Block* block);

    uint8_t          unk00[0x20];
    Block* end; // 0x20
};

// Whether the block after this one is the end of the heap, or passes the check.
bool Heap::CompactingStore_Store_QNextBlockIsValid(Block* block)
{
    Block* next = reinterpret_cast<Block*>(reinterpret_cast<uint8_t*>(block) + (block->sizeAndFlags & ~3u));
    if (next == end || CompactingStore_Store_QBlockIsValid(next))
        return true;
    return false;
}
}   // namespace ns_CompactingStore_Store_QNextBlockIsValid

// @f4 0x141b19420
namespace ns_CompactingStore_Store_ValidateBlocks {
struct IMemoryStoreBase {
    uint8_t pad00[8];
};

struct BSNonReentrantSpinLock {
    uint8_t pad00[8];
};

struct CompactingStoreBlockHeader {
    uint64_t size;
    uint64_t prev;
    uint64_t next;
};

struct CompactingStoreFreeBlock {
    uint64_t fields[3];
};

struct CompactingStoreStoreBlock {
    uint64_t fields[3];
};

struct CompactingStoreStore {
    IMemoryStoreBase base;
    BSNonReentrantSpinLock Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    CompactingStoreBlockHeader* pLastBlock;
    CompactingStoreFreeBlock* pSmallFreeA[66];
    CompactingStoreFreeBlock* pCurrentFree;
    CompactingStoreFreeBlock* pNextMerge;
    CompactingStoreStoreBlock* pStoreBlockMin;
    CompactingStoreStoreBlock* pNextStoreBlock;
    CompactingStoreStoreBlock* pFreeStoreBlockList;
    uint32_t CurrentThread;
    uint32_t pad274;
    uint64_t uiAllocated;
    uint32_t uiNumAllocatedBlocks;
    uint32_t pad284;
    uint64_t uiFree;
    uint32_t uiNumFreeBlocks;
    uint32_t uiCompacted;
    uint32_t uiBatchDeallocateTlsSlot;
};

namespace CompactingStore {

class Store {
public:
    void ValidateBlocks() const;
};

}

extern const char string_1907[];

int BSprintf(const char* format, ...);

// src: PC_PDB_2019 0x141b19420
void CompactingStore::Store::ValidateBlocks() const
{
    const CompactingStoreStore* store = (const CompactingStoreStore*)this;

    CompactingStoreBlockHeader* current = (CompactingStoreBlockHeader*)store->pAllocBase;
    CompactingStoreBlockHeader* end = (CompactingStoreBlockHeader*)store->pAllocEnd;
    CompactingStoreBlockHeader* previous = 0;
    uint64_t alignMask = 0xfffffffcu;

    while (current < end) {
        uint64_t size = current->size;
        bool valid;

        if (size & 1) {
            uint64_t owner;
            uint64_t base;
            valid = (uint8_t*)current >= store->pAllocBase
                 && (uint8_t*)current <= store->pAllocEnd
                 && ((owner = (uint64_t)current->prev, base = (uint64_t)store->pStoreBlockMin),
                     (((uint8_t)(owner - base)) & 0xf) == 0)
                 && owner >= base
                 && owner < (uint64_t)store->pStoreEnd
                 && ((CompactingStoreBlockHeader*)owner)->size - 0x10 == (uint64_t)current
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }
        else {
            valid = (uint8_t*)current >= store->pAllocBase
                 && (uint8_t*)current <= store->pAllocEnd
                 && (size & 3) == 0
                 && size >= 0x18
                 && size <= store->uiFree
                 && current->next >= (uint64_t)store->pAllocBase
                 && current->next <= (uint64_t)store->pAllocEnd
                 && current->prev >= (uint64_t)store->pAllocBase
                 && current->prev <= (uint64_t)store->pAllocEnd
                 && ((CompactingStoreBlockHeader*)current->next)->prev == (uint64_t)current
                 && ((CompactingStoreBlockHeader*)current->prev)->next == (uint64_t)current
                 && (((CompactingStoreBlockHeader*)current->prev)->size & 1) == 0
                 && (((CompactingStoreBlockHeader*)current->next)->size & 1) == 0
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }

        if (!valid)
            BSprintf(string_1907, current, previous);

        size &= alignMask;
        previous = current;
        current = (CompactingStoreBlockHeader*)((uint8_t*)current + size);
    }
}
}   // namespace ns_CompactingStore_Store_ValidateBlocks

// @f4 0x141b19570
namespace ns_CompactingStore_BatchDeallocateOperation_ctor {
// src: PC_PDB_2019 0x141b19570

// Base allocator whose constructor is shared with the other arena types.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* arenaStorage;  // +0x00
};

class CompactingStore;
class IMemoryTracker;

// The handle arena kept by a batch-deallocate operation.  Its fields form a
// small intrusive list headed by the node at offset eight.
class BatchDeallocateHandleArena : public BSTObjectArenaScrapAllocBase {
public:
    BatchDeallocateHandleArena()
        : node(nullptr),
          head(&node),
          tail(nullptr),
          field20(nullptr),
          field28(nullptr),
          field30(nullptr),
          count(0) {}

    void* node;         // +0x08
    void* head;         // +0x10
    void* tail;         // +0x18
    void* field20;      // +0x20
    void* field28;      // +0x28
    void* field30;      // +0x30
    uint32_t count;     // +0x38
};

class CompactingStore {
public:
    class BatchDeallocateOperation {
    public:
        BatchDeallocateOperation();  // src: PC_PDB_2019 0x141b19570

        BatchDeallocateHandleArena HandleArena;  // +0x00
        CompactingStore* pStore;                 // +0x40
        IMemoryTracker* pTrack;                  // +0x48
        bool bTrack;                             // +0x50
    };
};

CompactingStore::BatchDeallocateOperation::BatchDeallocateOperation()
    : HandleArena(), pStore(nullptr), pTrack(nullptr), bTrack(false) {}
}   // namespace ns_CompactingStore_BatchDeallocateOperation_ctor

// @f4 0x141b195c0
namespace ns_CompactingStore_BatchDeallocateOperation_dtor {
// Kernel32 thread-local slot store (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct ThreadRecord;

// Registry of threads: the thread-local slot that points at the calling thread's record.
struct ThreadRegistry
{
    uint8_t unk000[0x298];
    unsigned long tlsSlot;  // 0x298
};

// Per-thread record linked to its registry.
struct ThreadRecord
{
    uint8_t unk00[0x40];
    ThreadRegistry* registry;  // 0x40

    void CompactingStore_BatchDeallocateOperation_dtor();
};

void CompactingStore_Store_ProcessBatchDeallocate(ThreadRegistry* registry, ThreadRecord* record);
void BSTObjectArena_dtor_CompactingStore(ThreadRecord* record);

// Unregisters the record from its registry and clears the thread's slot, then finishes the teardown.
void ThreadRecord::CompactingStore_BatchDeallocateOperation_dtor()
{
    ThreadRegistry* owner = registry;
    if (owner)
    {
        CompactingStore_Store_ProcessBatchDeallocate(owner, this);
        TlsSetValue(owner->tlsSlot, 0);
    }
    BSTObjectArena_dtor_CompactingStore(this);
}
}   // namespace ns_CompactingStore_BatchDeallocateOperation_dtor

// @f4 0x141b19660
namespace ns_CompactingStore_ExecuteMove {
// src: PC_PDB_2019 0x141b19660
// Moves one compacting-store allocation. The size word carries flags in its low two bits; the block has a 16-byte
// header. Blocks with a move callback (flag 2) keep the callback pointer in their last 8 bytes: the callback moves the
// payload and the pointer is carried over to the new place. Plain blocks are moved with memmove_s.

namespace CompactingStore
{
    // src: RTTI (CompactingStore::MoveCallback)
    class MoveCallback
    {
    public:
        virtual void Move(void* apDest, void* apSrc, size_t auiSize) = 0;
        virtual ~MoveCallback();
    };

    void ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags);
}

void CompactingStore::ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags)
{
    size_t uiSize = (auiSizeFlags & ~3u) - 0x10;
    if (auiSizeFlags & 2)
    {
        size_t uiPayload = uiSize - 8;
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSrc + uiPayload);
        pCallback->Move(apDest, apSrc, uiPayload);
        *(MoveCallback**)((char*)apDest + uiPayload) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiSize, apSrc, uiSize);
    }
}
}   // namespace ns_CompactingStore_ExecuteMove

// @f4 0x141b196d0
namespace ns_BSTObjectArena_ctor_CompactingStore {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_CompactingStore(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_CompactingStore

// @f4 0x141b197a0
namespace ns_BSTObjectArena_dtor_CompactingStore {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* ptr;

    ~Item() {
        ptr = NULL;
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Clears queued pointer slots and frees all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_CompactingStore

// @f4 0x141b19970
namespace ns_CompactingStore_NoopMoveCallback_operator_call {
// Does nothing (an empty override or callback).
void CompactingStore_NoopMoveCallback_operator_call()
{
}
}   // namespace ns_CompactingStore_NoopMoveCallback_operator_call

// @f4 0x141b19980
namespace ns_CompactingStore_HandleType_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" Cls* CompactingStore_HandleType_scalar_deleting_dtor(Cls* self, uint8_t flags)
{
    self->ptr = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CompactingStore_HandleType_scalar_deleting_dtor

// @f4 0x141b199d0
namespace ns_CompactingStore_MoveCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CompactingStore_MoveCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CompactingStore_MoveCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = CompactingStore_MoveCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CompactingStore_MoveCallback_scalar_deleting_dtor

// @f4 0x141b19a20
namespace ns_CompactingStore_NoopMoveCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CompactingStore_MoveCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CompactingStore_NoopMoveCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = CompactingStore_MoveCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CompactingStore_NoopMoveCallback_scalar_deleting_dtor

// @f4 0x141b19a70
namespace ns_CompactingStore_Store_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class StoreBase;
void IMemoryStoreBase_dtor(StoreBase* store) throw();

// The base of the store.  Its own destructor is out of line in the game; here it is the one call.
class __declspec(novtable) StoreBase {
public:
    virtual ~StoreBase() throw() { IMemoryStoreBase_dtor(this); }

    uint64_t unk08;
};

class CompactingStore {
public:
    // The memory store behind a compacting heap: one reserved address range and a thread-local slot.  src: RTTI
    class Store : public StoreBase {
    public:
        enum { ReleaseRange = 0x8000 };

        Store();

        // Gives back the address range and the thread-local slot.
        virtual ~Store() throw()
        {
            VirtualFree(range, 0, ReleaseRange);
            TlsFree(tlsIndex);
        }

        void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

        void* range;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
        uint64_t unkF0;
        uint64_t unkF8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
        uint64_t unk138;
        uint64_t unk140;
        uint64_t unk148;
        uint64_t unk150;
        uint64_t unk158;
        uint64_t unk160;
        uint64_t unk168;
        uint64_t unk170;
        uint64_t unk178;
        uint64_t unk180;
        uint64_t unk188;
        uint64_t unk190;
        uint64_t unk198;
        uint64_t unk1A0;
        uint64_t unk1A8;
        uint64_t unk1B0;
        uint64_t unk1B8;
        uint64_t unk1C0;
        uint64_t unk1C8;
        uint64_t unk1D0;
        uint64_t unk1D8;
        uint64_t unk1E0;
        uint64_t unk1E8;
        uint64_t unk1F0;
        uint64_t unk1F8;
        uint64_t unk200;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint32_t tlsIndex;
    };
};

// The destructor above is virtual, so deleting a store goes through the function the compiler writes for it:
// destroy, then free when asked to.  That function is the one at this address.  Nothing else in this file uses the
// class, so the template below exists only to have the class's virtual functions emitted; it is not game code.
template <class Tag>
void EmitStore()
{
    CompactingStore::Store store;
}

template void EmitStore<int>();
}   // namespace ns_CompactingStore_Store_scalar_deleting_dtor

// @f4 0x141b19af0
namespace ns_BSTObjectArena_Add_CompactingStore_HandleType {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_CompactingStore(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_CompactingStore_HandleType(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_CompactingStore(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_CompactingStore_HandleType

// @f4 0x141b19b80
namespace ns_BSTObjectArena_Begin_CompactingStore {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_CompactingStore(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_CompactingStore

// @f4 0x141b19bf0
namespace ns_BSTObjectArena_Clear_CompactingStore {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint64 items and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        *curItem = 0;
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_CompactingStore

// @f4 0x141b19d40
namespace ns_BSTObjectArena_ClearFront_CompactingStore {
extern "C" void BSTObjectArena_RemoveHeadPage_CompactingStore(void* self);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t* unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_CompactingStore(Cls* self)
{
    *self->unk30 = 0;
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 = self->unk30 + 1;
    if (self->unk30 >= reinterpret_cast<uint64_t*>(limit)) {
        BSTObjectArena_RemoveHeadPage_CompactingStore(self);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_CompactingStore

// @f4 0x141b19e00
namespace ns_BSTObjectArena_RemoveHeadPage_CompactingStore {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_CompactingStore(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CompactingStore

// @f4 0x141b19e80
namespace ns_BSTObjectArena_Reserve_CompactingStore {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_CompactingStore(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CompactingStore

// @f4 0x142bfd3b0
namespace ns_atexit_CompactingStore_NoopMoveCallback_instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char CompactingStore_MoveCallback_vftable;
extern void* CompactingStore_NoopMoveCallback_instance;

void atexit_CompactingStore_NoopMoveCallback_instance()
{
    CompactingStore_NoopMoveCallback_instance = &CompactingStore_MoveCallback_vftable;
}
}   // namespace ns_atexit_CompactingStore_NoopMoveCallback_instance

// @f4 0x142bfd3c0
namespace ns_atexit_CompactingStore_NullAccessor {
struct Record { unsigned char unknown[8]; volatile long refs; };
extern Record* CompactingStore_NullAccessor;

void atexit_CompactingStore_NullAccessor()
{
    Record* object = CompactingStore_NullAccessor;
    if (object)
        _InterlockedDecrement(&object->refs);
}
}   // namespace ns_atexit_CompactingStore_NullAccessor
