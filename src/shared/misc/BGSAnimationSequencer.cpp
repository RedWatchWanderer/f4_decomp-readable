// Functions of shared/misc/BGSAnimationSequencer in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "TESObjectREFR.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "MemoryManager.h"
#include "shared/FixedString.h"
#include "types/BGSAnimationSequencer.h"
#include "types/ActionOutput.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x14016adf0  shared/misc/BGSAnimationSequencer.cpp:48
namespace ns_BGSAnimationSequencer_dtor {
class BGSActionData
{
public:
    virtual ~BGSActionData();
};

struct TableEntry
{
    const char* key;
    BGSActionData* value;
    TableEntry* next;
};

struct RecordTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* allocator;
    TableEntry* chainEnd;
    TableEntry* entries;
};

struct BGSAnimationSequencer
{
    void* owner;
    void* context;
    RecordTable table;
};

void BSFixedString_dtor(const char** key);
void BSTScatterTableBase_dtor_BGSActionData(RecordTable* table);

void BGSAnimationSequencer_dtor(BGSAnimationSequencer* registry)
{
    RecordTable& table = registry->table;
    TableEntry* entry = table.entries;
    if (entry)
    {
        for (uint32_t remaining = table.capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                delete entry->value;
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }
    }
    else
    {
        table.capacity = 0;
    }
    table.freeCount = table.capacity;
    table.freeIndex = table.capacity;
    BSTScatterTableBase_dtor_BGSActionData(&table);
}
}   // namespace ns_BGSAnimationSequencer_dtor

// @f4 0x14016ae90  shared/misc/BGSAnimationSequencer.cpp:59
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);

class BGSActionData;

class TESIdleForm;


class BGSActionData
{
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual BGSAnimationSequencer* GetAnimationSequencer();
    char pad[0x20];
    ActionOutput Output;             // 0x28
    unsigned int uiFlags;            // 0x58
};

// src: PC_PDB_2019 0x14016ae90
bool BGSAnimationSequencer::EvaluateSequence(BGSActionData& arData)
{
    int result = 0;
    arData.Output.iResult = result;
    ActionOutput* out = &arData.Output;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (out->pSequence && out->iResult >= result)
    {
        if (_strnicmp(out->AnimEvent.QString(), "NA_", 3) == 0)
        {
            arData.Output.iResult = 2;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            return arData.Output.iResult > result;
        }
        BGSAnimationSequencer* psequencer = arData.GetAnimationSequencer();
        if (psequencer)
        {
            arData.Output.iResult = 1;
            psequencer->AddSequence(arData);
        }
    }
    return arData.Output.iResult > result;
}

// @f4 0x14016b150  shared/misc/BGSAnimationSequencer.cpp:174
namespace ns_BGSAnimationSequencer_AddSequence {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

class BGSAction;

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void GetActorState();
    virtual void GetActionQueue();
    virtual void GetAnimationSequencer();
    virtual BGSActionData* CreateCopy() const;

    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    uint32_t ePriority;
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
};

struct ActionMapEntry
{
    BSFixedString Key;
    BGSActionData* Value;
    ActionMapEntry* pNext;
};


struct ActionMapKernel
{
    bool BSTScatterTableKernel_SetAt_BSFixedString_BGSActionData_NoOpPreviousValueFunctor(ActionMapEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, BGSActionData* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BGSActionData();
    void Insert(const BSFixedString& arKey, BGSActionData* const& arValue)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        unsigned int hash = crc;
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSActionData_NoOpPreviousValueFunctor(pEntries, hash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSActionData();
    }

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    ActionMapEntry* pSentinel;
    uint64_t uiAllocator;
    ActionMapEntry* pEntries;
};

struct ActionMap
{
    uint64_t unk00;
    ActionMapKernel kernel;
    void Insert(const BSFixedString& arKey, BGSActionData* const& arValue)
    {
        kernel.Insert(arKey, arValue);
    }
};

class BGSAnimationSequencer
{
public:
    uint32_t uiNumSequences;
    ActionMap ActionsM;

private:
    void AddSequence(const BGSActionData& arData);
};

// src: PC_PDB_2019 0x14016b150
void BGSAnimationSequencer::AddSequence(const BGSActionData& arData)
{
    BGSActionData* pdata = arData.CreateCopy();
    ActionsM.Insert(arData.AnimEvent, pdata);
    ++uiNumSequences;
}
}   // namespace ns_BGSAnimationSequencer_AddSequence

