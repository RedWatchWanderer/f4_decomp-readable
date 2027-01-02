// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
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
#include "combat/CombatAimController.h"
#include "BSTCreateFactoryManager.h"
#include "combat/CombatDisableAimController.h"
#include "combat/CombatMatchTargetAimController.h"
#include "combat/CombatMeleeAimController.h"
#include "combat/CombatProjectileAimController.h"
#include "combat/CombatProjectileDebugData.h"
#include "combat/CombatTrackTargetAimController.h"
#include "BSTCreateFactory.inl"

// @f4 0x140ff6d70  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6dc0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6e10  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6e60  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6eb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6f00  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6f50  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140ff6fa0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff6ff0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff7040  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff7090  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff70e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff7130  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff7180  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140ff8db0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::Create() const;

// @f4 0x140ff8e00  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::Create() const;
