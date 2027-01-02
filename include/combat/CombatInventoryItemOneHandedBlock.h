// CombatInventoryItemOneHandedBlock: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatInventoryItemShield.h"

class CombatController;
class TESForm;

class CombatInventoryItemOneHandedBlock : public CombatInventoryItemShield
{
public:
    CombatInventoryItemOneHandedBlock(TESForm *, float, float);
    CombatInventoryItemOneHandedBlock();
    virtual float CalculateScore(CombatController *) const;
    virtual CombatInventoryItemOneHandedBlock *Clone() const;
    virtual bool CheckShouldEquip(CombatController *) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};   // 0x40
