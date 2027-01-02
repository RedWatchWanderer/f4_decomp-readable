// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatAimController.h"
#include "BSTCreateFactory.h"
#include "combat/CombatDisableAimController.h"
#include "combat/CombatMatchTargetAimController.h"
#include "combat/CombatMeleeAimController.h"
#include "combat/CombatProjectileAimController.h"
#include "combat/CombatProjectileDebugData.h"
#include "combat/CombatTrackTargetAimController.h"

// @f4 0x140ff8ed0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatAimController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x140ff8ef0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x140ff8f10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x140ff8f30  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x140ff8f50  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x140ff8f70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x140ff8f90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
