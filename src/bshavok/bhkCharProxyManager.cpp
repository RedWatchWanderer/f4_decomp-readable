// Functions of bshavok/bhkCharProxyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141dd3040
namespace ns_BSTArray_ctor_bhkCharProxyManager {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_bhkCharProxyManager(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_bhkCharProxyManager

// @f4 0x141dd3060
namespace ns_BSTArray_ctor_bhkCharProxyManager_2 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharProxyManager_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharProxyManager_2(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharProxyManager_2

// @f4 0x141dd3080
namespace ns_BSTArray_ctor_bhkCharProxyManager_3 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharProxyManager_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharProxyManager_3(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharProxyManager_3

// @f4 0x141dd30a0
namespace ns_BSTArray_ctor_bhkCharProxyManager_4 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharProxyManager_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharProxyManager_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharProxyManager_4

// @f4 0x141dd3170
namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
};

void BSTAlignedHeapArrayAllocatorBase_ctor(BSScrapArrayAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ScrapArray {
    __forceinline void Construct() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapArraySet {
    ScrapArraySet* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor();

    ScrapArray arrays[4];
};

// Constructs the four scrap arrays in place.
ScrapArraySet* ScrapArraySet::bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor() {
    arrays[0].Construct();
    arrays[1].Construct();
    arrays[2].Construct();
    arrays[3].Construct();
    return this;
}
}   // namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor

// @f4 0x141dd3270
namespace ns_CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    HavokAllocator* debugAllocator;
    HavokAllocator* solverAllocator;
    HavokAllocator* timerAllocator;
    HavokAllocator* heap;
};

struct CharProxyBeforeWholePhysicsUpdateTask
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];

CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask::CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor(uint32_t flags)
{
    dispatch = hkBaseObject_vftable;
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x30;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor

// @f4 0x141dd32d0
namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharProxyBeforeWholePhysicsUpdateTriggerSeenTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharProxyBeforeWholePhysicsUpdateTriggerSeenTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_scalar_deleting_dtor

// @f4 0x141dd3330
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_Add {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharProxyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharProxyControllerPtrArray::Add(BhkCharProxyController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharProxyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharProxyController**>(data)[index]) BhkCharProxyController*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_Add

// @f4 0x141dd3390
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_AddUninitialized {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharProxyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharProxyController*));
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141dd33d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkCharProxyManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkCharProxyManager(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkCharProxyManager

// @f4 0x141dd3450
namespace ns_BSTArray_ConstructDefaultItems_bhkCharProxyManager {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
    SubArr a3;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_bhkCharProxyManager(bst_cdi::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkCharProxyManager

// @f4 0x141dd3510
namespace ns_BSTScatterTableKernel_GetAt_bhkCharProxyManager_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_bhkCharProxyManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_bhkCharProxyManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkCharProxyManager_2

// @f4 0x141dd3580
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkCharProxyManager {
// BSTScatterTableEntry<bhkCharProxyController*, uint>: one slot of the hash table.
struct BhkCharProxyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharProxyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharProxyController* and values uint: the counts of a hash table.
struct BhkCharProxyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharProxyControllerUintEntry* GetNewEntry(BhkCharProxyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharProxyControllerUintEntry* BhkCharProxyControllerUintEntryKernel::GetNewEntry(BhkCharProxyControllerUintEntry* entries)
{
    BhkCharProxyControllerUintEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkCharProxyManager

// @f4 0x141dd35e0
namespace ns_BSTScatterTableDefaultHashPolicy_bhkCharProxyController_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_bhkCharProxyController_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkCharProxyController_Hash

// @f4 0x141dd3670
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_MoveItems

// @f4 0x141dd36b0
namespace ns_BSTScatterTableKernel_QContainsKey_bhkCharProxyManager {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_bhkCharProxyManager(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_bhkCharProxyManager

// @f4 0x141dd3720
namespace ns_BSTScatterTableBase_QContainsKeyImpl_bhkCharProxyController {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_bhkCharProxyController

// @f4 0x141dd37b0
namespace ns_BSTScatterTableBase_Rehash_bhkCharProxyManager {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_bhkCharProxyManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_bhkCharProxyManager(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_bhkCharProxyManager_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkCharProxyManager

// @f4 0x141dd38c0
namespace ns_BSTHashMapBase_RemoveAt_bhkCharProxyController_u_int {
// BSTHashMapBase_RemoveAt_bhkCharProxyController_u_int: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharProxyManager(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_bhkCharProxyController_u_int(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_bhkCharProxyController_u_int(void* const& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_bhkCharProxyManager(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_bhkCharProxyController_u_int

// @f4 0x141dd3920
namespace ns_BSTScatterTableKernel_RemoveAt_bhkCharProxyManager {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharProxyManager(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_bhkCharProxyManager(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_bhkCharProxyManager(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_bhkCharProxyManager

// @f4 0x141dd3950
namespace ns_BSTScatterTableBase_RemoveAtImpl_bhkCharProxyController_u_int {
// BSTScatterTableBase_RemoveAtImpl_bhkCharProxyController_u_int: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharProxyManager(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_bhkCharProxyController_u_int(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_bhkCharProxyController_u_int(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_bhkCharProxyManager(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_bhkCharProxyController_u_int

// @f4 0x141dd39b0
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141dd3a20
namespace ns_BSTScatterTableKernel_SetAt_bhkCharProxyManager_2 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkCharProxyManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_bhkCharProxyManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharProxyManager(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkCharProxyManager_2

// @f4 0x141dd3b80
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharProxyController_u_int {
struct Owner
{
    char pad[0x20];
    void* table;        // 0x20

    int BSTScatterTableKernel_SetAtIfNotPresent_bhkCharProxyManager(void* table, uint32_t hash, void* key, void* extra, void* out);
    void BSTScatterTableBase_Rehash_bhkCharProxyManager();
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharProxyController_u_int(void** key, void* extra);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* name, int seed);

bool Owner::BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharProxyController_u_int(void** key, void* extra)
{
    bool found;
    uint32_t hashValue;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_bhkCharProxyManager(table, hash, key, extra, &found);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_bhkCharProxyManager();
        result = BSTScatterTableKernel_SetAtIfNotPresent_bhkCharProxyManager(table, hash, key, extra, &found);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharProxyController_u_int

// @f4 0x141dd3c20
namespace ns_BSTScatterTableBase_SetAtImpl_bhkCharProxyController_u_int {
struct ScatterEntry;
struct PointerIndex
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* endOfChain;
    void* allocator;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkCharProxyManager(PointerIndex* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key, const uint32_t& index, bool* replaced);
void BSTScatterTableBase_Rehash_bhkCharProxyManager(PointerIndex* table);

void BSTScatterTableBase_SetAtImpl_bhkCharProxyController_u_int(PointerIndex* table, const void* const& key, const uint32_t& index)
{
    bool replaced;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    const uint32_t keyHash = hash;
    if (!BSTScatterTableKernel_SetAt_bhkCharProxyManager(table, table->entries, keyHash, key, index, &replaced))
    {
        do
        {
            BSTScatterTableBase_Rehash_bhkCharProxyManager(table);
        } while (!BSTScatterTableKernel_SetAt_bhkCharProxyManager(table, table->entries, keyHash, key, index, &replaced));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkCharProxyController_u_int

// @f4 0x141dd3cb0
namespace ns_BSTArray_SetSize_bhkCharProxyManager {
struct Item60;
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Item60* item);

struct Item60 {
    __forceinline ~Item60() {
        bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(this);
    }

    uint8_t unk00[0x60];
};

struct ItemArray;
bool BSTAlignedHeapArrayAllocatorBase_Allocate(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t oldCount, uint32_t frontCount, uint32_t shiftCount, uint32_t itemSize);
void BSTArray_DestructItems_bhkWorld_2(ItemArray* array, uint32_t index, uint32_t count);
void BSTArray_ConstructDefaultItems_bhkCharProxyManager(ItemArray* array, uint32_t index, uint32_t count);

struct ItemArray {
    bool BSTArray_SetSize_bhkCharProxyManager(uint32_t newSize);

    __forceinline void Clear() {
        Item60* items = data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Item60();
            }
            size = 0;
        }
    }

    Item60* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// Resizes the array, constructing or destroying items as needed.
bool ItemArray::BSTArray_SetSize_bhkCharProxyManager(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, newSize, sizeof(Item60));
        } else {
            ok = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, newSize, size, 0, 0, sizeof(Item60));
        }
        if (!ok) {
            goto done;
        }
        BSTArray_ConstructDefaultItems_bhkCharProxyManager(this, size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems_bhkWorld_2(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_bhkCharProxyManager(this, size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace ns_BSTArray_SetSize_bhkCharProxyManager

// @f4 0x141dd3ec0
namespace ns_CharProxyBeforeWholePhysicsUpdateTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void CharProxyBeforeWholePhysicsUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Character Proxy BetweenCollideAndSolve");
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTask_getName

// @f4 0x141dd3ed0
namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Character Proxy BetweenCollideAndSolve ( Update Triggers Seen Only )");
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName

// @f4 0x141dd3ee0
namespace ns_CharProxyBeforeWholePhysicsUpdateTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern "C" char string_1995[];
extern "C" char string_92[];
extern "C" unsigned long hknpSimulationContext_getCurrentThreadNumber();
extern "C" void bhkCharProxyController_BeforeWholePhysicsUpdate(void* owner, void* element);
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks[];

struct ProfileEvent {
    void* vftable;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct PhysicsRecord {
    unsigned char data[96];
};

struct ProxyRecord {
    unsigned char data[24];
};

struct TaskOwner {
    unsigned char unk00[0x8b8];
    void* activeElement;
};

struct CharProxyTask {
    unsigned char unk00[0x10];
    TaskOwner* owner;
    PhysicsRecord** physicsRecords;
    ProxyRecord** proxyRecords;
};

void CharProxyBeforeWholePhysicsUpdateTask_process(CharProxyTask* self)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = string_1995;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }

    bhkAutoWorldMark_UseEmptyMarks[0] = 1;

    unsigned long index = hknpSimulationContext_getCurrentThreadNumber();
    self->owner->activeElement = &(*self->physicsRecords)[index];
    bhkCharProxyController_BeforeWholePhysicsUpdate(self->owner, &(*self->proxyRecords)[index]);
    self->owner->activeElement = 0;

    bhkAutoWorldMark_UseEmptyMarks[0] = 0;

    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = string_92;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTask_process

// @f4 0x141dd3fd0
namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned int hkMonitorStream_m_instance;              // TLS index of the monitor stream
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // thread flag at TLS offset 0x1539
extern const char string_1996[];              // timer begin tag
extern const char string_92[];              // timer end tag

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
};

struct hkMonitorStream {
    // Field names follow the Havok monitor stream layout (assumed).
    char* m_start;                              // +0x00
    char* m_end;                                // +0x08
    char* m_capacity;                           // +0x10
    char* m_capacityMinus16;                    // +0x18

    void addTimer(const char* apTag)
    {
        if (m_end < m_capacityMinus16) {
            hkTimerCommand* pCommand = (hkTimerCommand*)m_end;
            pCommand->m_commandAndMonitor = apTag;
            pCommand->m_time0 = (unsigned int)__rdtsc();
            m_end = (char*)(pCommand + 1);
        }
    }
};

struct hknpSimulationContext { static int getCurrentThreadNumber(); };

struct hknpThreadData { char unknown00[0x60]; };

struct bhkCharProxyController {
    char unknown00[0x8B8];
    hknpThreadData* pThreadData;                // +0x8B8
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
};

struct hknpThreadDataArray { hknpThreadData* pFirst; };

namespace {
class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask {
public:
    unsigned long long uiUnknown08;      // meaning unknown
    bhkCharProxyController* pController;        // +0x10
    hknpThreadDataArray* pThreadDatas;          // +0x18

    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void process();
};

// src: PC_PDB_2019 0x141dd3fd0
void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::process()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    pStream->addTimer(string_1996);
    bhkAutoWorldMark_UseEmptyMarks = true;
    pController->pThreadData = pThreadDatas->pFirst + (unsigned int)hknpSimulationContext::getCurrentThreadNumber();
    pController->BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    pController->pThreadData = 0;
    bhkAutoWorldMark_UseEmptyMarks = false;
    pStream->addTimer(string_92);
}
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_process

// @f4 0x142af9290
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharProxyManager {
extern float fHk2BSScaleSC_bhkCharProxyManager;
extern float fBS2HkScaleSC_bhkCharProxyManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharProxyManager()
{
    fBS2HkScaleSC_bhkCharProxyManager = 1.0f / fHk2BSScaleSC_bhkCharProxyManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharProxyManager

// @f4 0x142af92b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharProxyManager {
extern float fBS2HkScaleSC_bhkCharProxyManager;
extern float vBS2HkScaleSC_bhkCharProxyManager;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharProxyManager;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharProxyManager;

void init_bhkConvert_vBS2HkScaleSC_bhkCharProxyManager()
{
	vBS2HkScaleSC_bhkCharProxyManager = fBS2HkScaleSC_bhkCharProxyManager;
	vBS2HkScaleSC_m128_f32_1_bhkCharProxyManager = fBS2HkScaleSC_bhkCharProxyManager;
	vBS2HkScaleSC_m128_f32_2_bhkCharProxyManager = fBS2HkScaleSC_bhkCharProxyManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharProxyManager
