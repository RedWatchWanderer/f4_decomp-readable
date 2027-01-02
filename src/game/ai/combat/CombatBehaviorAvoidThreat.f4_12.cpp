// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyAvoidThreat.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"

// @f4 0x1410ec630  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ec650  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ec670  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ec690  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ec6b0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
