// CombatInventoryItemMagic: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/CombatInventoryItem.h"

class CombatMagicCaster;
class MagicItem;

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();
    virtual CombatMagicCaster *CreateCaster();
    virtual MagicItem *GetMagic() const;
};
