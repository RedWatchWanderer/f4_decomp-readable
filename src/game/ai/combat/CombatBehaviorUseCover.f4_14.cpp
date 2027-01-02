// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindFlankCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatChangePositionPathController.h"
#include "combat/CombatFindCoverPathSpeedController.h"

// @f4 0x1411d00f0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1411d0110  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1411d0130  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1411d0150  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1411d0170  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x1411d0190  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1411d01b0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
