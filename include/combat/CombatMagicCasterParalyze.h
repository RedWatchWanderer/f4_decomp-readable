// CombatMagicCasterParalyze: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatMagicCaster.h"

class CombatController;
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze : public CombatMagicCaster
{
public:
    CombatMagicCasterParalyze(CombatInventoryItemMagic *);
    CombatMagicCasterParalyze();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *);
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController *);
    virtual void NotifyStopCast(const CombatController *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x20
