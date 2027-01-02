// CombatInventoryItemRanged: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatInventoryItemComposite.h"
#include "combat/CombatRange.h"
#include "shared/BGSObjectInstanceT.h"

class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class CombatController;
class TESAmmo;
class TESForm;
class TESObjectWEAP;

class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged(const BGSObjectInstance &, TESForm *, float, const CombatRange &);
    CombatInventoryItemRanged();
    TESAmmo *QAmmo() const;
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &, TESAmmo *, float);
    static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &, TESAmmo *);
    virtual float CalculateScore(CombatController *) const;
    virtual CombatInventoryItemRanged *Clone() const;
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
    CombatRange Range;   // 0x40
    float fOptimalRange;   // 0x48
};   // 0x50
