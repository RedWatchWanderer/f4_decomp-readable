// Functions of shared/formcomponents/BGSSoundTagComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x140056090
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BGSSoundTagSet {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent(HashEntry* table, uint32_t hash, const uint64_t& key,
                       const uint64_t& value, uint64_t* previousValue);
    void BSTScatterTableBase_Rehash_BGSSoundTagComponent();
    void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BGSSoundTagSet(const uint64_t& key, const uint64_t& value, uint64_t* previousValue);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

void HashMap::BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BGSSoundTagSet(const uint64_t& key, const uint64_t& value, uint64_t* previousValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent(entries, hash, key, value, previousValue))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BGSSoundTagSet

// @f4 0x140056120
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSSoundTagComponent(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent

// @f4 0x140056320
namespace ns_BSTScatterTableBase_dtor_BGSSoundTagComponent {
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

void BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent_BGSSoundTagSet(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSoundTagComponent(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent_BGSSoundTagSet(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundTagComponent

// @f4 0x140056430
namespace ns_TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" char TESForm_RTTI_Type_Descriptor[];
extern "C" char BGSSoundTagSet_RTTI_Type_Descriptor[];
void* TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call(void* a, uint32_t* b) {
    void* p = TESForm_GetFormByNumericID(*b);
    return __RTDynamicCast(p, 0, TESForm_RTTI_Type_Descriptor, BGSSoundTagSet_RTTI_Type_Descriptor, 0);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call

// @f4 0x140056480
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSSoundTagComponentBGSSoundTagSetEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSSoundTagComponentBGSSoundTagSetEntry* BGSSoundTagComponentBGSSoundTagSetEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent

// @f4 0x1400564d0
namespace ns_BGSSoundTagComponent_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSSoundTagComponent_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSSoundTagComponent_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSSoundTagComponent_scalar_deleting_dtor {
    void* vptr;

    BGSSoundTagComponent_scalar_deleting_dtor(int flag);
};

BGSSoundTagComponent_scalar_deleting_dtor::BGSSoundTagComponent_scalar_deleting_dtor(int flag)
{
    vptr = BGSSoundTagComponent_vftable;
    BGSSoundTagComponent_ClearDataComponent(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BGSSoundTagComponent_scalar_deleting_dtor

// @f4 0x140056540
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>>
struct BGSSoundTagComponentBGSSoundTagSetEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSSoundTagComponentBGSSoundTagSetEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSSoundTagComponentBGSSoundTagSetEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent

// @f4 0x1400565b0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundTagComponent {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry(void*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundTagComponent

// @f4 0x140056610
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2

// @f4 0x140056670
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent_BGSSoundTagSet {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent_BGSSoundTagSet(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent_BGSSoundTagSet

// @f4 0x140056720
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent {
// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;
};

// BSTScatterTableKernel for keys BGSSoundTagComponent* and values BGSSoundTagSet*: the counts of a hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSoundTagComponentBGSSoundTagSetEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BGSSoundTagComponentBGSSoundTagSetEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSoundTagComponentBGSSoundTagSetEntry* BGSSoundTagComponentBGSSoundTagSetEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BGSSoundTagComponentBGSSoundTagSetEntry* entries)
{
    BGSSoundTagComponentBGSSoundTagSetEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent

// @f4 0x140056780
namespace ns_BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int* out, uint64_t value, int zero);
int BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash(void* a, uint64_t* b) {
    int n;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&n, *b, 0);
    return n;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash

// @f4 0x140056810
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent_BGSSoundTagSet {
void BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent_BGSSoundTagSet()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent_BGSSoundTagSet

// @f4 0x140056820
namespace ns_BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey {
// Returns the given object unchanged.
void* BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey

// @f4 0x140056830
namespace ns_BSTScatterTableEntry_QKey_BGSSoundTagComponent {
// Returns the given object unchanged.
void* BSTScatterTableEntry_QKey_BGSSoundTagComponent(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSSoundTagComponent

// @f4 0x140056840
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent {
extern uint8_t BSTScatterTableKernel_deadbeef_9[];

// Returns the address of a static object.
void* BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent()
{
    return BSTScatterTableKernel_deadbeef_9;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent

// @f4 0x140056850
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent {
struct NodeLinks
{
    void* unk00;
    void* unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent(NodeLinks* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent

// @f4 0x140056860
namespace ns_BSTScatterTableEntry_QValue_BGSSoundTagComponent {
struct ValueCell {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
};

void* BSTScatterTableEntry_QValue_BGSSoundTagComponent(ValueCell* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSSoundTagComponent

// @f4 0x140056870
namespace ns_BSTScatterTableBase_Rehash_BGSSoundTagComponent {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

inline void EnsureMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

// One slot of the hash map; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* unk18;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BGSSoundTagComponent_3(HashEntry* table, uint32_t hash, HashEntry* source);
    void BSTScatterTableBase_Rehash_BGSSoundTagComponent();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashMap::BSTScatterTableBase_Rehash_BGSSoundTagComponent()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    EnsureMemoryManager();
    HashEntry* newEntries = static_cast<HashEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(HashEntry), 0, false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSoundTagComponent_3(entries, hash, entry);
            }
            ++entry;
        }
        EnsureMemoryManager();
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundTagComponent

// @f4 0x140056980
namespace ns_BSTHashMapBase_Remove_BGSSoundTagComponent {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

struct ScatterHolder {
    uint64_t field_0;
    ScatterTable table;
};

struct Key {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Key* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool BSTHashMapBase_Remove_BGSSoundTagComponent(ScatterHolder* holder, const uint64_t* key)
{
    ScatterTable* table = &holder->table;
    Key hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2(table, entries, hashValue, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSoundTagComponent

// @f4 0x1400569d0
namespace ns_BSTScatterTableKernel_Remove_BGSSoundTagComponent {
// BSTScatterTableKernel_Remove_BGSSoundTagComponent: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x1400569d0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2(void* object, void* value, void* extra, void* extra2, void* buffer);

struct TempBuffer
{
    void* first;
    void* second;
};

void BSTScatterTableKernel_Remove_BGSSoundTagComponent(void* object, void* value, void* extra, void* extra2)
{
    TempBuffer buffer;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2(object, value, extra, extra2, &buffer);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSoundTagComponent

// @f4 0x1400569f0
namespace ns_BSTHashMapBase_RemoveAt_BGSSoundTagComponent_BGSSoundTagSet {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool BSTHashMapBase_RemoveAt_BGSSoundTagComponent_BGSSoundTagSet(TableOwner* owner, void* const& key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
    void* foundValue = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(table, table->entries, hash, key, foundValue);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSSoundTagComponent_BGSSoundTagSet

// @f4 0x140056a50
namespace ns_BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(object, source, count, context, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent

// @f4 0x140056a80
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent_BGSSoundTagSet {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int* out, uint64_t value, int zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(void* self, void* p, uint32_t n, void* q, void* extra);
struct S { char pad[0x20]; void* f20; };
void BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent_BGSSoundTagSet(S* self, uint64_t* b, uint64_t v) {
    int tmp;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&tmp, *b, 0);
    int n = tmp;
    uint64_t local = v;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(self, self->f20, n, b, &local);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent_BGSSoundTagSet

// @f4 0x140056ae0
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

struct Key {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Key* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent(ScatterTable* table, const uint64_t* key)
{
    Key hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2(table, entries, hashValue, key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent

// @f4 0x140056b50
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_3 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_3(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_3

// @f4 0x140056ca0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet
