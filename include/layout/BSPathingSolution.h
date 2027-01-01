// BSPathingSolution: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BSPathingNode_BSTArrayHeapAllocator.h"

namespace layout {
struct BSPathingSolution
{
    char pad00[0x90];
    BSTArray_BSPathingNode_BSTArrayHeapAllocator CurrentPathingNodes;   // 0x90
    char pada8[0x5];
    bool bRequestGoalUnused;   // 0xad
    char padae[0x2];
};   // 0xb0
}
