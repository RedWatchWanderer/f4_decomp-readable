// Scaleform::Render::GlyphCache: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/List_TextMeshProvider.h"

namespace layout {
struct Render_GlyphCache
{
    char pad00[0x1240];
    List_TextMeshProvider TextInUse;   // 0x1240
    char pad1250[0xa44];
    bool RasterCacheWarning;   // 0x1c94
    bool RasterTooBigWarning;   // 0x1c95
    char pad1c96[0x2];
};   // 0x1c98
}
