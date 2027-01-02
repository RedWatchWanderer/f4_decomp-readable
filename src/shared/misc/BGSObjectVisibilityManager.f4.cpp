// Functions of shared/misc/BGSObjectVisibilityManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1401b9bc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor {
struct ObjectVisibilityData {
    uint32_t v0, v1, v2, v3, v4, v5;
    __forceinline ObjectVisibilityData(const ObjectVisibilityData& o)
        : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4), v5(o.v5) {}
};

struct Pair {
    uint32_t Key;
    ObjectVisibilityData Value;
    __forceinline Pair(uint32_t k, const ObjectVisibilityData& v) : Key(k), Value(v) {}
};

struct BSTScatterTableEntry {
    Pair value;
    uint32_t pad1c;
    BSTScatterTableEntry* pNext;
    __forceinline BSTScatterTableEntry(uint32_t k, const ObjectVisibilityData& v, BSTScatterTableEntry* n)
        : value(k, v), pNext(n) {}
};

extern "C" {
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(void* table, BSTScatterTableEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(BSTScatterTableEntry* dst, BSTScatterTableEntry* next, const uint32_t* key, const ObjectVisibilityData* val);
}

struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;

    // Inserts or updates a uint32-keyed 24-byte value entry in the scatter table.
    // src: PC_PDB_2019 0x1401b9bc0
    bool SetAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey, const ObjectVisibilityData& aValue, void* arPreviousValueHandler);
};

bool BSTScatterTableKernel::SetAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey, const ObjectVisibilityData& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[(uiSize - 1) & auiHashValue];
        uint32_t k = aKey;
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(k, aValue, pTerminator);
            --uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            bool found = false;
            do {
                if (cur->value.Key == k) {
                    cur->value.Value = aValue;
                    found = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (found) {
                inserted = true;
            } else {
                BSTScatterTableEntry* spare = BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(this, apTable);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, phead->value.Key, 0);
                    BSTScatterTableEntry* home = &apTable[(uiSize - 1) & homeHash];
                    if (phead == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(spare, phead->pNext, &aKey, &aValue);
                        phead->pNext = spare;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(spare, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        prev->pNext = spare;
                        BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(phead, pTerminator, &aKey, &aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor

// @f4 0x1401b9d60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager {
typedef uint32_t ScatterKey;

struct ScatterVal {
    uint8_t raw[0x70];
    void operator=(const ScatterVal& o);
};

struct BSTScatterTableEntry {
    ScatterKey Key;
    uint8_t pad04[0x0c];
    ScatterVal Value;
    BSTScatterTableEntry* pNext;
    uint64_t pad88;
    BSTScatterTableEntry(const ScatterKey& k, const ScatterVal& v, BSTScatterTableEntry* n);
};

extern "C" {
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(void* table, BSTScatterTableEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, ScatterKey key, uint32_t seed);
    void BSTScatterTableKernel_ConstructEntry_CombatMathUtilities(BSTScatterTableEntry* dst, BSTScatterTableEntry* next, const ScatterKey* k, const ScatterVal* v);
    void BSTTuple_CombatMathUtilities_Box_float_operator_assign(ScatterVal* dst, const ScatterVal* src);
}

inline BSTScatterTableEntry::BSTScatterTableEntry(const ScatterKey& k, const ScatterVal& v, BSTScatterTableEntry* n) {
    BSTScatterTableKernel_ConstructEntry_CombatMathUtilities(this, n, &k, &v);
}

inline void ScatterVal::operator=(const ScatterVal& o) {
    BSTTuple_CombatMathUtilities_Box_float_operator_assign(this, &o);
}

struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;

    bool SetAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const ScatterKey& aKey, const ScatterVal& aValue, void* arPreviousValueHandler);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x1401b9d60
bool BSTScatterTableKernel::SetAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const ScatterKey& aKey, const ScatterVal& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[(uiSize - 1) & auiHashValue];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(aKey, aValue, pTerminator);
            --uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            bool found = false;
            do {
                if (cur->Key == aKey) {
                    cur->Value = aValue;
                    found = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (found) {
                inserted = true;
            } else {
                BSTScatterTableEntry* spare = BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(this, apTable);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, phead->Key, 0);
                    BSTScatterTableEntry* home = &apTable[(uiSize - 1) & homeHash];
                    if (phead == home) {
                        new (spare) BSTScatterTableEntry(aKey, aValue, phead->pNext);
                        phead->pNext = spare;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(spare, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        prev->pNext = spare;
                        new (phead) BSTScatterTableEntry(aKey, aValue, pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager
