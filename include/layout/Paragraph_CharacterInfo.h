// Scaleform::Render::Text::Paragraph::CharacterInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_TextFormat.h"

namespace layout {
struct Paragraph_CharacterInfo
{
    Ptr_TextFormat pFormat;   // 0x00
    unsigned __int64 Index;   // 0x08
    wchar_t Character;   // 0x10
    char pad12[0x6];
};   // 0x18
}
