// Scaleform::GFx::MovieDefImpl::BindTaskData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_MovieDataDef.h"

namespace layout {
struct MovieDefImpl_BindTaskData
{
    char pad00[0x18];
    Ptr_MovieDataDef pDataDef;   // 0x18
    char pad20[0xe0];
};   // 0x100
}
