// Functions of game/ai/combat/CombatInventoryItem in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatInventoryItemGrenade.h"
#include "BSTCreateFactory.h"
#include "combat/CombatInventoryItemMelee.h"
#include "combat/CombatInventoryItemOneHandedBlock.h"
#include "combat/CombatInventoryItemRanged.h"
#include "combat/CombatInventoryItemShield.h"
#include "combat/CombatInventoryItemThrown.h"
#include "combat/CombatInventoryItemTorch.h"

// @f4 0x1410536f0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141053710  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141053730  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141053750  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141053770  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141053790  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410537b0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
