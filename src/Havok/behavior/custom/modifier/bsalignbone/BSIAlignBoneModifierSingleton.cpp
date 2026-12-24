// Functions of Havok/behavior/custom/modifier/bsalignbone/BSIAlignBoneModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720f10
namespace ns_BSIAlignBoneModifierSingleton_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSIAlignBoneModifierSingleton_vftable[];

DispatchObject* BSIAlignBoneModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIAlignBoneModifierSingleton_vftable;
    return self;
}
}   // namespace ns_BSIAlignBoneModifierSingleton_ctor

// @f4 0x141720f30
namespace ns_BSIAlignBoneModifierSingleton_dtor {
struct C141720f30 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIAlignBoneModifierSingleton_vftable;

void BSIAlignBoneModifierSingleton_dtor(C141720f30* self)
{
    self->vptr = &BSIAlignBoneModifierSingleton_vftable;
}
}   // namespace ns_BSIAlignBoneModifierSingleton_dtor

// @f4 0x141720f40
namespace ns_BSIAlignBoneModifierSingleton_scalar_deleting_dtor {
void BSIAlignBoneModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIAlignBoneModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIAlignBoneModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSIAlignBoneModifierSingleton_scalar_deleting_dtor
