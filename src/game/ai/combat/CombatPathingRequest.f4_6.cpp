// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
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
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathingRequestMultiGoal.h"
#include "combat/CombatPathingGoalPolicyMultiGoal.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathingGoalPolicyStandard.h"
#include "combat/CombatPathingRequestStandard.h"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x1411f0730  game/ai/combat/CombatPathBuilder.inl:53
template CombatPathBuilder* CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestMultiGoal, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>(CombatPathingRequestMultiGoal*, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1411f0820  game/ai/combat/CombatPathBuilder.inl:53
template CombatPathBuilder* CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestMultiGoal, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestMultiGoal*, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1411f0920  game/ai/combat/CombatPathBuilder.inl:53
template CombatPathBuilder* CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestStandard*, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
