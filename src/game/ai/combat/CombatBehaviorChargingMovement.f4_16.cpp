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
#include "combat/CombatPathingGoalPolicyWithdraw.h"
#include "combat/CombatPathingSearchPolicyWithdraw.h"
#include "combat/CombatPathingGoalPolicyCharge.h"
#include "combat/CombatPathingSearchPolicyCharge.h"
#include "combat/CombatPathBuilderOpen.h"
#include "CombatPathBuilderT.h"
#include "combat/CombatPathBuilderStandard.h"
#include "AStarSearch.inl"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x140868db0  bspathfinding/astarsearch.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddGoalNode(const CombatNavmeshSearchNode&, float, float);

// @f4 0x140869890  bspathfinding/astarsearch.h:338
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(unsigned __int64, const CombatNavmeshSearchNode&, float, float);

// @f4 0x140869fa0  bspathfinding/astarsearch.h:323
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(unsigned __int64, const CombatNavmeshSearchNode&, float, float);

// @f4 0x14086a280  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x14086a480  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14086a4e0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14086a540  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14086a5a0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14086d4c0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::CreateNavmeshSearch();

// @f4 0x14086d5d0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateNavmeshSearch();
