// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141e22450
namespace ns_bhkThreadMemorySource_getMemoryStatistics {
class bhkThreadMemorySource;

// src: RTTI (slot 8 of bhkThreadMemorySource's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkThreadMemorySource_getMemoryStatistics(bhkThreadMemorySource* object)
{
}
}   // namespace ns_bhkThreadMemorySource_getMemoryStatistics

// @f4 0x141e22460
namespace ns_bhkThreadMemorySource_getAllocatedSize {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
uint32_t MemoryManager_Size(MemoryManager*, void*) throw();

class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual uint32_t getAllocatedSize(void* ptr, uint32_t size);

    char pad08[0x70];
    char* begin;    // 0x78
    char pad80[0x20];
    char* end;      // 0xa0
};

uint32_t bhkThreadMemorySource::getAllocatedSize(void* ptr, uint32_t size)
{
    if ((char*)ptr >= begin && (char*)ptr < end)
        return (size + 15) & ~15u;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Size(&MemoryManager_Instance_cbuffer, ptr);
}
}   // namespace ns_bhkThreadMemorySource_getAllocatedSize

// @f4 0x141e224c0
namespace ns_bhkThreadMemorySource_AttemptMergeAndDecommit {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct Manager;
struct Guard
{
    void* cs;
    Guard(void* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Guard() throw() { if (cs) LeaveCriticalSection(cs); }
};
struct Entry
{
    uint64_t header;        // 0x00
    char pad08[0x18];
    struct Entry* Next() { Entry* after = this + 1; return (Entry*)((uint8_t*)after + (header & 0x1fffffffffffffffULL)); }
    bool IsMarked() const { return (header >> 62) & 1; }
};

void bhkThreadMemorySource_ClearFullPages(Manager* self, void* item) throw();
void bhkThreadMemorySource_MergeBlocksAdjacentToUpwards(Manager* self, Entry* entry) throw();
void bhkThreadMemorySource_CleanEndBlocks(Manager* self) throw();

struct Manager
{
    char pad00[0x10];
    char lock[0x28];                // 0x10
    char* items;                    // 0x38
    char pad40[0x20];
    Entry* begin;         // 0x60
    Entry* end;           // 0x68
    char pad70[0x50];
    uint32_t itemCount;             // 0xc0

    void bhkThreadMemorySource_AttemptMergeAndDecommit();
};

void Manager::bhkThreadMemorySource_AttemptMergeAndDecommit()
{
    Guard guard(lock);
    uint32_t count = itemCount;
    char* item = items;
    if (count)
    {
        do
        {
            bhkThreadMemorySource_ClearFullPages(this, item);
            --count;
            item += 0x20;
        } while (count);
    }
    for (Entry* e = begin; e != end; )
    {
        if (e->IsMarked())
            bhkThreadMemorySource_MergeBlocksAdjacentToUpwards(this, e);
        e = e->Next();
    }
    bhkThreadMemorySource_CleanEndBlocks(this);
}
}   // namespace ns_bhkThreadMemorySource_AttemptMergeAndDecommit

// @f4 0x141e22580
namespace ns_bhkThreadMemorySource_GetName {
extern void* pname_bhkThreadMemorySource_3;

void* bhkThreadMemorySource_GetName()
{
    return pname_bhkThreadMemorySource_3;
}
}   // namespace ns_bhkThreadMemorySource_GetName

// @f4 0x141e22590
namespace ns_bhkThreadMemorySource_GetPageSize {
class bhkThreadMemorySource;

unsigned int bhkThreadMemorySource_GetPageSize(const bhkThreadMemorySource*)
{
    return 0x40000u;
}
}   // namespace ns_bhkThreadMemorySource_GetPageSize

// @f4 0x141e225a0
namespace ns_bhkThreadMemorySource_Size {
uint64_t bhkThreadMemorySource_Size(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint64_t *>(bytes - 0x20) &
         0x1fffffffffffffffULL;
}
}   // namespace ns_bhkThreadMemorySource_Size

// @f4 0x141e225c0
namespace ns_bhkThreadMemorySource_GetMemoryStats {
extern uint64_t pname_bhkThreadMemorySource_2;

struct Source
{
    uint8_t unk00[0x70];
    int32_t field70;
    uint8_t unk74[0x04];
    int32_t field78;
    uint8_t unk7c[0x0c];
    int32_t field88;
    uint8_t unk8c[0x04];
    int32_t field90;
    uint8_t unk94[0x04];
    int32_t field98;
    uint8_t unk9c[0x14];
    int32_t fieldb0;
    uint8_t unkb4[0x08];
    int32_t fieldbc;
    uint8_t unkc0[0x04];
    int32_t fieldc4;
};

struct Result
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    int32_t field20;
    uint8_t unk24[0x04];
    uint64_t field28;
};

void bhkThreadMemorySource_GetMemoryStats(Source* src, Result* out)
{
    out->field00 = pname_bhkThreadMemorySource_2;
    out->field08 = (uint64_t)(uint32_t)src->fieldbc;
    out->field10 = (uint64_t)(uint32_t)(src->field98 - src->field90 - src->field70 + src->field88);
    out->field18 = (uint64_t)(uint32_t)src->fieldb0;
    out->field20 = (src->fieldc4 << 5) + src->field78 - src->field70 + 0xd8;
    out->field28 = (uint64_t)(uint32_t)(src->field88 - (src->fieldc4 << 5) - src->field70 - src->fieldbc);
}
}   // namespace ns_bhkThreadMemorySource_GetMemoryStats

