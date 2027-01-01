// Scaleform::Render::Text::TextFilter: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Render_BlurFilterParams.h"

namespace layout {
struct Text_TextFilter
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0x10];
    Render_BlurFilterParams ShadowParams;   // 0x1c
    char pad40[0xc];
    unsigned char ShadowAlpha;   // 0x4c
    char pad4d[0x3];
};   // 0x50
}
