// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e240e0
namespace ns_bhkThreadMemorySource_DecommitPages {
extern "C" {
__declspec(dllimport) int VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
}

// DecommitRegionTail: releases the decommitable tail of a growable region and
// marks the region released.  src: reasoned name from VirtualFree(MEM_DECOMMIT)
// and the packed release bit in the region's state word.
void DecommitRegionTail(int /* managerState */, uint64_t* state) {
    uint64_t used = *state & 0x1fffffffffffffffULL;
    uintptr_t start = ((uintptr_t)state + 0x4003fULL) & ~0x3ffffULL;
    uintptr_t end = ((uintptr_t)state + 0x20ULL + used) & ~0x3ffffULL;
    if (start < end) {
        VirtualFree((void*)start, end - start, 0x4000UL);
        *state |= 0x2000000000000000ULL;
    }
}
}   // namespace ns_bhkThreadMemorySource_DecommitPages

// @f4 0x141e24150
namespace ns_bhkThreadMemorySource_TryCommitPages {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

class BSFixedString
{
public:
    const char* QString() const;
    const char* data;
};

extern BSFixedString AllocNameC_bhkThreadMemorySource;     // AllocNameC

class HeapBlock
{
public:
    uint64_t uiMemSize;
    bool IsUncommitted() const { return (uiMemSize >> 61) & 1; }
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class bhkThreadMemorySource
{
public:
    bool TryCommitPages(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141e24150
bool bhkThreadMemorySource::TryCommitPages(HeapBlock* apBlock)
{
    bool bResult = true;
    if (apBlock->IsUncommitted())
    {
        uint64_t start = (uint64_t)apBlock & ~0x3ffffull;
        uint64_t end = ((uint64_t)apBlock + 0x4001f + (apBlock->uiMemSize & 0x1fffffffffffffffull)) & ~0x3ffffull;
        AllocNameC_bhkThreadMemorySource.QString();
        if (VirtualAlloc((void*)start, end - start, 0x1000, 4))
            apBlock->uiMemSize &= 0xdfffffffffffffffull;
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace ns_bhkThreadMemorySource_TryCommitPages

// @f4 0x141e24230
namespace ns_bhkThreadMemorySource_AllocBlockPage {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long allocationType,
                                                          unsigned long protect);

// Page allocator that commits 2 MB blocks downwards from the top of a reserved range. Each block holds 255
// pages of 8 KB, one 32-byte descriptor per page and a header; blocks with free pages sit on a circular list.

struct PageDescriptor
{
    void* owner;              // 0x00
    PageDescriptor* next;     // 0x08 next free descriptor
    uint64_t data10;          // 0x10
    uint64_t data18;          // 0x18
};

struct Page
{
    char bytes[0x2000];
};

struct PageBlock
{
    Page pages[255];                    // 0x000000
    PageDescriptor descriptors[255];    // 0x1fe000
    PageBlock* prev;                    // 0x1fffe0
    PageBlock* next;                    // 0x1fffe8
    PageDescriptor* freeDescriptors;    // 0x1ffff0
    uint16_t freePages;                 // 0x1ffff8
    uint16_t usedPages;                 // 0x1ffffa
    bool locked;                        // 0x1ffffc
};

struct LockStats;
extern LockStats AllocNameC_bhkThreadMemorySource;
void BSFixedString_QString(LockStats* stats);

struct PageAllocator
{
    char base00[0x90];
    PageBlock* bottom;          // 0x90 lowest address of the reserved range
    PageBlock* top;             // 0x98 lowest committed block
    uint64_t reservedSize;      // 0xa0
    PageBlock* blocks;          // 0xa8 blocks with free pages, fullest first
    PageBlock* current;         // 0xb0
    uint32_t blockCount;        // 0xb8
    uint32_t freePages;         // 0xbc
    uint32_t reservedPages;     // 0xc0
    uint32_t committedBytes;    // 0xc4

    PageDescriptor* bhkThreadMemorySource_AllocBlockPage(void** page, bool grow);
};

PageDescriptor* PageAllocator::bhkThreadMemorySource_AllocBlockPage(void** page, bool grow)
{
    PageDescriptor* result = 0;
    PageBlock* block = 0;
    if (freePages != 0) {
        block = current;
        if (!block) {
            PageBlock* head = blocks;
            block = head;
            for (PageBlock* candidate = head->next; candidate != head; candidate = candidate->next) {
                const uint16_t count = candidate->freePages;
                if (count == 0)
                    break;
                const uint16_t best = block->freePages;
                if (count < best || (count == best && candidate > block))
                    block = candidate;
            }
        }
    } else if (grow) {
        PageBlock* const newBlock = top - 1;
        if (newBlock >= bottom) {
            BSFixedString_QString(&AllocNameC_bhkThreadMemorySource);
            if (VirtualAlloc(newBlock, sizeof(PageBlock), 0x1000, 4)) {
                block = newBlock;
                top = block;
                if (blocks) {
                    block->next = blocks;
                    block->prev = blocks->prev;
                    blocks->prev->next = block;
                    blocks->prev = block;
                } else {
                    block->prev = block;
                    block->next = block;
                }
                blocks = block;
                block->freeDescriptors = 0;
                block->usedPages = 0;
                block->freePages = 255;
                block->locked = false;
                committedBytes += sizeof(PageBlock);
                freePages += 255;
            }
        }
    }

    if (block) {
        PageDescriptor* descriptor = block->freeDescriptors;
        if (descriptor) {
            const ptrdiff_t offset = reinterpret_cast<char*>(descriptor) - reinterpret_cast<char*>(block) - 0x1fe000;
            *page = reinterpret_cast<char*>(block) + ((offset << 8) & ~static_cast<ptrdiff_t>(0x1fff));
            block->freeDescriptors = descriptor->next;
        } else {
            *page = reinterpret_cast<char*>(block) + block->usedPages * static_cast<int>(sizeof(Page));
            descriptor = &block->descriptors[block->usedPages];
            ++block->usedPages;
        }

        if (--block->freePages != 0) {
            --freePages;
            current = block;
        } else if (blocks) {
            PageBlock* next = block->next;
            if (next == block) {
                --freePages;
                current = 0;
            } else {
                if (block == current)
                    current = 0;
                if (block == blocks)
                    blocks = next;
                next->prev = block->prev;
                block->prev->next = next;
                block->next = blocks;
                block->prev = blocks->prev;
                blocks->prev->next = block;
                blocks->prev = block;
                --freePages;
            }
        } else {
            block->next = block;
            block->prev = block;
            --freePages;
            blocks = block;
        }
        result = descriptor;
    }
    return result;
}
}   // namespace ns_bhkThreadMemorySource_AllocBlockPage

// @f4 0x141e24550
namespace ns_bhkThreadMemorySource_FreeBlockPage {
struct PageFreeBlock {
    void* unk00;
    PageFreeBlock* next;
};

// A 2 MB page of equal blocks; its bookkeeping sits at the end of the page.
struct BlockPage {
    char blocks[0x1fffe0];
    BlockPage* prev;
    BlockPage* next;
    PageFreeBlock* freeList;
    unsigned short freeCount;
};

struct BlockPageAllocator {
    char pad00[0x98];
    BlockPage* decommitPage;
    char pad0a0[0x8];
    BlockPage* currentPage;
    BlockPage* firstFreePage;
    char pad0b8[0x4];
    int freeBlocks;
    char pad0c0[0x4];
    unsigned int committedBytes;
    char pad0c8[0x8];
    bool decommitEmptyPages;
};

// src: reasoned name (returns a block to its 2 MB page: free-list push, re-links a page that was full, decommits an emptied page)
void BlockPageAllocator_FreeBlock(BlockPageAllocator* allocator, PageFreeBlock* block, BlockPage* page)
{
    block->next = page->freeList;
    ++page->freeCount;
    page->freeList = block;
    ++allocator->freeBlocks;
    if (page->freeCount == 1) {
        BlockPage* next = page->next;
        if (next != page && page != allocator->currentPage) {
            next->prev = page->prev;
            page->prev->next = next;
            page->next = allocator->currentPage;
            page->prev = allocator->currentPage->prev;
            allocator->currentPage->prev->next = page;
            allocator->currentPage->prev = page;
            allocator->currentPage = page;
        }
        if (allocator->firstFreePage == 0) {
            allocator->firstFreePage = page;
        }
    } else if (page->freeCount == 0xff && allocator->decommitEmptyPages) {
        BlockPage* next = page->next;
        if (next != page && allocator->freeBlocks - 0xff > 0 && page == allocator->decommitPage) {
            if (page == allocator->firstFreePage) {
                allocator->firstFreePage = 0;
            }
            if (page == allocator->currentPage) {
                allocator->currentPage = next;
            }
            next->prev = page->prev;
            page->prev->next = next;
            allocator->decommitPage = (BlockPage*)((char*)allocator->decommitPage + 0x200000);
            VirtualFree(page, 0x200000, MEM_DECOMMIT);
            allocator->freeBlocks -= 0xff;
            allocator->committedBytes -= 0x200000;
        }
    }
}
}   // namespace ns_bhkThreadMemorySource_FreeBlockPage

// @f4 0x141e246f0
namespace ns_bhkThreadMemorySource_ClearFullPages {
struct BlockPage;

struct PageFreeBlock
{
    PageFreeBlock* prev;        // 0x00
    PageFreeBlock* next;        // 0x08
    char pad10[8];
    uint16_t blockCount;        // 0x18
    uint16_t freeCount;         // 0x1a
};

struct PageList
{
    PageFreeBlock* head;        // 0x00
    PageFreeBlock* tail;        // 0x08
    uint32_t blockTotal;        // 0x10
    uint32_t pad14;
    uint32_t byteTotal;         // 0x18
};

struct BlockPageAllocator
{
    char pad00[0x78];
    char* base;                 // 0x78
};

void BlockPageAllocator_FreeBlock(BlockPageAllocator* a, PageFreeBlock* block, BlockPage* page);

void bhkThreadMemorySource_ClearFullPages(BlockPageAllocator* alloc, PageList* list)
{
    PageFreeBlock* first = list->head;
    if (!first)
        return;
    PageFreeBlock* cur = first;
    do {
        if (cur->freeCount == cur->blockCount) {
            PageFreeBlock* page = cur;
            PageFreeBlock* prev = page->prev;
            if (cur == prev) {
                cur = 0;
            } else {
                if (cur == first)
                    first = prev;
                cur = cur->next;
            }
            PageFreeBlock* next = page->next;
            if (next == page) {
                list->head = 0;
                list->tail = 0;
            } else {
                if (page == list->tail)
                    list->tail = 0;
                if (page == list->head)
                    list->head = next;
                next->prev = page->prev;
                page->prev->next = next;
            }
            uint32_t count = page->blockCount;
            page->next = 0;
            page->prev = 0;
            list->byteTotal -= 0x2000;
            list->blockTotal -= count;
            BlockPageAllocator_FreeBlock(alloc, page,
                (BlockPage*)((((char*)page - alloc->base) & 0xffffffffffe00000ULL) + (uintptr_t)alloc->base));
        } else {
            cur = cur->next;
        }
    } while (cur && cur != first);
}
}   // namespace ns_bhkThreadMemorySource_ClearFullPages

// @f4 0x141e247e0
namespace ns_bhkThreadMemorySourceRunPMP {
struct Local20;

struct Local20
{
	unsigned char u0;
	char pad01[0x7];
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_ProcessMemoryProblem(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void bhkThreadMemorySourceRunPMP(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_ProcessMemoryProblem(MemoryManager_Instance_cbuffer, auiArg0, (unsigned int)auiArg1, &kLocal20, auiArg2);
}
}   // namespace ns_bhkThreadMemorySourceRunPMP

// @f4 0x141e24850
namespace ns_IsLargeRowBlockSize {
// True for 1024, 2048, 4096 and 8192.  src: reasoned name
// What the sizes are used for is not known yet.
bool IsSize1KTo8K(int size)
{
    switch (size) {
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_IsLargeRowBlockSize

// @f4 0x141e24880
namespace ns_MemoryManager_AutoEnableFailedAlloc_ctor {
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

bool MemoryManager_EnableFailedAlloc(bool flag);

// Returns MemoryManager_EnableFailedAlloc's answer for `true` as a one-byte boolean returned by value.
Bool MemoryManager_AutoEnableFailedAlloc_ctor()
{
    return Bool(MemoryManager_EnableFailedAlloc(true));
}
}   // namespace ns_MemoryManager_AutoEnableFailedAlloc_ctor

// @f4 0x141e248c0
namespace ns_bhkThreadMemorySource_scalar_deleting_dtor {
void bhkThreadMemorySource_dtor(void* apThis);

void* bhkThreadMemorySource_scalar_deleting_dtor(void* apThis)
{
	bhkThreadMemorySource_dtor(apThis);
	return apThis;
}
}   // namespace ns_bhkThreadMemorySource_scalar_deleting_dtor
