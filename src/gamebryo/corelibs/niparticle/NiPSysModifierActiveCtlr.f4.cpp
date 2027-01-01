// Functions of gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c74f30  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:79

struct NiObject {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char NiPSysModifierActiveCtlr_vftable;
void NiPSysModifierBoolCtlr_ctor(NiObject* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
NiObject* NiPSysModifierActiveCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    NiObject* object = static_cast<NiObject*>(MemoryManager::Instance().Allocate(0x60, 0, false));    NiObject* result = 0;
    if (object) {
        NiPSysModifierBoolCtlr_ctor(object);
        object->vtable = &NiPSysModifierActiveCtlr_vftable;
        result = object;
    }
    return result;
}

