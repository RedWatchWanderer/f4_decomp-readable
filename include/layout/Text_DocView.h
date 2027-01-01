// Scaleform::Render::Text::DocView: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Text_TextFilter.h"

namespace layout {
struct DocView_ImageSubstitutor;

struct Text_DocView
{
    char pad00[0x30];
    DocView_ImageSubstitutor* pImageSubstitutor;   // 0x30
    char pad38[0x88];
    unsigned int TextWidth;   // 0xc0
    unsigned int TextHeight;   // 0xc4
    char padc8[0x18];
    Text_TextFilter Filter;   // 0xe0
    char pad130[0x8];
    unsigned long BorderColor;   // 0x138
    unsigned long BackgroundColor;   // 0x13c
    unsigned short FormatCounter;   // 0x140
    char pad142[0x6];
    unsigned char Flags;   // 0x148
    char pad149[0x2];
    unsigned char RTFlags;   // 0x14b
    char pad14c[0x4];
};   // 0x150
}
