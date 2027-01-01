// BSPlatform::BSUserContent::ReleaseNote: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSStringT_char_DynamicMemoryManagementPol.h"

namespace layout {
struct BSUserContent_ReleaseNote
{
    BSStringT_char_DynamicMemoryManagementPol sDescription;   // 0x00
    BSStringT_char_DynamicMemoryManagementPol sVersionName;   // 0x10
    BSStringT_char_DynamicMemoryManagementPol sPublished;   // 0x20
    BSStringT_char_DynamicMemoryManagementPol sUpdated;   // 0x30
    BSStringT_char_DynamicMemoryManagementPol sId;   // 0x40
    int iVersion;   // 0x50
    char pad54[0x4];
};   // 0x58
}
