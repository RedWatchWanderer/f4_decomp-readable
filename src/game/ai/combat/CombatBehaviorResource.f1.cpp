// Functions of game/ai/combat/CombatBehaviorResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1410c6370  game/ai/combat/CombatBehaviorResource.cpp:260
// CombatBehaviorAcquireResource_dtor: releases the two references held by the owner and reports
// one of them to the global tracking state.  // src: reasoned name

extern "C" void CombatBehaviorThread_dtor(void* handle);

struct CombatBehaviorResource {
    virtual void destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class CombatBehaviorThread;
struct CombatBehaviorAcquireResource {
    CombatBehaviorResource* spResource;
    uint64_t reserved;
    CombatBehaviorThread* pChildThread;
};

void CombatBehaviorAcquireResource_dtor(CombatBehaviorAcquireResource* self)
{
    char dummy[8];
    char* pd = dummy;
    (void)pd;
    void* handle = self->pChildThread;
    if (handle) {
        CombatBehaviorThread_dtor(handle);
        MemoryManager::Instance().Deallocate(handle, false);
    }
    CombatBehaviorResource* resource = self->spResource;
    if (resource) {
        if (_InterlockedDecrement(&resource->m_uiRefCount) == 0)
            resource->DeleteThis();
    }
}
