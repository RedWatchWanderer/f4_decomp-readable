// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b1c120
namespace ns_BSSmallBlockAllocator_dtor {
extern "C" void* BSSmallBlockAllocator_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void* imp_DeleteCriticalSection;
extern "C" void IMemoryStore_dtor(void* self);

struct BSSmallBlockAllocator {
    void* vtable;
    uint8_t unk08[0x1200];
    uint8_t critSection[0x20];
    uint8_t unk1228[0x10];
    void* unk1238;
};

extern "C" void BSSmallBlockAllocator_dtor(BSSmallBlockAllocator* self)
{
    self->vtable = &BSSmallBlockAllocator_vftable;
    void* block = self->unk1238;
    if (block != nullptr) {
        reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(imp_VirtualFree)(block, 0, 0x8000);
    }
    reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(&self->critSection);
    int32_t i = 0x3f;
    uint8_t* p = &self->unk1228[0];
    do {
        p -= 0x48;
        reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(p);
        --i;
    } while (i >= 0);
    IMemoryStore_dtor(self);
}
}   // namespace ns_BSSmallBlockAllocator_dtor

// @f4 0x141b1c1a0
namespace ns_BSSmallBlockAllocator_GetMemoryStats {
// src: reasoned layout. The memory-usage record an allocator fills for the memory manager's statistics.
struct MemoryStats {
    const char* name;      // 00
    uint64_t usedBytes;    // 08
    uint64_t committed;    // 10
    uint64_t reserved;     // 18
    uint32_t overhead;     // 20
    uint32_t unk24;
    uint64_t freeBytes;    // 28
};

// src: reasoned layout. One size class of the small-block allocator (blocks of (index + 1) * 8 bytes).
struct SmallBlockPool {
    uint32_t freeBlocks;   // 00
    uint32_t usedBlocks;   // 04
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// src: RTTI (.?AVBSSmallBlockAllocator@@); fields from this function
class BSSmallBlockAllocator {
public:
    virtual ~BSSmallBlockAllocator();

    void* unk08;
    void* unk10;
    SmallBlockPool pools[64];   // 18
    void* unk1218;
    void* unk1220;
    void* unk1228;
    uint32_t reservedSize;      // 1230
    uint32_t unk1234;
    uint32_t committedEnd;      // 1238
    uint32_t unk123C;
    void* unk1240;
    uint32_t committedStart;    // 1248
};

// src: RTTI (slot 2 of BSSmallBlockAllocator's vtable) and a reasoned name. Reports the allocator's memory use: the
// committed and reserved sizes, the bookkeeping overhead and the bytes held in free and used blocks of every size class.
void GetMemoryStats(BSSmallBlockAllocator* allocator, MemoryStats* stats)
{
    memset(stats, 0, sizeof(*stats));
    uint32_t committed = allocator->committedEnd - allocator->committedStart;
    stats->name = "Small Object Allocator";
    stats->reserved = allocator->reservedSize;
    stats->committed = committed;
    stats->overhead = (committed >> 13) * 32 + 0x1268;
    uint32_t blockSize = 8;
    for (uint32_t i = 0; i < 64; ++i) {
        stats->freeBytes += allocator->pools[i].freeBlocks * blockSize;
        stats->usedBytes += allocator->pools[i].usedBlocks * blockSize;
        blockSize += 8;
    }
}
}   // namespace ns_BSSmallBlockAllocator_GetMemoryStats

// @f4 0x141b1c240
namespace ns_BSSmallBlockAllocator_Size {
// src: PC_PDB_2019 0x141b1c240
class BSSmallBlockAllocator {
public:
    unsigned __int64 Size(const void* apBlock) const;
    char pad00[0x1238];
    const char* pAllocBase;
};
unsigned __int64 BSSmallBlockAllocator::Size(const void* apBlock) const
{
    const char* base = pAllocBase;
    unsigned __int64 diff = (unsigned __int64)apBlock - (unsigned __int64)base;
    const char* region = (const char*)((diff & 0xffffffffffe00000ull) + (unsigned __int64)base);
    unsigned __int64 delta = (unsigned __int64)apBlock - (unsigned __int64)region;
    unsigned __int64 offset = ((unsigned __int64)(((__int64)delta) >> 13)) << 5;
    return *(const unsigned short*)(region + offset + 0x1FE01C);
}
}   // namespace ns_BSSmallBlockAllocator_Size

// @f4 0x141b1c280
namespace ns_BSSmallBlockAllocator_GetPoolStats {
// Allocation figures one memory pool reports.
class MemoryPoolStats
{
public:
    const char* pDesc;                 // 0x00
    unsigned int iOverhead;            // 0x08
    unsigned int iBlockSize;           // 0x0C
    unsigned int iReservedMem;         // 0x10
    unsigned int iReservedPages;       // 0x14
    unsigned int iCommittedMem;        // 0x18
    unsigned int iCommittedPages;      // 0x1C
    unsigned int iHighCommittedPages;  // 0x20
    unsigned int iFreeBlocks;          // 0x24
    unsigned int iUsedBlocks;          // 0x28
};

// Holds a critical section for its lifetime.
class BSCriticalSectionLocker
{
public:
    explicit BSCriticalSectionLocker(CRITICAL_SECTION* apSection) : pSection(apSection)
    {
        EnterCriticalSection(pSection);
    }
    ~BSCriticalSectionLocker()
    {
        if (pSection)
            LeaveCriticalSection(pSection);
    }

