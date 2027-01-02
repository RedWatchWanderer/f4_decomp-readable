// CombatInventoryItemGrenade: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatInventoryItemThrown.h"

class BGSObjectInstance;
class CombatRange;
class TESForm;

class CombatInventoryItemGrenade : public CombatInventoryItemThrown
{
public:
    CombatInventoryItemGrenade(const BGSObjectInstance &, TESForm *, float, const CombatRange &);
    CombatInventoryItemGrenade();
    virtual float GetEquipRange() const;
    virtual CombatInventoryItemGrenade *Clone() const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};   // 0x50
