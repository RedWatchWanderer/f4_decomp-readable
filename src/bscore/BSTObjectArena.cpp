// Functions of bscore/BSTObjectArena in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141b13790
namespace ns_BSTObjectArenaHeapAlloc_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}
}   // namespace ns_BSTObjectArenaHeapAlloc_Allocate

// @f4 0x141b137e0
namespace ns_BSTObjectArenaHeapAlloc_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTObjectArenaHeapAlloc_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTObjectArenaHeapAlloc_Deallocate

// @f4 0x141b13830
namespace ns_BSTObjectArenaScrapAllocBase_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectArenaScrapAllocBase_ctor(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTObjectArenaScrapAllocBase_ctor

// @f4 0x141b13890
namespace ns_BSTObjectArenaScrapAllocBase_dtor {
// Does nothing (an empty override or callback).
void BSTObjectArenaScrapAllocBase_dtor()
{
}
}   // namespace ns_BSTObjectArenaScrapAllocBase_dtor

// @f4 0x141b138a0
namespace ns_BSTObjectArenaScrapAlloc_Allocate {
// The scrap heap that backs the allocation.  src: reasoned name
struct ScrapHeap {
    char pad00[0x08];
};

extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, uint64_t count, uint64_t itemSize);

// A holder of the thread scrap heap.  src: reasoned name
struct ScrapHeapRef {
    ScrapHeap* heap;   // +0x00
};

// Allocates an array from the holder's scrap heap.
void* BSTObjectArenaScrapAlloc_Allocate(ScrapHeapRef* self, uint32_t count)
{
    return ScrapHeap_Allocate_u_int64_u_int64(self->heap, count, 8);
}
}   // namespace ns_BSTObjectArenaScrapAlloc_Allocate

// @f4 0x141b138c0
namespace ns_BSTObjectArenaScrapAlloc_Deallocate {
void ScrapHeap_Deallocate(void*);

void BSTObjectArenaScrapAlloc_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTObjectArenaScrapAlloc_Deallocate
