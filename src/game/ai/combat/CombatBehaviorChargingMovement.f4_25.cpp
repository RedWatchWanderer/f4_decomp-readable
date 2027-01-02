// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/CombatPathingGoalPolicyCharge.h"
#include "combat/CombatPathingSearchPolicyCharge.h"
#include "CombatPathingRequestGeneric.h"
#include "BSTCreateFactory.h"
#include "combat/CombatPathingGoalPolicyWithdraw.h"
#include "combat/CombatPathingSearchPolicyWithdraw.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatChargingSearchData.h"

// @f4 0x14086ead0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x14086eaf0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x14086eb10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
