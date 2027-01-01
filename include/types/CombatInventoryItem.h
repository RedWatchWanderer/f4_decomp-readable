// CombatInventoryItem: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/CombatFormObject.h"

class CombatController;
class CombatInventoryItemResource;

class CombatInventoryItem : public CombatFormObject
{
public:
    // src: PC_PDB_2019
    enum TYPE
    {
        NONE,
        MELEE,
        RANGED,
        BLOCK,
        MAGIC,
        UNUSED,
        STAFF,
        POTION,
        SCROLL,
        TORCH,
        TYPE_COUNT,
    };

    // src: PC_PDB_2019
    enum CATEGORY
    {
        OFFENSIVE,
        RESTORE,
        BUFF,
        DEFENSIVE,
        TACTICAL,
        SUPPORT,
        MISC,
        CATEGORY_COUNT,
    };

    virtual ~CombatInventoryItem();
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    virtual float CalculateScore(CombatController *) const;
    virtual CombatInventoryItem *Clone() const;
    virtual bool CheckBusy(CombatController *) const;
    virtual bool CheckShouldEquip(CombatController *) const;
    virtual bool GetResource(CombatController *, CombatInventoryItemResource &) const;
    virtual void Equip(CombatController *) const;
    virtual void Unequip(CombatController *) const;
    virtual bool IsValid() const;
    virtual void GetDescription(char *, unsigned int) const;
    virtual int GetType() const;
    virtual int GetEquipType(unsigned int) const;
    virtual int GetCategory() const;
};
