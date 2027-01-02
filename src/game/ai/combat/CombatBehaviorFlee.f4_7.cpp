// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFlee.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathBuilderOpen.h"
#include "CombatPathBuilderT.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "CombatPathingRequestGeneric.inl"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x141142000  game/ai/combat/CombatPathBuilder.inl:82
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard> const>(const CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*);

// @f4 0x1411420b0  game/ai/combat/CombatPathBuilder.inl:78
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFlee>();

// @f4 0x1411439d0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141143b60  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141143b90  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141147a50  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x141147b50  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x141147c50  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141147cb0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1411483c0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x141149b20  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x141149b50  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x141149ba0  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::GetBuilderType() const;

// @f4 0x14114a7d0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x14114a850  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
