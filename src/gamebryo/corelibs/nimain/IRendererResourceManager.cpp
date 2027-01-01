// Functions of gamebryo/corelibs/nimain/IRendererResourceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "types/IRendererResourceManager.h"

// @f4 0x141ba0750  gamebryo/corelibs/nimain/IRendererResourceManager.cpp:19
// The destructor of IRendererResourceManager: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


IRendererResourceManager::~IRendererResourceManager()
{
}

// @f4 0x141ba0760

// src: RTTI (slot 0 of IRendererResourceManager's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IRendererResourceManager* object, unsigned int flags)
{
    object->IRendererResourceManager::~IRendererResourceManager();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
