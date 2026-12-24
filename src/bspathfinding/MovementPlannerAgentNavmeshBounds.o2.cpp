// Functions of bspathfinding/MovementPlannerAgentNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548fc0
namespace ns_MovementPlannerAgentNavmeshBounds_ctor {
extern unsigned char MovementPlannerAgentNavmeshBounds_vftable[];
extern unsigned char MovementPlannerAgentNavmeshBounds_vftable_2[];
extern unsigned char MovementPlannerAgentNavmeshBounds_vftable_3[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];

struct RefHandle {
    volatile long refCount;
};

struct LinkHead {
    volatile __int64 next;
};

struct Component {
    void* vtable;
    char pad08[0x10];
    void* vtable2;
    void* vtable3;
    int count;
    __int64 owner;
    char link[8];
    int index;
    int flags;
    float range;
    RefHandle* handle;
    int minValue;
    char pad5c[0x2a4];
    char list[8];
    __int64 extra;
    float scale;
};

__int64 MemoryManager_Allocate(__int64 pool, int size, int alignment, int flags);
void MemoryManager_UpdateInitState(__int64 pool, __int64 state);
LinkHead* BSReadWriteLock_ctor(void* link);
void BSTArrayBase_ctor(void* list);
void MovementAgent_ctor();
void BSTSmartPointerIntrusiveRefCount_Release_NavmeshBoundsBuildObstacleOperation(RefHandle* handle);
RefHandle* NavmeshBoundsBuildObstacleOperation_ctor(__int64 memory);

Component* MovementPlannerAgentNavmeshBounds_ctor(Component* self)
{
    MovementAgent_ctor();
    self->vtable = MovementPlannerAgentNavmeshBounds_vftable;
    RefHandle* handle = 0;
    self->vtable2 = MovementPlannerAgentNavmeshBounds_vftable_2;
    self->count = 0;
    self->owner = 0;
    self->vtable3 = MovementPlannerAgentNavmeshBounds_vftable_3;
    LinkHead* head = BSReadWriteLock_ctor(self->link);
    char* list = self->list;
    head->next;
    self->index = -1;
    self->flags = 0;
    self->range = 3.402823466e+38F;
    self->handle = 0;
    self->minValue = (int)0x80000000;
    BSTArrayBase_ctor(list);
    self->extra = 0;
    self->scale = 1.0f;
    if (*(int*)MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
    __int64 memory = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 760, 0, 0);
    if (memory)
        handle = NavmeshBoundsBuildObstacleOperation_ctor(memory);
    RefHandle* old = self->handle;
    if (handle != old) {
        if (handle)
            _InterlockedIncrement(&handle->refCount);
        self->handle = handle;
        BSTSmartPointerIntrusiveRefCount_Release_NavmeshBoundsBuildObstacleOperation(old);
    }
    return self;
}
}   // namespace ns_MovementPlannerAgentNavmeshBounds_ctor
