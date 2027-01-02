// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFindAttackLocation.h"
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

// @f4 0x14110bb80  game/ai/combat/CombatPathBuilder.inl:82
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> const>(const CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>*);

// @f4 0x14110bc30  game/ai/combat/CombatPathBuilder.inl:78
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindAttackLocation>();

// @f4 0x14110d3d0  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x14110d400  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141110bb0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141110c10  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141111400  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x141112440  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x141112470  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x141112510  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetBuilderType() const;

// @f4 0x141112be0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x141112c60  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);

// @f4 0x141113de0  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x141113e60  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x1411160e0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x141116390  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x141116c60  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x141116e00  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x141116e50  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::StartSearch();
