// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathSmootherPOVNode.h"

namespace layout {
struct AStarNode_BSPathSmootherPOVNode
{
    float fCost;   // 0x00
    float fHeuristic;   // 0x04
    BSPathSmootherPOVNode NodeData;   // 0x08
    char pad18[0x80];
};   // 0x98
}
