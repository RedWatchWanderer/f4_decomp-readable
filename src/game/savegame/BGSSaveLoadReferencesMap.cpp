// Functions of game/savegame/BGSSaveLoadReferencesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include <atomic>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x140cfc8e0
namespace ns_BGSCellNumericIDArrayMap_dtor {
extern "C" {
    void BGSCellNumericIDArrayMap_Clear(void* param);
    void BSTScatterTableBase_dtor_uint_BSTArray(void* param2);
}

void BGSCellNumericIDArrayMap_dtor(void* param) {
    BGSCellNumericIDArrayMap_Clear(param);
    BSTScatterTableBase_dtor_uint_BSTArray((uint8_t*)param + 8);
}
}   // namespace ns_BGSCellNumericIDArrayMap_dtor

// @f4 0x140cfc910
namespace ns_BGSCellNumericIDArrayMap_Clear {
struct OwnedObject;

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// The heap-allocated array owned by one slot of the owner below.
struct SlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct SlotEntry
{
    uint64_t unk00;
    SlotArray* array;
    int64_t unk10;
};

struct SlotOwner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    SlotEntry* entries;
};

void BGSCellNumericIDArrayMap_Clear(OwnedObject* object)
{
    SlotOwner* owner = (SlotOwner*)object;
    SlotEntry* entry = owner->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = owner->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                SlotArray* array = entry->array;
                if (array != nullptr)
                {
                    if (array->data != nullptr)
                    {
                        array->Deallocate();
                        array->size = 0;
                    }
                    BSTArrayBase_dtor(&array->size);
                    BSTArrayHeapAllocator_dtor(array);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)array, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
    }
    else
    {
        owner->count = 0;
    }
    owner->unk10 = owner->count;
    owner->unk14 = owner->count;
}
}   // namespace ns_BGSCellNumericIDArrayMap_Clear

// @f4 0x140cfcb90
namespace ns_BGSCellNumericIDArrayMap_RemoveReference {
// BGSCellNumericIDArrayMap::RemoveReference
// src: PC_PDB_2019 0x140cfcb90
// src: New Vegas twin BGSCellNumericIDArrayMap::RemoveReference (fnv_decomp fallout/misc/saveload/bgssaveloadreferencesmap.cpp), CC0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* GetData() { return static_cast<T*>(Allocator::data); }
	const T* GetData() const { return static_cast<const T*>(Allocator::data); }

	void Find(const T& item, uint32_t& uiResult) const
	{
		for (int i = 0; (uint32_t)i < size && uiResult == (uint32_t)-1; ++i)
			uiResult = (GetData()[i] == item) ? i : uiResult;
	}
	uint32_t GetIndex(const T& item) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		Find(item, uiIndex);
		return uiIndex;
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
	{
		uint32_t uiRemaining = size - auiIndex - auiCount;
		uint32_t uiMove = uiRemaining < auiCount ? uiRemaining : auiCount;
		MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
		size -= auiCount;
	}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

typedef BSTArray<unsigned int> NumericIDArray;
typedef BSTScatterTableEntry<unsigned int, NumericIDArray*, BSTScatterTableDefaultKVStorage> NumericIDArrayEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NumericIDArray*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<NumericIDArrayEntry>, 8> > NumericIDArrayKernel;

class BGSCellNumericIDArrayMap
{
public:
	void RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID);

	unsigned __int64 uiPad00;
	NumericIDArrayKernel kMap;   // 08
};

void BGSCellNumericIDArrayMap::RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID)
{
	NumericIDArray* pnumericIDArray;
	if (kMap.GetAt(aiCellID, pnumericIDArray))
	{
		uint32_t iindex = pnumericIDArray->GetIndex(aiReferenceID);
		if (iindex != (uint32_t)-1)
			pnumericIDArray->RemoveFast(iindex);
	}
}
}   // namespace ns_BGSCellNumericIDArrayMap_RemoveReference

// @f4 0x140cfcc90
namespace ns_BGSSaveLoadReferencesMap_ctor {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef;
extern uint32_t BSTScatterTableKernel_deadbeef_uint_BSTArray;
extern uint32_t BSTScatterTableKernel_deadbeef_BGSCellNumericIDArrayMap;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The references a save knows, by form ID and by cell.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
class BGSSaveLoadReferencesMap {
public:
    BGSSaveLoadReferencesMap();

    BSTHashMap<&BSTScatterTableKernel_deadbeef> references;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_BSTArray> cellReferences;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BGSCellNumericIDArrayMap> worldReferences;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap()
{
}
}   // namespace ns_BGSSaveLoadReferencesMap_ctor

// @f4 0x140cfcd50
namespace ns_BGSSaveLoadReferencesMap_Clear {
// addr: 0x140cfcd50
// src: PC_PDB_2019 0x140cfcd50
// src: public symbol name, PC_PDB_2019 0x140cfcd50

// NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(const uint32_t& key, const uint32_t& value);
// scatter table destructor
void BSTScatterTableBase_dtor_uint_BSTArray(void* self);

struct ScatterTableBase {
    uint32_t hashState;    // 0x00
    uint32_t capacity;     // 0x04
    uint32_t freeCount;    // 0x08
    uint32_t freeOffset;   // 0x0c
    void* endOfChain;      // 0x10
    void* allocator;       // 0x18
    void* entries;         // 0x20
};

struct UIntToUIntMap {
    uint32_t hashPolicy;   // 0x00
    uint32_t hashSeed;     // 0x04
    ScatterTableBase table;  // 0x08

    struct Entry {
        uint32_t key;
        uint32_t value;
        void* link;
    };
};

struct CellReferenceTable {
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* endOfChain;
    void* allocator;
    void* entries;
};

struct BGSCellNumericIDArrayMap {
    uint32_t cellId;
    uint32_t referenceCount;
    CellReferenceTable table;  // 0x08

    // Clear
    void BGSCellNumericIDArrayMap_Clear();
};

struct WorldspaceCellMap {
    uint32_t hashPolicy;
    uint32_t hashSeed;
    ScatterTableBase table;  // 0x08

    struct Entry {
        uint32_t key;
        uint32_t pad04;
        BGSCellNumericIDArrayMap* value;  // 0x08
        void* link;                       // 0x10
    };
};

class MemoryManager {
public:
    // Deallocate
    void MemoryManager_Deallocate(void* p, bool aligned);

    friend void operator delete(void* p);

protected:
    // UpdateInitState
    static void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline void operator delete(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p, false);
}

class LocalBGSSaveLoadReferencesMap {
public:
    // Clear
    void BGSSaveLoadReferencesMap_Clear();

private:
    UIntToUIntMap MovedReferencesMap;                  // 0x00
    BGSCellNumericIDArrayMap InteriorReferencesMap;    // 0x30
    WorldspaceCellMap WorldspaceReferencesMap;         // 0x60
    BSSpinLock Lock;                                   // 0x90
};

// BGSSaveLoadReferencesMap::Clear
void LocalBGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap_Clear()
{
    ScatterTableBase& mtable = MovedReferencesMap.table;
    if (mtable.entries) {
        uint32_t remaining = mtable.capacity;
        if (remaining) {
            UIntToUIntMap::Entry* entry = static_cast<UIntToUIntMap::Entry*>(mtable.entries);
            do {
                --remaining;
                if (entry->link) {
                    BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry->key, entry->value);
                    entry->link = 0;
                }
                ++entry;
            } while (remaining);
        }
    }
    else {
        mtable.capacity = 0;
    }
    mtable.freeCount = mtable.capacity;
    mtable.freeOffset = mtable.capacity;

    InteriorReferencesMap.BGSCellNumericIDArrayMap_Clear();

    ScatterTableBase& wtable = WorldspaceReferencesMap.table;
    if (wtable.entries) {
        uint32_t remaining = wtable.capacity;
        if (remaining) {
            WorldspaceCellMap::Entry* entry = static_cast<WorldspaceCellMap::Entry*>(wtable.entries);
            do {
                --remaining;
                if (entry->link) {
                    BGSCellNumericIDArrayMap* cellMap = entry->value;
                    if (cellMap) {
                        cellMap->BGSCellNumericIDArrayMap_Clear();
                        BSTScatterTableBase_dtor_uint_BSTArray(&cellMap->table);
                        operator delete(cellMap);
                    }
                    entry->link = 0;
                }
                ++entry;
            } while (remaining);
        }
    }
    else {
        wtable.capacity = 0;
    }
    wtable.freeCount = wtable.capacity;
    wtable.freeOffset = wtable.capacity;
}
}   // namespace ns_BGSSaveLoadReferencesMap_Clear

// @f4 0x140cfd350
namespace ns_BGSSaveLoadReferencesMap_LoadChangedReference {
namespace {
struct GlobalData { uint8_t unk00[0x350]; void* unk350; };
struct Query { uint32_t unk00; void* unk08; };
struct Result { uint64_t unk00; uint32_t errorCode; uint32_t unk0C; uint32_t unk10; uint8_t unk14[0x20]; };
typedef void (*Reporter)(const char*, uint32_t);
}

extern "C" {
extern GlobalData* pSaveLoadGame;
static inline void* get_manager() { return pSaveLoadGame->unk350; }

extern const char str_Ref_08X_is_in_the_references_map_but_is[];
extern const char str_Ref_08X_is_in_the_references_map_but_the[];
extern const char str_CELLS_Could_not_find_cell_or_worldspace[];
bool BGSSaveLoadChangesMap_GetChanges(void* manager, uint32_t id, Query* query);
uint32_t BGSSaveLoadInitialData_GetInitialDataType_uint(uint32_t id, uint32_t mode, uint32_t detail);
void SaveGameWarning_char(const char* message, uint32_t code, uint32_t detail);
void BGSSaveLoadInitialData_LoadInitialDataStruct_BGSUnloadedFormBuffer(void** handle, uint32_t kind, Result* result);
void* BGSSaveLoadInitialData_CreateReference(uint32_t id, Result* result, uint32_t flags);
void BGSSaveLoadGame_LoadForm(GlobalData* global, void* object);
bool ReferenceInitialData_GetOriginalLocationCellAndWorld(Result* result, void** found, void** fallback);
void BGSConstructFormsInAllFilesMap_AddReference_TESObjectCELL(void* target, void* found, uint32_t id, uint32_t flags);
void BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace(void* target, void* fallback, uint32_t first, uint32_t second, uint32_t id, uint32_t flags);
}

// src: PC_PDB_2019 0x140cfd350

void BGSSaveLoadReferencesMap_LoadChangedReference(void* unused, uint32_t id, void* target)
{
    uint64_t zero = 0;
    Query query;
    query.unk00 = (uint32_t)zero;
    query.unk08 = (void*)zero;

    if (!BGSSaveLoadChangesMap_GetChanges(get_manager(), id, &query))
        return;

    uint32_t kind = BGSSaveLoadInitialData_GetInitialDataType_uint(id, (uint32_t)(zero + 0x40), query.unk00);

    if ((uint32_t)(kind - 5) > 1) {
        ((Reporter)SaveGameWarning_char)(str_Ref_08X_is_in_the_references_map_but_is, id);
        goto cleanup;
    }

    if (query.unk08 == (void*)zero) {
        ((Reporter)SaveGameWarning_char)(str_Ref_08X_is_in_the_references_map_but_the, id);
        goto cleanup;
    }

    Result result;
    BGSSaveLoadInitialData_LoadInitialDataStruct_BGSUnloadedFormBuffer(&query.unk08, kind, &result);

    if (kind == 5) {
        void* created = BGSSaveLoadInitialData_CreateReference(id, &result, 0);
        if (created != 0)
            BGSSaveLoadGame_LoadForm(pSaveLoadGame, created);
        goto cleanup;
    }

    void* found = (void*)zero;
    void* fallback = (void*)zero;

    if (ReferenceInitialData_GetOriginalLocationCellAndWorld(&result, &found, &fallback)) {
        if (found != (void*)zero) {
            BGSConstructFormsInAllFilesMap_AddReference_TESObjectCELL(target, found, id, (uint32_t)zero);
            goto cleanup;
        }
        BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace(target, fallback, result.unk0C, result.unk10, id, (uint32_t)zero);
    } else {
        SaveGameWarning_char(str_CELLS_Could_not_find_cell_or_worldspace, result.errorCode, id);
    }

cleanup:
    return;
}
}   // namespace ns_BGSSaveLoadReferencesMap_LoadChangedReference

// @f4 0x140cfd4d0
namespace ns_BGSSaveLoadReferencesMap_lambda_4a6d2788_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadReferencesMap_lambda_4a6d2788_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadReferencesMap_lambda_4a6d2788_operator_call

// @f4 0x140cfd5a0
namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadReferencesMap_lambda_5a8e17f4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_operator_call

// @f4 0x140cfd5c0
namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadReferencesMap_lambda_5a8e17f4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_helper_func_cdecl

// @f4 0x140cfd670
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor

// @f4 0x140cfd740
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap

// @f4 0x140cfd7b0
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_2

// @f4 0x140cfd820
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_BSTArray(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray

// @f4 0x140cfd8e0
namespace ns_BSTScatterTableBase_KillTable_uint_BGSCellNumericIDArrayMap {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_BGSCellNumericIDArrayMap(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSCellNumericIDArrayMap

// @f4 0x140cfd9a0
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BSContainer_HashMapDeleter {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_uint_BSTArray_BSContainer_HashMapDeleter(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BSContainer_HashMapDeleter

// @f4 0x140cfdac0
namespace ns_BSTScatterTableBase_KillTable_BGSCellNumericIDArrayMap_BSContainer {
struct OwnedObject;
struct PoolEntry;
struct PoolEntryObject;

void BGSCellNumericIDArrayMap_Clear(OwnedObject*);
void BSTScatterTableBase_dtor_uint_BSTArray(uint64_t*);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry* entries;
};

struct PoolEntry {
    uint64_t unk00;
    PoolEntryObject* object;
    int64_t unk10;
};

struct PoolEntryObject {
    uint64_t unk00;
    uint64_t unk08;
};

int BSTScatterTableBase_KillTable_BGSCellNumericIDArrayMap_BSContainer(PoolTable* self, void* unused, bool freeAll)
{
    PoolEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PoolEntryObject* object = entry->object;
                if (object != nullptr)
                {
                    BGSCellNumericIDArrayMap_Clear((OwnedObject*)object);
                    BSTScatterTableBase_dtor_uint_BSTArray(&object->unk08);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCellNumericIDArrayMap_BSContainer

// @f4 0x140cfdbd0
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_BSTArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSTArray(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor

// @f4 0x140cfdd40
namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor

// @f4 0x140cfdeb0
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSTArray(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_BSTArray(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableKernel

// @f4 0x140cfdf40
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableKernel

// @f4 0x140cfe260
namespace ns_BSTScatterTableBase_dtor_uint_BSTArray {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSTArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BSTArray(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BSTArray(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSTArray

// @f4 0x140cfe320
namespace ns_BSTScatterTableBase_dtor_BGSCellNumericIDArrayMap {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSCellNumericIDArrayMap(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSCellNumericIDArrayMap

// @f4 0x140cfe460
namespace ns_BSContainer_HashMapDeleter_operator_call_uint_BSTArray {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_operator_call_uint_BSTArray(Alloc* self, void* unused, Alloc* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_uint_BSTArray

// @f4 0x140cfe4d0
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSCellNumericIDArrayMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BGSCellNumericIDArrayMap_Clear(char*);
void BSTScatterTableBase_dtor_uint_BSTArray(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSContainer_HashMapDeleter_operator_call_BGSCellNumericIDArrayMap(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        BGSCellNumericIDArrayMap_Clear(arg2);
        BSTScatterTableBase_dtor_uint_BSTArray((arg2 + 0x8));
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg2, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSCellNumericIDArrayMap

// @f4 0x140cfe540
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSTScatterTableDefaultKVStorage

// @f4 0x140cfe590
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap

// @f4 0x140cfe5e0
namespace ns_BGSCellNumericIDArrayMap_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
};
void BGSCellNumericIDArrayMap_Clear(Object* apThis);
void BSTScatterTableBase_dtor_uint_BSTArray(void* apThis);

Object* BGSCellNumericIDArrayMap_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	BGSCellNumericIDArrayMap_Clear(apThis);
	BSTScatterTableBase_dtor_uint_BSTArray(&apThis->k8);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSCellNumericIDArrayMap_scalar_deleting_dtor

// @f4 0x140cfe640
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTScatterTableDefaultKVStorage

// @f4 0x140cfe690
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCellNumericIDArrayMap {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCellNumericIDArrayMap(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCellNumericIDArrayMap

// @f4 0x140cfe720
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSTArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSTArray(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSTArray

// @f4 0x140cfe760
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCellNumericIDArrayMap {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCellNumericIDArrayMap(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCellNumericIDArrayMap

// @f4 0x140cfe7e0
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3

// @f4 0x140cfe840
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4

// @f4 0x140cfe8a0
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTArray {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_uint_BSTArray(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTArray

// @f4 0x140cfe930
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCellNumericIDArrayMap {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSCellNumericIDArrayMap(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCellNumericIDArrayMap

// @f4 0x140cfe9d0
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTArray {
// BSTScatterTableEntry<uint, BSTArray<uint,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<uint,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* GetNewEntry(UintBSTArrayUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayUintBSTArrayHeapAllocatorEntry* UintBSTArrayUintBSTArrayHeapAllocatorEntryKernel::GetNewEntry(UintBSTArrayUintBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTArray

// @f4 0x140cfea30
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap {
// BSTScatterTableEntry<uint, BGSCellNumericIDArrayMap*>: one slot of the hash table.
struct UintBGSCellNumericIDArrayMapEntry {
    uint32_t key;
    void* value;
    UintBGSCellNumericIDArrayMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCellNumericIDArrayMap*: the counts of a hash table.
struct UintBGSCellNumericIDArrayMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCellNumericIDArrayMapEntry* GetNewEntry(UintBGSCellNumericIDArrayMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCellNumericIDArrayMapEntry* UintBGSCellNumericIDArrayMapEntryKernel::GetNewEntry(UintBGSCellNumericIDArrayMapEntry* entries)
{
    UintBGSCellNumericIDArrayMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap

// @f4 0x140cfeb70
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSTArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTArray

// @f4 0x140cfeb80
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap

// @f4 0x140cfeb90
namespace ns_BSTScatterTableDefaultKVStorage_QKey_uint_BSTArray {
void* BSTScatterTableDefaultKVStorage_QKey_uint_BSTArray(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_uint_BSTArray

// @f4 0x140cfeba0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSCellNumericIDArrayMap {
void* BSTScatterTableDefaultKVStorage_QKey_BGSCellNumericIDArrayMap(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSCellNumericIDArrayMap

// @f4 0x140cfebb0
namespace ns_BSTScatterTableEntry_QKey_uint_BSTArray {
void* BSTScatterTableEntry_QKey_uint_BSTArray(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_uint_BSTArray

// @f4 0x140cfebc0
namespace ns_BSTScatterTableEntry_QKey_BGSCellNumericIDArrayMap {
void* BSTScatterTableEntry_QKey_BGSCellNumericIDArrayMap(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSCellNumericIDArrayMap

// @f4 0x140cfebd0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BSTArray {
extern char BSTScatterTableKernel_deadbeef_uint_BSTArray;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_uint_BSTArray() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_uint_BSTArray() const
{
    return &BSTScatterTableKernel_deadbeef_uint_BSTArray;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BSTArray

// @f4 0x140cfebe0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCellNumericIDArrayMap {
extern char BSTScatterTableKernel_deadbeef_BGSCellNumericIDArrayMap;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSCellNumericIDArrayMap() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSCellNumericIDArrayMap() const
{
    return &BSTScatterTableKernel_deadbeef_BGSCellNumericIDArrayMap;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCellNumericIDArrayMap

// @f4 0x140cfebf0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint_BSTArray {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_uint_BSTArray(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint_BSTArray

// @f4 0x140cfec00
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCellNumericIDArrayMap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCellNumericIDArrayMap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCellNumericIDArrayMap

// @f4 0x140cfec10
namespace ns_BSTScatterTableEntry_QValue_uint_BSTArray {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_BSTArray(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BSTArray

// @f4 0x140cfec20
namespace ns_BSTScatterTableEntry_QValue_BGSCellNumericIDArrayMap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSCellNumericIDArrayMap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCellNumericIDArrayMap

// @f4 0x140cfec30
namespace ns_BSTScatterTableBase_Rehash_uint_BSTArray {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_uint_BSTArray();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_uint_BSTArray() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSTArray

// @f4 0x140cfed40
namespace ns_BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap

// @f4 0x140cfee50
namespace ns_BSTHashMapBase_RemoveAt_uint_BSTArray {
// BSTHashMapBase_RemoveAt_uint_BSTArray: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_BSTArray(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_BSTArray(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSTArray

// @f4 0x140cfeeb0
namespace ns_BSTScatterTableKernel_RemoveAt_BSTArray_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSTArray_BSTScatterTableHeapAllocator(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140cfeee0
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTArray {
// BSTScatterTableBase_RemoveAtImpl_uint_BSTArray: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint_BSTArray(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint_BSTArray(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTArray

// @f4 0x140cfef60
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSTArray(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSTArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140cff0b0
namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator

// @f4 0x140cff200
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BSTArray(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BSTArray(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140cff290
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator

// @f4 0x142a9d890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap

// @f4 0x142a9d8a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap

// @f4 0x142a9d8b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap

// @f4 0x142bd8960
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap

// @f4 0x142bd8970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap

// @f4 0x142bd8980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap
