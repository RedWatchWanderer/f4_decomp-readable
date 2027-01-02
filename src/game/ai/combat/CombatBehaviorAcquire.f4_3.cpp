// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatAcquireSearchDebugData.h"
#include "BSTCreateFactory.h"

// @f4 0x1410d77a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
