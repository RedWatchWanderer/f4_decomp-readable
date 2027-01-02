// CombatInventoryItem: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/CombatFormObject.h"
#include "shared/CombatFlagsT.h"
#include "shared/BGSObjectInstance.h"
#include "types/CombatInventoryItemSlot.h"

class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemResource;

class CombatInventoryItem : public CombatFormObject
{
public:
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

    CombatInventoryItem(const CombatInventoryItem &);
    CombatInventoryItem(const BGSObjectInstance &, float);
    CombatInventoryItem();
    CATEGORY QCategory() const;
    void SetCategory(CATEGORY);
    TYPE QType() const;
    void SetType(TYPE);
    TYPE QEquipType1() const;
    void SetEquipType1(TYPE);
    TYPE QEquipType2() const;
    void SetEquipType2(TYPE);
    unsigned __int64 QID() const;
    BGSObjectInstance QItem() const;
    float QScore() const;
    void SetScore(float);
    const CombatInventoryItemSlot &QSlot() const;
    void Initialize(const CombatInventoryItemSlot &);
    TYPE QEquipType(unsigned int) const;
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    virtual float CalculateScore(CombatController *) const = 0;
    virtual CombatInventoryItem *Clone() const = 0;
    float GetMinEquipTime() const;
    virtual bool CheckBusy(CombatController *) const;
    virtual bool CheckShouldEquip(CombatController *) const;
    virtual bool GetResource(CombatController *, CombatInventoryItemResource &) const;
    virtual void Equip(CombatController *) const;
    virtual void Unequip(CombatController *) const;
    virtual bool IsValid() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void GetDescription(char *, unsigned int) const;
    static unsigned __int64 GetID(const BGSObjectInstance &);
protected:
    virtual TYPE GetType() const;
    virtual TYPE GetEquipType(unsigned int) const;
    virtual CATEGORY GetCategory() const = 0;

public:
    BGSObjectInstance Item;   // 0x10
    float fScore;   // 0x20
    CombatFlagsT<int> Flags;   // 0x24
    CombatInventoryItemSlot Slot;   // 0x28
};   // 0x38
