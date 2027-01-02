// CombatMagicCasterOffensive: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatMagicCaster.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive : public CombatMagicCaster
{
public:
    CombatMagicCasterOffensive(CombatInventoryItemMagic *);
    CombatMagicCasterOffensive();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController *);
    virtual bool CheckStopCast(const CombatController *);
    virtual float CalcCastMagicChance(const CombatController *) const;
    virtual float CalcMagicHoldTime(const CombatController *) const;
    virtual void NotifyStartCast(const CombatController *);
    virtual void NotifyStopCast(const CombatController *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    AITimer CastTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
};   // 0x30
