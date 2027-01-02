// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFindFlankCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "CombatPathUtilities.inl"
#include "CombatPathRequest.inl"
#include "CombatPathingRequestGeneric.inl"

// @f4 0x1411c6930  game/ai/combat/CombatPathUtilities.inl:69
template CombatPath* CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411c6e40  game/ai/combat/CombatPathUtilities.h:59
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>(Actor*, const CombatPathingGoalPolicyFindFlankCover&, const CombatPathingSearchPolicyStandard&, CombatFlagsT<__int64>);

// @f4 0x1411c6e60  game/ai/combat/CombatPathUtilities.inl:19
template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor*, const CombatPathingGoalPolicyFindFlankCover&, const CombatPathingSearchPolicyStandard&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411cf7d0  game/ai/combat/combatpathingrequestgeneric.h:63
template CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
