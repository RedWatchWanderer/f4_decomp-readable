// EffectItemData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct EffectItemData
{
    float fMagnitude;   // 0x00
    int iArea;   // 0x04
    int iDuration;   // 0x08
};   // 0xc
}