// @f4 0x14016b200  shared/misc/BGSAnimationSequencer.cpp:214
namespace ns_BGSAnimationSequencer_NoAnimationEvent {
class BSFixedString;
const char* BSFixedString_QString(const BSFixedString* name);

// src: compares the first three characters to the literal "NA_" without case sensitivity.
bool HasNAPrefix(const BSFixedString* arEvent)
{
    return _strnicmp(BSFixedString_QString(arEvent), "NA_", 3) == 0;
}
}   // namespace ns_BGSAnimationSequencer_NoAnimationEvent

// @f4 0x14016b230  shared/misc/BGSAnimationSequencer.cpp:188
namespace ns_BGSAnimationSequencer_RemoveSequence {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}



class BGSActionData
{
public:
    char pad00[0x28];
    ActionOutput Output;    // 0x28 (ActionOutput base)
};

struct ActionsEntry;

// BSTScatterTableKernel<...>::AlwaysMatchExtractValueFunctor
struct LocalAlwaysMatchExtractValueFunctor
{
    BGSActionData** pValueStore;
};

struct ActionsTable;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchExtractValueFunctor>
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSActionData(ActionsTable* apThis, ActionsEntry* apEntries, unsigned int auiHash,
                   const BSFixedString& aKey, LocalAlwaysMatchExtractValueFunctor& arFunctor);

// BSTHashMap<BSFixedString, BGSActionData*> scatter table
struct ActionsTable
{
    bool Remove(const BSFixedString& aKey, BGSActionData*& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey.pData, 0);
        LocalAlwaysMatchExtractValueFunctor functor = { &arValue };
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSActionData(this, pEntries, uiHash, aKey, functor);
    }

    uint32_t uiPad00;
    uint32_t uiCapacity;            // 0x04
    uint32_t uiFree;                // 0x08
    uint32_t uiLastFree;            // 0x0c
    ActionsEntry* pEOL;   // 0x10
    void* pAllocator;               // 0x18
    ActionsEntry* pEntries;   // 0x20
};

class BGSAnimationSequencer
{
public:
    BGSActionData* RemoveSequence(const BSFixedString& arEvent);

    unsigned int uiNumSequences;    // 0x00
    char pad04[0x10 - 0x04];
    ActionsTable ActionsM;   // 0x08 BSTHashMap (table at 0x10)
};

// src: PC_PDB_2019 0x14016b230
BGSActionData* BGSAnimationSequencer::RemoveSequence(const BSFixedString& arEvent)
{
    BGSActionData* pdata = 0;
    if (uiNumSequences)
    {
        ActionsM.Remove(arEvent, pdata);
        if (pdata)
        {
            pdata->Output.ClearAnimEvent();
            --uiNumSequences;
        }
    }
    return pdata;
}
}   // namespace ns_BGSAnimationSequencer_RemoveSequence

// @f4 0x14016b2d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSequencer_lambda_1ea7fd10_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimationSequencer_lambda_1ea7fd10_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimationSequencer_lambda_1ea7fd10_operator_call

// @f4 0x14016b350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSequencer_lambda_b665ccfd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAnimationSequencer_lambda_b665ccfd_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAnimationSequencer_lambda_b665ccfd_operator_call

// @f4 0x14016b3e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSequencer_lambda_d9fed013_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSequencer_lambda_d9fed013_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAnimationSequencer_lambda_d9fed013_operator_call

// @f4 0x14016b430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSequencer_lambda_d9fed013_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSequencer_lambda_d9fed013_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAnimationSequencer_lambda_d9fed013_helper_func_cdecl

