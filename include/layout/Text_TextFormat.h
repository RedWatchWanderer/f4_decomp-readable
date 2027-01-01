// Scaleform::Render::Text::TextFormat: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/StringDH.h"

namespace layout {
struct Text_TextFormat
{
    char pad00[0x8];
    unsigned int RefCount;   // 0x08
    char pad0c[0x14];
    StringDH Url;   // 0x20
    char pad30[0x16];
    unsigned short FontSize;   // 0x46
    char pad48[0x2];
    unsigned short PresentMask;   // 0x4a
    char pad4c[0x4];
};   // 0x50
}
