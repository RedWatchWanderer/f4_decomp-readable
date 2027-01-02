// CombatMagicCasterWard: class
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

class CombatMagicCasterWard : public CombatMagicCaster
{
public:
    CombatMagicCasterWard(CombatInventoryItemMagic *);
    CombatMagicCasterWard();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *);
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController *);
    virtual bool CheckStopCast(const CombatController *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    bool CheckForHostileTarget(const CombatController *, bool) const;
    bool CheckForIncomingProjectile(const CombatController *) const;

public:
    AITimer CooldownTimer;   // 0x20
};   // 0x28
