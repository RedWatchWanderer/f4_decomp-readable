// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyAvoidThreat.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "CombatPathUtilities.inl"
#include "CombatPathRequest.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x1410e60f0  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1410e6470  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicyAvoidThreat&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x1410e64e0  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicyAvoidThreat&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1410ebd50  game/ai/combat/combatpathingrequestgeneric.h:63
template CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
