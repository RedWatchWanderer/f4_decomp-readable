// Scaleform::GFx::AS3::ValueStack: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct AS3_Value;

struct AS3_ValueStack
{
    AS3_Value* pCurrent;   // 0x00
    char pad08[0x18];
};   // 0x20
}
