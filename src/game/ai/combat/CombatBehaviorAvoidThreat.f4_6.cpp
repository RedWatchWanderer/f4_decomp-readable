// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyAvoidThreat.h"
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

// @f4 0x1410e6e60  game/ai/combat/CombatPathBuilder.inl:82
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> const>(const CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>*);

// @f4 0x1410e6f10  game/ai/combat/CombatPathBuilder.inl:78
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyAvoidThreat>();

// @f4 0x1410e80f0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1410e8210  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1410e8240  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1410eb330  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1410eb430  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1410eb530  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1410eb590  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1410ebd70  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x1410ecf30  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x1410ecf60  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x1410ed020  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::GetBuilderType() const;

// @f4 0x1410ed930  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x1410ed9b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);

// @f4 0x1410eeac0  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x1410eeb40  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x1410ef020  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1410ef090  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1410f0aa0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1410f0c10  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1410f10a0  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);
