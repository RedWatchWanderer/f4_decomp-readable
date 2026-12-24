// Functions of Havok/behavior/custom/modifier/bsdirectat/BSIDirectAtModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739870
namespace ns_BSIDirectAtModifierSingleton_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSIDirectAtModifierSingleton_vftable[];

DispatchObject* BSIDirectAtModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIDirectAtModifierSingleton_vftable;
    return self;
}
}   // namespace ns_BSIDirectAtModifierSingleton_ctor

// @f4 0x141739890
namespace ns_BSIDirectAtModifierSingleton_dtor {
struct C141739890 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIDirectAtModifierSingleton_vftable;

void BSIDirectAtModifierSingleton_dtor(C141739890* self)
{
    self->vptr = &BSIDirectAtModifierSingleton_vftable;
}
}   // namespace ns_BSIDirectAtModifierSingleton_dtor

// @f4 0x1417398a0
namespace ns_BSIDirectAtModifierSingleton_scalar_deleting_dtor {
void BSIDirectAtModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIDirectAtModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIDirectAtModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSIDirectAtModifierSingleton_scalar_deleting_dtor
