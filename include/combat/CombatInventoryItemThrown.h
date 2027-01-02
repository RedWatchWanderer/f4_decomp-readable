// CombatInventoryItemThrown: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItemRanged.h"

class BGSObjectInstance;
class CombatController;
class CombatRange;
class TESForm;

class CombatInventoryItemThrown : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemThrown(const BGSObjectInstance &, TESForm *, float, const CombatRange &);
    CombatInventoryItemThrown();
    virtual float GetEquipRange() const;
    virtual CombatInventoryItemThrown *Clone() const;
    virtual bool CheckBusy(CombatController *) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x50
