// Scaleform::GFx::MovieDataDef::FrameLabelInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/StringDH.h"

namespace layout {
struct MovieDataDef_FrameLabelInfo
{
    StringDH Name;   // 0x00
    unsigned long Number;   // 0x10
    char pad14[0x4];
};   // 0x18
}
