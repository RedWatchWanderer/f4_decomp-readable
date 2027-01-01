// Scaleform::Render::Fence: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_Fence
{
    char pad00[0x8];
    unsigned short RefCount;   // 0x08
    unsigned char HasData;   // 0x0a
    char pad0b[0x5];
};   // 0x10
}