// @f4 0x141e22640
namespace ns_bhkThreadMemorySource_Allocate {
struct CRITICAL_SECTION { uint8_t pad[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct AutoCriticalSection
{
    CRITICAL_SECTION* pSection;
    void Lock(CRITICAL_SECTION* apSection) { pSection = apSection; EnterCriticalSection(pSection); }
    void Unlock() { if (pSection) LeaveCriticalSection(pSection); }
};

struct HeapBlock
{
    union { uint64_t uiHeader; uint32_t uiSize; };
    uint8_t pad08[0x18];
};

class bhkThreadMemorySource;
extern "C" HeapBlock* bhkThreadMemorySource_RequestHeapBlock(bhkThreadMemorySource* apThis, int32_t aiSize);
extern "C" bool bhkThreadMemorySource_TryUseBlockForAllocation(bhkThreadMemorySource* apThis, HeapBlock* apBlock, uint64_t aiSize, int32_t aiMinSplit);
extern "C" HeapBlock* bhkThreadMemorySource_ExtendUsedSpace(bhkThreadMemorySource* apThis, uint64_t aiSize);

class BaseAllocator { public: virtual ~BaseAllocator(); };
class IMemoryStoreBase { public: virtual void* Allocate(uint64_t aiSize, uint32_t auiAlign) = 0; };

class bhkThreadMemorySource : public BaseAllocator, public IMemoryStoreBase
{
public:
    CRITICAL_SECTION kLock;
    uint8_t pad38[0x8C];
    uint32_t uiUsedSpace;
    virtual void* Allocate(uint64_t aiSize, uint32_t);
};

// src: PC_PDB_2019 0x141e22640
void* bhkThreadMemorySource::Allocate(uint64_t aiSize, uint32_t)
{
    AutoCriticalSection kLockGuard;
    kLockGuard.Lock(&kLock);
    bhkThreadMemorySource* pSelf = this;
    void* pResult = 0;
    HeapBlock* pBlock = bhkThreadMemorySource_RequestHeapBlock(pSelf, static_cast<int32_t>(aiSize));
    if (!pBlock || !bhkThreadMemorySource_TryUseBlockForAllocation(pSelf, pBlock, aiSize, 0x40))
        pBlock = bhkThreadMemorySource_ExtendUsedSpace(pSelf, aiSize);
    if (pBlock)
    {
        pBlock->uiHeader &= 0xBFFFFFFFFFFFFFFFULL;
        pSelf->uiUsedSpace += pBlock->uiSize;
        pResult = pBlock + 1;
    }
    kLockGuard.Unlock();
    return pResult;
}
}   // namespace ns_bhkThreadMemorySource_Allocate

// @f4 0x141e22700
namespace ns_bhkThreadMemorySource_Deallocate {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section) throw();

struct CriticalSection
{
    char data[0x28];
};

struct BSCriticalSection
{
    explicit BSCriticalSection(CriticalSection* s) throw() : section(s) { EnterCriticalSection(section); }
    ~BSCriticalSection() throw()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    CriticalSection* section;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class bhkThreadMemorySource;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    void bhkThreadMemorySource_Deallocate(void* apMem);

