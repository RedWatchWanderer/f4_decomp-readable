// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_LinearHeap;
struct Render_StrokeVertex;

struct Render_ArrayPaged_StrokeVertex
{
    Render_LinearHeap* pHeap;   // 0x00
    unsigned __int64 Size;   // 0x08
    unsigned __int64 NumPages;   // 0x10
    unsigned __int64 MaxPages;   // 0x18
    Render_StrokeVertex** Pages;   // 0x20
};   // 0x28
}
