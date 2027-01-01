// Scaleform::ArrayDataDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::fl::Catch>,Scaleform::AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::fl::Catch>,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct AS3_SPtr_Catch;

struct ArrayDataDH_Catch
{
    AS3_SPtr_Catch* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x10];
};   // 0x20
}
