// BSGraphics::RendererWindow: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSGraphics_RendererWindow
{
    char pad00[0x10];
    long uiWindowWidth;   // 0x10
    long uiWindowHeight;   // 0x14
    char pad18[0x38];
};   // 0x50
}
