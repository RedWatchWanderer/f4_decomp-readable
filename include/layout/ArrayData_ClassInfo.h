// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *,338>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayDefaultPolicy.h"

namespace layout {
struct Abc_ClassInfo;

struct ArrayData_ClassInfo
{
    Abc_ClassInfo** Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    ArrayDefaultPolicy Policy;   // 0x10
};   // 0x18
}
