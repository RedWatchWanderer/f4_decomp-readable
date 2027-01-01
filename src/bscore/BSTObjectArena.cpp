// Functions of bscore/BSTObjectArena in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141b13790  bscore/BSTObjectArena.cpp:37

class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void*BSTObjectArenaHeapAlloc::Allocate(uint32_t auiSize) const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize, 0, false);
}


// @f4 0x141b137e0  bscore/BSTObjectArena.cpp:41
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTObjectArenaHeapAlloc::Deallocate(void* apBlock) const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}

// @f4 0x141b13830  bscore/BSTObjectArena.cpp:17
BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase() throw() : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
{
}

// @f4 0x141b13890  bscore/BSTObjectArena.cpp:25
BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase() throw()
{
}

// @f4 0x141b138a0  bscore/BSTObjectArena.cpp:28
void* BSTObjectArenaScrapAlloc::Allocate(unsigned int auiSize) const
{
    return pScrapHeap->Allocate(auiSize, 8);
}

// @f4 0x141b138c0  bscore/BSTObjectArena.cpp:32
void BSTObjectArenaScrapAlloc::Deallocate(void* apBlock) const
{
    pScrapHeap->Deallocate(apBlock);
}
