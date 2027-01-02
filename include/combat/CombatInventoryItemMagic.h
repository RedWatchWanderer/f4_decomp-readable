// CombatInventoryItemMagic: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatRange.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemResource;
class CombatMagicCaster;
class EffectItem;
class MagicItem;
class TESForm;

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    CombatInventoryItemMagic(TESForm *, float);
    CombatInventoryItemMagic();
    virtual CombatMagicCaster *CreateCaster() = 0;
    virtual bool CheckShouldEquip(CombatController *) const;
    virtual bool GetResource(CombatController *, CombatInventoryItemResource &) const;
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    void SetRanges(const CombatRange &);
    static float CalculateScore(CombatController *, MagicItem *, CombatInventoryItem::TYPE, float);
    static float CalculateScore(CombatController *, MagicItem *, CombatInventoryItem::TYPE);
    virtual float CalculateScore(CombatController *) const;
    static float CalculateScoreMult(CombatController *, MagicItem *, CombatInventoryItem::TYPE, float);
    virtual MagicItem *GetMagic() const;
    void SetEffect(EffectItem *);
    EffectItem *QEffect() const;
    void SetDuration(float);
    float QDuration() const;
    void SetMagnitude(float);
    float QMagnitude() const;
    void SetCost(float);
    float QCost() const;
    virtual bool CheckBusy(CombatController *) const;
    virtual bool IsValid() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    static unsigned int GetClassType();
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int) const;

public:
    EffectItem *pEffect;   // 0x38
    float fDuration;   // 0x40
    float fMagnitude;   // 0x44
    float fCost;   // 0x48
    CombatRange Range;   // 0x4c
};   // 0x58
