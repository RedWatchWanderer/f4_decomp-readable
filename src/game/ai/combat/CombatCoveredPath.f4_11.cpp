// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathRequestCovered.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.h"
#include "combat/CombatCoveredPathDebugData.h"
#include "combat/BSPathingRequest.h"
#include "combat/CombatPathingRequestCovered.h"

// @f4 0x1408b8b70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1408b8b90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1408b8bb0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
