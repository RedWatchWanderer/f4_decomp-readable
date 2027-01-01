// Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct StyledText_ParagraphPtrWrapper;

struct ArrayData_ParagraphPtrWrapper
{
    StyledText_ParagraphPtrWrapper* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x8];
};   // 0x18
}
