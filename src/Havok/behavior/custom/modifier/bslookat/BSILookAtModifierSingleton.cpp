// Functions of Havok/behavior/custom/modifier/bslookat/BSILookAtModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720f70
namespace ns_BSILookAtModifierSingleton_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSILookAtModifierSingleton_vftable[];

DispatchObject* BSILookAtModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSILookAtModifierSingleton_vftable;
    return self;
}
}   // namespace ns_BSILookAtModifierSingleton_ctor

// @f4 0x141720f90
namespace ns_BSILookAtModifierSingleton_dtor {
struct C141720f90 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSILookAtModifierSingleton_vftable;

void BSILookAtModifierSingleton_dtor(C141720f90* self)
{
    self->vptr = &BSILookAtModifierSingleton_vftable;
}
}   // namespace ns_BSILookAtModifierSingleton_dtor

// @f4 0x141720fa0
namespace ns_BSILookAtModifierSingleton_scalar_deleting_dtor {
void BSILookAtModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSILookAtModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSILookAtModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSILookAtModifierSingleton_scalar_deleting_dtor
