// Scaleform::GFx::AS3::InstanceTraits::Traits: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct InstanceTraits_Traits
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x5c];
    void* pVM;   // 0x80
    char pad88[0x48];
};   // 0xd0
}
