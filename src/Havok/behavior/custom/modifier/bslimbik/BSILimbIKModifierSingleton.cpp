// Functions of Havok/behavior/custom/modifier/bslimbik/BSILimbIKModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171ea20
namespace ns_BSLimbIKModifierCastInfo_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSLimbIKModifierCastInfo_vftable[];

DispatchObject* BSLimbIKModifierCastInfo_ctor(DispatchObject* self)
{
    self->dispatch = BSLimbIKModifierCastInfo_vftable;
    return self;
}
}   // namespace ns_BSLimbIKModifierCastInfo_ctor

// @f4 0x14171ea40
namespace ns_BSLimbIKModifierCastInfo_dtor {
struct C14171ea40 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSLimbIKModifierCastInfo_vftable;

void BSLimbIKModifierCastInfo_dtor(C14171ea40* self)
{
    self->vptr = &BSLimbIKModifierCastInfo_vftable;
}
}   // namespace ns_BSLimbIKModifierCastInfo_dtor

// @f4 0x14171ea60
namespace ns_BSILimbIKModifierSingleton_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSILimbIKModifierSingleton_vftable[];

DispatchObject* BSILimbIKModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSILimbIKModifierSingleton_vftable;
    return self;
}
}   // namespace ns_BSILimbIKModifierSingleton_ctor

// @f4 0x14171ea80
namespace ns_BSILimbIKModifierSingleton_dtor {
struct C14171ea80 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSILimbIKModifierSingleton_vftable;

void BSILimbIKModifierSingleton_dtor(C14171ea80* self)
{
    self->vptr = &BSILimbIKModifierSingleton_vftable;
}
}   // namespace ns_BSILimbIKModifierSingleton_dtor

// @f4 0x14171ea90
namespace ns_BSILimbIKModifierSingleton_scalar_deleting_dtor {
void BSILimbIKModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSILimbIKModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSILimbIKModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSILimbIKModifierSingleton_scalar_deleting_dtor

// @f4 0x14171eac0
namespace ns_BSLimbIKModifierCastInfo_scalar_deleting_dtor {
void BSLimbIKModifierCastInfo_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSLimbIKModifierCastInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLimbIKModifierCastInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSLimbIKModifierCastInfo_scalar_deleting_dtor
