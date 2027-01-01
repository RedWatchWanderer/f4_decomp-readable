// Functions of bscore/ScrapHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/IMemoryStore.h"
#include "types/ScrapHeap.h"

// @f4 0x141b13d90  bscore/ScrapHeap.cpp:677
void ScrapHeap_Allocate(void* a, void* b, uint64_t value);

// Forwards with the value widened.
void ScrapHeap_AllocateAlignImpl(void* a, void* aSize, uint32_t aAlignment)
{
    ScrapHeap_Allocate(a, aSize, aAlignment);
}

// @f4 0x141b13da0  bscore/ScrapHeap.cpp:684
void ScrapHeap_Deallocate(void* heap, void* memory);

// src: modding community (ScrapHeap::Deallocate is ScrapHeap_Deallocate); frees *apBlock from the heap and clears it.
void ScrapHeap_DeallocateAlignImpl(void* heap, void** apBlock)
{
    ScrapHeap_Deallocate(heap, *apBlock);
    *apBlock = 0;
}

// @f4 0x141b13dd0  bscore/ScrapHeap.cpp:669
namespace ns_ScrapHeap_ContainsBlockImpl {
struct ScrapHeap
{
    uint8_t unk00[0x48];
    uint64_t pBaseAddress;
    uint64_t pEndAddress;
};

extern "C" bool ScrapHeap_ContainsBlockImpl(const ScrapHeap* self, uint64_t apBlock)
{
    if (apBlock >= self->pBaseAddress && apBlock <= self->pEndAddress)
    {
        return true;
    }
    return false;
}
}   // namespace ns_ScrapHeap_ContainsBlockImpl

// @f4 0x141b13df0  bscore/ScrapHeap.cpp:193
namespace ns_ScrapHeap_ctor {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

// The memory-store interface ScrapHeap derives from (constructor at 0x141b1dfc0).
class IMemoryStore_ctor_
{
public:
    IMemoryStore_ctor_() throw();
    virtual void Unknown00();
};

struct Block
{
    uint64_t SizeFlags;          // 0x00
    Block* pPrev;       // 0x08
};

// src: RTTI
class ScrapHeap : public IMemoryStore_ctor_
{
public:
    ScrapHeap(size_t maxSize, size_t minCommit);

    virtual void Unknown00();

    void InsertFreeBlock(Block* block) throw();

    void* pSmallBlockA[6];       // 0x08
    void* pFreeList;             // 0x38
    Block* pLastBlock;      // 0x40
    char* pBaseAddress;          // 0x48
    char* pEndAddress;           // 0x50
    char* pCommitEnd;            // 0x58
    size_t ReserveSize;         // 0x60
    size_t MinCommit;           // 0x68
    size_t TotalAllocated;      // 0x70
    uint64_t freeBlocks;        // 0x78
    uint64_t activeBlocks;      // 0x80
    uint32_t PMPBarrier;         // 0x88
};

ScrapHeap::ScrapHeap(size_t aReserveSize, size_t aMinCommit)
    : pFreeList(0), pLastBlock(0), pBaseAddress(0), pEndAddress(0), pCommitEnd(0),
      TotalAllocated(0), freeBlocks(0), activeBlocks(0), PMPBarrier(0)
{
    ReserveSize = (aReserveSize + 0xffff) & 0xffffffffffff0000ULL;
    size_t commit = ((aMinCommit > 0x10000 ? aMinCommit : 0x10000) + 0xffff) & 0xffffffffffff0000ULL;
    MinCommit = ReserveSize < commit ? ReserveSize : commit;
    memset(pSmallBlockA, 0, sizeof(pSmallBlockA));
    pBaseAddress = (char*)VirtualAlloc(0, ReserveSize, 0x2000, 4);
    if (VirtualAlloc(pBaseAddress, MinCommit, 0x1000, 4))
    {
        pLastBlock = (Block*)pBaseAddress;
        pCommitEnd = pBaseAddress + MinCommit;
        pEndAddress = pBaseAddress + aReserveSize;
        pLastBlock->SizeFlags = MinCommit - 0x10;
        pLastBlock->pPrev = 0;
        InsertFreeBlock(pLastBlock);
    }
}
}   // namespace ns_ScrapHeap_ctor

// @f4 0x141b13f30  bscore/ScrapHeap.cpp:216
extern "C" void* ScrapHeap_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void IMemoryStore_dtor(void* self);

extern "C" void ScrapHeap_dtor(ScrapHeap* self)
{
    ScrapHeap* p = self;
    *reinterpret_cast<void**>(p) = &ScrapHeap_vftable;
    void* block = p->pBaseAddress;
    reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(imp_VirtualFree)(block, 0, 0x8000);
    IMemoryStore_dtor(self);
}

// @f4 0x141b13f70  bscore/ScrapHeap.cpp:406
namespace ns_ScrapHeap_Allocate {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

class IMemoryHeap;

// MemoryManager::ProcessMemoryProblem; not yet declared in MemoryManager.h.
unsigned int MemoryManager_ProcessMemoryProblem(MemoryManager* apManager, IMemoryHeap* apHeap, int aState, bool* apRetry, unsigned __int64 aSize);

// src: PC_PDB_2019 (ScrapHeap layout, 144 bytes)
class ScrapHeap : public IMemoryStore {
public:
    struct Block {
        static const unsigned __int64 kAllocated = 0x8000000000000000ui64;
        static const unsigned __int64 kInTree = 0x4000000000000000ui64;
        static const unsigned __int64 kSizeMask = 0x3FFFFFFFFFFFFFFFui64;

        unsigned __int64 SizeFlags;
        Block* pPrev;
    };

    struct FreeBlock : Block {
        FreeBlock* pPrevFree;
        FreeBlock* pNextFree;
    };

    struct FreeTreeNode : FreeBlock {
        FreeTreeNode** ppRoot;
        FreeTreeNode* pLeft;
        FreeTreeNode* pRight;
        uintptr_t uiParentAndColor;
    };

    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);

private:
    void InsertFreeBlock(FreeBlock* apBlock);
    void RemoveFreeBlock(FreeBlock* apBlock);

    inline Block* GetNextBlock(Block* apBlock) const
    {
        return apBlock == pLastBlock ? 0 : reinterpret_cast<Block*>(reinterpret_cast<char*>(apBlock + 1) + (apBlock->SizeFlags & Block::kSizeMask));
    }

    FreeBlock* pSmallBlockA[6];
    FreeTreeNode* pFreeList;
    Block* pLastBlock;
    void* pBaseAddress;
    char* pEndAddress;
    char* pCommitEnd;
    unsigned __int64 ReserveSize;
    unsigned __int64 MinCommit;
    unsigned __int64 TotalAllocated;
    unsigned int KeepPagesRequest;
    unsigned int TotalFreeBlocks;
    unsigned int FreeSmallBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int PMPBarrier;
};

namespace {
    struct FreeTreeNodeAccess;

    // src: PC_PDB_2019 0x141b14b50
    inline bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpData)
    {
        char* pStart = reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1);
        char* pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
        unsigned __int64 uiPadding = pData - pStart;
        if (uiPadding)
            pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(ScrapHeap::FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
        if (pData + aSize <= reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1) + (apBlock->SizeFlags & ScrapHeap::Block::kSizeMask)) {
            arpData = pData;
            return true;
        }
        return false;
    }
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree {
public:
    struct LeftRight;
    template <class Direction>
    static T* Iterate(T* apNode);
};

typedef BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess> FreeTree;

// src: PC_PDB_2019 0x141b14be0
template <>
template <>
inline ScrapHeap::FreeTreeNode* FreeTree::Iterate<FreeTree::LeftRight>(ScrapHeap::FreeTreeNode* apNode)
{
    ScrapHeap::FreeTreeNode* pNext = 0;
    if (apNode) {
        if (apNode->pRight) {
            pNext = apNode->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        } else {
            ScrapHeap::FreeTreeNode* pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
            while (pParent && !pNext) {
                if (pParent->pLeft == apNode) {
                    pNext = pParent;
                } else {
                    apNode = pParent;
                    pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
                }
            }
        }
    }
    return pNext;
}

// src: PC_PDB_2019 0x141b13f70
void* ScrapHeap::Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment)
{
    FreeBlock* pblockToUse = 0;
    char* pData = 0;
    unsigned int uiProblemState = 0;
    bool bRetry = false;
    unsigned __int64 uiAlign = ((aAlignment > 8 ? aAlignment : 8) + 7) & ~7ui64;
    unsigned __int64 size = ((aSize > 16 ? aSize : 16) + 7) & ~7ui64;

    do {
        if (FreeSmallBlocks) {
            unsigned int uiIndex = static_cast<unsigned int>((size + 7) / 8) - 1;
            for (; uiIndex < 6 && !pblockToUse; ++uiIndex) {
                FreeBlock* pHead = pSmallBlockA[uiIndex];
                if (pHead) {
                    FreeBlock* pCurrent = pHead;
                    do {
                        if (!(reinterpret_cast<uintptr_t>(static_cast<Block*>(pCurrent) + 1) & (uiAlign - 1))) {
                            pblockToUse = pCurrent;
                            pData = reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1);
                        } else {
                            pCurrent = pCurrent->pNextFree;
                        }
                    } while (!pblockToUse && pCurrent != pHead);
                }
            }
        }

        if (!pblockToUse) {
            if (!(pLastBlock->SizeFlags & Block::kAllocated) &&
                GetCanService(static_cast<FreeBlock*>(pLastBlock), size, uiAlign, pData))
                pblockToUse = static_cast<FreeBlock*>(pLastBlock);

            if (!pblockToUse && pFreeList) {
                FreeTreeNode* pNode = pFreeList;
                FreeTreeNode* pBest = 0;
                unsigned __int64 uiBestSize = ~0ui64;
                while (pNode && uiBestSize != size) {
                    unsigned __int64 uiNodeSize = pNode->SizeFlags & Block::kSizeMask;
                    if (size <= uiNodeSize && uiNodeSize < uiBestSize) {
                        pBest = pNode;
                        uiBestSize = uiNodeSize;
                    }
                    if (size < uiNodeSize)
                        pNode = pNode->pLeft;
                    else if (size > uiNodeSize)
                        pNode = pNode->pRight;
                }
                pNode = pBest;
                while (pNode && !pblockToUse) {
                    unsigned __int64 uiBestCost = 0xFFFFFFFF;
                    FreeBlock* pCurrent = pNode;
                    do {
                        char* pCandidate;
                        if (GetCanService(pCurrent, size, uiAlign, pCandidate)) {
                            unsigned __int64 uiCost = pCandidate - reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1) +
                                                      ((pCurrent->SizeFlags & Block::kInTree) != 0);
                            if (uiCost < uiBestCost) {
                                pblockToUse = pCurrent;
                                pData = pCandidate;
                                uiBestCost = uiCost;
                            }
                        }
                        pCurrent = pCurrent->pNextFree;
                    } while (pCurrent != pNode);
                    pNode = FreeTree::Iterate<FreeTree::LeftRight>(pNode);
                }
            }
        }

        if (!pblockToUse) {
            if (pLastBlock->SizeFlags & Block::kAllocated) {
                Block* pLast = pLastBlock;
                char* pEnd = reinterpret_cast<char*>(pLast + 1) + (pLast->SizeFlags & Block::kSizeMask);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                if (static_cast<unsigned __int64>(pNewData - pEnd) > 0 && static_cast<unsigned __int64>(pNewData - pEnd) < sizeof(FreeBlock) + sizeof(Block))
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(FreeBlock) + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + size) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pblockToUse = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pLastBlock + 1) + (pLastBlock->SizeFlags & Block::kSizeMask));
                    pblockToUse->SizeFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pblockToUse) + 1);
                    pblockToUse->pPrev = pLastBlock;
                    pLastBlock = pblockToUse;
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            } else {
                char* pStart = reinterpret_cast<char*>(pLastBlock + 1);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + uiAlign - 1) & ~(uiAlign - 1));
                if (pNewData != pStart)
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
                char* pwantEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + size) + 0xFFFF) & ~0xFFFFui64);
                if (pwantEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pwantEnd - pCommitEnd, 0x1000, 4)) {
                    pblockToUse = static_cast<FreeBlock*>(pLastBlock);
                    RemoveFreeBlock(pblockToUse);
                    pblockToUse->SizeFlags = pwantEnd - reinterpret_cast<char*>(static_cast<Block*>(pblockToUse) + 1);
                    pCommitEnd = pwantEnd;
                    pData = pNewData;
                }
            }
        } else {
            RemoveFreeBlock(pblockToUse);
        }

        if (!pblockToUse) {
            if (++PMPBarrier == 1) {
                bool bscratch = false;
                uiProblemState = MemoryManager_ProcessMemoryProblem(&MemoryManager::Instance(), 0, uiProblemState, &bscratch, aSize);
                --PMPBarrier;
                bRetry = true;
            }
        } else {
            bRetry = false;
        }
    } while (bRetry);

    if (pblockToUse) {
        unsigned __int64 uiBlockSize = pblockToUse->SizeFlags & Block::kSizeMask;
        Block* pAllocated = reinterpret_cast<Block*>(pData) - 1;
        if (pAllocated != pblockToUse) {
            uiBlockSize = reinterpret_cast<char*>(static_cast<Block*>(pblockToUse) + 1) + (pblockToUse->SizeFlags & Block::kSizeMask) - pData;
            pAllocated->pPrev = pblockToUse;
            pAllocated->SizeFlags = uiBlockSize;
            pblockToUse->SizeFlags = reinterpret_cast<char*>(pAllocated) - reinterpret_cast<char*>(static_cast<Block*>(pblockToUse) + 1);
            InsertFreeBlock(pblockToUse);
            if (pblockToUse == pLastBlock)
                pLastBlock = pAllocated;
            else
                GetNextBlock(pAllocated)->pPrev = pAllocated;
        }

        if (uiBlockSize - size > sizeof(FreeBlock)) {
            FreeBlock* pnewBlock = reinterpret_cast<FreeBlock*>(pData + size);
            pnewBlock->SizeFlags = uiBlockSize - size - sizeof(Block);
            pnewBlock->pPrev = pAllocated;
            InsertFreeBlock(pnewBlock);
            if (pAllocated == pLastBlock)
                pLastBlock = pnewBlock;
            else
                GetNextBlock(pnewBlock)->pPrev = pnewBlock;
            uiBlockSize = size;
        }

        pAllocated->SizeFlags = uiBlockSize | Block::kAllocated;
        TotalAllocated += uiBlockSize;
        ++TotalAllocatedBlocks;
    } else {
        pData = 0;
    }
    return pData;
}
}   // namespace ns_ScrapHeap_Allocate

// @f4 0x141b14580  bscore/ScrapHeap.cpp:611
namespace ns_ScrapHeap_Deallocate {
extern "C" void ScrapHeap_RemoveFreeBlock(void* self, void* node);
extern "C" void* ScrapHeap_GetSuccessor(void* self, void* node);
extern "C" void ScrapHeap_InsertFreeBlock(void* self, void* node);
extern "C" void ScrapHeap_Clean(void* self);

struct ScrapHeap {
    uint8_t unk00[0x40];
    void* pLastBlock;
    void* pBaseAddress;
    void* pEndAddress;
    uint8_t unk58[0x18];
    uint64_t TotalAllocated;
    uint8_t unk78[0xc];
    uint32_t TotalAllocatedBlocks;
};

extern "C" void ScrapHeap_Deallocate(ScrapHeap* self, void* apMem)
{
    if (apMem == nullptr) {
        return;
    }
    if (apMem < self->pBaseAddress || apMem > self->pEndAddress) {
        return;
    }
    self->TotalAllocatedBlocks--;
    uint8_t* node = static_cast<uint8_t*>(apMem) - 0x10;
    uint64_t header = *reinterpret_cast<uint64_t*>(node);
    self->TotalAllocated -= header & 0x3fffffffffffffffULL;
    void* pprev = *reinterpret_cast<void**>(node + 8);
    while (pprev != nullptr) {
        if ((*reinterpret_cast<uint64_t*>(pprev) & 0x8000000000000000ULL) != 0) {
            break;
        }
        ScrapHeap_RemoveFreeBlock(self, pprev);
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        *reinterpret_cast<uint64_t*>(pprev) += h + 0x10;
        if (node == self->pLastBlock) {
            self->pLastBlock = pprev;
        }
        node = static_cast<uint8_t*>(pprev);
        pprev = *reinterpret_cast<void**>(static_cast<uint8_t*>(pprev) + 8);
    }
    void* rbx;
    if (node == self->pLastBlock) {
        rbx = nullptr;
    } else {
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        rbx = node + 0x10 + h;
        while (rbx != nullptr) {
            if ((*reinterpret_cast<uint64_t*>(rbx) & 0x8000000000000000ULL) != 0) {
                break;
            }
            ScrapHeap_RemoveFreeBlock(self, rbx);
            if (rbx == self->pLastBlock) {
                self->pLastBlock = node;
            }
            uint64_t h2 = *reinterpret_cast<uint64_t*>(rbx) & 0x3fffffffffffffffULL;
            *reinterpret_cast<uint64_t*>(node) += h2 + 0x10;
            rbx = ScrapHeap_GetSuccessor(self, node);
        }
    }
    *reinterpret_cast<uint64_t*>(node) &= 0x7fffffffffffffffULL;
    ScrapHeap_InsertFreeBlock(self, node);
    if (rbx != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + 8) = node;
    } else {
        self->pLastBlock = node;
    }
    ScrapHeap_Clean(self);
}
}   // namespace ns_ScrapHeap_Deallocate

// @f4 0x141b146d0  bscore/ScrapHeap.cpp:733
class ScrapHeap;

void ScrapHeap_GetMemoryStats(ScrapHeap*)
{
}

// @f4 0x141b146e0  bscore/ScrapHeap.cpp:160
// src: reasoned; the 62-bit value of the word (the two top bits are flags). Name unknown.
unsigned long long ScrapHeap_Size(void* unused, const unsigned long long* apMem)
{
    return *apMem & 0x3fffffffffffffff;
}

// @f4 0x141b14700  bscore/ScrapHeap.cpp:167
namespace ns_ScrapHeap_IsHeapOf {
struct ScrapHeap
{
    uint8_t unk00[0x48];
    uint64_t pBaseAddress;
    uint64_t pEndAddress;
};

extern "C" bool ScrapHeap_IsHeapOf(const ScrapHeap* self, uint64_t apMem)
{
    if (apMem >= self->pBaseAddress && apMem <= self->pEndAddress)
    {
        return true;
    }
    return false;
}
}   // namespace ns_ScrapHeap_IsHeapOf

// @f4 0x141b14720  bscore/ScrapHeap.cpp:236
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int KeepPagesRequest;
};
void ScrapHeap_SetKeepPages(UnknownRecord* record)
{
    ++record->KeepPagesRequest;
}

// @f4 0x141b14730  bscore/ScrapHeap.cpp:396
// A memory region whose release work is held off while the counter at +0x78 is not zero (its earlier fields are not
// known here).
struct DeferredRegion
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* pFreeList;
	void* pLastBlock;
	void* pBaseAddress;
	void* pEndAddress;
	void* pCommitEnd;
	void* ReserveSize;
	void* MinCommit;
	void* TotalAllocated;
	int KeepPagesRequest;  // 78

	void ScrapHeap_Clean();
	void ScrapHeap_ClearKeepPages();
};

// Drops one hold, then lets the region do the work that was held off (it checks the counter itself).
void DeferredRegion::ScrapHeap_ClearKeepPages()
{
	--KeepPagesRequest;
	ScrapHeap_Clean();
}

// @f4 0x141b14740  bscore/ScrapHeap.cpp:349
namespace ns_ScrapHeap_Clean {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Block
{
    uint64_t SizeFlags;              // 0x00 (top bit = in use)
    Block* pPrev;      // 0x08
};

struct ScrapHeap
{
    char pad00[0x40];
    Block* pLastBlock;  // 0x40
    uint64_t pBaseAddress;              // 0x48
    char pad50[8];
    uint64_t pCommitEnd;               // 0x58
    char pad60[8];
    uint64_t MinCommit;           // 0x68
    char pad70[8];
    int32_t KeepPagesRequest;               // 0x78

    void ScrapHeap_InsertFreeBlock(Block* block);
    void ScrapHeap_RemoveFreeBlock(Block* block);
    void ScrapHeap_Clean();
};

void ScrapHeap::ScrapHeap_Clean()
{
    if (KeepPagesRequest != 0)
        return;
    Block* pblock = pLastBlock;
    if (pblock->SizeFlags & 0x8000000000000000ULL)
        return;
    uint64_t pdecommitStart = ((uint64_t)pblock + 0xffff) & 0xffffffffffff0000ULL;
    if (pdecommitStart >= pCommitEnd)
        return;
    if (pdecommitStart - pBaseAddress <= MinCommit)
        return;
    uint64_t diff = pdecommitStart - (uint64_t)pblock;
    if (diff == 0)
    {
        pLastBlock = pblock->pPrev;
        ScrapHeap_RemoveFreeBlock(pblock);
    }
    else if (diff >= 0x20)
    {
        ScrapHeap_RemoveFreeBlock(pblock);
        pblock->SizeFlags = diff - 0x10;
        ScrapHeap_InsertFreeBlock(pblock);
    }
    else
        return;
    VirtualFree((void*)pdecommitStart, pCommitEnd - pdecommitStart, 0x4000);
    pCommitEnd = pdecommitStart;
}
}   // namespace ns_ScrapHeap_Clean

// @f4 0x141b14810  bscore/ScrapHeap.cpp:690
// Does nothing (an empty override or callback).
void ScrapHeap_SetMaxMemory(unsigned int auiMaxMemory)
{
}

// @f4 0x141b14820  bscore/ScrapHeap.cpp:223
// src: reasoned; the number of 8-byte units needed for the size, minus one. Name unknown.
unsigned long long ScrapHeap_GetSmallBlockIndex(unsigned long long aSize)
{
    return ((aSize + 7) >> 3) - 1;
}

// @f4 0x141b14840  bscore/ScrapHeap.cpp:231
namespace ns_ScrapHeap_GetSuccessor {
struct ScrapHeap {
    char pad[0x40];
    char* pLastBlock;     // 0x40
    char* GetSuccessor(char* block) const;
};

// Returns the block following the one at the given address (header holds the size in its low 62 bits), or null at the end.
char*ScrapHeap::GetSuccessor(char* apBlock) const {
    if (apBlock == pLastBlock)
        return 0;
    return apBlock + 0x10 + (*(uint64_t*)apBlock & 0x3fffffffffffffffULL);
}
}   // namespace ns_ScrapHeap_GetSuccessor

// @f4 0x141b14870  bscore/ScrapHeap.cpp:242
namespace ns_ScrapHeap_InsertFreeBlock {
struct FreeBlock
{
    uint64_t SizeFlags;  // 00
    uint64_t pPrev;         // 08
    FreeBlock* pLeft;        // 10
    FreeBlock* pRight;        // 18

    void InsertBefore(FreeBlock* pos)
    {
        pRight = pos;
        pLeft = pos->pLeft;
        pos->pLeft->pRight = this;
        pos->pLeft = this;
    }
};

struct FreeBlockTree
{
    uint64_t unk00;  // 00
};

void BSTIntrusiveRBTree_Insert_ScrapHeap(FreeBlockTree* tree, FreeBlock* block, FreeBlock** found);

struct ScrapHeap
{
    uint64_t unk00;           // 00
    FreeBlock* pSmallBlockA[6];  // 08
    FreeBlockTree pFreeList;  // 38
    uint64_t pLastBlock;           // 40
    uint64_t pBaseAddress;           // 48
    uint64_t pEndAddress;           // 50
    uint64_t pCommitEnd;           // 58
    uint64_t ReserveSize;           // 60
    uint64_t MinCommit;           // 68
    uint64_t TotalAllocated;           // 70
    uint32_t KeepPagesRequest;           // 78
    uint32_t TotalFreeBlocks;       // 7C
    uint32_t FreeSmallBlocks;  // 80

    void ScrapHeap_InsertFreeBlock(FreeBlock* block);
};

void ScrapHeap::ScrapHeap_InsertFreeBlock(FreeBlock* apBlock)
{
    uint32_t bin = (uint32_t)((apBlock->SizeFlags + 7) >> 3) - 1;
    if (bin < 6) {
        FreeBlock** head = &pSmallBlockA[bin];
        if (*head) {
            apBlock->pRight = *head;
            apBlock->pLeft = (*head)->pLeft;
            (*head)->pLeft->pRight = apBlock;
            (*head)->pLeft = apBlock;
        } else {
            apBlock->pRight = apBlock;
            apBlock->pLeft = apBlock;
        }
        *head = apBlock;
        ++FreeSmallBlocks;
    } else {
        FreeBlock* pcurrent = 0;
        BSTIntrusiveRBTree_Insert_ScrapHeap(&pFreeList, apBlock, &pcurrent);
        if (pcurrent == apBlock) {
            apBlock->pRight = apBlock;
            apBlock->pLeft = apBlock;
            apBlock->SizeFlags |= 0x4000000000000000ull;
        } else {
            apBlock->InsertBefore(pcurrent);
        }
    }
    ++TotalFreeBlocks;
}
}   // namespace ns_ScrapHeap_InsertFreeBlock

// @f4 0x141b14970  bscore/ScrapHeap.cpp:289
namespace ns_ScrapHeap_RemoveFreeBlock {
// src: PC_PDB_2019 0x141b14970

struct TaggedRBNode;
void UnlinkTaggedRBNode(TaggedRBNode* node);

struct FreeBlock {
    uint64_t sizeAndFlags;
    uint8_t unk08[8];
    FreeBlock* prev;
    FreeBlock* next;
    FreeBlock** rootPtr;
    FreeBlock* left;
    FreeBlock* right;
    uint64_t parentAndColor;

    inline FreeBlock* parent() const {
        return (FreeBlock*)(parentAndColor & ~1ULL);
    }
    inline void setParent(FreeBlock* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
};

struct ScrapHeap {
    uint8_t unk00[8];
    FreeBlock* pSmallBlockA[6];
    FreeBlock* pFreeList;
    uint8_t unk40[0x3c];
    uint32_t TotalFreeBlocks;
    uint32_t FreeSmallBlocks;
};

void target(ScrapHeap* self, FreeBlock* apBlock) {
    uint64_t sz = apBlock->sizeAndFlags;
    uint32_t idx = (uint32_t)((sz + 7) >> 3) - 1;
    if (idx < 6) {
        FreeBlock* prightBlock = apBlock->next;
        if (prightBlock == apBlock) {
            self->pSmallBlockA[idx] = 0;
        } else {
            if (self->pSmallBlockA[idx] == apBlock) {
                self->pSmallBlockA[idx] = prightBlock;
            }
            prightBlock->prev = apBlock->prev;
            apBlock->prev->next = prightBlock;
        }
        --self->FreeSmallBlocks;
        --self->TotalFreeBlocks;
        return;
    }

    if (sz & 0x4000000000000000ULL) {
        FreeBlock* n = apBlock->next;
        if (n != apBlock) {
            FreeBlock** rootPtr = &self->pFreeList;
            n->parentAndColor = (apBlock->parentAndColor & 1) ? (n->parentAndColor | 1ULL) : (n->parentAndColor & ~1ULL);
            FreeBlock* p = apBlock->parent();
            n->setParent(p);
            if (!p) {
                *rootPtr = n;
            } else if (p->left == apBlock) {
                p->left = n;
            } else {
                p->right = n;
            }
            FreeBlock* l = apBlock->left;
            n->left = l;
            if (l) {
                l->setParent(n);
            }
            FreeBlock* r = apBlock->right;
            n->right = r;
            if (r) {
                r->setParent(n);
            }
            n->sizeAndFlags |= 0x4000000000000000ULL;
            n->rootPtr = rootPtr;
            n->prev = apBlock->prev;
            apBlock->prev->next = n;
            apBlock->sizeAndFlags &= ~0x4000000000000000ULL;
            --self->TotalFreeBlocks;
            return;
        }
        UnlinkTaggedRBNode((TaggedRBNode*)apBlock);
        apBlock->sizeAndFlags &= ~0x4000000000000000ULL;
        --self->TotalFreeBlocks;
        return;
    }

    apBlock->next->prev = apBlock->prev;
    apBlock->prev->next = apBlock->next;
    --self->TotalFreeBlocks;
}
}   // namespace ns_ScrapHeap_RemoveFreeBlock

// @f4 0x141b14b50  bscore/ScrapHeap.cpp:114
namespace ns_GetCanService {
// src: PC_PDB_2019 (ScrapHeap::Block / ScrapHeap::FreeBlock; Block's members are reasoned: a 16-byte header whose
// first word is the block size with two flag bits on top, then the previous block)
class ScrapHeap
{
public:
    struct Block
    {
        unsigned __int64 GetSize() const { return SizeFlags & 0x3FFFFFFFFFFFFFFFull; }
        char* GetData() { return reinterpret_cast<char*>(this + 1); }

        unsigned __int64 SizeFlags;  // +0x00
        Block* pPrev;                  // +0x08
    };

    struct FreeBlock : public Block
    {
        FreeBlock* pLeft;   // +0x10
        FreeBlock* pRight;  // +0x18
    };
};

namespace {
// src: PC_PDB_2019 0x141b14b50
bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpOutAlignedAddress)
{
    char* pblockStart = apBlock->GetData();
    char* pwantStart = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pblockStart) + aAlignment - 1) & ~(aAlignment - 1));
    // A padded start leaves room for a free block in front of the aligned address.
    // Q14: the padding is tested as a difference (pwantStart != pblockStart compiles with other registers).
    const unsigned __int64 uiPadding = pwantStart - pblockStart;
    if (uiPadding != 0)
        pwantStart = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pblockStart) + sizeof(ScrapHeap::FreeBlock) + aAlignment - 1) & ~(aAlignment - 1));
    if (pwantStart + aSize <= apBlock->GetData() + apBlock->GetSize()) {
        arpOutAlignedAddress = pwantStart;
        return true;
    }
    return false;
}
}
}   // namespace ns_GetCanService

// @f4 0x141b14be0  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141b14c50  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight {
struct ScrapHeap_FreeTreeNode {
    ScrapHeap_FreeTreeNode** SizeFlags;
    uint64_t pPrev;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    ScrapHeap_FreeTreeNode* pLeftNode;
    ScrapHeap_FreeTreeNode* pRightNode;
    uintptr_t ParentAndBlack;

    ScrapHeap_FreeTreeNode* GetParent() const {
        return reinterpret_cast<ScrapHeap_FreeTreeNode*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(ScrapHeap_FreeTreeNode* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            ParentAndBlack |= 1;
        } else {
            ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node);

static inline void RotateInline(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node) {
    ScrapHeap_FreeTreeNode* y = node->pRightNode;
    ScrapHeap_FreeTreeNode* p = node->GetParent();
    ScrapHeap_FreeTreeNode* yl = y->pLeftNode;
    y->pLeftNode = node;
    node->SetParent(y);
    node->pRightNode = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeftNode == node) {
        p->pLeftNode = y;
    } else {
        p->pRightNode = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(ScrapHeap_FreeTreeNode*& arpTreeRoot, ScrapHeap_FreeTreeNode*& arpChild, ScrapHeap_FreeTreeNode*& arpParent) {
    ScrapHeap_FreeTreeNode* ptemp = arpParent->pRightNode;
    if (ptemp->IsRed()) {
        ptemp->ParentAndBlack |= 1;
        arpParent->ParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->pRightNode;
    }
    ScrapHeap_FreeTreeNode* ptempChild0 = ptemp->pLeftNode;
    ScrapHeap_FreeTreeNode* wr = ptemp->pRightNode;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        ptemp->ParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            ptempChild0->ParentAndBlack |= 1;
            ptemp->ParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(arpTreeRoot, ptemp);
            ptemp = arpParent->pRightNode;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->ParentAndBlack |= 1;
        if (ptemp->pRightNode != 0) {
            ptemp->pRightNode->ParentAndBlack |= 1;
        }
        BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight

// @f4 0x141b14d90  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft {
struct ScrapHeap_FreeTreeNode {
    ScrapHeap_FreeTreeNode** SizeFlags;
    uint64_t pPrev;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    ScrapHeap_FreeTreeNode* pLeftNode;
    ScrapHeap_FreeTreeNode* pRightNode;
    uintptr_t ParentAndBlack;

    ScrapHeap_FreeTreeNode* GetParent() const {
        return reinterpret_cast<ScrapHeap_FreeTreeNode*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(ScrapHeap_FreeTreeNode* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            ParentAndBlack |= 1;
        } else {
            ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node);

static inline void RotateInline(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node) {
    ScrapHeap_FreeTreeNode* y = node->pLeftNode;
    ScrapHeap_FreeTreeNode* p = node->GetParent();
    ScrapHeap_FreeTreeNode* yl = y->pRightNode;
    y->pRightNode = node;
    node->SetParent(y);
    node->pLeftNode = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRightNode == node) {
        p->pRightNode = y;
    } else {
        p->pLeftNode = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(ScrapHeap_FreeTreeNode*& arpTreeRoot, ScrapHeap_FreeTreeNode*& arpChild, ScrapHeap_FreeTreeNode*& arpParent) {
    ScrapHeap_FreeTreeNode* ptemp = arpParent->pLeftNode;
    if (ptemp->IsRed()) {
        ptemp->ParentAndBlack |= 1;
        arpParent->ParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->pLeftNode;
    }
    ScrapHeap_FreeTreeNode* ptempChild0 = ptemp->pRightNode;
    ScrapHeap_FreeTreeNode* wr = ptemp->pLeftNode;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        ptemp->ParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            ptempChild0->ParentAndBlack |= 1;
            ptemp->ParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(arpTreeRoot, ptemp);
            ptemp = arpParent->pLeftNode;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->ParentAndBlack |= 1;
        if (ptemp->pLeftNode != 0) {
            ptemp->pLeftNode->ParentAndBlack |= 1;
        }
        BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft

// @f4 0x141b14ed0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight {
struct ScrapHeap_FreeTreeNode {
    uint64_t SizeFlags;
    uint64_t pPrev;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    ScrapHeap_FreeTreeNode* pLeftNode;
    ScrapHeap_FreeTreeNode* pRightNode;
    uintptr_t ParentAndBlack;

    ScrapHeap_FreeTreeNode* GetParent() const {
        return reinterpret_cast<ScrapHeap_FreeTreeNode*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(ScrapHeap_FreeTreeNode* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

static inline void RotateInner(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node) {
    ScrapHeap_FreeTreeNode* y = node->pRightNode;
    ScrapHeap_FreeTreeNode* p = node->GetParent();
    ScrapHeap_FreeTreeNode* yl = y->pLeftNode;
    y->pLeftNode = node;
    node->SetParent(y);
    node->pRightNode = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeftNode == node) {
        p->pLeftNode = y;
    } else {
        p->pRightNode = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node) {
    ScrapHeap_FreeTreeNode* y = node->pLeftNode;
    ScrapHeap_FreeTreeNode* p = node->GetParent();
    ScrapHeap_FreeTreeNode* yr = y->pRightNode;
    y->pRightNode = node;
    node->SetParent(y);
    node->pLeftNode = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRightNode == node) {
        p->pRightNode = y;
    } else {
        p->pLeftNode = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft(ScrapHeap_FreeTreeNode*& arpTreeRoot, ScrapHeap_FreeTreeNode*& apNode, ScrapHeap_FreeTreeNode*& apParent, ScrapHeap_FreeTreeNode* apGrandparent) {
    ScrapHeap_FreeTreeNode* puncle = apGrandparent->pRightNode;
    if (puncle != 0 && puncle->IsRed()) {
        apParent->ParentAndBlack |= 1;
        puncle->ParentAndBlack |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->ParentAndBlack &= ~static_cast<uintptr_t>(1);
        return (apParent->ParentAndBlack & 1) ? true : false;
    } else {
        if (apNode == apParent->pRightNode) {
            RotateInner(arpTreeRoot, apParent);
            ScrapHeap_FreeTreeNode* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->ParentAndBlack |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight

// @f4 0x141b15020  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft {
struct ScrapHeap_FreeTreeNode {
    uint64_t SizeFlags;
    uint64_t pPrev;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    ScrapHeap_FreeTreeNode* pLeftNode;
    ScrapHeap_FreeTreeNode* pRightNode;
    uintptr_t ParentAndBlack;

    ScrapHeap_FreeTreeNode* GetParent() const {
        return reinterpret_cast<ScrapHeap_FreeTreeNode*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(ScrapHeap_FreeTreeNode* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

static inline void RotateInner(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node) {
    ScrapHeap_FreeTreeNode* y = node->pLeftNode;
    ScrapHeap_FreeTreeNode* p = node->GetParent();
    ScrapHeap_FreeTreeNode* yl = y->pRightNode;
    y->pRightNode = node;
    node->SetParent(y);
    node->pLeftNode = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRightNode == node) {
        p->pRightNode = y;
    } else {
        p->pLeftNode = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(ScrapHeap_FreeTreeNode*& root, ScrapHeap_FreeTreeNode* node) {
    ScrapHeap_FreeTreeNode* y = node->pRightNode;
    ScrapHeap_FreeTreeNode* p = node->GetParent();
    ScrapHeap_FreeTreeNode* yr = y->pLeftNode;
    y->pLeftNode = node;
    node->SetParent(y);
    node->pRightNode = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeftNode == node) {
        p->pLeftNode = y;
    } else {
        p->pRightNode = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight(ScrapHeap_FreeTreeNode*& arpTreeRoot, ScrapHeap_FreeTreeNode*& apNode, ScrapHeap_FreeTreeNode*& apParent, ScrapHeap_FreeTreeNode* apGrandparent) {
    ScrapHeap_FreeTreeNode* puncle = apGrandparent->pLeftNode;
    if (puncle != 0 && puncle->IsRed()) {
        apParent->ParentAndBlack |= 1;
        puncle->ParentAndBlack |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->ParentAndBlack &= ~static_cast<uintptr_t>(1);
        return (apParent->ParentAndBlack & 1) ? true : false;
    } else {
        if (apNode == apParent->pLeftNode) {
            RotateInner(arpTreeRoot, apParent);
            ScrapHeap_FreeTreeNode* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->ParentAndBlack |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft

// @f4 0x141b15170  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight {
// Left rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode
{
	void* SizeFlags;
	void* pPrev;
	void* pLeft;
	void* pRight;
	void* ppRoot;
	TreeNode* pLeftNode;
	TreeNode* pRightNode;
	uintptr_t ParentAndBlack;

	TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(ParentAndBlack & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode* a_parent)
	{
		ParentAndBlack &= 1;
		ParentAndBlack |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct FreeTreeNode
{
	TreeNode* SizeFlags;

	void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TreeNode* a_node);
};

void FreeTreeNode::BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TreeNode* apNode)
{
	TreeNode* pnewRotationRoot = apNode->pRightNode;
	TreeNode* parent = apNode->GetParent();
	TreeNode* inner = pnewRotationRoot->pLeftNode;
	pnewRotationRoot->pLeftNode = apNode;
	apNode->SetParent(pnewRotationRoot);
	apNode->pRightNode = inner;
	if (inner)
		inner->SetParent(apNode);
	if (!parent)
		SizeFlags = pnewRotationRoot;
	else if (parent->pLeftNode == apNode)
		parent->pLeftNode = pnewRotationRoot;
	else
		parent->pRightNode = pnewRotationRoot;
	pnewRotationRoot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight

// @f4 0x141b151e0  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft {
// A red-black tree node.  src: reasoned name
// (the link block starts at +0x28: left, right, parent; the parent pointer's
// low bit carries the node colour)
struct FreeTreeNode {
    uint8_t pad000[0x28];  // 0x00
    FreeTreeNode* pLeftNode;        // 0x28
    FreeTreeNode* pRightNode;       // 0x30
    FreeTreeNode* ParentAndBlack;      // 0x38 (low bit: colour)
};

// Stores a parent pointer while keeping the node's colour bit.
// src: reasoned name (tagged parent update)
static inline void SetParent(FreeTreeNode* node, FreeTreeNode* parent)
{
    node->ParentAndBlack = reinterpret_cast<FreeTreeNode*>(
        reinterpret_cast<uintptr_t>(parent) |
        (reinterpret_cast<uintptr_t>(node->ParentAndBlack) & static_cast<uintptr_t>(1)));
}

// Rotates the subtree rooted at x to the right, relinking x's left child in its
// place and keeping every parent pointer's colour bit.  src: reasoned name
// (red-black tree right rotation; the first argument is the tree's root slot)
void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(FreeTreeNode** arpTreeRoot, FreeTreeNode* apNode)
{
    FreeTreeNode* pnewRotationRoot = apNode->pLeftNode;
    FreeTreeNode* parent = apNode->ParentAndBlack;
    FreeTreeNode* moved = pnewRotationRoot->pRightNode;

    pnewRotationRoot->pRightNode = apNode;
    SetParent(apNode, pnewRotationRoot);

    parent = reinterpret_cast<FreeTreeNode*>(
        reinterpret_cast<uintptr_t>(parent) & ~static_cast<uintptr_t>(1));

    apNode->pLeftNode = moved;
    if (moved)
        SetParent(moved, apNode);

    if (parent == 0)
        *arpTreeRoot = pnewRotationRoot;
    else if (parent->pRightNode == apNode)
        parent->pRightNode = pnewRotationRoot;
    else
        parent->pLeftNode = pnewRotationRoot;

    SetParent(pnewRotationRoot, parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft

// @f4 0x141b15250  VC/type_traits:1790
void* std_move_ScrapHeap_FreeTreeNode(void* value)
{
    return value;
}

// @f4 0x141b15260
namespace ns_ScrapHeap_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class HeapBase_IMemoryStore_dtor
{
public:
    virtual ~HeapBase_IMemoryStore_dtor() throw();

    char pad[0x40];
};

class Region
{
public:
    ~Region() throw() { VirtualFree(block, 0, 0x8000); }

    void* block;
};

class ScrapHeap : public HeapBase_IMemoryStore_dtor
{
public:
    virtual ~ScrapHeap() throw() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* ScrapHeap_scalar_deleting_dtor(uint32_t flags);

    Region pBaseAddress;
};

void* ScrapHeap::ScrapHeap_scalar_deleting_dtor(uint32_t flags)
{
    this->ScrapHeap::~ScrapHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_ScrapHeap_scalar_deleting_dtor

// @f4 0x141b152e0  bscore/win32/bscorememory_win32.inl:36
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, unsigned long long size, unsigned long allocationType, unsigned long protect);

// src: Windows import (VirtualAlloc with MEM_COMMIT, PAGE_READWRITE); true when the pages were committed. Name unknown.
bool BSPlatformVirtualCommit(void* apNameC, void* apPtr, unsigned long long aiCommitSize, unsigned int aiPageSizeFlag, bool abGPU)
{
    return VirtualAlloc(apPtr, aiCommitSize, 0x1000, 4) != 0;
}

// @f4 0x141b15310  bscore/win32/bscorememory_win32.inl:44
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_DECOMMIT); true when the pages were decommitted. Name unknown.
bool BSPlatformVirtualDeCommit(void* apPtr, unsigned long long aiDecommitSize)
{
    return VirtualFree(apPtr, aiDecommitSize, 0x4000) == 1;
}

// @f4 0x141b15370  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_ScrapHeap {
struct ScrapHeap_FreeBlock {
    unsigned __int64 SizeFlags;
    char pad[24];
};

struct FreeTreeNode : public ScrapHeap_FreeBlock {
    FreeTreeNode **ppRoot;
    FreeTreeNode *pLeftNode;
    FreeTreeNode *pRightNode;
    unsigned __int64 ParentAndBlack;
};

inline bool IsRed(FreeTreeNode *node)
{
    return ~(unsigned int)node->ParentAndBlack & 1;
}

char BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(FreeTreeNode **arpTreeRoot, FreeTreeNode **pcurrent, FreeTreeNode **pparent, FreeTreeNode *pnode);
char BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(FreeTreeNode **arpTreeRoot, FreeTreeNode **pcurrent, FreeTreeNode **pparent, FreeTreeNode *pnode);

void BSTIntrusiveRBTree_Insert_ScrapHeap(FreeTreeNode **arpTreeRoot, FreeTreeNode *apInsertNode, FreeTreeNode **arpCurrent) {
    FreeTreeNode *pCurrent = *arpTreeRoot;
    if (pCurrent == nullptr) {
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 k = apInsertNode->SizeFlags & 0x3FFFFFFFFFFFFFFFULL;
    char found = 0;
    FreeTreeNode *pParent;
    FreeTreeNode *pparent;
    while (true) {
        unsigned __int64 sizeFlags = pCurrent->SizeFlags;
        pParent = pCurrent;
        pparent = pCurrent;
        unsigned __int64 currentKey = sizeFlags & 0x3FFFFFFFFFFFFFFFULL;
        if (k < currentKey) {
            pCurrent = pCurrent->pLeftNode;
        } else if (k > currentKey) {
            pCurrent = pCurrent->pRightNode;
        } else {
            *arpCurrent = pCurrent;
            found = 1;
        }
        if (pCurrent == nullptr) {
            break;
        }
        if (found) {
            return;
        }
    }

    if (!found) {
        FreeTreeNode *pcurrent = apInsertNode;
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = (unsigned __int64)pParent & 0xFFFFFFFFFFFFFFFEuLL;
        (&apInsertNode->ppRoot)[0] = arpTreeRoot;
        if (k < (pParent->SizeFlags & 0x3FFFFFFFFFFFFFFFULL)) {
            pParent->pLeftNode = apInsertNode;
        } else {
            pParent->pRightNode = apInsertNode;
        }
        if (IsRed(pParent)) {
            while (true) {
                FreeTreeNode *pgrandparent = (FreeTreeNode *)((unsigned __int64)pParent->ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                char result;
                if (pParent == pgrandparent->pLeftNode) {
                    result = BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(arpTreeRoot, &pcurrent, &pparent, pgrandparent);
                } else {
                    result = BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(arpTreeRoot, &pcurrent, &pparent, pgrandparent);
                }
                if (result) {
                    break;
                }
                pParent = pparent;
            }
        }
        *arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_ScrapHeap

// @f4 0x141b15580  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_ScrapHeap {
struct ScrapHeap_FreeTreeNode {
    uint64_t SizeFlags;
    uint64_t pPrev;
    uint64_t pLeft;
    uint64_t pRight;
    ScrapHeap_FreeTreeNode** ppRoot;
    ScrapHeap_FreeTreeNode* pLeftNode;
    ScrapHeap_FreeTreeNode* pRightNode;
    uintptr_t ParentAndBlack;

    ScrapHeap_FreeTreeNode* GetParent() const {
        return reinterpret_cast<ScrapHeap_FreeTreeNode*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(ScrapHeap_FreeTreeNode* p) {
        ParentAndBlack &= static_cast<uintptr_t>(1);
        ParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (ParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~ParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            ParentAndBlack |= 1;
        } else {
            ParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = ParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        ParentAndBlack = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(ScrapHeap_FreeTreeNode** rootPtr, ScrapHeap_FreeTreeNode*& x, ScrapHeap_FreeTreeNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(ScrapHeap_FreeTreeNode** rootPtr, ScrapHeap_FreeTreeNode*& x, ScrapHeap_FreeTreeNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(ScrapHeap_FreeTreeNode* node) {
    bool isBlack = node->IsBlack();
    ScrapHeap_FreeTreeNode** rootPtr = node->ppRoot;
    ScrapHeap_FreeTreeNode* x;
    ScrapHeap_FreeTreeNode* pparent;
    ScrapHeap_FreeTreeNode* y = node;
    ScrapHeap_FreeTreeNode* cx;
    ScrapHeap_FreeTreeNode* cp;

    ScrapHeap_FreeTreeNode* pleftChild = node->pLeftNode;
    ScrapHeap_FreeTreeNode* right = 0;
    if (pleftChild == 0) {
        cx = node->pRightNode;
        x = cx;
    } else {
        right = node->pRightNode;
        if (right == 0) {
            cx = pleftChild;
            x = cx;
        } else {
            y = right;
            while (y->pLeftNode != 0) {
                y = y->pLeftNode;
            }
            cx = y->pRightNode;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->pLeftNode) {
                cp->pLeftNode = cx;
            } else {
                cp->pRightNode = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        pleftChild->SetParent(y);
        y->pLeftNode = pleftChild;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->pLeftNode = cx;
            y->pRightNode = right;
            right->SetParent(y);
        }
        ScrapHeap_FreeTreeNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->pLeftNode) {
                nodeParent->pLeftNode = y;
            } else {
                nodeParent->pRightNode = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool boldsuccessorBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = boldsuccessorBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->pLeftNode) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_ScrapHeap
