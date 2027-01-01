// Scaleform::GFx::Text::EditorKit::RestrictParams: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/RangeDataArray_void.h"

namespace layout {
struct EditorKit_RestrictParams
{
    RangeDataArray_void RestrictRanges;   // 0x00
    char pad18[0x8];
};   // 0x20
}