    CRITICAL_SECTION* pSection;
};

class IMemoryStore
{
public:
    virtual ~IMemoryStore();
};

class BSSmallBlockAllocator : public IMemoryStore
{
public:
    enum
    {
        kPoolCount = 64,
        kPageShift = 13
    };

    struct Pool
    {
        unsigned char unk00[0x10];
        unsigned int uiFreeBlocks;  // 0x10
        unsigned int uiUsedBlocks;  // 0x14
        unsigned int uiMemory;      // 0x18
        unsigned int unk1C;         // 0x1C
        CRITICAL_SECTION Lock;      // 0x20
    };

    bool GetPoolStats(MemoryPoolStats* apStats, unsigned int auiPoolIndex) const;

    Pool PoolA[kPoolCount];  // 0x08
};

// The pool description string (cdescRoot in the original source; not in the shared map).
extern const char cdescRoot_BSSmallBlockAllocator[];

// src: PC_PDB_2019 0x141b1c280
bool BSSmallBlockAllocator::GetPoolStats(MemoryPoolStats* apStats, unsigned int auiPoolIndex) const
{
    if (auiPoolIndex < kPoolCount)
    {
        const Pool& rPool = PoolA[auiPoolIndex];
        BSCriticalSectionLocker locker(const_cast<CRITICAL_SECTION*>(&rPool.Lock));
    memset(apStats, 0, sizeof(MemoryPoolStats));
    apStats->pDesc = cdescRoot_BSSmallBlockAllocator;
    apStats->iOverhead = (rPool.uiMemory >> kPageShift) * 32 + sizeof(Pool);
    apStats->iBlockSize = auiPoolIndex * 8;
    apStats->iReservedMem = rPool.uiMemory;
    apStats->iReservedPages = rPool.uiMemory >> 16;
    apStats->iCommittedMem = rPool.uiMemory;
    apStats->iCommittedPages = rPool.uiMemory >> 16;
    apStats->iFreeBlocks = rPool.uiFreeBlocks;
    apStats->iUsedBlocks = rPool.uiUsedBlocks;
        return true;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocator_GetPoolStats

// @f4 0x141b1c370
namespace ns_BSSmallBlockAllocator_QTotalPools {
// Returns the fixed value 0x40; what the value means is not known yet.
int BSSmallBlockAllocator_QTotalPools()
{
    return 0x40;
}
}   // namespace ns_BSSmallBlockAllocator_QTotalPools

// @f4 0x141b1c380
namespace ns_BSSmallBlockAllocator_QBlockInStore {
struct TargetStruct
{
    uint8_t unk00[0x1238];
    uint64_t min;
    uint8_t unk1230[8];
    uint64_t max;
};

extern "C" bool BSSmallBlockAllocator_QBlockInStore(TargetStruct* self, uint64_t value)
{
    if (value >= self->min && value < self->max)
    {
        return true;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocator_QBlockInStore

// @f4 0x141b1c3f0
namespace ns_BSSmallBlockAllocator_AllocateAlignImpl {
void BSSmallBlockAllocator_BaseAllocate(void*, void*, void*, unsigned char);

void BSSmallBlockAllocator_AllocateAlignImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BSSmallBlockAllocator_BaseAllocate(apArg1, apArg2, apArg3, 1);
}
}   // namespace ns_BSSmallBlockAllocator_AllocateAlignImpl

// @f4 0x141b1c400
namespace ns_BSSmallBlockAllocator_TryAllocateImpl {
void BSSmallBlockAllocator_BaseAllocate(void*, void*, void*, int);

void BSSmallBlockAllocator_TryAllocateImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BSSmallBlockAllocator_BaseAllocate(apArg1, apArg2, apArg3, 0);
}
}   // namespace ns_BSSmallBlockAllocator_TryAllocateImpl

// @f4 0x141b1c410
namespace ns_BSSmallBlockAllocator_DeallocateAlignImpl {
// Win32 critical section (declared by hand: the build has no Windows SDK headers).
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// src: PC_PDB_2019 0x141b1c410
// BSSmallBlockAllocator::DeallocateAlignImpl(arpFreeBlock) (BSCore/BSSmallBlockAllocator.cpp): returns a block to the
// pool of its block page. When that empties the page, the page leaves the pool and goes back to the allocator.

// src: PC_PDB_2019 (BSCriticalSection, reduced)
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&kCriticalSection); }
    void Unlock() { LeaveCriticalSection(&kCriticalSection); }

    CRITICAL_SECTION kCriticalSection;   // 00
};

namespace BSSmallBlockAllocatorUtil
{
    // src: PC_PDB_2019 (BSSmallBlockAllocatorUtil::BlockPage, reduced; field names reasoned)
    struct BlockPage
    {
        BlockPage* pPrev;                 // 00
        BlockPage* pNext;                 // 08
        void* pFreeList;                  // 10
        unsigned short usFreeBlocks;      // 18
        unsigned short usTotalBlocks;     // 1a
        unsigned short usBlockSize;       // 1c
    };

    // src: PC_PDB_2019 (BSSmallBlockAllocatorUtil::Pool, field names reasoned)
    struct Pool
    {
        bool DeallocateToPage(BlockPage* apPage, void* apBlock);

        BlockPage* pPageList;             // 00
        BlockPage* pCurrentPage;          // 08
        unsigned int uiTotalBlocks;       // 10
        unsigned int uiUsedBlocks;        // 14
        int iCommittedBytes;              // 18
    };
}

// src: PC_PDB_2019 (IMemoryStore, reduced)
class IMemoryStore
{
public:
    virtual ~IMemoryStore();
};

// src: PC_PDB_2019 (BSSmallBlockAllocator)
class BSSmallBlockAllocator : public IMemoryStore
{
public:
    enum
    {
        kMegaBlockPageSize = 0x200000,
        kBlockPageShift = 13,
        kBlockPageSize = 1 << kBlockPageShift
    };

    // src: PC_PDB_2019 (BSSmallBlockAllocator::MegaBlockPage, reduced: the block page table at its end)
    struct MegaBlockPage
    {
        char acBlocks[0xff00 << 5];
        BSSmallBlockAllocatorUtil::BlockPage BlockPageA[256];
    };

    // src: PC_PDB_2019 (BSSmallBlockAllocator::Pool)
    struct Pool : public BSSmallBlockAllocatorUtil::Pool
    {
        BSCriticalSection Lock;           // 20
    };

private:
    virtual void DeallocateAlignImpl(void*& arpFreeBlock) throw();

    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage* apPage, MegaBlockPage* apMegaBlockPage, bool abAllowDecommit);
    void PopUnusedBlockPages();

    Pool PoolA[64];                       // 0008
    BSCriticalSection Lock;               // 1208
    unsigned int AddressSpaceSize;        // 1230
    char* pAllocBase;                     // 1238
    char* pBlockPageCommitMin;            // 1240
    char* pBlockPageCommit;               // 1248
    MegaBlockPage* pMegaBlockPageList;    // 1250
    MegaBlockPage* pMegaBlockCurrAlloc;   // 1258
    unsigned int TotalFreeBlockPages;     // 1260
    bool bAllowDecommits;                 // 1264
};

void BSSmallBlockAllocator::DeallocateAlignImpl(void*& arpFreeBlock) throw()
{
    char* pBlock = static_cast<char*>(arpFreeBlock);
    MegaBlockPage* pMegaBlockPage = reinterpret_cast<MegaBlockPage*>(
        pAllocBase + ((pBlock - pAllocBase) & ~static_cast<__int64>(kMegaBlockPageSize - 1)));
    BSSmallBlockAllocatorUtil::BlockPage* pPage =
        &pMegaBlockPage->BlockPageA[(pBlock - reinterpret_cast<char*>(pMegaBlockPage)) >> kBlockPageShift];
    Pool& rPool = PoolA[(pPage->usBlockSize >> 3) - 1];

    bool bPageEmpty;
    {
        BSAutoLock<BSCriticalSection> kLocker(rPool.Lock);
        bPageEmpty = rPool.DeallocateToPage(pPage, pBlock);
        if (bPageEmpty)
        {
            BSSmallBlockAllocatorUtil::BlockPage* pNext = pPage->pNext;
            if (pNext == pPage)
            {
                rPool.pPageList = 0;
            }
            else
            {
                if (pPage == rPool.pPageList)
                    rPool.pPageList = pNext;
                pNext->pPrev = pPage->pPrev;
                pPage->pPrev->pNext = pNext;
            }
            if (pPage == rPool.pCurrentPage)
                rPool.pCurrentPage = 0;
            unsigned int uiBlocks = pPage->usTotalBlocks;
            rPool.uiTotalBlocks -= uiBlocks;
            rPool.uiUsedBlocks += uiBlocks - pPage->usFreeBlocks;
            rPool.iCommittedBytes -= kBlockPageSize;
            pPage->pNext = 0;
            pPage->pPrev = 0;
        }
    }

    if (bPageEmpty)
    {
        BSAutoLock<BSCriticalSection> kLocker(Lock);
        FreeBlockPage(pPage, pMegaBlockPage, bAllowDecommits);
        PopUnusedBlockPages();
    }
    arpFreeBlock = 0;
}
}   // namespace ns_BSSmallBlockAllocator_DeallocateAlignImpl

// @f4 0x141b1c570
namespace ns_BSSmallBlockAllocator_ContainsBlockImpl {
struct TargetStruct
{
    uint8_t unk00[0x1238];
    uint64_t min;
    uint8_t unk1230[8];
    uint64_t max;
};

extern "C" bool BSSmallBlockAllocator_ContainsBlockImpl(TargetStruct* self, uint64_t value)
{
    if (value >= self->min && value < self->max)
    {
        return true;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocator_ContainsBlockImpl

// @f4 0x141b1c590
namespace ns_BSSmallBlockAllocator_BaseAllocate {
struct BSSmallBlockAllocatorUtil {
	struct Pool {
		void* pFreeList;
		void* pPageList;
		void* pCurrentPage;
		unsigned int uiBlockSize;
		CRITICAL_SECTION Lock;
	};
};

struct BSAutoCriticalSection {
	CRITICAL_SECTION* pLock;
	explicit BSAutoCriticalSection(CRITICAL_SECTION* akLock) : pLock(akLock) { EnterCriticalSection(pLock); }
	~BSAutoCriticalSection()
	{
		if (pLock)
			LeaveCriticalSection(pLock);
	}
};

class BSSmallBlockAllocator {
private:
	void* BaseAllocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAddPages);
	void* AllocateFromPool(BSSmallBlockAllocatorUtil::Pool& akPool, bool abAddPages) throw();

	void* pMemoryStoreVtable;
	BSSmallBlockAllocatorUtil::Pool PoolA[64];
};

// src: PC_PDB_2019 0x141b1c590
void* BSSmallBlockAllocator::BaseAllocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAddPages)
{
	const unsigned __int64 kMinBlock = 8;
	unsigned __int64 requested = auiAlignment;
	unsigned __int64 alignment = requested > kMinBlock ? requested : kMinBlock;
	unsigned __int64 size = (auiSize - 1 + alignment) & -(__int64)alignment;
	size = size <= kMinBlock ? kMinBlock : size;
	void* result = 0;
	if (size <= 0x200) {
		BSSmallBlockAllocatorUtil::Pool& pool = PoolA[(size >> 3) - 1];
		BSAutoCriticalSection guard(&pool.Lock);
		result = AllocateFromPool(pool, abAddPages);
	}
	return result;
}
}   // namespace ns_BSSmallBlockAllocator_BaseAllocate

// @f4 0x141b1c710
namespace ns_BSSmallBlockAllocator_RegisterUserPool {
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

extern void BSSmallBlockAllocatorUtil_Pool_AddPage(void* pool, void* page, void* freeBlock);  // BSSmallBlockAllocatorUtil::Pool::AddPage
extern void* BSSmallBlockAllocator_AllocBlockPage(void* self, char** ppBuffer, bool commit);  // BSSmallBlockAllocator::AllocBlockPage

// BSSmallBlockAllocatorUtil::Pool  (src: PDB 1.10.155)
struct Pool {
    unsigned char m_pad0[0x10];
    uint32_t TotalFreeBlocks;  // src: PDB 1.10.155
};

// BSSmallBlockAllocatorUtil::UserPoolBase  (src: PDB 1.10.155)
struct UserPoolBase {
    unsigned char m_pad0[8];
    Pool MyPool;  // src: PDB 1.10.155
};

struct BSCriticalSection {
    void* CriticalSection;
};

// Holds the critical section pointer across the allocation loop.
struct CriticalSectionGuard {
    BSCriticalSection* section;
    explicit CriticalSectionGuard(BSCriticalSection* p) : section(p) { EnterCriticalSection(&p->CriticalSection); }
};

// BSSmallBlockAllocator  (src: PDB 1.10.155)
struct BSSmallBlockAllocator {
    unsigned char m_pad0[0x1208];
    BSCriticalSection Lock;  // src: PDB 1.10.155

    // Ensures the pool can hold aInitialReserve free blocks.  src: PDB 1.10.155
    void RegisterUserPool(UserPoolBase* apPool, uint32_t aInitialReserve);
};

void BSSmallBlockAllocator::RegisterUserPool(UserPoolBase* apPool, uint32_t aInitialReserve)
{
    CriticalSectionGuard guard(&Lock);

    char* pBuffer = nullptr;
    while (apPool->MyPool.TotalFreeBlocks < aInitialReserve)
    {
        void* page = BSSmallBlockAllocator_AllocBlockPage(this, &pBuffer, true);
        if (page == nullptr)
            break;
        BSSmallBlockAllocatorUtil_Pool_AddPage(&apPool->MyPool, page, pBuffer);
    }

    if (guard.section != nullptr)
        LeaveCriticalSection(&guard.section->CriticalSection);
}
}   // namespace ns_BSSmallBlockAllocator_RegisterUserPool

// @f4 0x141b1c7b0
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_BSSmallBlockAllocator_DeallocateToUserPool {
#define WIN32_LEAN_AND_MEAN

// src: PC_PDB_2019 0x141b1c7b0

struct BSCriticalSection {
    void Lock() throw() {
        EnterCriticalSection(&cs);
    }
    void Unlock() throw() {
        LeaveCriticalSection(&cs);
    }

    CRITICAL_SECTION cs;
};

class IMemoryStore {
public:
    virtual ~IMemoryStore() throw();
};

class BSSmallBlockAllocator;

namespace BSSmallBlockAllocatorUtil {

struct BlockPage {
    BlockPage* pNext;
    BlockPage* pPrev;
    uint64_t pad10;
    uint16_t usAllocated;
    uint16_t usTotal;
    uint32_t pad1c;
};

struct Pool {
    bool DeallocateToPage(BlockPage* apPage, void* apBlock) throw();

    BlockPage* pHead;
    BlockPage* pCurr;
    uint32_t uiAllocated;
    uint32_t uiFree;
    uint32_t uiTotalBytes;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase() throw();

    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

}

class BSSmallBlockAllocator : public IMemoryStore {
public:
    struct MegaBlockPage {
        uint8_t PageData[255 * 8192];
        BSSmallBlockAllocatorUtil::BlockPage BlockPages[256];
    };

    uint8_t PoolA[4608];
    BSCriticalSection Lock;
    unsigned int AddressSpaceSize;
    char* pAllocBase;
    char* pBlockPageCommitMin;
    char* pBlockPageCommit;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pMegaBlockCurrAlloc;
    unsigned int TotalFreeBlockPages;
    bool bAllowDecommits;

private:
    void DeallocateToUserPool(BSSmallBlockAllocatorUtil::UserPoolBase& arPool, void* apBlock);
    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage* apPage, MegaBlockPage* apMegaPage, bool abAllowDecommit) throw();
    void PopUnusedBlockPages() throw();
};

void BSSmallBlockAllocator::DeallocateToUserPool(BSSmallBlockAllocatorUtil::UserPoolBase& arPool, void* apBlock) {
    ptrdiff_t offset = static_cast<char*>(apBlock) - pAllocBase;
    MegaBlockPage* pMegaPage = reinterpret_cast<MegaBlockPage*>(pAllocBase + (offset & ~0x1FFFFFULL));
    ptrdiff_t pageIdx = (static_cast<char*>(apBlock) - reinterpret_cast<char*>(pMegaPage)) >> 13;
    BSSmallBlockAllocatorUtil::BlockPage* pPage = &pMegaPage->BlockPages[pageIdx];

    if (arPool.MyPool.DeallocateToPage(pPage, apBlock)) {
        BSSmallBlockAllocatorUtil::Pool* pPool = &arPool.MyPool;
        uint32_t total = pPool->uiFree + pPool->uiAllocated;
        if (total > pPage->usTotal && (total - pPage->usTotal) >= arPool.InitialReserve) {
            BSSmallBlockAllocatorUtil::BlockPage* pPrev = pPage->pPrev;
            if (pPrev == pPage) {
                arPool.MyPool.pHead = 0;
            } else {
                if (pPage == arPool.MyPool.pHead) {
                    arPool.MyPool.pHead = pPrev;
                }
                pPrev->pNext = pPage->pNext;
                pPage->pNext->pPrev = pPrev;
            }
            if (pPage == arPool.MyPool.pCurr) {
                arPool.MyPool.pCurr = 0;
            }

            uint16_t pageTotal = pPage->usTotal;
            arPool.MyPool.uiAllocated -= pageTotal;
            uint16_t pageAllocated = pPage->usAllocated;
            arPool.MyPool.uiTotalBytes -= 0x2000;
            arPool.MyPool.uiFree += pageTotal - pageAllocated;
            pPage->pPrev = 0;
            pPage->pNext = 0;

            BSAutoLock<BSCriticalSection> lock(Lock);
            FreeBlockPage(pPage, pMegaPage, arPool.BatchModeEnableCount <= 0);
            PopUnusedBlockPages();
        }
    }
}
}   // namespace ns_BSSmallBlockAllocator_DeallocateToUserPool
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x141b1c8e0
namespace ns_BSSmallBlockAllocator_Pool_ctor {
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

struct Object {
    void* a;            // 00
    void* b;            // 08
    void* c;            // 10
    void* d;            // 18
    char section[0x28]; // 20
};

// src: Windows import (InitializeCriticalSection); clears the four pointers and creates the lock; returns the object. Name unknown.
Object* BSSmallBlockAllocator_Pool_ctor(Object* object)
{
    object->a = 0;
    object->b = 0;
    object->c = 0;
    object->d = 0;
    InitializeCriticalSection(object->section);
    return object;
}
}   // namespace ns_BSSmallBlockAllocator_Pool_ctor

// @f4 0x141b1c940
namespace ns_BSSmallBlockAllocator_PopUnusedBlockPages {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);

const unsigned long kDecommit = 0x4000;

struct HeapChunk
{
    unsigned char storage[0x1fffe0];
    HeapChunk* previous;
    HeapChunk* next;
    uint64_t freePageMap;
    uint16_t freePages;
};

struct ChunkHeap
{
    unsigned char heapState[0x1240];
    HeapChunk* firstChunk;
    HeapChunk* committedEnd;
    HeapChunk* freeList;
    HeapChunk* cachedChunk;
    uint32_t freePages;
    bool allowDecommit;

    void BSSmallBlockAllocator_PopUnusedBlockPages();
};

void ChunkHeap::BSSmallBlockAllocator_PopUnusedBlockPages()
{
    const uint16_t pagesPerChunk = 255;
    HeapChunk* end = committedEnd;
    if (end > firstChunk)
    {
        HeapChunk* chunk = end - 1;
        do
        {
            if (chunk->freePages != pagesPerChunk)
                break;
            HeapChunk* next = chunk->next;
            if (chunk == cachedChunk)
                cachedChunk = 0;
            if (next == chunk)
            {
                freeList = 0;
            }
            else
            {
                if (chunk == freeList)
                    freeList = next;
                next->previous = chunk->previous;
                chunk->previous->next = next;
            }
            freePages -= pagesPerChunk;
            end = chunk--;
        } while (end > firstChunk);

        if (allowDecommit)
        {
            size_t bytes = reinterpret_cast<unsigned char*>(committedEnd)
                         - reinterpret_cast<unsigned char*>(end);
            if (bytes >= sizeof(HeapChunk))
            {
                VirtualFree(end, bytes, kDecommit);
                committedEnd = end;
            }
        }
    }
}
}   // namespace ns_BSSmallBlockAllocator_PopUnusedBlockPages

// @f4 0x141b1ca30
namespace ns_BSSmallBlockAllocator_AllocBlockPage {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned __int64, unsigned long, unsigned long);

struct PoolEntry {
    char reserved[8];
    PoolEntry* next;
    char state[14];
    unsigned short signature;
};
struct PoolPage {
    char blocks[255][8192];
    PoolEntry entries[255];
    PoolPage* prev;
    PoolPage* next;
    PoolEntry* recycled;
    unsigned short remaining;
    unsigned short used;
    unsigned char flags;
};
struct PagePool {
    char data[0x1230];
    unsigned int capacity;
    char* base;
    void* reserved;
    PoolPage* end;
    PoolPage* head;
    PoolPage* current;
    unsigned int available;
};

PoolEntry* BSSmallBlockAllocator_AllocBlockPage(PagePool* pool, void** block, bool grow) {
    PoolEntry* entry = 0;
    PoolPage* page = 0;
    if (pool->available) {
        page = pool->current;
        if (!page) {
            PoolPage* first = pool->head;
            page = first;
            for (PoolPage* p = first->next; p != first && p->remaining; p = p->next) {
                if (p->remaining < page->remaining || (p->remaining == page->remaining && p < page))
                    page = p;
            }
        }
    } else if (grow) {
        PoolPage* end = pool->end + 1;
        if (reinterpret_cast<char*>(end) <= pool->base + pool->capacity &&
            VirtualAlloc(pool->end, sizeof(PoolPage), 0x1000, 4)) {
            page = pool->end;
            pool->end = end;
            if (pool->head) {
                page->next = pool->head;
                page->prev = pool->head->prev;
                pool->head->prev->next = page;
                pool->head->prev = page;
            } else {
                page->prev = page;
                page->next = page;
            }
            pool->head = page;
            page->recycled = 0;
            page->remaining = 255;
            page->used = 0;
            page->flags = 0;
            pool->available += 255;
        }
    }
    if (page) {
        entry = page->recycled;
        if (entry) {
            page->recycled = entry->next;
            *block = page->blocks[entry - page->entries];
        } else {
            entry = &page->entries[page->used];
            *block = page->blocks[page->used];
            ++page->used;
            entry->signature = 0xfeed;
        }
        if (--page->remaining) {
            pool->current = page;
        } else if (pool->head) {
            PoolPage* next = page->next;
            if (next == page) {
                pool->current = 0;
            } else {
                if (page == pool->current)
                    pool->current = 0;
                if (page == pool->head)
                    pool->head = next;
                next->prev = page->prev;
                page->prev->next = next;
                page->next = pool->head;
                page->prev = pool->head->prev;
                pool->head->prev->next = page;
                pool->head->prev = page;
            }
        } else {
            page->next = page;
            page->prev = page;
            pool->head = page;
        }
        --pool->available;
    }
    return entry;
}
}   // namespace ns_BSSmallBlockAllocator_AllocBlockPage

// @f4 0x141b1cd20
namespace ns_BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocator {
uint64_t BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocator(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x1ffff0);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value1;
    *reinterpret_cast<uint16_t*>(arg3 + 0x1ffff8) = (*reinterpret_cast<const uint16_t*>(arg3 + 0x1ffff8) + 1);
    *reinterpret_cast<uint64_t*>(arg3 + 0x1ffff0) = arg2;
    *reinterpret_cast<uint16_t*>(arg2 + 0x1e) = static_cast<uint16_t>(0xfeed);
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(arg3 + 0x1ffff8);
    if (!(value6 != 1)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3 + 0x1fffe8);
        if (!(value7 == arg3)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1250);
            if (!(arg3 == value8)) {
                const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg3 + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(value7 + 0x1fffe0) = value9;
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg3 + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(value11 + 0x1fffe8) = value7;
                const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1250);
                *reinterpret_cast<uint64_t*>(arg3 + 0x1fffe8) = value13;
                const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1250);
                const uint64_t value16 = *reinterpret_cast<const uint64_t*>(value15 + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(arg3 + 0x1fffe0) = value16;
                const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1250);
                const uint64_t value19 = *reinterpret_cast<const uint64_t*>(value18 + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(value19 + 0x1fffe8) = arg3;
                const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1250);
                *reinterpret_cast<uint64_t*>(value21 + 0x1fffe0) = arg3;
                *reinterpret_cast<uint64_t*>(arg1 + 0x1250) = arg3;
                *reinterpret_cast<uint32_t*>(arg1 + 0x1260) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1260) + 1);
                const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1258);
                if (!(value25 != 0)) {
                    *reinterpret_cast<uint64_t*>(arg1 + 0x1258) = arg3;
                    return value21;
                }
                return value21;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x1260) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1260) + 1);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1258);
            if (!(value10 != 0)) {
                *reinterpret_cast<uint64_t*>(arg1 + 0x1258) = arg3;
                return static_cast<uint64_t>(0xfeed);
            }
            return static_cast<uint64_t>(0xfeed);
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x1260) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1260) + 1);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1258);
        if (!(value9 != 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x1258) = arg3;
            return static_cast<uint64_t>(0xfeed);
        }
        return static_cast<uint64_t>(0xfeed);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1260) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1260) + 1);
    return static_cast<uint64_t>(0xfeed);
}
}   // namespace ns_BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocator

// @f4 0x141b1ce00
namespace ns_BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocatorUtil_BlockPage_bool {
struct Object;

struct Object
{
	char pad00[0x1238];
	unsigned __int64 u1238;
};

void BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocator(Object*, unsigned __int64, unsigned __int64, unsigned int);

void BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocatorUtil_BlockPage_bool(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocator(apThis, auiArg1, ((auiArg1 - apThis->u1238) & 0xffffffffffe00000) + apThis->u1238, (unsigned char)auiArg2);
}
}   // namespace ns_BSSmallBlockAllocator_FreeBlockPage_BSSmallBlockAllocatorUtil_BlockPage_bool

// @f4 0x141b1ce30
namespace ns_lambda_52ba5854_ctor {
void* lambda_52ba5854_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_52ba5854_ctor

// @f4 0x141b1ce40
namespace ns_lambda_52ba5854_operator_call {
// src: PC_PDB_2019 0x141b1ce40 (declaration types; members are read and written at byte offsets)

void lambda_52ba5854_operator_call(uint8_t* a0, uint8_t* a1)
{
    *(uint64_t*)(a1 + 0x1ffff0) = (uint64_t)0;
    *(uint16_t*)(a1 + 0x1ffff8) = (uint16_t)0xff; *(uint16_t*)((uint8_t*)(a1 + 0x1ffff8) + 2) = (uint16_t)0x0;
    *(uint8_t*)(a1 + 0x1ffffc) = (uint8_t)0x0;
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x1260) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x1260) + 0xff);
}
}   // namespace ns_lambda_52ba5854_operator_call

// @f4 0x141b1ce70
namespace ns_BSSmallBlockAllocator_Pool_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void BSSmallBlockAllocator_Pool_dtor(Object* apArg1)
{
    DeleteCriticalSection(&apArg1->m20);
}
}   // namespace ns_BSSmallBlockAllocator_Pool_dtor

// @f4 0x141b1ce80
namespace ns_BSSmallBlockAllocator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSSmallBlockAllocator;

void BSSmallBlockAllocator_dtor(BSSmallBlockAllocator* object);  // BSSmallBlockAllocator's destructor

// src: RTTI (slot 0 of BSSmallBlockAllocator's vtable, .?AVBSSmallBlockAllocator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSmallBlockAllocator* object, unsigned int flags)
{
    BSSmallBlockAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSmallBlockAllocator_scalar_deleting_dtor

// @f4 0x141b1cee0
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVUserPoolBase@BSSmallBlockAllocatorUtil@@)
namespace BSSmallBlockAllocatorUtil {
    class UserPoolBase {
    public:
        virtual ~UserPoolBase() {}
    };
}

// src: RTTI (slot 0 of BSSmallBlockAllocatorUtil::UserPoolBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSmallBlockAllocatorUtil::UserPoolBase* object, unsigned int flags)
{
    object->BSSmallBlockAllocatorUtil::UserPoolBase::~UserPoolBase();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_scalar_deleting_dtor
