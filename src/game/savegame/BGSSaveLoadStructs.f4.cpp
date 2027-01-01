// Functions of game/savegame/BGSSaveLoadStructs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "types/BGSSaveLoadBaseObjectStats.h"

// @f4 0x140d02e60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
typedef uint32_t ScatterKey;

struct BGSUnloadedFormBuffer {
    uint64_t ptr;
    BGSUnloadedFormBuffer() : ptr(0) {}
};

struct BGSFormChanges {
    uint32_t iChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
    BGSFormChanges() : iChangeFlags(0), UnloadedFormBuffer() {}
    BGSFormChanges(const BGSFormChanges& other) : iChangeFlags(other.iChangeFlags), UnloadedFormBuffer() { UnloadedFormBuffer = other.UnloadedFormBuffer; }
};

struct BSTScatterTableEntry_unsigned_int_BGSFormChanges {
    ScatterKey Key;
    uint32_t pad04;
    BGSFormChanges Value;
    BSTScatterTableEntry_unsigned_int_BGSFormChanges* pNext;
    BSTScatterTableEntry_unsigned_int_BGSFormChanges(ScatterKey k, const BGSFormChanges& v, BSTScatterTableEntry_unsigned_int_BGSFormChanges* n)
        : Key(k), Value(v), pNext(n) {}
};

extern "C" {
    BSTScatterTableEntry_unsigned_int_BGSFormChanges* BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator(void* table, BSTScatterTableEntry_unsigned_int_BGSFormChanges* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, ScatterKey key, uint32_t seed);
}

struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry_unsigned_int_BGSFormChanges* pTerminator;

    bool SetAt(BSTScatterTableEntry_unsigned_int_BGSFormChanges* entries, uint32_t hash, const ScatterKey& key, const BGSFormChanges& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x140d02e60
bool BSTScatterTableKernel::SetAt(BSTScatterTableEntry_unsigned_int_BGSFormChanges* entries, uint32_t auiHashValue, const ScatterKey& aKey, const BGSFormChanges& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BGSFormChanges* phead = &entries[(uiSize - 1) & auiHashValue];
        ScatterKey k = aKey;
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry_unsigned_int_BGSFormChanges(k, aValue, pTerminator);
            --uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BGSFormChanges* cur = phead;
            bool found = false;
            do {
                if (cur->Key == k) {
                    cur->Value = aValue;
                    found = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (found) {
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_BGSFormChanges* pentry = BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator(this, entries);
                if (pentry) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BGSFormChanges* home = &entries[(uiSize - 1) & homeHash];
                    if (phead == home) {
                        new (pentry) BSTScatterTableEntry_unsigned_int_BGSFormChanges(aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        BSTScatterTableEntry_unsigned_int_BGSFormChanges* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_unsigned_int_BGSFormChanges), phead, sizeof(BSTScatterTableEntry_unsigned_int_BGSFormChanges));
                        prev->pNext = pentry;
                        new (phead) BSTScatterTableEntry_unsigned_int_BGSFormChanges(aKey, aValue, pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140d03010  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor {

struct BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats {
    uint64_t Key;
    BGSSaveLoadBaseObjectStats Value;
    BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* pNext;
    BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats(const uint64_t& newKey, const BGSSaveLoadBaseObjectStats& newValue, BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(ScatterTable* table, BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* sentinel;
    bool SetAt(BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* entries, uint32_t hash, const uint64_t* key, const BGSSaveLoadBaseObjectStats* value);
};

// src: PC_PDB_2019 0x140d03010
bool ScatterTable::SetAt(BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* entries, uint32_t auiHashValue, const uint64_t* aKey, const BGSSaveLoadBaseObjectStats* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats), phead, sizeof(BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry_TESForm_ptr_BGSSaveLoadBaseObjectStats(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor
