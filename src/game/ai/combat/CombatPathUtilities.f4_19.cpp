// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x14122c380  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x14122c400  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x14122c700  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x14122c770  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);
