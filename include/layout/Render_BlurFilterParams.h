// Scaleform::Render::BlurFilterParams: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Render_Color.h"
#include "layout/Render_Point_float.h"

namespace layout {
struct Render_BlurFilterParams
{
    unsigned int Mode;   // 0x00
    unsigned int Passes;   // 0x04
    float BlurX;   // 0x08
    float BlurY;   // 0x0c
    Render_Point_float Offset;   // 0x10
    float Strength;   // 0x18
    Render_Color Colors[2];   // 0x1c
};   // 0x24
}
