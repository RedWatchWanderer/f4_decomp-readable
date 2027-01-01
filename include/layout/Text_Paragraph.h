// Scaleform::Render::Text::Paragraph: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Paragraph_TextBuffer.h"
#include "layout/Ptr_ParagraphFormat.h"
#include "layout/RangeDataArray_TextFormat.h"

namespace layout {
struct Text_Paragraph
{
    Paragraph_TextBuffer Text;   // 0x00
    Ptr_ParagraphFormat pFormat;   // 0x18
    RangeDataArray_TextFormat FormatInfo;   // 0x20
    char pad38[0xc];
    unsigned short ModCounter;   // 0x44
    char pad46[0x2];
};   // 0x48
}
