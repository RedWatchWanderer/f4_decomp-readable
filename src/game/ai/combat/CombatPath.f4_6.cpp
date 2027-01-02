// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatAnimatedPath.h"
#include "BSTCreateFactory.h"

// @f4 0x1411e1940  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
