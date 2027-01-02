// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NISQRT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BSPathSmootherPOVNode.h"
#include "types/BSPathSmootherPOVLink.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "AStarSearch.inl"

// @f4 0x1424d3000  bspathfinding/astarqueue.h:77
template AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AStarQueue();

// @f4 0x1424d4750  bspathfinding/astarqueue.h:101
template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*);

// @f4 0x1424d4860  bspathfinding/astarsearch.h:312
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AddStartNode(unsigned __int64, const BSPathSmootherPOVNode&, float);

// @f4 0x1424d4b80  bspathfinding/astarsearch.h:489
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath();

// @f4 0x1424d4c00  bspathfinding/astarsearch.h:502
template void AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildPathStart();

// @f4 0x1424d4e20  bspathfinding/astarsearch.h:237
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::CheckSearchTimer() const;

// @f4 0x1424d56b0  bspathfinding/astarsearch.h:733
template CREATE_ASTARNODE_RESULT AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::GetOrCreateAStarNode(unsigned __int64, float, const BSPathSmootherPOVNode&, AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*&);

// @f4 0x1424d5990  bspathfinding/astarqueue.h:131
template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();

// @f4 0x1424d5a30  bspathfinding/AStarNode.h:192
template float AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QCost() const;

// @f4 0x1424d5a50  bspathfinding/AStarNode.h:221
template float AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QFitness() const;

// @f4 0x1424d5a90  bspathfinding/AStarNode.h:206
template float AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QHeuristic() const;

// @f4 0x1424d5ae0  bspathfinding/AStarNode.h:154
template const BSPathSmootherPOVNode& AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QNodeData() const;

// @f4 0x1424d5af0  bspathfinding/AStarNode.h:179
template BSPathSmootherPOVLink& AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QParentLink();

// @f4 0x1424d5b00  bspathfinding/AStarNode.h:173
template const BSPathSmootherPOVLink& AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::QParentLink() const;

// @f4 0x1424d5b30  bspathfinding/astarsearch.h:211
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::QSearchFinished() const;

// @f4 0x1424d5b40  bspathfinding/astarsearch.h:210
template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::QSearchStarted() const;
