// Functions of gamebryo/corelibs/niparticle/NiPSysDragModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "NiObject.h"
#include "MemoryManager.h"

// @f4 0x141c6f2f0  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:170

// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// src: RTTI
class NiPSysDragModifier : public NiObject {
public:
    // NiPSysDragModifier::NiPSysDragModifier  // src: modding community (Buffout 4 PDB)
    NiPSysDragModifier* NiPSysDragModifier_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysDragModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = MemoryManager::Instance().Allocate(0x50, 0, false);  // sizeof(NiPSysDragModifier)
    if (memory) {
        return static_cast<NiPSysDragModifier*>(memory)->NiPSysDragModifier_ctor();
    }
    return 0;
}
