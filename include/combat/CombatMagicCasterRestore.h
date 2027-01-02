// CombatMagicCasterRestore: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatMagicCaster.h"

class Actor;
class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemMagic;
class EffectSetting;

class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    CombatMagicCasterRestore(CombatInventoryItemMagic *);
    CombatMagicCasterRestore();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *);
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController *);
    virtual bool CheckStopCast(const CombatController *);
    virtual void NotifyStartCast(const CombatController *);
    virtual void NotifyStopCast(const CombatController *);
    static bool CheckRestoreTarget(const CombatController *, Actor *, const EffectSetting &, const ActorValueInfo *, bool);
    static void Unequip(const CombatController *, const CombatInventoryItemMagic *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    void CheckTotalMagnitude(const CombatController *, float);

public:
    AITimeStamp fCastStartTimeStamp;   // 0x20
    float fTotalMagnitude;   // 0x24
    const ActorValueInfo *pActorValue;   // 0x28
};   // 0x30
