// Functions of bscore/BSTObjectArena in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"

// @f4 0x141b13790  bscore/BSTObjectArena.cpp:37

void*BSTObjectArenaHeapAlloc::Allocate(uint32_t auiSize) const
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}


// @f4 0x141b137e0  bscore/BSTObjectArena.cpp:41

void BSTObjectArenaHeapAlloc_Deallocate(void*, void* apBlock)
{
    MemoryManager::Instance().Deallocate(apBlock, false);
}

// @f4 0x141b13830  bscore/BSTObjectArena.cpp:17
namespace ns_BSTObjectArenaScrapAllocBase_ctor {

void* BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apArg1)
{
    void* result = MemoryManager::Instance().GetThreadScrapHeap();
    apArg1->pScrapHeap = result;
    return apArg1;
}
}   // namespace ns_BSTObjectArenaScrapAllocBase_ctor

// @f4 0x141b13890  bscore/BSTObjectArena.cpp:25
// Does nothing (an empty override or callback).
void BSTObjectArenaScrapAllocBase_dtor()
{
}

// @f4 0x141b138a0  bscore/BSTObjectArena.cpp:28

extern "C" void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t count, uint64_t itemSize);

// A holder of the thread scrap heap.  src: reasoned name
struct ScrapHeapRef {
    ScrapHeap* pScrapHeap;   // +0x00
};

// Allocates an array from the holder's scrap heap.
void* BSTObjectArenaScrapAlloc_Allocate(ScrapHeapRef* self, uint32_t auiSize)
{
    return ScrapHeap_Allocate(self->pScrapHeap, auiSize, 8);
}

// @f4 0x141b138c0  bscore/BSTObjectArena.cpp:32
void ScrapHeap_Deallocate(void*);

void BSTObjectArenaScrapAlloc_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
