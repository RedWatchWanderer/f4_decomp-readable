// Scaleform::GFx::MovieDataDef: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_LoadTaskData.h"

namespace layout {
struct MovieDataDef
{
    char pad00[0x40];
    Ptr_LoadTaskData pData;   // 0x40
};   // 0x48
}
