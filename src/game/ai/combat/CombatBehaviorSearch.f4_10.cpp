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
#define BSTSMARTPOINTERCONVERT_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NISQRT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathUtilities.h"
#include "combat/CombatPathingGoalPolicyInvestigateLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/CombatPathingGoalPolicySearch.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathingGoalPolicySearchWander.h"
#include "CombatPathUtilities.inl"
#include "CombatPathRequest.inl"

// @f4 0x14119dbb0  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14119dd90  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x14119df70  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x14119e410  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>(Actor*, const CombatPathingGoalPolicyInvestigateLocation&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14119e5c0  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicySearch&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x14119e670  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicySearch&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x14119e720  game/ai/combat/CombatPathUtilities.h:56
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander>(Actor*, const CombatPathingGoalPolicySearchWander&, CombatFlagsT<__int64>);

// @f4 0x14119e800  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicySearchWander&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x14119e820  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicySearchWander&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);
