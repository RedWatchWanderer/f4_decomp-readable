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
#include "combat/CombatPathBuilderStandard.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathBuilderT.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "CombatNavmeshSearchT.inl"
#include "CombatNavmeshSearchTunnel.inl"

// @f4 0x14121fa30  game/ai/combat/CombatPathBuilder.inl:162
template CombatNavmeshSearch* CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();

// @f4 0x141221750  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();

// @f4 0x141221780  game/ai/combat/CombatPathBuilder.inl:378
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::FinishSearch();

// @f4 0x141225320  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);

// @f4 0x1412253a0  game/ai/combat/CombatPathBuilder.inl:554
template CombatPathingGoalPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
