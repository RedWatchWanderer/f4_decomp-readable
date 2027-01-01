// NiTexture: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class NiTexture;

namespace layout {
struct BSGraphics_Texture;

struct NiTexture
{
    char pad00[0x18];
    unsigned int uiFlags;   // 0x18
    char pad1c[0x4];
    ::NiTexture* m_pkPrev;   // 0x20
    ::NiTexture* m_pkNext;   // 0x28
    char pad30[0x8];
    BSGraphics_Texture* pRendererTexture;   // 0x38
    char pad40[0x8];
};   // 0x48
}
