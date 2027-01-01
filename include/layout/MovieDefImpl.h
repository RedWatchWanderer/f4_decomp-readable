// Scaleform::GFx::MovieDefImpl: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_BindTaskData.h"

namespace layout {
struct MovieDefImpl
{
    char pad00[0x38];
    Ptr_BindTaskData pBindData;   // 0x38
};   // 0x40
}
