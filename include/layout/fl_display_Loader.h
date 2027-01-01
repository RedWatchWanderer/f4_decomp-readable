// Scaleform::GFx::AS3::Instances::fl_display::Loader: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_SPtr_LoaderInfo.h"

namespace layout {
struct fl_display_Loader
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x54];
    AS3_SPtr_LoaderInfo pContentLoaderInfo;   // 0x78
};   // 0x80
}
