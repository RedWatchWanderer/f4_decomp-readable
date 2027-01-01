#pragma once
#include "f4_common.h"
#include "shared/WordPair.h"

// The magic item of the combat inventory (CombatInventoryItemMagic), as its copies see it: the three floats are copied as raw 32-bit values.
struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* pEffect;
    uint32_t fDuration;
    uint32_t fMagnitude;
    uint32_t fCost;
    WordPair Range;
};
