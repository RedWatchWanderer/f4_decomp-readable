// Interface3D::Renderer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Interface3D_Renderer
{
    char pad00[0x48];
    float OpacityAlpha;   // 0x48
    bool bEnabled;   // 0x4c
    bool _Offscreen3DEnabled;   // 0x4d
    char pad4e[0x1fa];
};   // 0x248
}
