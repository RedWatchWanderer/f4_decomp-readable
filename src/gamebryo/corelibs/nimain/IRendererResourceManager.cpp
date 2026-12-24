// Functions of gamebryo/corelibs/nimain/IRendererResourceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141ba0750
namespace ns_IRendererResourceManager_dtor {
// The destructor of IRendererResourceManager: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager();
};

IRendererResourceManager::~IRendererResourceManager()
{
}
}   // namespace ns_IRendererResourceManager_dtor

// @f4 0x141ba0760
namespace ns_IRendererResourceManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIRendererResourceManager@@)
class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager() {}
};

// src: RTTI (slot 0 of IRendererResourceManager's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IRendererResourceManager* object, unsigned int flags)
{
    object->IRendererResourceManager::~IRendererResourceManager();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IRendererResourceManager_scalar_deleting_dtor
