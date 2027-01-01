// Functions of gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "MemoryManager.h"

// @f4 0x141c72980  gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier.cpp:201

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
class NiPSysGravityFieldModifier : public NiObject {
public:
    // NiPSysGravityFieldModifier::NiPSysGravityFieldModifier  // src: modding community (Buffout 4 PDB)
    NiPSysGravityFieldModifier* NiPSysGravityFieldModifier_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysGravityFieldModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = MemoryManager::Instance().Allocate(0x68, 0, false);  // sizeof(NiPSysGravityFieldModifier)
    if (memory) {
        return static_cast<NiPSysGravityFieldModifier*>(memory)->NiPSysGravityFieldModifier_ctor();
    }
    return 0;
}
