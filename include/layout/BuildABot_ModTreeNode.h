// BuildABot::ModTreeNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_Mod.h"

namespace layout {
struct BuildABot_ModTreeNode
{
    char pad00[0x20];
    BSTArray_Mod AvailableModA;   // 0x20
    char pad38[0x14];
    unsigned char ucIndex;   // 0x4c
    char pad4d[0x3];
};   // 0x50
}
