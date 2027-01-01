// Scaleform::GFx::AS3::Traits: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_AbsoluteIndex.h"
#include "layout/ArrayLH_Pair.h"

namespace layout {
struct AS3_Traits
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x4];
    unsigned __int64 FirstOwnSlotNum;   // 0x28
    char pad30[0x8];
    ArrayLH_Pair VArray;   // 0x38
    char pad50[0x8];
    AS3_AbsoluteIndex FirstOwnSlotInd;   // 0x58
    char pad60[0x20];
    void* pVM;   // 0x80
    char pad88[0x40];
};   // 0xc8
}
