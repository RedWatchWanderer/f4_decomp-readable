// Functions of game/ai/combat/CombatInventory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14103d710
namespace ns_CombatEquipment_CheckItemRange {
// src: PC_PDB_2019 0x14103d710 (declaration types; members are read and written at byte offsets)

extern float fCombatInventoryEquipmentMinScoreMult_uValue_str;

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual float GetMaxRange();  // 30

    uint8_t unk08[0x20 - 0x08];
    float unk20;    // 20
    uint8_t unk24;  // 24
};

class CombatEquipment {
public:
    bool CheckItemRange(CombatInventoryItem* item) const;

    uint8_t unk00[0x18];
    float unk18;  // 18
    uint8_t unk1c[0x20 - 0x1c];
    float unk20;  // 20
    float unk24;  // 24
};

bool CombatEquipment::CheckItemRange(CombatInventoryItem* item) const
{
    bool result = true;
    float range = item->GetMaxRange();
    if (range > 0.0f && unk18 > 0.0f && range < unk20) {
        if (range < unk24) {
            result = false;
        } else if ((item->unk24 & 0xf) != 0 || unk18 * fCombatInventoryEquipmentMinScoreMult_uValue_str > item->unk20) {
            result = false;
        }
    }
    return result;
}
}   // namespace ns_CombatEquipment_CheckItemRange

// @f4 0x141045050
namespace ns_CombatInventory_CheckMinimumRange {
extern "C" float CombatInventory_CalculateModifiedOptimalRange(void* self, void* obj);
extern "C" float fCombatRangedDistance_uValue_str;
extern "C" float real_7f7fffff;

struct Cls {
    uint8_t unk00[0x1bc];
    float unk1bc;
    uint8_t unk1c0[0x14];
    float unk1d4;
    uint8_t unk1d8[0x10];
    int16_t unk1e8;
};

struct Vtbl {
    uint8_t unk00[0x30];
    float (*unk30)(void* self);
};

extern "C" bool CombatInventory_CheckMinimumRange(Cls* self, void* obj)
{
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj);
    float xmm0 = vtbl->unk30(obj);
    if (xmm0 > 0.0f) {
        if (xmm0 < fCombatRangedDistance_uValue_str) {
            int eax = self->unk1e8;
            eax = static_cast<unsigned int>(eax) >> 1;
            if ((static_cast<unsigned char>(eax) & 1) != 0) {
                xmm0 = CombatInventory_CalculateModifiedOptimalRange(self, obj);
            }
        }
        xmm0 += self->unk1bc;
    } else {
        xmm0 = real_7f7fffff;
    }
    return xmm0 > self->unk1d4;
}
}   // namespace ns_CombatInventory_CheckMinimumRange

// @f4 0x1410451d0
namespace ns_CombatInventoryResourceManager_CheckResourceUnused {
class Actor;
class ActorValueInfo;
class CombatController;
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class CombatInventoryItemResource {
public:
    CombatInventoryItemResource() : actorValue(0), cost(0.0f) {}
    const ActorValueInfo* actorValue;
    float cost;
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
    CombatController* controller;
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
    BSTArray<ActorValueEntry, BSScrapArrayAllocator> entries;
    Actor* actor;
    CombatInventory* inventory;
};

// src: PC_PDB_2019 0x1410451d0
bool CombatInventoryResourceManager::CheckResourceUnused(CombatInventoryItem* item)
{
    CombatInventoryItemResource resource;
    if (item->GetResource(inventory->controller, resource)) {
        ActorValueEntry& entry = GetActorValueEntry(item, resource.actorValue);
        if (entry.remainingValue == entry.initialValue)
            entry.remainingValue -= resource.cost;
        else
            return false;
    }
    return true;
}
}   // namespace ns_CombatInventoryResourceManager_CheckResourceUnused

// @f4 0x141046290
namespace ns_CompareSortedItems {
extern "C" uint32_t CompareSortedItems_CombatInventory(float* rcx, float* rdx)
{
    float val_rdx = *rdx;
    uint32_t result = 0xFFFFFFFFU;

    if (val_rdx < *rcx)
    {
        result = 1;
    }

    return result;
}
}   // namespace ns_CompareSortedItems

// @f4 0x14104b040
namespace ns_CombatInventory_CalculateOptimalRange {
extern "C" float fCombatInventoryOptimalRangeMultMin_uValue_str;

struct VTable {
    uint64_t unk_field_1[7];
    float (*func38)(void*);
};

struct Obj {
    VTable* vtable;
};

struct Self {
    uint64_t unk_field_2[59];
    float unk1d8;
};

extern "C" float CombatInventory_CalculateOptimalRange(Self* self, Obj* obj)
{
    float result = obj->vtable->func38(obj);
    float limit = fCombatInventoryOptimalRangeMultMin_uValue_str;
    if (result < limit) {
        limit = result;
    }
    float scaled = result * self->unk1d8;
    if (scaled > limit) {
        return scaled;
    }
    return limit;
}
}   // namespace ns_CombatInventory_CalculateOptimalRange
