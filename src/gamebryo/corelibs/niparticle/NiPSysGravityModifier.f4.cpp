// Functions of gamebryo/corelibs/niparticle/NiPSysGravityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "MemoryManager.h"

// @f4 0x141c5f350  gamebryo/corelibs/niparticle/NiPSysGravityModifier.cpp:353

// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiPSysGravityModifier : public NiObject {
public:
    // NiPSysGravityModifier::NiPSysGravityModifier  // src: modding community (Buffout 4 PDB)
    NiPSysGravityModifier* NiPSysGravityModifier_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysGravityModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = MemoryManager::Instance().Allocate(0x60, 0, false);  // sizeof(NiPSysGravityModifier)
    if (memory) {
        return static_cast<NiPSysGravityModifier*>(memory)->NiPSysGravityModifier_ctor();
    }
    return 0;
}
