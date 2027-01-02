// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFlank.h"
#include "combat/CombatPathingSearchPolicyFlank.h"
#include "combat/CombatPathingGoalPolicyFlankDistant.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathingSearchPolicyDistract.h"
#include "combat/CombatPathBuilderOpen.h"
#include "combat/CombatPathingGoalPolicyDistract.h"
#include "CombatPathBuilderT.h"
#include "combat/CombatPathBuilderStandard.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingSearchPolicy.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x14112aff0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14112b050  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14112b0b0  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14112b110  game/ai/combat/CombatPathBuilder.inl:229
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&);

// @f4 0x14112b990  game/ai/combat/CombatTunnelPath.inl:85
template float CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);

// @f4 0x14112b9b0  game/ai/combat/CombatTunnelPath.inl:85
template float CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);

// @f4 0x14112c4b0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::CreateNavmeshSearch();

// @f4 0x14112c5c0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x14112c6d0  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::CreateNavmeshSearch();

// @f4 0x14112e950  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::FinishSearch();

// @f4 0x14112e9a0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::FinishSearch();

// @f4 0x14112e9f0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::FinishSearch();

// @f4 0x14112ea40  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::FinishSearch();

// @f4 0x14112ea90  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x14112eac0  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x14112eb50  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::GetBuilderType() const;

// @f4 0x14112ec30  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::GetBuilderType() const;

// @f4 0x14112ed10  game/ai/combat/combatpathingrequestgeneric.h:62
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::GetBuilderType() const;

// @f4 0x1411300b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::GetGoalPolicy(unsigned int);

// @f4 0x141130130  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::GetGoalPolicy(unsigned int);

// @f4 0x1411301b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::GetGoalPolicy(unsigned int);

// @f4 0x141130230  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::GetGoalPolicy(unsigned int);

// @f4 0x1411302b0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x141130330  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);

// @f4 0x141133f00  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::GetSearchPolicy(unsigned int);

// @f4 0x141133f80  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::GetSearchPolicy(unsigned int);

// @f4 0x141134000  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::GetSearchPolicy(unsigned int);

// @f4 0x141134080  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::GetSearchPolicy(unsigned int);

// @f4 0x141134100  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x141134180  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x1411348e0  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x141134950  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x141138090  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::Search();

// @f4 0x141138350  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::Search();

// @f4 0x141138c30  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x141138da0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x141139780  game/ai/combat/CombatTunnelPath.inl:20
template void CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::Setup(CombatNavmeshSearch*);

// @f4 0x1411399d0  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x141139a40  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x141139ab0  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x141139ee0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::StartSearch();

// @f4 0x141139f30  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::StartSearch();

// @f4 0x141139f80  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::StartSearch();

// @f4 0x141139fd0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::StartSearch();

// @f4 0x14113a020  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x14113a070  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::StartSearch();
