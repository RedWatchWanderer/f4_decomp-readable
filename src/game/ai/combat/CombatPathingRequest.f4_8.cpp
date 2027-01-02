// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathingDebugData.h"
#include "BSTCreateFactory.h"
#include "combat/BSPathingRequest.h"
#include "combat/CombatPathingRequestAdapter.h"
#include "combat/CombatPathingRequestMultiGoal.h"
#include "combat/CombatPathingRequestStandard.h"

// @f4 0x1411f5390  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1411f53b0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x1411f53d0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x1411f53f0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x1411f5410  bssystem/bstcreatefactory.h:111
class CombatPathingSearchArea;
template void BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
