// TESPackage: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/PACKAGE_DATA.h"

class TESPackageData;

namespace layout {
struct TESPackage
{
    char pad00[0x20];
    PACKAGE_DATA PackData;   // 0x20
    char pad2c[0x4];
    ::TESPackageData* pPackData;   // 0x30
    char pad38[0x90];
};   // 0xc8
}
