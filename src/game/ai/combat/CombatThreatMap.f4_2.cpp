// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatThreatExplosion.h"
#include "BSTCreateFactoryManager.h"
#include "combat/CombatThreatLOF.h"
#include "combat/CombatThreatMelee.h"
#include "combat/CombatThreatProjectile.h"

// @f4 0x1410abbe0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410abc30  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410abc80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410abcd0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410abd20  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410abd70  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410abdc0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410abe10  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);
