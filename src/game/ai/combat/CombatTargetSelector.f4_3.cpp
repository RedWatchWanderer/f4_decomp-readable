// Functions of game/ai/combat/CombatTargetSelector in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatTargetSelectorFixed.h"
#include "BSTCreateFactory.h"
#include "combat/CombatTargetSelectorPreferred.h"
#include "combat/CombatTargetSelectorRandom.h"
#include "combat/CombatTargetSelectorStandard.h"

// @f4 0x1410a5f60  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410a5f80  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410a5fa0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410a5fc0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
