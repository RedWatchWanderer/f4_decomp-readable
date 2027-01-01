// Scaleform::GFx::AS3::VMAppDomain: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_MultinameHash_Traits.h"
#include "layout/ArrayLH_VMAppDomain.h"

namespace layout {
struct AS3_VMAppDomain
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x4];
    AS3_VMAppDomain* ParentDomain;   // 0x28
    AS3_MultinameHash_Traits ClassTraitsSet;   // 0x30
    ArrayLH_VMAppDomain ChildDomains;   // 0x40
};   // 0x58
}
