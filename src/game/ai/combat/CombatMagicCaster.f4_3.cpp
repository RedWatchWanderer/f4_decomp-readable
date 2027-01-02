// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "BSTCreateFactory.h"
#include "combat/CombatMagicCasterArmor.h"
#include "combat/CombatMagicCasterBoundItem.h"
#include "combat/CombatMagicCasterChameleon.h"
#include "combat/CombatMagicCasterCloak.h"
#include "combat/CombatMagicCasterDisarm.h"
#include "combat/CombatMagicCasterInvisibility.h"
#include "combat/CombatMagicCasterLight.h"
#include "combat/CombatMagicCasterOffensive.h"
#include "combat/CombatMagicCasterParalyze.h"
#include "combat/CombatMagicCasterReanimate.h"
#include "combat/CombatMagicCasterRestore.h"
#include "combat/CombatMagicCasterScript.h"
#include "combat/CombatMagicCasterStagger.h"
#include "combat/CombatMagicCasterSummon.h"
#include "combat/CombatMagicCasterTargetEffect.h"
#include "combat/CombatMagicCasterWard.h"

// @f4 0x14107e4d0  bssystem/bstcreatefactory.h:111
template<class T0, class T1> class CombatInventoryItemMagicT;
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e4f0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e510  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e530  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e550  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e570  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e590  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e5b0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e5d0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e5f0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e610  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e630  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e650  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e670  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e690  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107e6b0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ecd0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ecf0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ed10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ed30  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ed50  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ed70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ed90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107edb0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107edd0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107edf0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ee10  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ee30  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ee50  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ee70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107ee90  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x14107eeb0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
