// Scaleform::ArrayData<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>,Scaleform::AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>,329>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct AS3_SPtr_VMAppDomain;

struct ArrayData_VMAppDomain
{
    AS3_SPtr_VMAppDomain* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x8];
};   // 0x18
}
