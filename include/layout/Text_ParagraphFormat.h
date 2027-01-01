// Scaleform::Render::Text::ParagraphFormat: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Text_ParagraphFormat
{
    char pad00[0x8];
    unsigned int RefCount;   // 0x08
    char pad0c[0x4];
    unsigned int* pTabStops;   // 0x10
    char pad18[0x10];
};   // 0x28
}
