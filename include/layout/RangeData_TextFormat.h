// Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_TextFormat.h"

namespace layout {
struct RangeData_TextFormat
{
    char pad00[0x10];
    Ptr_TextFormat Data;   // 0x10
};   // 0x18
}
