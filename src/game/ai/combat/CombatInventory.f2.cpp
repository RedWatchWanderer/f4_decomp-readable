// Functions of game/ai/combat/CombatInventory in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "types/CombatController.h"
#include "types/ScrapHeap.h"

// @f4 0x14103d710  game/ai/combat/CombatInventory.cpp:87
namespace ns_CombatEquipment_CheckItemRange {
// src: PC_PDB_2019 0x14103d710 (declaration types; members are read and written at byte offsets)

extern float fCombatInventoryEquipmentMinScoreMult_uValue_str;

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual float GetMaxRange();  // 30

    uint8_t unk08[0x20 - 0x08];
    float fScore;    // 20
    uint8_t unk24;  // 24
};

class CombatEquipment {
public:
    bool CheckItemRange(CombatInventoryItem* item) const;

    uint8_t unk00[0x18];
    float fEquipmentScore;  // 18
    uint8_t unk1c[0x20 - 0x1c];
    float fEquipmentOptimalRange;  // 20
    float fEquipmentMinimumRange;  // 24
};

bool CombatEquipment::CheckItemRange(CombatInventoryItem* apItem) const
{
    bool result = true;
    float fmaxRange = apItem->GetMaxRange();
    if (fmaxRange > 0.0f && fEquipmentScore > 0.0f && fmaxRange < fEquipmentOptimalRange) {
        if (fmaxRange < fEquipmentMinimumRange) {
            result = false;
        } else if ((apItem->unk24 & 0xf) != 0 || fEquipmentScore * fCombatInventoryEquipmentMinScoreMult_uValue_str > apItem->fScore) {
            result = false;
        }
    }
    return result;
}
}   // namespace ns_CombatEquipment_CheckItemRange

// @f4 0x141045050  game/ai/combat/CombatInventory.cpp:1191
extern "C" float CombatInventory_CalculateModifiedOptimalRange(void* self, void* obj);
extern "C" float fCombatRangedDistance_uValue_str;

struct Cls {
    uint8_t unk00[0x1bc];
    float fActorExtents;
    uint8_t unk1c0[0x14];
    float fMinimumRange;
    uint8_t unk1d8[0x10];
    int16_t Flags;
};

struct Vtbl {
    uint8_t unk00[0x30];
    float (*GetMaxRange)(void* self);
};

extern "C" bool CombatInventory_CheckMinimumRange(Cls* self, void* apItem)
{
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(apItem);
    float xmm0 = vtbl->GetMaxRange(apItem);
    if (xmm0 > 0.0f) {
        if (xmm0 < fCombatRangedDistance_uValue_str) {
            int eax = self->Flags;
            eax = static_cast<unsigned int>(eax) >> 1;
            if ((static_cast<unsigned char>(eax) & 1) != 0) {
                xmm0 = CombatInventory_CalculateModifiedOptimalRange(self, apItem);
            }
        }
        xmm0 += self->fActorExtents;
    } else {
        xmm0 = FLT_MAX;
    }
    return xmm0 > self->fMinimumRange;
}

// @f4 0x1410451d0  game/ai/combat/CombatInventory.cpp:2063
namespace ns_CombatInventoryResourceManager_CheckResourceUnused {
class ActorValueInfo;


class CombatInventoryItemResource {
public:
    CombatInventoryItemResource() : pActorValue(0), fValue(0.0f) {}
    const ActorValueInfo* pActorValue;
    float fValue;
};

class CombatInventoryItem {
public:
    // The magic-item vtable binds slot 13 to the named GetResource override.
    bool GetResource(CombatController* controller, CombatInventoryItemResource& resource) const {
        typedef bool (*Query)(const CombatInventoryItem*, CombatController*, CombatInventoryItemResource&);
        const Query* table = *reinterpret_cast<const Query* const*>(this);
        return table[13](this, controller, resource);
    }
};

class CombatInventory {
public:
    CombatController* pCombatController;
};

class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        const ActorValueInfo* actorValue;
        float initialValue;
        float remainingValue;
        float restoreRate;
    };

    ActorValueEntry& GetActorValueEntry(CombatInventoryItem* item, const ActorValueInfo* actorValue);
    bool CheckResourceUnused(CombatInventoryItem* item);

private:
    BSTArray<ActorValueEntry, BSScrapArrayAllocator> ActorValueArray;
    Actor* pOwner;
    CombatInventory* pInventory;
};

// src: PC_PDB_2019 0x1410451d0
bool CombatInventoryResourceManager::CheckResourceUnused(CombatInventoryItem* apItem)
{
    CombatInventoryItemResource resource;
    if (apItem->GetResource(pInventory->pCombatController, resource)) {
        ActorValueEntry& entry = GetActorValueEntry(apItem, resource.pActorValue);
        if (entry.remainingValue == entry.initialValue)
            entry.remainingValue -= resource.fValue;
        else
            return false;
    }
    return true;
}
}   // namespace ns_CombatInventoryResourceManager_CheckResourceUnused

// @f4 0x141046290  game/ai/combat/CombatInventory.cpp:1138
extern "C" uint32_t CompareSortedItems(float* arItem1, float* arItem2)
{
    float val_rdx = *arItem2;
    uint32_t result = 0xFFFFFFFFU;

    if (val_rdx < *arItem1)
    {
        result = 1;
    }

    return result;
}

// @f4 0x14104b040  game/ai/combat/CombatInventory.h:222
extern "C" float fCombatInventoryOptimalRangeMultMin_uValue_str;

struct VTable {
    uint64_t unk_field_1[7];
    float (*GetOptimalRange)(void*);
};

struct Obj {
    VTable* vtable;
};

struct Self {
    uint64_t unk_field_2[59];
    float fOptimalRangeMult;
};

extern "C" float CombatInventory_CalculateOptimalRange(Self* self, Obj* apItem)
{
    float result = apItem->vtable->GetOptimalRange(apItem);
    float limit = fCombatInventoryOptimalRangeMultMin_uValue_str;
    if (result < limit) {
        limit = result;
    }
    float scaled = result * self->fOptimalRangeMult;
    if (scaled > limit) {
        return scaled;
    }
    return limit;
}
