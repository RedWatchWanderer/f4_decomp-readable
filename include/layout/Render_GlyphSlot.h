// Scaleform::Render::GlyphSlot: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/List_TextNotifier.h"

namespace layout {
struct Render_GlyphSlot
{
    char pad00[0x18];
    Render_GlyphSlot* pPrevInBand;   // 0x18
    Render_GlyphSlot* pNextInBand;   // 0x20
    Render_GlyphSlot* pPrevActive;   // 0x28
    Render_GlyphSlot* pNextActive;   // 0x30
    char pad38[0x18];
    List_TextNotifier TextFields;   // 0x50
    char pad60[0x8];
};   // 0x68
}
