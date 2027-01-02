// Functions of game/ai/combat/CombatInventoryItem in the original source (src: PDB 1.10.155).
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
#include "combat/CombatInventoryItemGrenade.h"
#include "BSTCreateFactoryManager.h"
#include "combat/CombatInventoryItemMelee.h"
#include "combat/CombatInventoryItemOneHandedBlock.h"
#include "combat/CombatInventoryItemRanged.h"
#include "combat/CombatInventoryItemShield.h"
#include "combat/CombatInventoryItemThrown.h"
#include "combat/CombatInventoryItemTorch.h"
#include "BSTCreateFactory.inl"

// @f4 0x1410516c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141051710  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141051760  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410517b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141051800  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141051850  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410518a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410518f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141051940  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141051990  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410519e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141051a30  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141051a80  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141051ad0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410534c0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::Create() const;

// @f4 0x141053510  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::Create() const;

// @f4 0x141053560  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::Create() const;

// @f4 0x1410535b0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::Create() const;

// @f4 0x141053600  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::Create() const;

// @f4 0x141053650  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::Create() const;

// @f4 0x1410536a0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::Create() const;
