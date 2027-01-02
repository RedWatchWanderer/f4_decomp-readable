// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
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
#include "BSTSmartPointer.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingSearchPolicy.h"
#include "combat/CombatTargetLocationSearch.inl"
#include "CombatNavmeshSearchT.inl"
#include "CombatNavmeshSearchTunnel.inl"

// @f4 0x141099b20  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141099bc0  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x14109cd70  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14109cdd0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14109e4e0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x14109e510  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x14109ecb0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x14109ed30  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);

// @f4 0x14109fe60  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x14109fee0  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x1410a0270  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1410a0310  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1410a0cd0  game/ai/combat/CombatPathBuilder.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;

// @f4 0x1410a0ce0  game/ai/combat/CombatPathBuilder.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QCurrentNode() const;

// @f4 0x1410a0d10  game/ai/combat/CombatPathBuilder.h:366
template CombatPathingGoalPolicyFindTargetLocation& CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();

// @f4 0x1410a0d20  game/ai/combat/CombatPathBuilder.h:366
template CombatPathingGoalPolicyFindTargetLocation& CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x1410a0db0  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>& CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();

// @f4 0x1410a0dc0  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyStandard& CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::QSearchPolicy();

// @f4 0x1410a1780  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1410a1a70  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1410a26f0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x1410a2740  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::StartSearch();
