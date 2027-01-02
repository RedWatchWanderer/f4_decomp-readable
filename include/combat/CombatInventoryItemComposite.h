// CombatInventoryItemComposite: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatInventoryItem.h"

class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class TESForm;

class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    CombatInventoryItemComposite(const BGSObjectInstance &, TESForm *, float);
    CombatInventoryItemComposite();
    TESForm *QSecondaryItem() const;
    virtual bool IsValid() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void GetDescription(char *, unsigned int) const;

    TESForm *pSecondaryItem;   // 0x38
};   // 0x40
