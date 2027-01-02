// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyInvestigateLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathingGoalPolicySearch.h"
#include "combat/CombatPathingGoalPolicySearchWander.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x1411b7730  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1411b7a00  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1411b7cd0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1411b7f80  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1411b8230  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();

// @f4 0x1411b83a0  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1411b8fc0  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x1411b9040  game/ai/combat/combatpathingrequestgeneric.inl:30
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch*);

// @f4 0x1411b94a0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x1411b9500  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::StartSearch();

// @f4 0x1411b9560  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x1411b95b0  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::StartSearch();

// @f4 0x1411b9600  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();

// @f4 0x1411b9650  game/ai/combat/CombatPathBuilder.inl:361
template bool CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::StartSearch();
