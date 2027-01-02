// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatThreatExplosion.h"
#include "BSTCreateFactory.h"
#include "combat/CombatThreatLOF.h"
#include "combat/CombatThreatMelee.h"
#include "combat/CombatThreatProjectile.h"

// @f4 0x1410ad2c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ad2e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ad300  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1410ad320  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
