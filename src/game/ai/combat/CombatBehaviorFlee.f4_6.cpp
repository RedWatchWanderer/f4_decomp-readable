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
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathingGoalPolicyFlee.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "CombatPathUtilities.inl"
#include "CombatPathRequest.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x141140570  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x141140750  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x141140d20  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicyFindCover&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x141140dd0  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicyFindCover&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x141140e80  game/ai/combat/CombatPathUtilities.h:56
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFlee>(Actor*, const CombatPathingGoalPolicyFlee&, CombatFlagsT<__int64>);

// @f4 0x141140f20  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicyFlee&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x141140fc0  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicyFlee&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411483a0  game/ai/combat/combatpathingrequestgeneric.h:63
template CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
