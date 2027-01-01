// Scaleform::ArrayData<Scaleform::RangeData<void *>,Scaleform::AllocatorLH<Scaleform::RangeData<void *>,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct RangeData_void;

struct ArrayData_RangeData_void
{
    RangeData_void* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x8];
};   // 0x18
}
