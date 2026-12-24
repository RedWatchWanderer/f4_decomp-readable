// Functions of gamebryo/corelibs/niparticle/NiPSysDragModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c6f2f0
namespace ns_NiPSysDragModifier_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class NiPSysDragModifier : public NiObject {
public:
    // NiPSysDragModifier::NiPSysDragModifier  // src: modding community (Buffout 4 PDB)
    NiPSysDragModifier* NiPSysDragModifier_ctor_void();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysDragModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().Allocate(0x50, 0, false);  // sizeof(NiPSysDragModifier)
    if (memory) {
        return static_cast<NiPSysDragModifier*>(memory)->NiPSysDragModifier_ctor_void();
    }
    return 0;
}
}   // namespace ns_NiPSysDragModifier_CreateObject
