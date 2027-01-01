// BGSPerkEntry::CreatePerkEntryOfType  // src: PDB 1.10.155 0x14056f3c0
// Class names and vtables from the RTTI symbols in the listing.

#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"
#include "types/BGSPerk.h"
#include "enums/PERK_ENTRY_TYPE.h"
#include "MemoryManager.h"

void* operator new(size_t a_size)
{
    return MemoryManager::Instance().Allocate(a_size, 0, false);
}

class BGSPerkEntry
{
public:
    BGSPerkEntry() : unk08(0) {}

    virtual void CheckConditionFilters() {}
    virtual void GetFunction() {}
    virtual void GetFunctionData() {}
    virtual void Unk_03() {}
    virtual void GetType() {}
    virtual void ClearData() {}
    virtual void InitItem() {}
    virtual void Load() {}
    virtual void SetConditionParams() {}
    virtual void Initialize(void* a_arg) {}
    virtual ~BGSPerkEntry() {}

    uint16_t unk08;  // 0x08
};

class TESQuest;
class BGSQuestPerkEntry : public BGSPerkEntry
{
public:
    BGSQuestPerkEntry() : unk18(0) { unk10 = 0; }

    TESQuest* unk10;     // 0x10
    uint16_t unk18;  // 0x18
};

class SpellItem;
class BGSAbilityPerkEntry : public BGSPerkEntry
{
public:
    BGSAbilityPerkEntry() { unk10 = 0; }

    SpellItem* unk10;  // 0x10
};

class TESCondition;
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    BGSEntryPointPerkEntry() : pFunctionData(0), pConditionsArray(0), pParent(0)
    {
        unk10 = 0;
        Data_cNumConditions = 0;
    }

    uint16_t unk10;  // 0x10
    uint8_t Data_cNumConditions;   // 0x12
    BGSEntryPointFunctionData* pFunctionData;     // 0x18
    TESCondition* pConditionsArray;     // 0x20
    BGSPerk* pParent;     // 0x28
};

BGSPerkEntry* BGSPerkEntry_CreatePerkEntryOfType(uint32_t aePerkEntryType, BGSPerk* apParent)
{
    BGSPerkEntry* pretVal = 0;
    switch (aePerkEntryType)
    {
    case PERK_ENTRY_TYPE_QUEST:
        pretVal = new BGSQuestPerkEntry;
        break;
    case PERK_ENTRY_TYPE_ABILITY:
        pretVal = new BGSAbilityPerkEntry;
        break;
    case PERK_ENTRY_TYPE_ENTRY_POINT:
        pretVal = new BGSEntryPointPerkEntry;
        break;
    }
    if (pretVal)
        pretVal->Initialize(apParent);
    return pretVal;
}
