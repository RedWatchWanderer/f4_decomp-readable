// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Fence>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>,2>,Scaleform::ArrayConstPolicy<128,64,1> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayConstPolicy.h"

namespace layout {
struct Ptr_Fence;

struct ArrayData_Fence
{
    Ptr_Fence* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    ArrayConstPolicy Policy;   // 0x10
};   // 0x18
}
