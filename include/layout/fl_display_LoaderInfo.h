// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_SPtr_DisplayObject.h"
#include "layout/AS3_SPtr_Loader.h"

namespace layout {
struct fl_display_LoaderInfo
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x3c];
    AS3_SPtr_DisplayObject Content;   // 0x60
    AS3_SPtr_Loader pLoader;   // 0x68
    char pad70[0x8];
};   // 0x78
}
