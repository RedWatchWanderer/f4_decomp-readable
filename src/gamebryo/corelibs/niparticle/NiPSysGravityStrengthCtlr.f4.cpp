// Functions of gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c73640  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:73
struct Object {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char NiPSysGravityStrengthCtlr_vftable;
void NiPSysModifierFloatCtlr_ctor(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* NiPSysGravityStrengthCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    Object* object = static_cast<Object*>(MemoryManager::Instance().Allocate(0x60, 0, false));    Object* result = 0;
    if (object) {
        NiPSysModifierFloatCtlr_ctor(object);
        object->vtable = &NiPSysGravityStrengthCtlr_vftable;
        result = object;
    }
    return result;
}