    CriticalSection Lock;     // 0x10 of bhkThreadMemorySource
    char pad30[0xd8 - 0x38];
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
private:
    friend class IMemoryHeap;
    void BaseNonRowBlockFree(void* apMem) throw();
};

void IMemoryHeap::bhkThreadMemorySource_Deallocate(void* apMem)
{
    bhkThreadMemorySource* self = (bhkThreadMemorySource*)((char*)this - 8);
    BSCriticalSection guard(&Lock);
    self->BaseNonRowBlockFree(apMem);
}
}   // namespace ns_bhkThreadMemorySource_Deallocate

// @f4 0x141e22760
namespace ns_bhkThreadMemorySource_PointerInHeap {
class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Owns(void* ptr);

    char pad08[0x68];
    char* begin;    // 0x70
    char pad78[0x20];
    char* end;      // 0x98
};

bool bhkThreadMemorySource::Owns(void* ptr)
{
    return (char*)ptr >= begin && (char*)ptr < end;
}
}   // namespace ns_bhkThreadMemorySource_PointerInHeap

// @f4 0x141e22780
namespace ns_bhkThreadMemorySource_TotalSize {
extern "C" uint64_t bhkThreadMemorySource_TotalSize(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}
}   // namespace ns_bhkThreadMemorySource_TotalSize

// @f4 0x141e227a0
namespace ns_bhkThreadMemorySource_GetHeapStats {
struct _RTL_CRITICAL_SECTION {
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

// src: PC_PDB_2019 0x141e227a0

struct HeapStats {
	const char* pHeapName;
	unsigned __int64 MemHeapSize;
	unsigned __int64 MemHeapCommitted;
	unsigned __int64 iMemAllocatedToBlocks;
	int iNumBlocks;
	int iNumFreeBlocks;
	unsigned __int64 iMemFreeInBlocks;
	unsigned __int64 iMemUsedInBlocks;
	unsigned __int64 iSmallestFreeBlock;
	unsigned __int64 iLargestFreeBlock;
	unsigned __int64 iHeapOverhead;
	unsigned __int64 iFreeListOverhead;
	unsigned __int64 iBlockOverhead;
	unsigned __int64 iTotalFree;
};

struct HeapBlock {
	unsigned __int64 uiMemSize;
	HeapBlock* pPrevious;
	HeapBlock* pFreeOrUsed;
	HeapBlock* pNextFree;

	unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
	HeapBlock* GetNext() { return (HeapBlock*)((char*)(this + 1) + GetSize()); }
	bool IsFree() const { return ((uiMemSize >> 62) & 1) != 0; }
	bool IsMega() const { return ((uiMemSize >> 61) & 1) != 0; }
};

struct BSCriticalSection {
	_RTL_CRITICAL_SECTION CriticalSection;
};

struct BSAutoLockCS {
	BSCriticalSection* m_lock;
	BSAutoLockCS(BSCriticalSection* aLock) : m_lock(aLock) { EnterCriticalSection(&m_lock->CriticalSection); }
	~BSAutoLockCS() { if (m_lock) LeaveCriticalSection(&m_lock->CriticalSection); }
};

extern const char* pname_bhkThreadMemorySource;

class bhkThreadMemorySource {
public:
	virtual void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

