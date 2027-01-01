// Scaleform::GFx::AS3::SlotContainerType::Pair: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_SlotInfo.h"
#include "layout/Ptr_ASStringNode.h"

namespace layout {
struct SlotContainerType_Pair
{
    Ptr_ASStringNode Key;   // 0x00
    __int64 Prev;   // 0x08
    AS3_SlotInfo Value;   // 0x10
};   // 0x38
}
