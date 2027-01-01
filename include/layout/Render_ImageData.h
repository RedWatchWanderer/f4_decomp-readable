// Scaleform::Render::ImageData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_Palette.h"

namespace layout {
struct Render_ImagePlane;

struct Render_ImageData
{
    char pad00[0x10];
    Render_ImagePlane* pPlanes;   // 0x10
    Ptr_Palette pPalette;   // 0x18
    char pad20[0x20];
};   // 0x40
}
