// CombatInventoryItemStaff: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatInventoryItemMagic.h"

class MagicItem;
class TESForm;

class CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemStaff(TESForm *, float);
    CombatInventoryItemStaff();
    virtual MagicItem *GetMagic() const;
    static unsigned int GetClassType();
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
};   // 0x58
