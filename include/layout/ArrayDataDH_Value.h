// Scaleform::ArrayDataDH<Scaleform::GFx::AS3::Value,Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct AS3_Value;
struct MemoryHeap;

struct ArrayDataDH_Value
{
    AS3_Value* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x8];
    const MemoryHeap* pHeap;   // 0x18
};   // 0x20
}
