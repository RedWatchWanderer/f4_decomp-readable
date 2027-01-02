// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathingRequestGeneric.h"
#include "BSTCreateFactory.inl"

// @f4 0x14109d810  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;
