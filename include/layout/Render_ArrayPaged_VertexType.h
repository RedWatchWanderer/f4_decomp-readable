// Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType,4,16>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct GlyphFitter_VertexType;

struct Render_ArrayPaged_VertexType
{
    char pad00[0x8];
    unsigned __int64 Size;   // 0x08
    unsigned __int64 NumPages;   // 0x10
    char pad18[0x8];
    GlyphFitter_VertexType** Pages;   // 0x20
};   // 0x28
}
