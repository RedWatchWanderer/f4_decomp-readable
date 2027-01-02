// Functions of game/ai/combat/CombatBehaviorMovementRequest in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatMovementRequestFollowActor.h"
#include "BSTCreateFactory.h"

// @f4 0x140885960  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
