// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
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
#include "combat/CombatInventoryItemMagic.h"
#include "CombatInventoryItemMagicT.h"
#include "combat/CombatInventoryItemPotion.h"
#include "combat/CombatInventoryItemScroll.h"
#include "combat/CombatInventoryItemStaff.h"
#include "BSTCreateFactory.inl"

// @f4 0x14107a240  bssystem/bstcreatefactory.h:110
class CombatMagicCasterArmor;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>::Create() const;

// @f4 0x14107a290  bssystem/bstcreatefactory.h:110
class CombatMagicCasterBoundItem;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>::Create() const;

// @f4 0x14107a2e0  bssystem/bstcreatefactory.h:110
class CombatMagicCasterChameleon;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>::Create() const;

// @f4 0x14107a330  bssystem/bstcreatefactory.h:110
class CombatMagicCasterCloak;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>::Create() const;

// @f4 0x14107a380  bssystem/bstcreatefactory.h:110
class CombatMagicCasterDisarm;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>::Create() const;

// @f4 0x14107a3d0  bssystem/bstcreatefactory.h:110
class CombatMagicCasterInvisibility;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>::Create() const;

// @f4 0x14107a420  bssystem/bstcreatefactory.h:110
class CombatMagicCasterLight;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>::Create() const;

// @f4 0x14107a470  bssystem/bstcreatefactory.h:110
class CombatMagicCasterOffensive;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>::Create() const;

// @f4 0x14107a4c0  bssystem/bstcreatefactory.h:110
class CombatMagicCasterParalyze;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>::Create() const;

// @f4 0x14107a510  bssystem/bstcreatefactory.h:110
class CombatMagicCasterReanimate;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>::Create() const;

// @f4 0x14107a560  bssystem/bstcreatefactory.h:110
class CombatMagicCasterRestore;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>::Create() const;

// @f4 0x14107a5b0  bssystem/bstcreatefactory.h:110
class CombatMagicCasterScript;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>::Create() const;

// @f4 0x14107a600  bssystem/bstcreatefactory.h:110
class CombatMagicCasterStagger;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>::Create() const;

// @f4 0x14107a650  bssystem/bstcreatefactory.h:110
class CombatMagicCasterSummon;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>::Create() const;

// @f4 0x14107a6a0  bssystem/bstcreatefactory.h:110
class CombatMagicCasterTargetEffect;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>::Create() const;

// @f4 0x14107a6f0  bssystem/bstcreatefactory.h:110
class CombatMagicCasterWard;
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>::Create() const;

// @f4 0x14107a740  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>::Create() const;

// @f4 0x14107a790  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>::Create() const;

// @f4 0x14107a7e0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>::Create() const;

// @f4 0x14107a830  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>::Create() const;

// @f4 0x14107a880  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>::Create() const;

// @f4 0x14107a8d0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>::Create() const;

// @f4 0x14107a920  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>::Create() const;

// @f4 0x14107a970  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>::Create() const;

// @f4 0x14107a9c0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>::Create() const;

// @f4 0x14107aa10  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>::Create() const;

// @f4 0x14107aa60  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>::Create() const;

// @f4 0x14107aab0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>::Create() const;

// @f4 0x14107ab00  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>::Create() const;

// @f4 0x14107ab50  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>::Create() const;

// @f4 0x14107aba0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>::Create() const;

// @f4 0x14107abf0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>::Create() const;

// @f4 0x14107ac40  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>::Create() const;

// @f4 0x14107ac90  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>::Create() const;

// @f4 0x14107ace0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>::Create() const;

// @f4 0x14107ad30  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>::Create() const;

// @f4 0x14107ad80  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>::Create() const;

// @f4 0x14107add0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>::Create() const;

// @f4 0x14107ae20  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>::Create() const;

// @f4 0x14107ae70  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>::Create() const;

// @f4 0x14107aec0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>::Create() const;

// @f4 0x14107af10  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>::Create() const;

// @f4 0x14107af60  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>::Create() const;

// @f4 0x14107afb0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>::Create() const;

// @f4 0x14107b000  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>::Create() const;

// @f4 0x14107b050  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>::Create() const;

// @f4 0x14107b0a0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>::Create() const;

// @f4 0x14107b0f0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>::Create() const;

// @f4 0x14107b140  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>::Create() const;

// @f4 0x14107b190  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>::Create() const;

// @f4 0x14107b1e0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>::Create() const;

// @f4 0x14107b230  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>::Create() const;

// @f4 0x14107b280  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>::Create() const;

// @f4 0x14107b2d0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>::Create() const;

// @f4 0x14107b320  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>::Create() const;

// @f4 0x14107b370  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>::Create() const;

// @f4 0x14107b3c0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>::Create() const;

// @f4 0x14107b410  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>::Create() const;

// @f4 0x14107b460  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>::Create() const;

// @f4 0x14107b4b0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>::Create() const;

// @f4 0x14107b500  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>::Create() const;

// @f4 0x14107b550  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>::Create() const;

// @f4 0x14107b5a0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>::Create() const;

// @f4 0x14107b5f0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>::Create() const;
