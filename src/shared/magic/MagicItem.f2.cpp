// Functions of shared/magic/MagicItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140078ef0
struct EntryFlags {
    uint8_t unk00[0x73];
    uint8_t flags;
};

struct WeightedEntry {
    uint8_t unk00[0x10];
    EntryFlags *owner;
    float value;
};

struct MagicItem {
    uint8_t unk00[0x98];
    WeightedEntry **listOfEffects_pBuffer;
    uint8_t unkA0[0x8];
    uint32_t listOfEffects_iSize;
};

// Sums the weights of the entries whose owner does not have bit 0 set,
// then returns the floored whole part of the sum, never below 0.
float MagicItem_GetRawCost(MagicItem *list)
{
    float total = 0.0f;
    for (uint32_t i = 0; i < list->listOfEffects_iSize; ++i) {
        WeightedEntry *entry = list->listOfEffects_pBuffer[i];
        if ((entry->owner->flags & 1) == 0)
            total += entry->value;
    }
    if (total < 0.0f)
        return 0.0f;
    float whole = (float)(int32_t)total;
    float frac = total - whole;
    if (frac >= 0.0f)
        return whole;
    return whole - 1.0f;
}
