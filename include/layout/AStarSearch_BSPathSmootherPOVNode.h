// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AStarQueue_BSPathSmootherPOVNode.h"
#include "layout/BSPrecisionTimer.h"

namespace layout {
struct AStarNode_BSPathSmootherPOVNode;

struct AStarSearch_BSPathSmootherPOVNode
{
    char pad00[0x68];
    AStarQueue_BSPathSmootherPOVNode SearchQueue;   // 0x68
    AStarNode_BSPathSmootherPOVNode* pBestNodeSoFar;   // 0x110
    AStarNode_BSPathSmootherPOVNode* pLastSearchedNode;   // 0x118
    char pad120[0x8];
    BSPrecisionTimer SearchTimer;   // 0x128
    char pad138[0x78];
};   // 0x1b0
}
