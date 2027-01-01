// Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc,Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct MovieImpl_FontDesc;

struct ArrayData_FontDesc
{
    MovieImpl_FontDesc* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x8];
};   // 0x18
}
