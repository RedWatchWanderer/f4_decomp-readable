// CombatMagicCaster: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatFormObject.h"
#include "combat/CombatInventoryItem.h"
#include "NiPointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemMagic;
class CombatProjectileAimController;
class MagicItem;
class NiPoint3;
template<class T0> class BSScrapArray;
template<class T> class CombatHandlePtrProxy;

class CombatMagicCaster : public CombatFormObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic *);
    CombatMagicCaster();
    virtual ~CombatMagicCaster();
    virtual CombatInventoryItem::CATEGORY GetCategory() const = 0;
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController *);
    virtual bool CheckStopCast(const CombatController *);
    virtual float CalcCastMagicChance(const CombatController *) const;
    virtual float CalcMagicHoldTime(const CombatController *) const;
protected:
    static CombatHandlePtrProxy<Actor> GetMagicTarget(const CombatController *, const MagicItem *);
    virtual CombatHandlePtrProxy<Actor> GetMagicTarget(const CombatController *) const;
public:
    virtual void NotifyStartCast(const CombatController *);
    virtual void NotifyStopCast(const CombatController *);
    virtual void SetupAimController(CombatProjectileAimController *);
    static void Equip(const CombatController *, const CombatInventoryItemMagic *);
    static void Unequip(const CombatController *, const CombatInventoryItemMagic *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
protected:
    bool CheckCost(const CombatController *) const;
    static bool CheckCost(const CombatController *, const CombatInventoryItemMagic *);
    bool CheckTargetValid(const CombatController *) const;
    static bool CheckTargetValid(const CombatController *, Actor *, const CombatInventoryItemMagic *);
    bool CheckAlreadyCast(const CombatController *) const;
    static bool CheckAlreadyCast(Actor *, const MagicItem *);
    static bool CheckTargetEngaged(const CombatController *);
    static bool CheckTargetDetected(const CombatController *);
    static bool FindAreaEffectTargets(const CombatController *, const CombatInventoryItemMagic *, const NiPoint3 &, float, BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> > &);

public:
    NiPointer<CombatInventoryItemMagic> spMagicItem;   // 0x10
    MagicItem *pMagic;   // 0x18
};   // 0x20