	BSCriticalSection Lock;
	void* pRowA;
	void* pSmallRowIndexA;
	void* pLargeRowIndexA;
	void* pListA;
	void* pLargeFreeTreeA;
	HeapBlock* pFirstBlock;
	HeapBlock* pLastBlock;
	void* pMemoryRoot;
	char* pAllocBase;
	char* pBlockStart;
	char* pAllocEnd;
	char* pCommitEnd;
	char* pBlockPageCommit;
	char* pAddressSpaceEnd;
	void* pMegaBlockPageList;
	void* pCurrMegaBlockPageAlloc;
	int iAddressSpaceSize;
	int iTotalFreeBlockPages;
	unsigned int uiUsedRows;
	int iTotalAllocated;
	int iTotalFreeBlocks;
	int iTotalBlocks;
	bool bAllowDecommits;
};

void bhkThreadMemorySource::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
	BSAutoLockCS kLock(&Lock);

	apStats->pHeapName = pname_bhkThreadMemorySource;
	apStats->MemHeapSize = iAddressSpaceSize;
	apStats->MemHeapCommitted = (unsigned __int64)(pAddressSpaceEnd - pBlockPageCommit) - (unsigned __int64)pAllocBase + (unsigned __int64)pCommitEnd;
	apStats->iMemAllocatedToBlocks = iTotalAllocated;
	apStats->iNumBlocks = iTotalBlocks;
	apStats->iNumFreeBlocks = iTotalFreeBlocks;
	apStats->iHeapOverhead = 0xd8;
	apStats->iFreeListOverhead = (unsigned __int64)(pBlockStart - pAllocBase);
	apStats->iBlockOverhead = iTotalBlocks * 32;
	HeapBlock* pBlock = pFirstBlock;
	apStats->iMemFreeInBlocks = (unsigned __int64)pCommitEnd - ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) - iTotalAllocated - (unsigned __int64)pBlockStart;
	apStats->iMemUsedInBlocks = ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) + iTotalAllocated;
	apStats->iSmallestFreeBlock = 0xfffffff;
	apStats->iLargestFreeBlock = 0;

	if (abFullBlockInfo) {
		apStats->iMemFreeInBlocks = 0;
		apStats->iMemUsedInBlocks = 0;
		if (pBlock) {
			do {
				unsigned __int64 size = pBlock->GetSize();
				if (pBlock->IsFree()) {
					apStats->iMemFreeInBlocks += size + 32;
					if (size < apStats->iSmallestFreeBlock)
						apStats->iSmallestFreeBlock = size;
					if (size > apStats->iLargestFreeBlock)
						apStats->iLargestFreeBlock = size;
					if (pBlock->IsMega())
						apStats->MemHeapCommitted -= (((unsigned int)size + 32 + (unsigned int)(size_t)pBlock) & 0xfffc0000) - (((unsigned int)(size_t)pBlock + 0x3ffff) & 0xfffc0000);
				} else {
					apStats->iMemUsedInBlocks += size + 32;
				}
				if (pBlock == pLastBlock)
					break;
				pBlock = pBlock->GetNext();
			} while (pBlock);
		}
		if (apStats->iNumFreeBlocks == 0)
			apStats->iSmallestFreeBlock = 0;
	}
	apStats->iTotalFree = apStats->iMemFreeInBlocks - apStats->iMemAllocatedToBlocks + apStats->MemHeapSize;
}
}   // namespace ns_bhkThreadMemorySource_GetHeapStats

// @f4 0x141e22990
namespace ns_bhkThreadMemorySource_ShouldTrySmallBlockPools {
class bhkThreadMemorySource;

// src: RTTI (slot 13 of bhkThreadMemorySource's vtable); the function's name is not known. Answers whether a block of
// the given size is small enough (at most 0x200 bytes) for this source.
bool bhkThreadMemorySource_ShouldTrySmallBlockPools(bhkThreadMemorySource* object, size_t size)
{
    return size <= 0x200;
}
}   // namespace ns_bhkThreadMemorySource_ShouldTrySmallBlockPools

// @f4 0x141e229b0
namespace ns_bhkThreadMemorySource_BlockPage_PopBlock {
uint64_t bhkThreadMemorySource_BlockPage_PopBlock(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    *reinterpret_cast<uint16_t*>(arg1 + 0x1a) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x1a) + static_cast<uint16_t>(0xffff));
    return value1;
}
}   // namespace ns_bhkThreadMemorySource_BlockPage_PopBlock

