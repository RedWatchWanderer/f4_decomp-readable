// Scaleform::Render::Text::HighlightInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Render_Color.h"

namespace layout {
struct Text_HighlightInfo
{
    char pad00[0x4];
    Render_Color TextColor;   // 0x04
    Render_Color UnderlineColor;   // 0x08
    unsigned char Flags;   // 0x0c
    char pad0d[0x3];
};   // 0x10
}
