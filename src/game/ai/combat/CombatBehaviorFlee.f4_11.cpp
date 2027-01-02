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
#include "combat/CombatPathingSearchPolicy.h"
#include "combat/CombatPathingGoalPolicyFlee.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x14114b980  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x14114ba00  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x14114c0f0  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x14114c160  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x14114d090  game/ai/combat/CombatPathBuilder.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;

// @f4 0x14114d0a0  game/ai/combat/CombatPathBuilder.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::QCurrentNode() const;

// @f4 0x14114d0b0  game/ai/combat/CombatPathBuilder.h:366
template CombatPathingGoalPolicyFlee& CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();

// @f4 0x14114d0c0  game/ai/combat/CombatPathBuilder.h:366
template CombatPathingGoalPolicyFlee& CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x14114dc20  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x14114dd90  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x14114e220  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x14114e3f0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x14114e440  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::StartSearch();
