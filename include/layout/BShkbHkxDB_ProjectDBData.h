// BShkbHkxDB::ProjectDBData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BSFixedString_BSTArrayHeapAllocator.h"

namespace layout {
struct BShkbHkxDB_ProjectDBData
{
    char pad00[0xd8];
    BSTArray_BSFixedString_BSTArrayHeapAllocator EventNamesA;   // 0xd8
    char padf0[0x68];
    unsigned int uiLoadedState;   // 0x158
    char pad15c[0x3c];
};   // 0x198
}
