// BSGraphics::Texture: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct ID3D11Texture2D;

namespace layout {
struct BSGraphics_Texture
{
    char pad00[0x8];
    ::ID3D11Texture2D* pTexture2D;   // 0x08
    char pad10[0x2c];
    unsigned char uiMinLOD;   // 0x3c
    unsigned char uiDegradeLevel;   // 0x3d
    char pad3e[0x2];
};   // 0x40
}
