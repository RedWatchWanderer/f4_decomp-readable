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
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "combat/CombatNavmeshSearchNode.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "AStarSearch.inl"

// @f4 0x140874d60  bspathfinding/astarsearch.h:719
template CREATE_ASTARNODE_RESULT AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*&);

// @f4 0x140874d90  bspathfinding/astarsearch.h:733
template CREATE_ASTARNODE_RESULT AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode(unsigned __int64, float, const CombatNavmeshSearchNode&, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*&);

// @f4 0x140878e80  bspathfinding/astarqueue.h:131
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarQueue<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>::PopFront();
