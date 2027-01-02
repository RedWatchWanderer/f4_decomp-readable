// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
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
#include "combat/CombatNavmeshSearchNode.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "AStarSearch.inl"

// @f4 0x140869810  bspathfinding/astarqueue.h:101
template void AStarQueue<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>::AddNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x14086a8e0  bspathfinding/astarnodeheap.h:93
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarNodeHeap<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 512>::AllocateNode();

// @f4 0x14086b1f0  bspathfinding/astarsearch.h:489
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::BuildNodePath();

// @f4 0x14086baf0  bspathfinding/astarsearch.h:502
template void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::BuildPathStart();

// @f4 0x14086c3c0  bspathfinding/astarsearch.h:237
template bool AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::CheckSearchTimer() const;
