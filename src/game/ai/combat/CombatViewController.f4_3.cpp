// Functions of game/ai/combat/CombatViewController in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatViewControllerGlance.h"
#include "BSTCreateFactory.h"
#include "combat/CombatViewControllerPath.h"
#include "combat/CombatViewControllerStandard.h"

// @f4 0x1409bddb0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1409bddd0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1409bddf0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
