// CombatInventoryItemPotion: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatInventoryItemMagic.h"

class CombatController;
class TESForm;

class CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemPotion(TESForm *, float);
    CombatInventoryItemPotion();
    virtual bool CheckBusy(CombatController *) const;
    static unsigned int GetClassType();
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
};   // 0x58
