// Functions of bshavok/bhkCharRigidBodyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dd5050
namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_ctor {
// The allocator base is not declared in the shared headers yet; declare the layout
// needed to construct the three deferred-command arrays.
// src: PC_PDB_2019 0x141dd5050
struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase();
    char data[0x10];
};

void BSTArrayBase_ctor(BSTArrayBase*);

struct bhkCharRigidBodyManager {
    struct ThreadLocalCharRBDeferredCmds {
        ThreadLocalCharRBDeferredCmds();

        struct ArrayStorage {
            BSTAlignedHeapArrayAllocatorBase allocator;
            BSTArrayBase array;
            char padding[4];
            ArrayStorage() { BSTArrayBase_ctor(&array); }
        };

        ArrayStorage setCharRBLinVelCmdA;
        ArrayStorage addConstraintImmCmdA;
        ArrayStorage handleBumpedCharacterCmdA;
    };
};

// src: PC_PDB_2019 0x141dd5050
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds() {}
}   // namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_ctor

// @f4 0x141dd50f0
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharRigidBodyBetweenCollideAndSolveTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharRigidBodyBetweenCollideAndSolveTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_scalar_deleting_dtor

// @f4 0x141dd5150
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Add {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BhkCharRigidBodyController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkCharRigidBodyControllerPtrArray::Add(BhkCharRigidBodyController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkCharRigidBodyController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkCharRigidBodyController**>(data)[index]) BhkCharRigidBodyController*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Add

// @f4 0x141dd51b0
namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyManager {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharRigidBodyControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharRigidBodyController*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyManager

// @f4 0x141dd51f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkCharRigidBodyManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkCharRigidBodyManager(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkCharRigidBodyManager

// @f4 0x141dd5270
namespace ns_BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager {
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
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(bst_cdi::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager

// @f4 0x141dd5310
namespace ns_BSTScatterTableKernel_GetAt_bhkCharRigidBodyManager_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_bhkCharRigidBodyManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_bhkCharRigidBodyManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkCharRigidBodyManager_2

// @f4 0x141dd5380
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyManager {
// BSTScatterTableEntry<bhkCharRigidBodyController*, uint>: one slot of the hash table.
struct BhkCharRigidBodyControllerUintEntry {
    void* key;
    uint32_t value;
    BhkCharRigidBodyControllerUintEntry* next;
};

// BSTScatterTableKernel for keys bhkCharRigidBodyController* and values uint: the counts of a hash table.
struct BhkCharRigidBodyControllerUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkCharRigidBodyControllerUintEntry* GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkCharRigidBodyControllerUintEntry* BhkCharRigidBodyControllerUintEntryKernel::GetNewEntry(BhkCharRigidBodyControllerUintEntry* entries)
{
    BhkCharRigidBodyControllerUintEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyManager

// @f4 0x141dd53e0
namespace ns_BSTScatterTableDefaultHashPolicy_bhkCharRigidBodyController_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_bhkCharRigidBodyController_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkCharRigidBodyController_Hash

// @f4 0x141dd5470
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_MoveItems {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x8);
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_MoveItems

// @f4 0x141dd54c0
namespace ns_BSTScatterTableKernel_QContainsKey_bhkCharRigidBodyManager {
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

bool BSTScatterTableKernel_QContainsKey_bhkCharRigidBodyManager(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace ns_BSTScatterTableKernel_QContainsKey_bhkCharRigidBodyManager

// @f4 0x141dd5530
namespace ns_BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	ScatterEntry* found = 0;
	if (m_entries)
	{
		ScatterEntry* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_bhkCharRigidBodyController

// @f4 0x141dd55c0
namespace ns_BSTScatterTableBase_Rehash_bhkCharRigidBodyManager {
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
void BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_bhkCharRigidBodyManager(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkCharRigidBodyManager

// @f4 0x141dd56d0
namespace ns_BSTHashMapBase_RemoveAt_bhkCharRigidBodyController_u_int {
// BSTHashMapBase_RemoveAt_bhkCharRigidBodyController_u_int: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyManager(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_bhkCharRigidBodyController_u_int(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_bhkCharRigidBodyController_u_int(void* const& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyManager(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_bhkCharRigidBodyController_u_int

// @f4 0x141dd5730
namespace ns_BSTScatterTableKernel_RemoveAt_bhkCharRigidBodyManager {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyManager(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_bhkCharRigidBodyManager(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyManager(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_bhkCharRigidBodyManager

// @f4 0x141dd5760
namespace ns_BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController_u_int {
struct InternedName;
struct NameEntry;

struct RemovedValue
{
    uint32_t* destination;
};

struct NameMap
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t entryCount;
    NameEntry* chainEnd;
    void* allocator;
    NameEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyManager(NameEntry* entries, uint32_t hash, const InternedName* const& key, RemovedValue& output);
    bool BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController_u_int(const InternedName* const& key, uint32_t* value);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const InternedName* key, uint32_t seed);

bool NameMap::BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController_u_int(const InternedName* const& key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    RemovedValue output = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt_bhkCharRigidBodyManager(entries, hash, key, output);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_bhkCharRigidBodyController_u_int

// @f4 0x141dd57c0
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141dd5830
namespace ns_BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager_2 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyManager(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager_2

// @f4 0x141dd5990
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_u_int {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	ScatterEntry* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyManager(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_bhkCharRigidBodyManager();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_u_int(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_u_int(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_bhkCharRigidBodyManager(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_bhkCharRigidBodyManager();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkCharRigidBodyController_u_int

// @f4 0x141dd5a30
namespace ns_BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_u_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkCharRigidBodyManager(HashMap* map);

void BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_u_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkCharRigidBodyManager(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_bhkCharRigidBodyManager(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkCharRigidBodyController_u_int

// @f4 0x141dd5ac0
namespace ns_BSTArray_SetSize_bhkCharRigidBodyManager {
struct Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor
{
    ~Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor() throw();
    char pad[0x48];
};

struct Array : BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10

    bool BSTArray_SetSize_bhkCharRigidBodyManager(uint32_t newSize);
};

bool BSTAlignedHeapArrayAllocatorBase_Allocate(Array* self, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(Array* self, uint8_t alignment, uint32_t count, uint32_t oldCount,
                   uint32_t a, uint32_t b, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(Array* self, uint32_t first, uint32_t count);
void BSTArray_DestructItems_bhkWorld_3(Array* self, uint32_t first, uint32_t count);

bool Array::BSTArray_SetSize_bhkCharRigidBodyManager(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor* e = (Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor*)data;
        if (e)
        {
            uint32_t n = base.size;
            for (uint32_t i = 0; i < n; ++i)
                e[i].~Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
            base.size = 0;
        }
    }
    else if (newSize == base.size)
    {
        result = true;
    }
    else
    {
        if (newSize > capacity)
        {
            if (capacity == 0)
                result = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, newSize, 0x48);
            else
                result = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, newSize, base.size, 0, 0, 0x48);
            if (result)
                BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(this, base.size, newSize - base.size);
        }
        else if (newSize < base.size)
            BSTArray_DestructItems_bhkWorld_3(this, newSize, base.size - newSize);
        else
            BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(this, base.size, newSize - base.size);
    }
    if (result)
        base.size = newSize;
    return result;
}
}   // namespace ns_BSTArray_SetSize_bhkCharRigidBodyManager

// @f4 0x141dd5be0
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void CharRigidBodyBetweenCollideAndSolveTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Character Rigid Body BetweenCollideAndSolve");
}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_getName

// @f4 0x141dd5bf0
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

template <class T>
class NiPointer
{
public:
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

class hknpSolverData
{
    uint64_t storage[9];
};

class bhkNPCollisionObject;

struct hknpSimulationContext
{
    static int __cdecl getCurrentThreadNumber();
};

struct bhkCharRigidBodyController
{
    uint64_t unk00[0x470 / 8];
    struct ContextData
    {
        uint64_t unk00[0xb0 / 8];
        hknpSolverData* solverData;
    }* contextData;

    void BetweenPhysicsCollideAndSolve(hknpSolverData& solverData, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* collisionObjects);
};

struct MonitorStream
{
    struct TimerCommand
    {
        const char* name;
        uint32_t timer;
        uint32_t secondTimer;

        void SetTime() { timer = static_cast<uint32_t>(__rdtsc()); }
    };

    uint8_t* start;
    uint8_t* current;
    uint8_t* capacity;
    uint8_t* capacityMinusCommandSize;

    bool MemoryAvailable() const { return current < capacityMinusCommandSize; }
    TimerCommand* GetCurrentCommand() const { return reinterpret_cast<TimerCommand*>(current); }
    void SetCurrentCommand(TimerCommand* command) { current = reinterpret_cast<uint8_t*>(command); }
};

namespace {

class CharRigidBodyBetweenCollideAndSolveTask
{
public:
    uint64_t unk08;
    bhkCharRigidBodyController* controller;
    hknpSolverData* solverData;
    BSTArray<hknpSolverData>* solverDataArray;
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> >* collisionObjectArray;

    virtual void process();
};

// src: PC_PDB_2019 0x141dd5bf0
void CharRigidBodyBetweenCollideAndSolveTask::process()
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "TtbhkCharRigidBodyManager-CharRigidBodyBetweenCollideAndSolveTask";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }

    bhkAutoWorldMark_UseEmptyMarks = true;

    bhkCharRigidBodyController::ContextData* ctx = controller->contextData;
    uint32_t threadNum = hknpSimulationContext::getCurrentThreadNumber();
    ctx->solverData = &(*solverDataArray)[threadNum];
    controller->BetweenPhysicsCollideAndSolve(*solverData, &(*collisionObjectArray)[threadNum]);
    ctx->solverData = 0;

    bhkAutoWorldMark_UseEmptyMarks = false;

    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "Et";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }
}

}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_process
