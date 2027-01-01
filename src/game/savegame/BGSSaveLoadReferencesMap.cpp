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
#include "BSTArray_inst.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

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
struct BGSCellNumericIDArrayMap;

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, BGSCellNumericIDArrayMap*, int);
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

void BGSCellNumericIDArrayMap_Clear(BGSCellNumericIDArrayMap* object)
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
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (BGSCellNumericIDArrayMap*)array, 0);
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
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned int&, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140cfd740  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>*&) const;

// @f4 0x140cfd7b0  bscore/BSTScatterTable.h:342
class BGSCellNumericIDArrayMap;
template bool BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry*, unsigned int, const unsigned int&, BGSCellNumericIDArrayMap*&) const;

// @f4 0x140cfd820  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x140cfd8e0  bscore/BSTScatterTable.h:962
class BGSCellNumericIDArrayMap;
template void BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableBase::KillTable(void (&)(const unsigned int&, BGSCellNumericIDArrayMap* const&), bool);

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
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140cfdd40  bscore/BSTScatterTable.h:438
class BGSCellNumericIDArrayMap;
template bool BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry*, unsigned int, const unsigned int&, BGSCellNumericIDArrayMap* const&, BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140cfdeb0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140cfdf40  bscore/BSTScatterTable.h:1058
class BGSCellNumericIDArrayMap;
template bool BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableBase::SetAtImpl(const unsigned int&, BGSCellNumericIDArrayMap* const&, BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140cfe260  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140cfe320  bscore/BSTScatterTable.h:1024
class BGSCellNumericIDArrayMap;
template BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableBase::~BSTScatterTableBase();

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
template BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140cfe690  bscore/BSTScatterTable.h:1665
class BGSCellNumericIDArrayMap;
template BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140cfe720  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140cfe760  bscore/BSTScatterTable.h:1666
class BGSCellNumericIDArrayMap;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140cfe7e0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x140cfe840  bscore/BSTScatterTable.h:301
class BGSCellNumericIDArrayMap;
template const BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x140cfe8a0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::GetAtImpl(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>*&) const;

// @f4 0x140cfe930  bscore/BSTScatterTable.h:1133
class BGSCellNumericIDArrayMap;
template bool BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableBase::GetAtImpl(const unsigned int&, BGSCellNumericIDArrayMap*&) const;

// @f4 0x140cfe9d0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140cfea30  bscore/BSTScatterTable.h:236
class BGSCellNumericIDArrayMap;
template BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry*);

// @f4 0x140cfeb70  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>* const&);

// @f4 0x140cfeb80  bscore/BSTScatterTable.h:148
class BGSCellNumericIDArrayMap;
template void BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::NoOpFunctor(const unsigned int&, BGSCellNumericIDArrayMap* const&);

// @f4 0x140cfeb90  bscore/BSTScatterTable.h:1615
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::QKey() const;

// @f4 0x140cfeba0  bscore/BSTScatterTable.h:1615
class BGSCellNumericIDArrayMap;
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BGSCellNumericIDArrayMap*>::QKey() const;

// @f4 0x140cfebb0  bscore/BSTScatterTable.h:77
template const unsigned int& BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140cfebc0  bscore/BSTScatterTable.h:77
class BGSCellNumericIDArrayMap;
template const unsigned int& BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140cfebd0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x140cfebe0  bscore/BSTScatterTable.h:163
class BGSCellNumericIDArrayMap;
template BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::QTerminatorAddr();

// @f4 0x140cfebf0  bscore/BSTScatterTable.h:1616
template BSTArray<unsigned int, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::QValue() const;

// @f4 0x140cfec00  bscore/BSTScatterTable.h:1616
class BGSCellNumericIDArrayMap;
template BGSCellNumericIDArrayMap* const& BSTScatterTableDefaultKVStorage<unsigned int, BGSCellNumericIDArrayMap*>::QValue() const;

// @f4 0x140cfec10  bscore/BSTScatterTable.h:78
template BSTArray<unsigned int, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140cfec20  bscore/BSTScatterTable.h:78
class BGSCellNumericIDArrayMap;
template BGSCellNumericIDArrayMap* const& BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140cfec30  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::Rehash();

// @f4 0x140cfed40  bscore/BSTScatterTable.h:916
class BGSCellNumericIDArrayMap;
template void BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableBase::Rehash();

// @f4 0x140cfee50  bscore/bsthashmap.h:228
template bool BSTHashMap<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::MapBase::RemoveAt(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>*&);

// @f4 0x140cfeeb0  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::RemoveAt(BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>*&);

// @f4 0x140cfeee0  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::RemoveAtImpl(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>*&);

// @f4 0x140cfef60  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140cff0b0  bscore/BSTScatterTable.h:370
class BGSCellNumericIDArrayMap;
template bool BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableEntry*);

// @f4 0x140cff200  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const unsigned int&, BSTArray<unsigned int, BSTArrayHeapAllocator>* const&);

// @f4 0x140cff290  bscore/BSTScatterTable.h:1077
class BGSCellNumericIDArrayMap;
template bool BSTDefaultScatterTable<unsigned int, BGSCellNumericIDArrayMap*>::TableBase::SetAtImpl(const unsigned int&, BGSCellNumericIDArrayMap* const&);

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
