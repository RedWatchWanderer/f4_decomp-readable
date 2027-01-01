// BSGraphics::Renderer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSGraphics_RendererData.h"

namespace layout {
struct BSGraphics_Renderer
{
    bool bSkipNextPresent;   // 0x00
    char pad01[0xf];
    BSGraphics_RendererData Data;   // 0x10
};   // 0x25d0
}
