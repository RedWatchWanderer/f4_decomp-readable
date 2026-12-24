// Functions of shared/misc/BSClonePool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401cb9d0
namespace ns_BSCloneReserver_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern void* BSTSingletonSDMBase_pinstanceS_51;           // clone pool

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSClonePools_KillClones(void* pool, void* object, uint32_t count) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;   // 0x08
};

struct NiPointer
{
    NiRefObject* object;
};

// src: RTTI (BSCloneReserver, virtual slot 0: deleting destructor)
class BSCloneReserver : public NiRefObject
{
public:
    virtual ~BSCloneReserver()
    {
        if (object.object && count && BSTSingletonSDMBase_pinstanceS_51)
            BSClonePools_KillClones(BSTSingletonSDMBase_pinstanceS_51, object.object, count);
        NiRefObject* held = object.object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    void* BSCloneReserver_scalar_deleting_dtor(uint32_t flags);

    NiPointer object;   // 0x10
    uint32_t count;               // 0x18
};

// Destroys the reserver (returning its reserved clones to the pool) and frees it when bit 0 is set.
void* BSCloneReserver::BSCloneReserver_scalar_deleting_dtor(uint32_t flags)
{
    this->BSCloneReserver::~BSCloneReserver();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSCloneReserver_scalar_deleting_dtor
