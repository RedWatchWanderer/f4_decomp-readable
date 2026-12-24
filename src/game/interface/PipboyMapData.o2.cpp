// Functions of game/interface/PipboyMapData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x140c2e0a0
namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_NiPointer_TESObjectREFR_Deallocate(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Deallocate

// @f4 0x140c2e0f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PipboyMapData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PipboyMapData(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PipboyMapData

// @f4 0x140c2e140
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_DestroyList {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_DestroyList(void** self)
{
    void* ptr = *self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_DestroyList

// @f4 0x140c2e2f0
namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData_4 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_PipboyMapData_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyMapData_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData_4

// @f4 0x140c2e350
namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData_5 {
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

    TableEntry* BSTScatterTableKernel_GetAt_PipboyMapData_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyMapData_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyMapData_5

// @f4 0x140c2e400
namespace ns_BSTScatterTableBase_GetAtImpl_PipboyMapData {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_PipboyMapData(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PipboyMapData

// @f4 0x140c2e490
namespace ns_BSTScatterTableBase_GetAtImpl_MapMarkerData_PipboyObject {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_MapMarkerData_PipboyObject(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MapMarkerData_PipboyObject

// @f4 0x140c2e530
namespace ns_BSTScatterTableBase_GetAtImpl_PipboyMapData_2 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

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

bool BSTScatterTableBase_GetAtImpl_PipboyMapData_2(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PipboyMapData_2

// @f4 0x140c2e5c0
namespace ns_BSTScatterTableBase_GetAtImpl_PipboyMapData_3 {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_PipboyMapData_3(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PipboyMapData_3

// @f4 0x140c2e650
namespace ns_BSTSetBase_GetIsElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x140c2e6f0
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData {
// BSTScatterTableEntry<MapMarkerData*, PipboyObject*>: one slot of the hash table.
struct MapMarkerDataPipboyObjectEntry {
    void* key;
    void* value;
    MapMarkerDataPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MapMarkerData* and values PipboyObject*: the counts of a hash table.
struct MapMarkerDataPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MapMarkerDataPipboyObjectEntry* GetNewEntry(MapMarkerDataPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MapMarkerDataPipboyObjectEntry* MapMarkerDataPipboyObjectEntryKernel::GetNewEntry(MapMarkerDataPipboyObjectEntry* entries)
{
    MapMarkerDataPipboyObjectEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData

// @f4 0x140c2e750
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData_2 {
// reasoned name: hands out the next free slot of a scatter (hash) table, scanning down from the free offset
struct ScatterEntry {
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeOffset;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyMapData_2(ScatterTable* table, ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (table->free) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            ScatterEntry* candidate = &entries[table->freeOffset];
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        table->free--;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData_2

// @f4 0x140c2e7b0
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData_3 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_PipboyMapData_3(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyMapData_3

// @f4 0x140c2e800
namespace ns_PipboyPrimitiveValue_unsigned_char_GetType {
unsigned char PipboyPrimitiveValue_unsigned_char_GetType(void* self)
{
    return 2;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_GetType

// @f4 0x140c2e810
namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_GetType {
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_GetType()
{
    return 6;
}
}   // namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_GetType

// @f4 0x140c2e820
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_GetType {
// PipboyPrimitiveValue<BGSLocalizedString>, virtual function slot 4 (// src: RTTI):
// returns the primitive value type tag; a localized string value is type 6.

unsigned char PipboyPrimitiveValue_BGSLocalizedString_GetType()
{
    return 6;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_GetType

// @f4 0x140c2e830
namespace ns_BSTHashMapBase_GetValue_PipboyMapData {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue_PipboyMapData(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_PipboyMapData

// @f4 0x140c2e850
namespace ns_BSTScatterTableBase_GetValueImpl_PipboyMapData {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl_PipboyMapData(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_PipboyMapData

// @f4 0x140c2e870
namespace ns_BSTScatterTableDefaultHashPolicy_MapMarkerData_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_MapMarkerData_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MapMarkerData_Hash

// @f4 0x140c2ea00
namespace ns_BSTSingletonSDM_KillSDM_PipboyMapData {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_259;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_PipboyMapData() {
    if (BSTSingletonSDMBase_pinstanceS_259) {
        BSTSingletonSDMBase_pinstanceS_259->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_259 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PipboyMapData

// @f4 0x140c2ea30
namespace ns_BSTSingletonSDMBase_KillSDM_PipboyMapData {
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerUpdateEvent* BSTSingletonSDMBase_pinstanceS_259_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_259_global) {
        BSTSingletonSDMBase_pinstanceS_259_global->~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_259_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PipboyMapData

// @f4 0x140c2ea60
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorCellEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c2ea90
namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerUpdateEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c2eac0
namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyMapData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PipboyMapData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PipboyMapData

// @f4 0x140c2ead0
namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_OnValueChanged {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_unsigned_char_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_unsigned_char_OnValueChanged

// @f4 0x140c2eae0
namespace ns_PipboyPrimitiveThrottledValue_float_OnValueChanged {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_float_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_float_OnValueChanged

// @f4 0x140c2eaf0
namespace ns_PipboyPrimitiveThrottledValue_bool_OnValueChanged {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_bool_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace ns_PipboyPrimitiveThrottledValue_bool_OnValueChanged

// @f4 0x140c2eb00
namespace ns_PipboyPrimitiveValue_unsigned_char_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_unsigned_char_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_char_OnValueChanged

// @f4 0x140c2eb10
namespace ns_PipboyPrimitiveValue_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_OnValueChanged

// @f4 0x140c2eb20
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_BGSLocalizedString_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_OnValueChanged

// @f4 0x140c2eb30
namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PlayerUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerUpdateEvent >* BSTSingletonSDMBase_pinstanceS_259_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_259_global) {
        BSTSingletonSDMBase_pinstanceS_259_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_259_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ProcessEvent

// @f4 0x140c2eb90
namespace ns_BSTScatterTableKernel_QContainsKey_PipboyMapData {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_PipboyMapData(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_PipboyMapData

// @f4 0x140c2ebf0
namespace ns_BSTScatterTableBase_QContainsKeyImpl_PipboyMapData {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_PipboyMapData(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_PipboyMapData

// @f4 0x140c2ed60
namespace ns_BSTEventSource_BGSActorCellEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BGSActorCellEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_RegisterSink

// @f4 0x140c2ef10
namespace ns_BSTEventSource_PlayerUpdateEvent_RegisterSink {
// BSTEventSource<PlayerUpdateEvent>::RegisterSink  // src: PDB 1.10.155

void BSSpinLock_Lock(void* lock, void* param);  // BSSpinLock::Lock  // src: PDB 1.10.155

// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSSpinLock  // src: PDB 1.10.155
struct PlayerUpdateSpinLock {
    unsigned int OwningThread;
    volatile long uiLockCount;
};

// BSTEventSource<PlayerUpdateEvent>  // src: PDB 1.10.155
struct PlayerUpdateEventSource {
    PlayerUpdateSpinLock mLock;                  // +0x00
    PlayerUpdateSinkArray pSinksA;               // +0x08
    PlayerUpdateSinkArray pPendingRegistersA;    // +0x20
    PlayerUpdateSinkArray pPendingUnregistersA;  // +0x38
    unsigned char cNotifying;                    // +0x50
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateAllocatorFunctor {
    const void* vftable;
    BSTArrayHeapAllocator* pAllocator;
};

// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSTEventSource_PlayerUpdateEvent_RegisterSink(PlayerUpdateEventSource* pThis, void* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&pThis->mLock, nullptr);

    PlayerUpdateSinkArray* pArray;
    if (pThis->cNotifying > 0) {
        pArray = &pThis->pPendingRegistersA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    } else {
        pArray = &pThis->pSinksA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    }

    uint32_t unregisterCount = pThis->pPendingUnregistersA.size;
    uint32_t unregisterIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < unregisterCount && unregisterIndex == 0xFFFFFFFFu; ++i) {
        if (((void**)pThis->pPendingUnregistersA.data)[i] == pSink)
            unregisterIndex = i;
    }
    if (unregisterIndex != 0xFFFFFFFFu) {
        uint32_t moveCount = unregisterCount - unregisterIndex - 1;
        moveCount = moveCount < 1 ? moveCount : 1;
        pThis->pPendingUnregistersA.MoveItems(pThis->pPendingUnregistersA.data, unregisterIndex,
            unregisterCount - moveCount, moveCount, 8u);
        --pThis->pPendingUnregistersA.size;
    }

    long lockCount = pThis->mLock.uiLockCount;
    if (lockCount - 1 == 0) {
        pThis->mLock.OwningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&pThis->mLock.uiLockCount, 0, lockCount);
    } else {
        _InterlockedDecrement(&pThis->mLock.uiLockCount);
    }
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_RegisterSink
