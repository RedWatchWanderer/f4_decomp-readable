// Scaleform::Render::ImagePlane: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_ImagePlane
{
    unsigned long Width;   // 0x00
    unsigned long Height;   // 0x04
    unsigned __int64 Pitch;   // 0x08
    unsigned __int64 DataSize;   // 0x10
    unsigned char* pData;   // 0x18
};   // 0x20
}
