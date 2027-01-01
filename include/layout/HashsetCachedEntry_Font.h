// Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>,Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> > >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_Font.h"

namespace layout {
struct HashsetCachedEntry_Font
{
    __int64 NextInChain;   // 0x00
    char pad08[0x8];
    Ptr_Font Value;   // 0x10
};   // 0x18
}
