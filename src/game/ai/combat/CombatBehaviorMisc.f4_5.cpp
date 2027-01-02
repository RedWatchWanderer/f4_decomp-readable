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
#include "combat/CombatPathingGoalPolicyFindValidLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "combat/CombatPathDestinationLocation.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "CombatPathUtilities.inl"
#include "CombatPathRequest.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x1411711d0  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411713b0  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x141171640  game/ai/combat/CombatPathUtilities.h:56
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindValidLocation>(Actor*, const CombatPathingGoalPolicyFindValidLocation&, CombatFlagsT<__int64>);

// @f4 0x1411716e0  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicyFindValidLocation&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x141171770  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicyFindValidLocation&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x14117aa70  game/ai/combat/combatpathingrequestgeneric.h:63
template CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x14117aa90  game/ai/combat/combatpathingrequestgeneric.h:63
template CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
