// CombatInventoryItemMagicT.h: CombatInventoryItemMagicT<ItemType, CasterType>, a magic item of a combat inventory whose effect a caster of one
// kind uses. One definition for all its types.
// src: PC_PDB_2019 (the type records: base, members, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"

class CombatController;
class CombatMagicCaster;
class TESForm;

template<class ItemType, class CasterType> class CombatInventoryItemMagicT : public ItemType
{
public:
    CombatInventoryItemMagicT(TESForm*, float);
    CombatInventoryItemMagicT();
    virtual CombatMagicCaster* CreateCaster();
    virtual CombatInventoryItemMagicT* Clone() const;
    virtual bool CheckShouldEquip(CombatController*) const;
    virtual void Equip(CombatController*) const;
    virtual void Unequip(CombatController*) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};
