// CombatInventoryItemMelee: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "shared/BGSObjectInstanceT.h"

class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class CombatController;
class TESObjectWEAP;

class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    CombatInventoryItemMelee(const BGSObjectInstance &, float, float);
    CombatInventoryItemMelee();
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &);
    virtual float CalculateScore(CombatController *) const;
    virtual CombatInventoryItemMelee *Clone() const;
    virtual bool CheckBusy(CombatController *) const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int) const;
    virtual CombatInventoryItem::CATEGORY GetCategory() const;

public:
    float fMaxRange;   // 0x38
};   // 0x40
