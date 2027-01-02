// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyRetreat.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathBuilderOpen.h"
#include "CombatPathBuilderT.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingSearchPolicy.h"
#include "CombatPathingRequestGeneric.inl"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x1410fe330  game/ai/combat/CombatPathBuilder.inl:82
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const>(const CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*);

// @f4 0x1410fe3e0  game/ai/combat/CombatPathBuilder.inl:78
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyRetreat>();

// @f4 0x1410fe9d0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1410feb60  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1410feb90  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141100f80  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141100fe0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1411013c0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x141102290  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x1411022c0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x141102310  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetBuilderType() const;

// @f4 0x141102ad0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x141103c20  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x141103ca0  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x141103fb0  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x141104020  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x141105400  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x141105570  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1411059f0  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x141105bc0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x141105c10  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::StartSearch();
