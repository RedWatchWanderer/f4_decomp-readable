// AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct AStarNode_BSPathSmootherPOVNode;

struct AStarQueue_BSPathSmootherPOVNode
{
    float fMaxFitness;   // 0x00
    char pad04[0x4];
    AStarNode_BSPathSmootherPOVNode* Buckets[20];   // 0x08
};   // 0xa8
}
