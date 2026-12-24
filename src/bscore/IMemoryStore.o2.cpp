// Functions of bscore/IMemoryStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141b1e000
namespace ns_IMemoryStore_TryAllocateImpl {
class ScrapHeap;

int IMemoryStore_TryAllocateImpl(const ScrapHeap*)
{
    return 0;
}
}   // namespace ns_IMemoryStore_TryAllocateImpl

// @f4 0x141b1e010
namespace ns_IMemoryStore_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (.?AVIMemoryStore@@)
class IMemoryStore : public IMemoryStoreBase {
public:
    virtual ~IMemoryStore() {}
};

// src: RTTI (slot 0 of IMemoryStore's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStore* object, unsigned int flags)
{
    object->IMemoryStore::~IMemoryStore();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMemoryStore_scalar_deleting_dtor

// @f4 0x141b1e060
namespace ns_IMemoryStoreBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (slot 0 of IMemoryStoreBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStoreBase* object, unsigned int flags)
{
    object->IMemoryStoreBase::~IMemoryStoreBase();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMemoryStoreBase_scalar_deleting_dtor
