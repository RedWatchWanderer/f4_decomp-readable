// CombatMagicCasterReanimate: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatInventoryItem.h"
#include "combat/CombatMagicCaster.h"
#include "NiPointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemMagic;
class CombatProjectileAimController;
template<class T> class CombatHandlePtrProxy;

class CombatMagicCasterReanimate : public CombatMagicCaster
{
public:
    CombatMagicCasterReanimate(CombatInventoryItemMagic *);
    CombatMagicCasterReanimate();
    virtual ~CombatMagicCasterReanimate();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *);
    virtual CombatHandlePtrProxy<Actor> GetMagicTarget(const CombatController *) const;
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController *);
    virtual void NotifyStopCast(const CombatController *);
    virtual void SetupAimController(CombatProjectileAimController *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    static BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> FindTarget(const CombatController *, const CombatInventoryItemMagic *);
    static bool IsTargetValid(const CombatController *, const CombatInventoryItemMagic *, Actor *);

public:
    NiPointer<CombatProjectileAimController> spAimController;   // 0x20
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x28
};   // 0x30
