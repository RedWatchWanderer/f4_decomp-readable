// TESRegionObject: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/TESRegionObject_REGION_OBJECT_DATA.h"

namespace layout {
struct TESRegionObject
{
    char pad00[0x10];
    TESRegionObject_REGION_OBJECT_DATA Data;   // 0x10
    char pad3c[0x14];
};   // 0x50
}
