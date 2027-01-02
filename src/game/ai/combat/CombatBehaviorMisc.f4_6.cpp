// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFindValidLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathBuilderOpen.h"
#include "CombatPathBuilderT.h"
#include "CombatPathingRequestGeneric.inl"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x141172140  game/ai/combat/CombatPathBuilder.inl:82
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> const>(const CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>*);

// @f4 0x1411721f0  game/ai/combat/CombatPathBuilder.inl:82
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> const>(const CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>*);

// @f4 0x141172250  game/ai/combat/CombatPathBuilder.inl:78
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindValidLocation>();

// @f4 0x1411722a0  game/ai/combat/CombatPathBuilder.inl:78
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyReturnToCombatArea>();

// @f4 0x1411741e0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1411742b0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141174370  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141174510  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141174540  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141174570  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1411745a0  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x141179650  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x141179750  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x141179af0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141179b50  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141179bb0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x141179c10  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14117aaa0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x14117abb0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
