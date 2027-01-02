// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindValidLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.h"
#include "combat/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatDisableActionController.h"

// @f4 0x14117bce0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bd00  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bd20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bd40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bd60  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bd80  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bda0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bdc0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14117bde0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x14117be00  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x14117be20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatDisableActionController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
