// Functions of game/ai/AttractionObjectLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140835af0
namespace ns_lambda_81dd6ffd_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_81dd6ffd_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_81dd6ffd_operator_call

// @f4 0x140835b70
namespace ns_lambda_248191de_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_248191de_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_248191de_operator_call

// @f4 0x140835c00
namespace ns_lambda_9182a2a1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_9182a2a1_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_9182a2a1_operator_call

// @f4 0x140835c20
namespace ns_lambda_9182a2a1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9182a2a1_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_9182a2a1_helper_func_cdecl

// @f4 0x140835c70
namespace ns_lambda_21799a7c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21799a7c_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_21799a7c_operator_call

// @f4 0x140835cc0
namespace ns_lambda_21799a7c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21799a7c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_21799a7c_helper_func_cdecl

// @f4 0x140835d60
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS {
struct RefObj {
    virtual ~RefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    RefObj* ptr;

    __forceinline ~NiPtr() {
        RefObj* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct AlwaysMatch {};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140835d60
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOS

// @f4 0x140835ec0
namespace ns_BSTScatterTableKernel_GetAt_AttractionObjectLOS {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr
{
    NiRefObject* object;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AttractionObjectLOS

// @f4 0x140835f60
namespace ns_BSTScatterTableBase_KillTable_AttractionObjectLOS {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject
{
public:
	virtual ~RefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	RefObject* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_AttractionObjectLOS(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_AttractionObjectLOS(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AttractionObjectLOS

// @f4 0x140836030
namespace ns_BSTScatterTableKernel_SetAt_AttractionObjectLOS {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AttractionObjectLOS(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140836030
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AttractionObjectLOS(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AttractionObjectLOS

// @f4 0x140836200
namespace ns_BSTScatterTableBase_SetAtImpl_AttractionObjectLOS {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_AttractionObjectLOS(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_AttractionObjectLOS(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_AttractionObjectLOS(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AttractionObjectLOS(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_AttractionObjectLOS(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AttractionObjectLOS

// @f4 0x140836290
namespace ns_BSTArray_ctor_AttractionObjectLOS {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AttractionObjectLOS(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AttractionObjectLOS

// @f4 0x140836580
namespace ns_BSTArray_dtor_AttractionObjectLOS {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_AttractionObjectLOS();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_dtor_AttractionObjectLOS() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_dtor_AttractionObjectLOS

// @f4 0x140836630
namespace ns_BSTScatterTableBase_dtor_AttractionObjectLOS {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class RefCounted
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

struct Entry
{
    void* unk00;
    RefCounted* ref;   // 0x08
    void* handle;                // 0x10

    void BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(RefCounted** ref) throw();
};

struct Table
{
    uint32_t unk00;
    uint32_t count;              // 0x04
    uint32_t unk08;              // 0x08
    uint32_t unk0c;              // 0x0c
    char pad10[0x10];
    Entry* entries;    // 0x20

    void BSTScatterTableBase_dtor_AttractionObjectLOS() throw();
};

void Table::BSTScatterTableBase_dtor_AttractionObjectLOS() throw()
{
    Entry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = count; remaining; )
        {
            --remaining;
            if (entry->handle)
            {
                entry->BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(&entry->ref);
                RefCounted* ref = entry->ref;
                entry->handle = 0;
                if (ref && AtomicDecrement(&ref->refCount) == 0)
                    ref->DeleteThis();
            }
            ++entry;
        }
        void* block = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        count = 0;
        unk08 = 0;
        entries = 0;
        unk0c = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_AttractionObjectLOS

// @f4 0x1408367d0
namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_NiPointer_AttractionObjectLOSUtils_CacheEntry {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_NiPointer_AttractionObjectLOSUtils_CacheEntry(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_NiPointer_AttractionObjectLOSUtils_CacheEntry

// @f4 0x140836810
namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_AttractionObjectLOSUtils_CacheEntry {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_AttractionObjectLOSUtils_CacheEntry(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_AttractionObjectLOSUtils_CacheEntry

// @f4 0x1408368a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AttractionObjectLOS {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_AttractionObjectLOS(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AttractionObjectLOS

// @f4 0x140836910
namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor

// @f4 0x140836980
namespace ns_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;         // +0x00

    Cls* AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor(int flags);
};

Cls* Cls::AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor

// @f4 0x1408369f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_AttractionObjectLOS {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AttractionObjectLOS(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AttractionObjectLOS

// @f4 0x140836a40
namespace ns_BSTArray_Clear_AttractionObjectLOS {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_AttractionObjectLOS(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_AttractionObjectLOS(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AttractionObjectLOS

// @f4 0x140836b20
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AttractionObjectLOS {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AttractionObjectLOS(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AttractionObjectLOS

// @f4 0x140836b80
namespace ns_BSTArray_DestructItems_AttractionObjectLOS {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_DestructItems_AttractionObjectLOS(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_DestructItems_AttractionObjectLOS

// @f4 0x140836bd0
namespace ns_BSTHashMapBase_GetAt_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_AttractionObjectLOS(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_AttractionObjectLOS(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry

// @f4 0x140836c30
namespace ns_BSTScatterTableKernel_GetAt_AttractionObjectLOS_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_AttractionObjectLOS_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_AttractionObjectLOS_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_AttractionObjectLOS_2

// @f4 0x140836c90
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry {
// BSTScatterTableBase_GetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_AttractionObjectLOS(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_AttractionObjectLOS(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry

// @f4 0x140836d00
namespace ns_BSTScatterTableKernel_GetNewEntry_AttractionObjectLOS {
// BSTScatterTableEntry<unsigned___int64, NiPointer<AttractionObjectLOSUtils::CacheEntry>>: one slot of the hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry {
    uint64_t key;
    void* value;
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<AttractionObjectLOSUtils::CacheEntry>: the counts of a hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel::GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries)
{
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AttractionObjectLOS

// @f4 0x140836dd0
namespace ns_BSTArray_Insert_u_int_NiPointer_AttractionObjectLOSUtils_CacheEntry {
// addr: 0x140836dd0
// src: PC_PDB_2019 0x140836dd0
// src: reasoned layouts from the disassembly

struct CacheEntry
{
	virtual ~CacheEntry();
	long refCount;
};
struct CachePtr
{
	CacheEntry* ptr;
	CachePtr(const CachePtr& a_rhs) : ptr(a_rhs.ptr)  // copies, then takes a reference
	{
		CacheEntry* p = a_rhs.ptr;
		if (p)
			_InterlockedIncrement(&p->refCount);
		ptr = p;
	}
};
class CacheArray : public BSTArrayHeapAllocator
{
public:
	BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert_u_int_NiPointer_AttractionObjectLOSUtils_CacheEntry(CacheArray* array, uint32_t aiIndex, const CachePtr& aValue)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
	bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, array->data, array->capacity, aiIndex, 8);
	if (inserted)
	{
		new (static_cast<CachePtr*>(array->data) + aiIndex) CachePtr(aValue);
	}
	return inserted;
}
}   // namespace ns_BSTArray_Insert_u_int_NiPointer_AttractionObjectLOSUtils_CacheEntry

// @f4 0x140836e50
namespace ns_BSTArray_InsertUninitialized_AttractionObjectLOS {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_AttractionObjectLOS(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_AttractionObjectLOS(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_AttractionObjectLOS

// @f4 0x140836e90
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry

// @f4 0x140836ea0
namespace ns_BSTSingletonSDMBase_QInstancePtr_AttractionObjectLOS {
struct StaticObject;

extern StaticObject BSTSingletonSDMBase_pinstanceS_110;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr_AttractionObjectLOS()
{
    return &BSTSingletonSDMBase_pinstanceS_110;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_AttractionObjectLOS

// @f4 0x140836eb0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_AttractionObjectLOS {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* BSTScatterTableDefaultKVStorage_QKey_AttractionObjectLOS(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_AttractionObjectLOS

// @f4 0x140836ec0
namespace ns_BSTScatterTableEntry_QKey_AttractionObjectLOS {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_AttractionObjectLOS(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_AttractionObjectLOS

// @f4 0x140836ed0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AttractionObjectLOS {
struct StaticObject;

extern StaticObject BSTScatterTableKernel_deadbeef_171;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTScatterTableKernel_QTerminatorAddr_AttractionObjectLOS()
{
    return &BSTScatterTableKernel_deadbeef_171;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AttractionObjectLOS

// @f4 0x140836ee0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_AttractionObjectLOS {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTScatterTableDefaultKVStorage_QValue_AttractionObjectLOS(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_AttractionObjectLOS

// @f4 0x140836ef0
namespace ns_BSTScatterTableEntry_QValue_AttractionObjectLOS {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTScatterTableEntry_QValue_AttractionObjectLOS(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AttractionObjectLOS

// @f4 0x140836f00
namespace ns_BSTScatterTableBase_Rehash_AttractionObjectLOS {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_AttractionObjectLOS_2(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_AttractionObjectLOS();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_AttractionObjectLOS() {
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
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_AttractionObjectLOS_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AttractionObjectLOS

// @f4 0x142a6e4a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS

// @f4 0x142a6e4d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AttractionObjectLOS {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AttractionObjectLOS(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AttractionObjectLOS

// @f4 0x142a6e4e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS

// @f4 0x142a6e4f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2

// @f4 0x142a6e500
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3

// @f4 0x142a6e510
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4

// @f4 0x142a6e520
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5

// @f4 0x142a6e530
namespace ns_init_AttractMapLock {
extern uint32_t AttractMapLock_uiLockCount;

void init_AttractMapLock()
{
    AttractMapLock_uiLockCount = 0;
}
}   // namespace ns_init_AttractMapLock

// @f4 0x142a6e540
namespace ns_init_DEG_15_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float DEG_15_AttractionObjectLOS;

// Derives one global setting from another at startup.
void init_DEG_15_AttractionObjectLOS()
{
    DEG_15_AttractionObjectLOS = DEG_1_AttractionObjectLOS * 15.0f;
}
}   // namespace ns_init_DEG_15_AttractionObjectLOS

// @f4 0x142a6e560
namespace ns_init_DEG_1_AttractionObjectLOS {
extern float DEG_TO_RAD_AttractionObjectLOS;
extern float DEG_1_AttractionObjectLOS;

void init_DEG_1_AttractionObjectLOS()
{
    DEG_1_AttractionObjectLOS = DEG_TO_RAD_AttractionObjectLOS;
}
}   // namespace ns_init_DEG_1_AttractionObjectLOS

// @f4 0x142a6e580
namespace ns_init_DEG_360_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float DEG_360_AttractionObjectLOS;

// Derives one global setting from another at startup.
void init_DEG_360_AttractionObjectLOS()
{
    DEG_360_AttractionObjectLOS = DEG_1_AttractionObjectLOS * 360.0f;
}
}   // namespace ns_init_DEG_360_AttractionObjectLOS

// @f4 0x142a6e5a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AttractionObjectLOS {
extern unsigned char EmptyIdentifierSC_AttractionObjectLOS[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AttractionObjectLOS()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AttractionObjectLOS, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AttractionObjectLOS

// @f4 0x142a6e5b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_AttractionObjectLOS {
extern float fHk2BSScaleSC_AttractionObjectLOS;
extern float fBS2HkScaleSC_AttractionObjectLOS;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AttractionObjectLOS()
{
    fBS2HkScaleSC_AttractionObjectLOS = 1.0f / fHk2BSScaleSC_AttractionObjectLOS;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AttractionObjectLOS

// @f4 0x142a6e5d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AttractionObjectLOS {
extern float DEG_15_AttractionObjectLOS;
extern float fMaxAngleToConsiderForwardC_AttractionObjectLOS;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AttractionObjectLOS()
{
    fMaxAngleToConsiderForwardC_AttractionObjectLOS = DEG_15_AttractionObjectLOS;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AttractionObjectLOS

// @f4 0x142a6e5f0
namespace ns_init_Movement_Constants_fSmallAngleS_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float fSmallAngleS_AttractionObjectLOS;

void init_Movement_Constants_fSmallAngleS_AttractionObjectLOS()
{
    fSmallAngleS_AttractionObjectLOS = DEG_1_AttractionObjectLOS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AttractionObjectLOS

// @f4 0x142a6e610
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float fSmallAngleSpeedS_AttractionObjectLOS;

void init_Movement_Constants_fSmallAngleSpeedS_AttractionObjectLOS()
{
    fSmallAngleSpeedS_AttractionObjectLOS = DEG_1_AttractionObjectLOS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AttractionObjectLOS

// @f4 0x142a6e630
namespace ns_init_bhkConvert_vBS2HkScaleSC_AttractionObjectLOS {
extern float fBS2HkScaleSC_AttractionObjectLOS;
extern float vBS2HkScaleSC_AttractionObjectLOS;
extern float vBS2HkScaleSC_m128_f32_1_AttractionObjectLOS;
extern float vBS2HkScaleSC_m128_f32_2_AttractionObjectLOS;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AttractionObjectLOS()
{
    vBS2HkScaleSC_AttractionObjectLOS = fBS2HkScaleSC_AttractionObjectLOS;
    vBS2HkScaleSC_m128_f32_1_AttractionObjectLOS = fBS2HkScaleSC_AttractionObjectLOS;
    vBS2HkScaleSC_m128_f32_2_AttractionObjectLOS = fBS2HkScaleSC_AttractionObjectLOS;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AttractionObjectLOS

// @f4 0x142a6e660
namespace ns_init_bhkConvert_vHk2BSScaleSC_AttractionObjectLOS {
extern float fHk2BSScaleSC_AttractionObjectLOS;
extern float vHk2BSScaleSC_AttractionObjectLOS;
extern float vHk2BSScaleSC_m128_f32_1_AttractionObjectLOS;
extern float vHk2BSScaleSC_m128_f32_2_AttractionObjectLOS;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AttractionObjectLOS()
{
    vHk2BSScaleSC_AttractionObjectLOS = fHk2BSScaleSC_AttractionObjectLOS;
    vHk2BSScaleSC_m128_f32_1_AttractionObjectLOS = fHk2BSScaleSC_AttractionObjectLOS;
    vHk2BSScaleSC_m128_f32_2_AttractionObjectLOS = fHk2BSScaleSC_AttractionObjectLOS;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AttractionObjectLOS

// @f4 0x142bc36a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS

// @f4 0x142bc3700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS

// @f4 0x142bc3710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_2

// @f4 0x142bc3720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_3

// @f4 0x142bc3730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_4

// @f4 0x142bc3740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AttractionObjectLOS_5
