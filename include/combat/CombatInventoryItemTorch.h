// CombatInventoryItemTorch: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class TESForm;
class TESObjectLIGH;

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    CombatInventoryItemTorch(TESForm *, float, float);
    CombatInventoryItemTorch();
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *, TESObjectLIGH *);
    virtual float CalculateScore(CombatController *) const;
    virtual CombatInventoryItemTorch *Clone() const;
    virtual bool CheckBusy(CombatController *) const;
    virtual bool CheckShouldEquip(CombatController *) const;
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
