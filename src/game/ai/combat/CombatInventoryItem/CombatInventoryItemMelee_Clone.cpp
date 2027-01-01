#include "f4_common.h"
#include "MemoryManager.h"

void CombatInventoryItem_ctor(void* dest, const void* src);

// The engine's allocation path behind the item's operator new.
inline void* operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
}
inline void operator delete(void*) {}

// src: RTTI.
struct __declspec(novtable) CombatInventoryItem {
    virtual void Unk00() {}

    uint8_t unk08[0x30];

    CombatInventoryItem() {}
    CombatInventoryItem(const CombatInventoryItem& other) {
        CombatInventoryItem_ctor(this, &other);
    }
};

struct CombatInventoryItemMelee : CombatInventoryItem {
    uint32_t fMaxRange;

    virtual void Unk00() {}
};

CombatInventoryItemMelee* CombatInventoryItemMelee_Clone(const CombatInventoryItemMelee* other) {
    return new CombatInventoryItemMelee(*other);
}
