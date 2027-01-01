// Functions of bsmenu/BSTranslator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include <intrin.h>
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "layout/BSFixedStringWCS.h"

// @f4 0x142418d80  bsmenu/BSTranslator.cpp:25
namespace ns_BSTranslator_AddTranslation {
struct BSTranslator;

struct BSTranslator
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void AddTranslation();
};

void BSTScatterTableBase_SetAtImpl_BSFixedStringWCS_BSTScatterTableHeapAllocator(void*);

void BSTranslator::AddTranslation()
{
    BSTScatterTableBase_SetAtImpl_BSFixedStringWCS_BSTScatterTableHeapAllocator(&m8);
}
}   // namespace ns_BSTranslator_AddTranslation

// @f4 0x142418d90  bsmenu/BSTranslator.cpp:17
namespace ns_BSTranslator_GetTranslation {
struct Inner;

struct BSTranslator {
    void* unk00;
    uint8_t inner[0x8];
    void GetTranslation(void* first, void* second);
};

void BSTScatterTableBase_GetAtImpl_BSFixedStringWCS(void* inner, void* second, void* first);

// Forwards to the inner object with the two arguments in its order.
void BSTranslator::GetTranslation(void* arTranslation, void* arString)
{
    BSTScatterTableBase_GetAtImpl_BSFixedStringWCS(inner, arString, arTranslation);
}
}   // namespace ns_BSTranslator_GetTranslation

// @f4 0x142418db0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSFixedStringWCS_BSTranslator: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSFixedStringWCS_BSTranslator(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x142418dd0  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSFixedStringWCS_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}

// @f4 0x142418df0  bscore/BSTScatterTable.h:342
void BSFixedStringWCS_operator_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTranslator(ChainTable* table, ChainNode* buckets, uint32_t hash, const layout::BSFixedStringWCS* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == reinterpret_cast<uint64_t>(key->pData)) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool result = found != 0;
    if (result) {
        BSFixedStringWCS_operator_assign(context, &found->value);
    }
    return result;
}

// @f4 0x142418e60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringWCS_NoOpPreviousValueFunctor {
struct BSFixedStringWCS { const void* pData; };
extern "C" {
void BSFixedStringWCS_ctor_2(BSFixedStringWCS* dst, const BSFixedStringWCS* src);
void BSFixedStringWCS_operator_assign(BSFixedStringWCS* dst, const BSFixedStringWCS* src);
}
struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BSFixedStringWCS(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* dst, BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* next, const BSFixedStringWCS* key, const BSFixedStringWCS* value);
}
extern BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* BSTScatterTableKernel_GetNewEntry_BSFixedStringWCS(ScatterTable* table, BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS {
    BSFixedStringWCS Key;
    BSFixedStringWCS Value;
    BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* pNext;

    __forceinline BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* nextEntry, const BSFixedStringWCS& newKey, const BSFixedStringWCS& newValue) {
        BSFixedStringWCS_ctor_2(&Key, &newKey); BSFixedStringWCS_ctor_2(&Value, &newValue); pNext = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* sentinel;

    bool SetAt(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entries, uint32_t hash, const BSFixedStringWCS* key, const BSFixedStringWCS* value);
};

// src: PC_PDB_2019 0x142418e60
bool ScatterTable::SetAt(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entries, uint32_t auiHashValue, const BSFixedStringWCS* aKey, const BSFixedStringWCS* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->pNext) {
            new (entry) BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* cur = entry;
            do {
                if (cur->Key.pData == aKey->pData) {
                    BSFixedStringWCS_operator_assign(&cur->Value, aValue);
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringWCS(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->Key.pData, 0);
                    BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* pcoll = &entries[existingHash & (capacity - 1)];
                    if (entry == pcoll) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringWCS(freeEntry, entry->pNext, aKey, aValue);
                        entry->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != entry) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS), entry, sizeof(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS));
                        pcoll->pNext = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringWCS(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringWCS_NoOpPreviousValueFunctor

// @f4 0x142418fd0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSFixedStringWCS(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedStringWCS_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedStringWCS_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringWCS_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSFixedStringWCS(table);
    }
}

// @f4 0x142419060  bscore/BSTScatterTable.h:1611
void BSFixedStringWCS_ctor_2(NiObject* object1, NiObject* object2);

NiObject* BSTScatterTableDefaultKVStorage_BSFixedStringWCS_BSFixedStringWCS_ctor(NiObject* object1, NiObject* object2, NiObject* object3)
{
    BSFixedStringWCS_ctor_2(object1, object2);
    BSFixedStringWCS_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}

// @f4 0x142419090  bscore/BSTScatterTable.h:70
uint64_t BSFixedStringWCS_ctor_2(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_BSFixedStringWCS(uint64_t self, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    BSFixedStringWCS_ctor_2(self, aKey);
    BSFixedStringWCS_ctor_2(self + 0x8, aValue);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apNext;
    return self;
}

// @f4 0x142419100  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringWCS {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};

struct ListAllocator
{
    ListNode* BSTScatterTableHeapAllocator_Allocate_BSFixedStringWCS(uint32_t count);
};

ListNode* ListAllocator::BSTScatterTableHeapAllocator_Allocate_BSFixedStringWCS(uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<ListNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * sizeof(ListNode), 0, false));
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringWCS

// @f4 0x142419150  bscore/BSTScatterTable.h:209
uint64_t BSFixedStringWCS_ctor_2(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_BSFixedStringWCS(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSFixedStringWCS_ctor_2(apEntry, aKey);
        BSFixedStringWCS_ctor_2(apEntry + 0x8, aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x10) = apNext;
    }
}

// @f4 0x1424191b0  bscore/BSTScatterTable.h:301
struct Entry
{
    const void* Key;
    void* Value;
    Entry* pNext;
};

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;

    Entry* FindBucket(Entry* entries, uint32_t hash) const
    {
        if (!entries)
        {
            return 0;
        }
        const size_t mask = capacity - 1;
        return entries + (mask & hash);
    }
};

Entry* BSTScatterTableKernel_GetAt_BSTranslator_2(const EntryTable* table, Entry* entries,
    uint32_t hash, const void* const* key)
{
    Entry* presult = 0;
    Entry* pentry = table->FindBucket(entries, hash);
    if (pentry && pentry->pNext)
    {
        do
        {
            if (pentry->Key == *key)
            {
                presult = pentry;
                break;
            }
            pentry = pentry->pNext;
        }
        while (pentry && pentry != table->chainEnd);
    }
    return presult;
}

// @f4 0x142419210  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringWCS {
struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t m_next;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedStringWCS_operator_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSFixedStringWCS(BSTScatterTableBase* table, layout::BSFixedStringWCS* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);

    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedStringWCS_operator_assign(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringWCS

// @f4 0x1424192b0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS>: one slot of the hash table.
struct BSFixedStringWCSBSFixedStringWCSEntry {
    void* Key;
    void* Value;
    BSFixedStringWCSBSFixedStringWCSEntry* pNext;
};

// BSTScatterTableKernel for keys BSFixedStringWCS and values BSFixedStringWCS: the counts of a hash table.
struct BSFixedStringWCSBSFixedStringWCSEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringWCSBSFixedStringWCSEntry* GetNewEntry(BSFixedStringWCSBSFixedStringWCSEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringWCSBSFixedStringWCSEntry* BSFixedStringWCSBSFixedStringWCSEntryKernel::GetNewEntry(BSFixedStringWCSBSFixedStringWCSEntry* apTable)
{
    BSFixedStringWCSBSFixedStringWCSEntry* presult = nullptr;
    if (uiFree) {
        uint32_t uimask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uimask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x142419310  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSFixedStringWCS_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}

// @f4 0x1424193a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedStringWCS {
struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedStringWCS_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entries, uint32_t hash, BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedStringWCS(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* entries = static_cast<BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSFixedStringWCS_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedStringWCS

// @f4 0x1424194c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringWCS_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedStringWCS(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedStringWCS_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedStringWCS(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringWCS_BSTScatterTableHeapAllocator

// @f4 0x142419610  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedStringWCS_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedStringWCS(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringWCS_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringWCS_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSFixedStringWCS(map);
}