// @f4 0x141e229d0
namespace ns_bhkThreadMemorySource_BlockPage_PushBlock {
struct FreeList {
    char unused0[0x10];
    void* head;
    char unused18[2];
    uint16_t count;
};

// Pushes a free block onto the list: links it to the old head, counts it and makes it the new head.
void bhkThreadMemorySource_BlockPage_PushBlock(FreeList* list, void** block)
{
    *block = list->head;
    ++list->count;
    list->head = block;
}
}   // namespace ns_bhkThreadMemorySource_BlockPage_PushBlock

// @f4 0x141e229f0
namespace ns_bhkThreadMemorySource_Row_RemoveFullPage {
struct Node {
    Node* next;
    Node* prev;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct List {
    Node* head;
    Node* tail;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void bhkThreadMemorySource_Row_RemoveFullPage(List* self, Node* node)
{
    Node* next = node->prev;
    if (next == node) {
        self->head = nullptr;
        self->tail = nullptr;
    } else {
        if (node == self->tail) {
            self->tail = nullptr;
        }
        if (node == self->head) {
            self->head = next;
        }
        Node* prev = node->next;
        next->next = prev;
        Node* prev2 = node->next;
        prev2->prev = next;
    }
    uint32_t size = node->unk18;
    node->prev = nullptr;
    node->next = nullptr;
    self->unk10 -= size;
    self->unk18 += 0xFFFFE000U;
}
}   // namespace ns_bhkThreadMemorySource_Row_RemoveFullPage

// @f4 0x141e22a40
namespace ns_bhkThreadMemorySource_Row_AddPage {
struct bhkThreadMemorySource_Row_AddPage_Item {
    bhkThreadMemorySource_Row_AddPage_Item* next;
};

struct bhkThreadMemorySource_Row_AddPage_Block {
    bhkThreadMemorySource_Row_AddPage_Block* next;
    bhkThreadMemorySource_Row_AddPage_Block* prev;
    bhkThreadMemorySource_Row_AddPage_Item* freeItems;
    uint16_t itemCount;
    uint16_t freeCount;
};

struct bhkThreadMemorySource_Row_AddPage_Pool {
    bhkThreadMemorySource_Row_AddPage_Block* head;
    bhkThreadMemorySource_Row_AddPage_Block* current;
    uint32_t freeTotal;
    uint32_t pad;
    uint32_t totalBytes;
    int32_t itemSize;
};

// Links a fresh block into the pool's block ring and threads its memory into a list of free items.
void bhkThreadMemorySource_Row_AddPage(bhkThreadMemorySource_Row_AddPage_Pool* pool, bhkThreadMemorySource_Row_AddPage_Block* block, int bytes, bhkThreadMemorySource_Row_AddPage_Item* memory)
{
    pool->totalBytes += 0x2000;
    if (pool->head) {
        block->prev = pool->head;
        block->next = pool->head->next;
        pool->head->next->prev = block;
        pool->head->next = block;
    } else {
        block->next = block;
        block->prev = block;
    }
    bhkThreadMemorySource_Row_AddPage_Item* freeItems = 0;
    uint16_t count = 0;
    while (bytes >= pool->itemSize) {
        memory->next = freeItems;
        freeItems = memory;
        bytes -= pool->itemSize;
        memory = (bhkThreadMemorySource_Row_AddPage_Item*)((char*)memory + pool->itemSize);
        ++count;
    }
    block->freeItems = freeItems;
    block->freeCount = count;
    block->itemCount = count;
    pool->current = block;
    pool->freeTotal += count;
    pool->head = block;
}
}   // namespace ns_bhkThreadMemorySource_Row_AddPage

// @f4 0x141e22bf0
namespace ns_bhkThreadMemorySource_ConstructTables {
struct HeapBlock;
struct HeapBlockFreeHead;

class bhkThreadMemorySource
{
    struct Row
    {
        HeapBlock* pFreeBlock;
        HeapBlock* pFirstBlock;
        HeapBlock* pLastBlock;
        unsigned int uiFreeBlocks;
        unsigned int uiBlockSize;
    };

    unsigned char allocatorBasesAndLock[0x38];
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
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
    unsigned char megaBlockPages[0x10];
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;

    void ConstructTables();

    void AddRow(unsigned int blockSize)
    {
        memset(pRowA + uiUsedRows, 0, sizeof(Row));
        pRowA[uiUsedRows].uiBlockSize = blockSize;
        ++uiUsedRows;
    }
};

// src: PC_PDB_2019 0x141e22bf0
void bhkThreadMemorySource::ConstructTables()
{
    const unsigned int smallCount = 41;
    const unsigned int largeCount = 8;
    pSmallRowIndexA = reinterpret_cast<unsigned short*>(pAllocBase);
    pLargeRowIndexA = pSmallRowIndexA + smallCount;
    char* cursor = reinterpret_cast<char*>(
        (reinterpret_cast<uintptr_t>(pLargeRowIndexA + largeCount) + 7) & ~uintptr_t(7));
    pRowA = reinterpret_cast<Row*>(cursor);

    unsigned int remaining = smallCount;
    unsigned int previousSmallRow = smallCount;
    for (; remaining != 0; --remaining)
    {
        const size_t smallIndex = size_t(remaining) - 1;
        size_t size = smallIndex << 4;
        size_t alignment;
        if (size > 512)
        {
            size = 640;
            alignment = 128;
        }
        else if (size == 512)
            alignment = 128;
        else if (size >= 256)
            alignment = 64;
        else
            alignment = size >= 64 ? 32 : 16;

        const size_t blockSize = (size - 1 + alignment) & ~(alignment - 1);
        const unsigned int row = static_cast<unsigned int>(blockSize >> 4);
        if (row != previousSmallRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousSmallRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        unsigned short* table = pSmallRowIndexA;
        table[smallIndex] = rowIndex;
    }

    remaining = largeCount;
    unsigned int previousLargeRow = largeCount;
    for (; remaining != 0; --remaining)
    {
        const size_t size = size_t(remaining) << 10;
        size_t blockSize;
        if (size > 4096)
            blockSize = 8192;
        else if (size > 2048)
            blockSize = 4096;
        else
            blockSize = size > 1024 ? 2048 : 1024;

        const unsigned int row = (static_cast<unsigned int>(blockSize) - 1) >> 10;
        if (row != previousLargeRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousLargeRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        pLargeRowIndexA[remaining - 1] = rowIndex;
    }

    pListA = reinterpret_cast<HeapBlock**>(cursor);
    cursor += smallCount * sizeof(*pListA);
    char* listStart = reinterpret_cast<char*>(pListA);
    memset(listStart, 0, cursor - listStart);

    pLargeFreeTreeA = reinterpret_cast<HeapBlockFreeHead**>(cursor);
    cursor += 32 * sizeof(*pLargeFreeTreeA);
    char* treeStart = reinterpret_cast<char*>(pLargeFreeTreeA);
    memset(treeStart, 0, cursor - treeStart);

    pBlockStart = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(cursor) + 127) & ~uintptr_t(127));
    pAllocEnd = pBlockStart;
}
}   // namespace ns_bhkThreadMemorySource_ConstructTables

// @f4 0x141e22e20
namespace ns_bhkThreadMemorySource_RequestHeapBlock {
struct HeapBlock;          // src: PDB 1.10.155
struct HeapBlockFreeHead;  // src: PDB 1.10.155

// Header in front of every block the thread memory source hands out.
struct HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        struct { HeapBlock* pPrevFree; } Free;
        struct
        {
            unsigned int uiMemContext : 8;
            unsigned int uiStackTrace : 22;
            unsigned int uiCheckPoint : 2;
        } Used;
    } FreeOrUsed;
    HeapBlock* pNextFree;

    // Marks a block that carries a stack trace request on its current context.
    bool IsContinuation() const  // src: reasoned
    {
        return ((uiMemSize >> 61) & 1) != 0;
    }
};

// First free block of a run; also a node of the large free tree.
struct HeapBlockFreeHead : HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;
};

// Per-thread block cache in front of the main Havok memory source.
struct bhkThreadMemorySource  // src: PDB 1.10.155
{
    char m_header[0x50];                  // allocator bases, lock and row index tables
    HeapBlock** pListA;                   // 0x50  free block heads by sixteen-byte row
    HeapBlockFreeHead** pLargeFreeTreeA;  // 0x58  free trees by kilobyte row
    HeapBlock* pFirstBlock;               // 0x60
    HeapBlock* pLastBlock;                // 0x68
    void* pMemoryRoot;                    // 0x70
    char* pAllocBase;                     // 0x78
    char* pBlockStart;                    // 0x80
    char* pAllocEnd;                      // 0x88

private:
    HeapBlock* RequestHeapBlock(int ainBytes);  // src: PC_PDB_2019 0x141e22e20
};

HeapBlockFreeHead* HeapBlockFreeHead_TreeSearch(HeapBlockFreeHead* pNode, unsigned __int64 uiBytes);

// src: PC_PDB_2019 0x141e22e20
HeapBlock* bhkThreadMemorySource::RequestHeapBlock(int ainBytes)
{
    unsigned __int64 uiBytes = ainBytes;
    HeapBlock* pResult = nullptr;
    __int64 iRow = (int)((uiBytes + 15) >> 4);

    // Small blocks: first non-empty free list at or above the requested row.
    if (iRow < 41)
    {
        HeapBlock** ppFree = &this->pListA[iRow];
        do
        {
            pResult = *ppFree;
            ++iRow;
            ++ppFree;
            if (pResult != nullptr)
                return pResult;
        } while (iRow < 41);
    }

    // Large blocks: search the free trees, starting at the tree for this size.
    int iBit = 0;
    _BitScanReverse((unsigned long*)&iBit, (unsigned long)((uiBytes + 1023) >> 10));
    __int64 iTree = iBit;
    HeapBlockFreeHead* pRun;
    HeapBlockFreeHead* pRunStart;
    do
    {
        pRun = HeapBlockFreeHead_TreeSearch(this->pLargeFreeTreeA[iTree], uiBytes);
        pRunStart = pRun;
        if (pRun != nullptr)
            goto ScanRun;
    } while (++iTree < 32);
    goto Done;

ScanRun:
    for (HeapBlock* pBlock = pRun; pBlock != nullptr; pBlock = pBlock->pNextFree)
    {
        // The first block of the run and a traced block each score one higher;
        // an offset of all ones marks a block that must not be handed out.
        unsigned int uiOffset = (unsigned int)(__int64)pBlock - (unsigned int)(__int64)this->pBlockStart;
        if (pBlock == pRunStart)
            ++uiOffset;
        if (pBlock->IsContinuation())
            ++uiOffset;
        if (uiOffset < 0xFFFFFFFFu)
            pResult = pBlock;
    }

Done:
    return pResult;
}
}   // namespace ns_bhkThreadMemorySource_RequestHeapBlock

// @f4 0x141e22f10
namespace ns_bhkThreadMemorySource_TryUseBlockForAllocation {
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *lpAddress, unsigned __int64 dwSize,
                                                             unsigned long flAllocationType, unsigned long flProtect);

extern BSFixedString AllocNameC_bhkThreadMemorySource;

class HeapBlock {
public:
  enum : unsigned __int64 {
    SIZE_MASK = 0x1fffffffffffffffULL,
    FLAG_MASK = 0xe000000000000000ULL,
    UNCOMMITTED = 0x2000000000000000ULL,
  };
  unsigned __int64 uiSizeAndFlags;
  HeapBlock *pPrevBlock;
  void *pad10[2];

  unsigned __int64 GetSize() const { return uiSizeAndFlags & SIZE_MASK; }
  char *GetData() { return reinterpret_cast<char *>(this + 1); }
  HeapBlock *GetNextBlock() { return reinterpret_cast<HeapBlock *>(GetData() + GetSize()); }
  void InitAsFree(unsigned __int64 aiSize);
};

class bhkThreadMemorySource {
public:
  char pad00[0x68];
  HeapBlock *pLastBlock;
  char pad70[0xcc - 0x70];
  int iTotalBlocks;
  bool bAllowDecommits;

private:
  void RemoveFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void AddFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void MergeBlocksAdjacentToUpwards(HeapBlock *apBlock);
  void DecommitPages(HeapBlock *apBlock);
  void CleanEndBlocks();
  bool TryCommitPages(HeapBlock *apBlock);
  bool TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin);
};

static __forceinline char *AlignUp(char *p) {
  return reinterpret_cast<char *>((reinterpret_cast<unsigned __int64>(p) + 0x3ffff) & ~0x3ffffULL);
}
static __forceinline char *AlignDown(char *p) {
  return reinterpret_cast<char *>(reinterpret_cast<unsigned __int64>(p) & ~0x3ffffULL);
}
// src: PC_PDB_2019 0x141e22f10
bool bhkThreadMemorySource::TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin) {
  bool bResult = false;
  int iSize = static_cast<int>(apBlock->GetSize());
  unsigned __int64 uiRemaining = iSize - ainBytes;
  RemoveFreeBlock(apBlock, iSize);
  if (static_cast<unsigned int>(uiRemaining) >= aiSplitMin + sizeof(HeapBlock)) {
    HeapBlock *pNewBlock = reinterpret_cast<HeapBlock *>(apBlock->GetData() + ainBytes);
    unsigned __int64 uiNewSize = uiRemaining - sizeof(HeapBlock);
    unsigned __int64 uiUncommitted = apBlock->uiSizeAndFlags & HeapBlock::UNCOMMITTED;
    bool bCommitted = true;
    if (uiUncommitted) {
      char *pEnd = apBlock->GetData() + iSize;
      char *pNewEnd = pNewBlock->GetData() + sizeof(HeapBlock);
      char *pCommitEnd = AlignUp(pEnd < pNewEnd ? pEnd : pNewEnd);
      char *pCommitStart = AlignDown(reinterpret_cast<char *>(apBlock));
      AllocNameC_bhkThreadMemorySource.QString();
      if (!VirtualAlloc(pCommitStart, pCommitEnd - pCommitStart, 0x1000, 4)) {
        bCommitted = false;
      } else {
        if (pCommitEnd == reinterpret_cast<char *>(pNewBlock) + uiRemaining)
          uiUncommitted = 0;
        apBlock->uiSizeAndFlags &= ~HeapBlock::UNCOMMITTED;
      }
    }
    if (bCommitted) {
      pNewBlock->InitAsFree(uiNewSize);
      pNewBlock->pPrevBlock = apBlock;
      pNewBlock->uiSizeAndFlags |= uiUncommitted & HeapBlock::UNCOMMITTED;
      if (apBlock == pLastBlock)
        pLastBlock = pNewBlock;
      else
        pNewBlock->GetNextBlock()->pPrevBlock = pNewBlock;
      AddFreeBlock(pNewBlock, uiNewSize);
      ++iTotalBlocks;
      apBlock->uiSizeAndFlags &= HeapBlock::FLAG_MASK;
      apBlock->uiSizeAndFlags |= ainBytes;
      MergeBlocksAdjacentToUpwards(pNewBlock);
      if (bAllowDecommits)
        DecommitPages(pNewBlock);
      CleanEndBlocks();
      bResult = true;
    }
  } else {
    bResult = TryCommitPages(apBlock);
  }
  if (!bResult)
    AddFreeBlock(apBlock, iSize);
  return bResult;
}
}   // namespace ns_bhkThreadMemorySource_TryUseBlockForAllocation

// @f4 0x142c00aa0
namespace ns_atexit_AllocNameC_bhkThreadMemorySource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_bhkThreadMemorySource;
void BSFixedString_dtor(void *object);

void atexit_AllocNameC_bhkThreadMemorySource() { BSFixedString_dtor(&AllocNameC_bhkThreadMemorySource); }
}   // namespace ns_atexit_AllocNameC_bhkThreadMemorySource
