// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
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
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/ParentSpaceNode.h"
#include "types/TeleportLink.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "AStarSearch.inl"

// @f4 0x14077e210  bspathfinding/astarsearch.h:404
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::Search<BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>&, BSTArray<TeleportLink, BSTArrayHeapAllocator>&, bool);

// @f4 0x14077e390  bspathfinding/astarqueue.h:77
template AStarQueue<ParentSpaceNode, TeleportLink>::AStarQueue();

// @f4 0x14077ed10  bspathfinding/astarqueue.h:101
template void AStarQueue<ParentSpaceNode, TeleportLink>::AddNode(AStarNode<ParentSpaceNode, TeleportLink>*);

// @f4 0x14077ee10  bspathfinding/astarsearch.h:312
template AStarNode<ParentSpaceNode, TeleportLink>* AStarSearch<ParentSpaceNode, TeleportLink, 1>::AddStartNode(unsigned __int64, const ParentSpaceNode&, float);

// @f4 0x14077ef90  bspathfinding/astarnodeheap.h:110
template AStarNode<ParentSpaceNode, TeleportLink>* AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>::AllocateNode(const ParentSpaceNode&);

// @f4 0x14077efe0  bspathfinding/astarnodeheap.h:93
template AStarNode<ParentSpaceNode, TeleportLink>* AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>::AllocateNode();

// @f4 0x14077f020  bspathfinding/astarsearch.h:489
template AStarNode<ParentSpaceNode, TeleportLink>* AStarSearch<ParentSpaceNode, TeleportLink, 1>::BuildNodePath();

// @f4 0x14077f080  bspathfinding/astarsearch.h:502
template void AStarSearch<ParentSpaceNode, TeleportLink, 1>::BuildPathStart();

// @f4 0x14077f2c0  bspathfinding/astarsearch.h:237
template bool AStarSearch<ParentSpaceNode, TeleportLink, 1>::CheckSearchTimer() const;

// @f4 0x14077f790  bspathfinding/astarsearch.h:719
template CREATE_ASTARNODE_RESULT AStarSearch<ParentSpaceNode, TeleportLink, 1>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<ParentSpaceNode, TeleportLink>*&);

// @f4 0x14077f7c0  bspathfinding/astarsearch.h:733
template CREATE_ASTARNODE_RESULT AStarSearch<ParentSpaceNode, TeleportLink, 1>::GetOrCreateAStarNode(unsigned __int64, float, const ParentSpaceNode&, AStarNode<ParentSpaceNode, TeleportLink>*&);
