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
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "types/BGSSaveLoadReferencesMap.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"

// @f4 0x140cfc8e0  game/savegame/BGSSaveLoadReferencesMap.cpp:24
extern "C" {
    void BGSCellNumericIDArrayMap_Clear(void* param);
    void BSTScatterTableBase_dtor_uint_BSTArray(void* param2);
}

void BGSCellNumericIDArrayMap_dtor(void* param) {
    BGSCellNumericIDArrayMap_Clear(param);
    BSTScatterTableBase_dtor_uint_BSTArray((uint8_t*)param + 8);
}

// @f4 0x140cfc910  game/savegame/BGSSaveLoadReferencesMap.cpp:29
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

// @f4 0x140cfcb90  game/savegame/BGSSaveLoadReferencesMap.cpp:53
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
	T* GetData() { return Allocator::data; }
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

// @f4 0x140cfcc90  game/savegame/BGSSaveLoadReferencesMap.cpp:66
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

// @f4 0x140cfcd50  game/savegame/BGSSaveLoadReferencesMap.cpp:76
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

class BGSSaveLoadReferencesMap {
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
void BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap_Clear()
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

// @f4 0x140cfd350  game/savegame/BGSSaveLoadReferencesMap.cpp:157

class BGSReconstructFormsInAllFilesMap;

namespace {
struct GlobalData { uint8_t unk00[0x350]; void* pChangesMap; };
struct Query { uint32_t iChangeFlags; void* UnloadedFormBuffer; };
struct Result { uint64_t unk00; uint32_t iOriginalLocationID; uint32_t iOriginalCellX; uint32_t iOriginalCellY; uint8_t unk14[0x20]; };
typedef void (*Reporter)(const char*, uint32_t);
}

extern "C" {
extern GlobalData* pSaveLoadGame;
static inline void* get_manager() { return pSaveLoadGame->pChangesMap; }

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

void BGSSaveLoadReferencesMap::LoadChangedReference(uint32_t id, BGSReconstructFormsInAllFilesMap* target)
{
    uint64_t zero = 0;
    Query query;
    query.iChangeFlags = (uint32_t)zero;
    query.UnloadedFormBuffer = (void*)zero;

    if (!BGSSaveLoadChangesMap_GetChanges(get_manager(), id, &query))
        return;

    uint32_t einitialDataType = BGSSaveLoadInitialData_GetInitialDataType_uint(id, (uint32_t)(zero + 0x40), query.iChangeFlags);

    if ((uint32_t)(einitialDataType - 5) > 1) {
        ((Reporter)SaveGameWarning_char)("Ref %08X is in the references map but is neither a created reference or a moved reference", id);
        return;
    }

    if (query.UnloadedFormBuffer == (void*)zero) {
        ((Reporter)SaveGameWarning_char)("Ref %08X is in the references map but there is no unloaded buffer for it in the changes map", id);
        return;
    }

    Result result;
    BGSSaveLoadInitialData_LoadInitialDataStruct_BGSUnloadedFormBuffer(&query.UnloadedFormBuffer, einitialDataType, &result);

    if (einitialDataType == 5) {
        void* pform = BGSSaveLoadInitialData_CreateReference(id, &result, 0);
        if (pform != 0)
            BGSSaveLoadGame_LoadForm(pSaveLoadGame, pform);
        return;
    }

    void* found = (void*)zero;
    void* pworld = (void*)zero;

    if (ReferenceInitialData_GetOriginalLocationCellAndWorld(&result, &found, &pworld)) {
        if (found != (void*)zero) {
            BGSConstructFormsInAllFilesMap_AddReference_TESObjectCELL(target, found, id, (uint32_t)zero);
            return;
        }
        BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace(target, pworld, result.iOriginalCellX, result.iOriginalCellY, id, (uint32_t)zero);
    } else {
        SaveGameWarning_char("CELLS: Could not find cell or worldspace %08X for moved reference %08X", result.iOriginalLocationID, id);
    }

    return;
}


// @f4 0x140cfd4d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadReferencesMap_lambda_4a6d2788_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadReferencesMap_lambda_4a6d2788_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadReferencesMap_lambda_4a6d2788_operator_call

// @f4 0x140cfd5a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadReferencesMap_lambda_5a8e17f4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_operator_call

// @f4 0x140cfd5c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadReferencesMap_lambda_5a8e17f4_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadReferencesMap_lambda_5a8e17f4_helper_func_cdecl

// @f4 0x140cfd670  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    **arFunctor = pentry->Value;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->pTerminator) {
                        if (previous)
                            previous->pNext = table->pTerminator;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->uiFree;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->pTerminator);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor

// @f4 0x140cfd740  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap {
struct BSTScatterTableEntry
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap

// @f4 0x140cfd7b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_2 {
struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_2(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_2

// @f4 0x140cfd820  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_BSTArray(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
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

// @f4 0x140cfd8e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BGSCellNumericIDArrayMap {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_BGSCellNumericIDArrayMap(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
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

// @f4 0x140cfd9a0  bscore/BSTScatterTable.h:962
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

struct BSTScatterTableEntry {
    uint64_t field_00;
    ArrayHolder* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_uint_BSTArray_BSContainer_HashMapDeleter(BSTScatterTableBase* table, int aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* entries = table->pTable;
    if (entries) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    ArrayHolder* holder = entry->Value;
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
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTArray_BSContainer_HashMapDeleter

// @f4 0x140cfdac0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCellNumericIDArrayMap_BSContainer {
struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr;
struct BGSCellNumericIDArrayMap;

void BGSCellNumericIDArrayMap_Clear(OwnedObject*);
void BSTScatterTableBase_dtor_uint_BSTArray(uint64_t*);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pTable;
};

struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr {
    uint64_t unk00;
    BGSCellNumericIDArrayMap* Value;
    int64_t pNext;
};

struct BGSCellNumericIDArrayMap {
    uint64_t unk00;
    uint64_t unk08;
};

void BSTScatterTableBase_KillTable_BGSCellNumericIDArrayMap_BSContainer(BSTScatterTableBase* self, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pentry = self->pTable;
    if (pentry != nullptr)
    {
        uint32_t uisize = self->uiSize;
        while (uisize--)
        {
            if (pentry->pNext != 0)
            {
                BGSCellNumericIDArrayMap* object = pentry->Value;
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
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* released = self->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->uiSize = 0;
            self->pTable = nullptr;
        }
    }
    else
    {
        self->uiSize = 0;
    }
    self->uiFree = self->uiSize;
    self->uiLastFree = self->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCellNumericIDArrayMap_BSContainer

// @f4 0x140cfdbd0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_uint_BSTArray(BSTScatterTableKernel* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry* entry, BSTScatterTableEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry* Find(BSTScatterTableKernel* table, BSTScatterTableEntry* start, const uint32_t* key)
{
    BSTScatterTableEntry* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint_BSTArray(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor

// @f4 0x140cfdd40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* entry, BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pentry = BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor

// @f4 0x140cfdeb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSTArray(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BSTArray(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableKernel

// @f4 0x140cfdf40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableKernel

// @f4 0x140cfe260  bscore/BSTScatterTable.h:1024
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
        for (uint32_t count = object->size; count-- != 0;) {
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

// @f4 0x140cfe320  bscore/BSTScatterTable.h:1024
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
        for (uint32_t count = object->size; count-- != 0;) {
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

// @f4 0x140cfe460  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_uint_BSTArray {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_operator_call_uint_BSTArray(Alloc* self, void* unused, Alloc* apItem)
{
    if (apItem != nullptr) {
        if (apItem->pBuffer != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(apItem));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apItem) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(apItem) + 0x10);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_uint_BSTArray

// @f4 0x140cfe4d0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSCellNumericIDArrayMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BGSCellNumericIDArrayMap_Clear(char*);
void BSTScatterTableBase_dtor_uint_BSTArray(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSContainer_HashMapDeleter_operator_call_BGSCellNumericIDArrayMap(char* self, char* arg1, char* apItem)
{
    if (apItem != 0) {
        BGSCellNumericIDArrayMap_Clear(apItem);
        BSTScatterTableBase_dtor_uint_BSTArray((apItem + 0x8));
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSCellNumericIDArrayMap

// @f4 0x140cfe540
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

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

// @f4 0x140cfe590
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr {
    void* vftable;  // 00
    char pad08[8];
    void* pNext;     // 10

    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr::BSTScatterTableEntry_scalar_deleting_dtor_BGSCellNumericIDArrayMap(uint32_t flags)
{
    pNext = NULL;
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

struct BGSCellNumericIDArrayMap
{
	char pad00[0x8];
	Member8 k8;
};
void BGSCellNumericIDArrayMap_Clear(BGSCellNumericIDArrayMap* apThis);
void BSTScatterTableBase_dtor_uint_BSTArray(void* apThis);

BGSCellNumericIDArrayMap* BGSCellNumericIDArrayMap_scalar_deleting_dtor(BGSCellNumericIDArrayMap* apThis, unsigned int auiFlags)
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

// @f4 0x140cfe640  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSTScatterTableDefaultKVStorage

// @f4 0x140cfe690  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCellNumericIDArrayMap {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCellNumericIDArrayMap(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCellNumericIDArrayMap

// @f4 0x140cfe720  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSTArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSTArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSTArray

// @f4 0x140cfe760  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCellNumericIDArrayMap {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCellNumericIDArrayMap(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCellNumericIDArrayMap

// @f4 0x140cfe7e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_3

// @f4 0x140cfe840  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4 {
struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4(BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4(BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadReferencesMap_4

// @f4 0x140cfe8a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTArray {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct BSTScatterTableEntry
{
    uint32_t Key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t Value;     // 0x08
    BSTScatterTableEntry* pNext;  // 0x10
};

struct BSTScatterTableBase
{
    uint32_t unk00;        // 0x00
    uint32_t uiSize;         // 0x04
    uint64_t m_next;        // 0x08
    BSTScatterTableEntry* pTerminator;      // 0x10
    uint64_t unk18;        // 0x18
    BSTScatterTableEntry* pTable;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_uint_BSTArray(BSTScatterTableBase* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry* found = nullptr;
    if (table->pTable != nullptr)
    {
        BSTScatterTableEntry* bucket = &table->pTable[hash & (table->uiSize - 1)];
        if (bucket != nullptr && bucket->pNext != nullptr)
        {
            do
            {
                if (bucket->Key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->pNext;
            } while (bucket != nullptr && bucket != table->pTerminator);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->Value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTArray

// @f4 0x140cfe930  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCellNumericIDArrayMap {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BGSCellNumericIDArrayMap(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCellNumericIDArrayMap

// @f4 0x140cfe9d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTArray {
// BSTScatterTableEntry<uint, BSTArray<uint,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTArray<uint,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTArray

// @f4 0x140cfea30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap {
// BSTScatterTableEntry<uint, BGSCellNumericIDArrayMap*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BGSCellNumericIDArrayMap*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BGSCellNumericIDArrayMap_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap

// @f4 0x140cfeb70  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSTArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTArray

// @f4 0x140cfeb80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCellNumericIDArrayMap

// @f4 0x140cfeb90  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_uint_BSTArray(void* value)
{
    return value;
}

// @f4 0x140cfeba0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_BGSCellNumericIDArrayMap(void* value)
{
    return value;
}

// @f4 0x140cfebb0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_uint_BSTArray(void* value)
{
    return value;
}

// @f4 0x140cfebc0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSCellNumericIDArrayMap(void* value)
{
    return value;
}

// @f4 0x140cfebd0  bscore/BSTScatterTable.h:163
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

// @f4 0x140cfebe0  bscore/BSTScatterTable.h:163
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

// @f4 0x140cfebf0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint_BSTArray {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_uint_BSTArray(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint_BSTArray

// @f4 0x140cfec00  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCellNumericIDArrayMap {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCellNumericIDArrayMap(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCellNumericIDArrayMap

// @f4 0x140cfec10  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_BSTArray {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_uint_BSTArray(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BSTArray

// @f4 0x140cfec20  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCellNumericIDArrayMap {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BGSCellNumericIDArrayMap(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCellNumericIDArrayMap

// @f4 0x140cfec30  bscore/BSTScatterTable.h:916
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
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSTArray

// @f4 0x140cfed40  bscore/BSTScatterTable.h:916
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
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap

// @f4 0x140cfee50  bscore/bsthashmap.h:228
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
void Owner::BSTHashMapBase_RemoveAt_uint_BSTArray(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSTArray

// @f4 0x140cfeeb0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSTArray_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSTArray_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140cfeee0  bscore/BSTScatterTable.h:1150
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

void Table::BSTScatterTableBase_RemoveAtImpl_uint_BSTArray(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTArray

// @f4 0x140cfef60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSTArray(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint_BSTArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140cff0b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSCellNumericIDArrayMap(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator

// @f4 0x140cff200  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BSTArray(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTArray_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BSTArray(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140cff290  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCellNumericIDArrayMap_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSCellNumericIDArrayMap(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCellNumericIDArrayMap_BSTScatterTableHeapAllocator

// @f4 0x142a9d890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap

// @f4 0x142a9d8a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap

// @f4 0x142a9d8b0  bsresource/bsresourcestreamer.h:162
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
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadReferencesMap()
{
}

// @f4 0x142bd8970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadReferencesMap

// @f4 0x142bd8980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadReferencesMap
