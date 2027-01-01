// Functions of shared/formcomponents/BGSSoundTagComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140055da0  bscore/BSTScatterTable.h:438
typedef void* PtrT;
struct ScatterEntry {
    uint64_t Key;
    PtrT Value;
    ScatterEntry* pNext;

    ScatterEntry(const uint64_t& newKey, const PtrT& newValue, ScatterEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const PtrT* value, PtrT& prevOut);
};

// src: PC_PDB_2019 0x140055da0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const PtrT* aValue, PtrT& arPreviousValueHandler) {
    bool result = false;
    if (entries) {
        ScatterEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    arPreviousValueHandler = cur->Value;
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
                    ScatterEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), phead, sizeof(ScatterEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
