// Functions of game/ai/combat/CombatBehaviorResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410c6370
namespace ns_CombatBehaviorAcquireResource_dtor {
// CombatBehaviorAcquireResource_dtor: releases the two references held by the owner and reports
// one of them to the global tracking state.  // src: reasoned name

extern "C" void CombatBehaviorThread_dtor(void* handle);
extern "C" void MemoryManager_UpdateInitState(uint8_t* tracking, int* state);
extern "C" void MemoryManager_Deallocate(uint8_t* tracking, void* handle, int flags);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct TrackedHandle {
    virtual void destroy();
    virtual void release();
    volatile long refCount;
};

struct Owner {
    TrackedHandle* resource;
    uint64_t reserved;
    void* handle;
};

void CombatBehaviorAcquireResource_dtor(Owner* self)
{
    char dummy[8];
    char* pd = dummy;
    (void)pd;
    void* handle = self->handle;
    if (handle) {
        CombatBehaviorThread_dtor(handle);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, handle, 0);
    }
    TrackedHandle* resource = self->resource;
    if (resource) {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            resource->release();
    }
}
}   // namespace ns_CombatBehaviorAcquireResource_dtor
