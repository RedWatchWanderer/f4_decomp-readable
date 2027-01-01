// Scaleform::Render::Text::StyledText: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayLH_ParagraphPtrWrapper.h"
#include "layout/Ptr_Allocator.h"
#include "layout/Ptr_ParagraphFormat.h"
#include "layout/Ptr_TextFormat.h"

namespace layout {
struct Text_StyledText
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0x4];
    Ptr_Allocator pTextAllocator;   // 0x10
    ArrayLH_ParagraphPtrWrapper Paragraphs;   // 0x18
    Ptr_ParagraphFormat pDefaultParagraphFormat;   // 0x30
    Ptr_TextFormat pDefaultTextFormat;   // 0x38
    unsigned char RTFlags;   // 0x40
    char pad41[0x7];
};   // 0x48
}
