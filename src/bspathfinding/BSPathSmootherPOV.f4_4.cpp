// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/AStarNode.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x1424d3450  bscore/BSTArray.inl:43
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;
template BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, BSTSmallArrayHeapAllocator<96>>::BSTArray();

// @f4 0x1424d4e90  bscore/BSTArray.inl:1188
template void BSTArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, BSTSmallArrayHeapAllocator<96>>::Clear(bool);
