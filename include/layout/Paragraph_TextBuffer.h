// Scaleform::Render::Text::Paragraph::TextBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Paragraph_TextBuffer
{
    wchar_t* pText;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x8];
};   // 0x18
}
