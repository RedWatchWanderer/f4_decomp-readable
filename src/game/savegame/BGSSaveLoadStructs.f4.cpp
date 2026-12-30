// Functions of game/savegame/BGSSaveLoadStructs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140d02e60
namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
typedef uint32_t ScatterKey;

struct BGSUnloadedFormBuffer {
    uint64_t ptr;
    BGSUnloadedFormBuffer() : ptr(0) {}
};

struct BGSFormChanges {
    uint32_t flags;
    BGSUnloadedFormBuffer data;
    BGSFormChanges() : flags(0), data() {}
    BGSFormChanges(const BGSFormChanges& other) : flags(other.flags), data() { data = other.data; }
};

struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    BGSFormChanges val;
    ScatterEntry* next;
    ScatterEntry(ScatterKey k, const BGSFormChanges& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, ScatterKey key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const BGSFormChanges& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x140d02e60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const BGSFormChanges& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140d03010
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor {
struct BGSSaveLoadBaseObjectStats { uint64_t a, b, c;  };

struct ScatterEntry {
    uint64_t key;
    BGSSaveLoadBaseObjectStats value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const BGSSaveLoadBaseObjectStats& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const BGSSaveLoadBaseObjectStats* value);
};

// src: PC_PDB_2019 0x140d03010
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const BGSSaveLoadBaseObjectStats* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor
