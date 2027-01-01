// Scaleform::GFx::Text::EditorKit: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AutoPtr_RestrictParams.h"
#include "layout/Ptr_CompositionString.h"

namespace layout {
struct Text_EditorKit
{
    char pad00[0x28];
    Ptr_CompositionString pComposStr;   // 0x28
    AutoPtr_RestrictParams pRestrict;   // 0x30
    char pad40[0x60];
    unsigned short Flags;   // 0xa0
    char pada2[0xe];
};   // 0xb0
}
