// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatCoverLocation.h"
#include "combat/CombatCoverSearchDebugData.h"
#include "combat/CombatCoverSearchResult.h"
#include "combat/CombatEnterCoverPathController.h"
#include "combat/CombatMantlePathController.h"

// @f4 0x14101dc50  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dc70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dc90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dcb0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dcd0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x14101dcf0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dd10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dd30  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dd50  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dd70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14101dd90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
