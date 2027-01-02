// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyCovered.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathingSearchPolicyCovered.h"
#include "combat/CombatPathingGoalPolicyStandard.h"
#include "combat/CombatPathBuilderOpen.h"
#include "CombatPathBuilderT.h"
#include "combat/CombatPathBuilderStandard.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingSearchPolicy.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x1408b26f0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b27b0  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b2910  game/ai/combat/CombatPathBuilder.inl:203
template CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b2a50  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b2a80  game/ai/combat/CombatTunnelPath.inl:96
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b2ab0  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b2ae0  game/ai/combat/CombatPathBuilder.h:175
template CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1408b6290  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1408b6390  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1408b6490  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1408b6830  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1408b6890  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1408b68f0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1408b6950  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1408b69b0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x1408b6de0  game/ai/combat/CombatTunnelPath.inl:85
template float CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);

// @f4 0x1408b7610  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x1408b7720  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x1408b8ca0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x1408b8cd0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::FinishSearch();

// @f4 0x1408b8d00  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x1408b8d30  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x1408b8d60  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x1408b93b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x1408b9430  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::GetGoalPolicy(unsigned int);

// @f4 0x1408b94b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);

// @f4 0x1408b9530  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x1408b95b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);

// @f4 0x1408bbe90  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x1408bbf10  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::GetSearchPolicy(unsigned int);

// @f4 0x1408bbf90  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x1408bc010  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x1408bc090  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x1408bc400  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1408bc470  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1408bcdc0  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyCovered& CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::QSearchPolicy();

// @f4 0x1408bcdd0  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyStandard& CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::QSearchPolicy();

// @f4 0x1408bcde0  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>& CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();

// @f4 0x1408bcdf0  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyStandard& CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::QSearchPolicy();

// @f4 0x1408bce80  game/ai/combat/CombatTunnelPath.h:40
template bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::QTunneled() const;

// @f4 0x1408bd580  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1408bd850  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::Search();

// @f4 0x1408bdb20  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1408bddf0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1408be0a0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1408bee00  game/ai/combat/CombatTunnelPath.inl:20
template void CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(CombatNavmeshSearch*);

// @f4 0x1408bf060  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x1408bf0c0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::StartSearch();

// @f4 0x1408bf120  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::StartSearch();

// @f4 0x1408bf180  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x1408bf1d0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::StartSearch();
