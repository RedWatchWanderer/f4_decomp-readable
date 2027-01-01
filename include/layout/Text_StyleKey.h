// Scaleform::GFx::Text::StyleKey: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/StringLH.h"

namespace layout {
struct Text_StyleKey
{
    int Type;   // 0x00
    char pad04[0x4];
    StringLH Value;   // 0x08
    unsigned __int64 HashValue;   // 0x10
};   // 0x18
}