// @f4 0x14016b4b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSequencer_lambda_2490fbff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAnimationSequencer_lambda_2490fbff_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimationSequencer_lambda_2490fbff_operator_call

// @f4 0x14016b4d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSequencer_lambda_2490fbff_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAnimationSequencer_lambda_2490fbff_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimationSequencer_lambda_2490fbff_helper_func_cdecl

// @f4 0x14016b520  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*, unsigned int, const BSFixedString&, BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x14016b630  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClearFunctor {

struct BGSActionData
{
    virtual void Delete(uint32_t flags);
};

struct BSTScatterTableEntry_BSFixedString_BGSActionData_ptr
{
    FixedString key;
    BGSActionData* Value;
    BSTScatterTableEntry_BSFixedString_BGSActionData_ptr* pNext;

    void Clear()
    {
        if (pNext)
        {
            if (Value)
                Value->Delete(1);
            pNext = 0;
            BSFixedString_dtor(&key);
        }
    }

    static void BSFixedString_dtor(FixedString* key);
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_BSFixedString_BGSActionData_ptr* sentinel;
    void* allocator;
    BSTScatterTableEntry_BSFixedString_BGSActionData_ptr* buckets;
};

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

__forceinline void FreeBuckets(BSTScatterTableEntry_BSFixedString_BGSActionData_ptr* buckets)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buckets, false);
}

void BSTScatterTableBase_KillTable_ClearFunctor(HashTable* table, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_BSFixedString_BGSActionData_ptr* pentry = table->buckets;
    if (pentry)
    {
        uint32_t uisize = table->capacity;
        while (uisize)
        {
            --uisize;
            pentry->Clear();
            ++pentry;
        }
        if (abFreeMemory)
        {
            FreeBuckets(table->buckets);
            table->capacity = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClearFunctor

// @f4 0x14016b700  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*, unsigned int, const BSFixedString&, BGSActionData* const&, BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14016b870  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BGSActionData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSActionData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableBase::SetAtImpl(const BSFixedString&, BGSActionData* const&, BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14016b900  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSActionData*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, BGSActionData* const&);

// @f4 0x14016b930  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedString, BGSActionData*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, BGSActionData* const&);

// @f4 0x14016b9c0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, BGSActionData*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14016ba10  shared/misc/BGSActionData.h:110
namespace ns_ActionOutput_ClearAnimEvent {
struct ActionOutput;

struct ActionOutput
{
    uint8_t pad0[0x8];
    void* TargetAnimEvent; // +0x8
    void ClearAnimEvent();
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void ActionOutput::ClearAnimEvent()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(this, BSFixedString_QEmptyString_empty);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&TargetAnimEvent, BSFixedString_QEmptyString_empty);
}
}   // namespace ns_ActionOutput_ClearAnimEvent

// @f4 0x14016bab0  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*, const BSFixedString&, BGSActionData* const&);

// @f4 0x14016bb00  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*);

// @f4 0x14016bbe0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableBase::Rehash();

// @f4 0x14016bcf0  bscore/bsthashmap.h:228
template bool BSTHashMap<BSFixedString, BGSActionData*>::MapBase::RemoveAt(const BSFixedString&, BGSActionData*&);

// @f4 0x14016bd50  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::RemoveAt(BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*, unsigned int, const BSFixedString&, BGSActionData*&);

// @f4 0x14016bd80  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableBase::RemoveAtImpl(const BSFixedString&, BGSActionData*&);

// @f4 0x14016be00  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableEntry*);

// @f4 0x14016bf50  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSActionData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSActionData(HashMap* map);
template bool BSTDefaultScatterTable<BSFixedString, BGSActionData*>::TableBase::SetAtImpl(const BSFixedString&, BGSActionData* const&);

// @f4 0x1429ad0c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSequencer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSequencer;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSequencer(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSequencer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSequencer

// @f4 0x1429ad0d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer

// @f4 0x1429ad0e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAnimationSequencer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimationSequencer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAnimationSequencer, 0);
}

// @f4 0x142b585a0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSequencer()
{
}

// @f4 0x142b585b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSequencer
