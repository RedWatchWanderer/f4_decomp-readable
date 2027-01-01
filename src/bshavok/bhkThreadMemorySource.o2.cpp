// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// @f4 0x141e230e0  bshavok/bhkThreadMemorySource.cpp:840

extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);
static const unsigned long MEM_COMMIT = 0x1000;
static const unsigned long PAGE_READWRITE = 0x04;

class HeapBlock
{
public:
    bool IsFree() const { return (uiMemSize >> 62) & 1; }
    uint64_t GetSize() const { return uiMemSize & 0x1fffffffffffffffULL; }
    void Init(uint64_t auiSize);

    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class HeapBlockFreeHead;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
};

struct BSCriticalSection
{
    _RTL_CRITICAL_SECTION CriticalSection;
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
    struct Row;
    struct MegaBlockPage;

private:
    HeapBlock* ExtendUsedSpace(uint64_t ainBytes);
    void RemoveFreeBlock(HeapBlock* apBlock, uint64_t auiSize);
    bool TryCommitPages(HeapBlock* apBlock);

public:
    BSCriticalSection Lock;
    Row* pRowA;
    uint16_t* pSmallRowIndexA;
    uint16_t* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

extern BSFixedString AllocNameC_bhkThreadMemorySource;

// src: PC_PDB_2019 0x141e230e0
HeapBlock* bhkThreadMemorySource::ExtendUsedSpace(uint64_t ainBytes)
{
    char* pbase;
    bool bReuseLast;
    if (pLastBlock && pLastBlock->IsFree()) {
        pbase = reinterpret_cast<char*>(pLastBlock);
        bReuseLast = true;
    } else {
        pbase = pAllocEnd;
        bReuseLast = false;
    }
    char* pcommitEnd = pCommitEnd;
    char* pnewAllocEnd = pbase + sizeof(HeapBlock) + ainBytes;
    HeapBlock* pBlock = reinterpret_cast<HeapBlock*>(pbase);
    HeapBlock* result;

    if (pnewAllocEnd <= pBlockPageCommit) {
        if (pnewAllocEnd <= pcommitEnd) {
            pAllocEnd = pnewAllocEnd;
            result = pBlock;
        } else {
            char* pnewCommitEnd = pcommitEnd + (((int)(pnewAllocEnd - pcommitEnd) + 0x3FFFF) & 0xFFFFFFFFFFFC0000);
            if (pnewCommitEnd > pAddressSpaceEnd) {
                result = nullptr;
                goto done;
            }
            AllocNameC_bhkThreadMemorySource.QString();
            if (!VirtualAlloc(pcommitEnd, pnewCommitEnd - pcommitEnd, MEM_COMMIT, PAGE_READWRITE)) {
                result = nullptr;
                goto done;
            }
            // Q14: Keep pnewAllocEnd live across the result assignment so VC11
            // reuses the register that held pnewCommitEnd for the return pointer.
            pCommitEnd = pnewCommitEnd;
            result = pBlock;
            pAllocEnd = pnewAllocEnd;
        }
    } else {
        result = nullptr;
    }

    if (result) {
        if (pFirstBlock == nullptr) {
            pFirstBlock = pBlock;
        }
        if (bReuseLast) {
            if (TryCommitPages(pBlock)) {
                RemoveFreeBlock(pBlock, pBlock->GetSize());
                pBlock->uiMemSize = ainBytes | (pBlock->uiMemSize & 0xE000000000000000);
            } else {
                result = nullptr;
            }
        } else {
            pBlock->Init(ainBytes);
            pBlock->pPrevious = pLastBlock;
            ++iTotalBlocks;
            pLastBlock = pBlock;
        }
    }
done:
    return result;
}

// @f4 0x141e23a60  bshavok/bhkThreadMemorySource.cpp:509
struct FreeNode
{
    char pad00[0x10];
    FreeNode* FreeOrUsed;       // 0x10
    FreeNode* pNextFree;       // 0x18
};

struct FreeBucket;

void HeapBlockFreeHead_TreeInsert(FreeBucket* bucket, FreeNode* node);

struct FreeBucket
{
    char pad00[0x10];
};

struct FreeLists
{
    char pad00[0x50];
    FreeNode** pListA;     // 0x50
    FreeBucket* pLargeFreeTreeA;    // 0x58
    char pad60[0x68];
    int32_t iTotalFreeBlocks;                  // 0xc8

    void bhkThreadMemorySource_AddFreeBlock(FreeNode* node, uint64_t size);
};

void FreeLists::bhkThreadMemorySource_AddFreeBlock(FreeNode* apBlock, uint64_t ainBytes)
{
    apBlock->pNextFree = 0;
    apBlock->FreeOrUsed = 0;
    int units = (int)((ainBytes + 15) >> 4);
    if (units < 41)
    {
        FreeNode* head = pListA[units];
        if (head)
        {
            apBlock->pNextFree = head;
            apBlock->FreeOrUsed = head->FreeOrUsed;
            if (apBlock->FreeOrUsed)
                apBlock->FreeOrUsed->pNextFree = apBlock;
            head->FreeOrUsed = apBlock;
        }
        pListA[units] = apBlock;
    }
    else
    {
        unsigned long index = 0;
        _BitScanReverse(&index, (unsigned long)((ainBytes + 1023) >> 10));
        HeapBlockFreeHead_TreeInsert((FreeBucket*)((char*)pLargeFreeTreeA + (int64_t)(int)index * 8), apBlock);
    }
    ++iTotalFreeBlocks;
}
