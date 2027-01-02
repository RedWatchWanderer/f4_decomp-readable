// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterPlanarAngleVarCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NewOverloads.h"

// @f4 0x141c71610  gamebryo/corelibs/niparticle/NiPSysEmitterPlanarAngleVarCtlr.cpp:73

struct NiObject {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char NiPSysEmitterPlanarAngleVarCtlr_vftable;
void NiPSysModifierFloatCtlr_ctor(NiObject* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
NiObject* NiPSysEmitterPlanarAngleVarCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    NiObject* object = static_cast<NiObject*>(operator new(0x60));    NiObject* result = 0;
    if (object) {
        NiPSysModifierFloatCtlr_ctor(object);
        object->vtable = &NiPSysEmitterPlanarAngleVarCtlr_vftable;
        result = object;
    }
    return result;
}

