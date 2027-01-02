// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatSuppressiveFireBehavior.h"
#include "BSTCreateFactory.h"

// @f4 0x1409b9010  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
