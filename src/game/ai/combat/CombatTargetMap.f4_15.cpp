// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatTargetLocation.h"
#include "combat/CombatTargetLocationSearch.h"
#include "combat/CombatTargetLocationSearchResult.h"

// @f4 0x14109e380  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14109e3a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14109e3c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14109e3e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14109e400  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x14109e420  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14109e440  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14109e460  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
