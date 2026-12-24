// Functions of shared/misc/BSClonePool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstring>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x1401c9f70
namespace ns_BSClonePools_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char BSTScatterTableKernel_deadbeef_44;
void MemoryManager_UpdateInitState(void *manager, int *state) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Entry {
  char data[0x10];
  Entry *next;
};

struct BSClonePools {
  char pad[0x14];
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t mask;
  void *sentinel;
  char pad2[0x8];
  Entry *entries;
  uint32_t lock;
  BSClonePools();
};

extern BSClonePools *BSTSingletonSDMBase_pinstanceS_51;

// src: PC_PDB_2019 0x1401c9f70
BSClonePools::BSClonePools() {
  BSTSingletonSDMBase_pinstanceS_51 = this;
  uint32_t n = 1;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  capacity = n;
  freeCount = n;
  sentinel = &BSTScatterTableKernel_deadbeef_44;
  mask = n;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  entries = (Entry *)((MemoryManager *)&MemoryManager_Instance_cbuffer)->Allocate((size_t)n * 24, 0, false);
  if (entries && capacity) {
    Entry *e = entries;
    uint32_t c = capacity;
    do {
      e->next = 0;
      --c;
      ++e;
    } while (c);
  }
  lock = 0;
}
}   // namespace ns_BSClonePools_ctor

// @f4 0x1401cb110
namespace ns_BSTScatterTableKernel_SetAt_BSClonePool {
struct RefObj {
    volatile long refCount;
};

struct SmartPtr;
extern "C" {
void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* p = other.ptr;
        RefObj* old = ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(old);
        }
        return *this;
    }
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSClonePool(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1401cb110
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSClonePool(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSClonePool

// @f4 0x1401cb2d0
namespace ns_BSTScatterTableBase_SetAtImpl_BSClonePool {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSClonePool(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSClonePool(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSClonePool(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSClonePool(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSClonePool(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSClonePool

// @f4 0x1401cb360
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_u_int {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_u_int(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x1401cb3c0
namespace ns_BSTDefaultScatterTable_ctor_BSClonePool {
void BSTScatterTableBase_ctor_BSClonePool(void* apThis);

void* BSTDefaultScatterTable_ctor_BSClonePool(void* apThis)
{
	BSTScatterTableBase_ctor_BSClonePool(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_BSClonePool

// @f4 0x1401cb3e0
namespace ns_BSTHashMap_ctor_BSClonePool {
void BSTScatterTableBase_ctor_BSClonePool(void*);

void* BSTHashMap_ctor_BSClonePool(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSClonePool(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_BSClonePool

// @f4 0x1401cb400
namespace ns_BSTHashMapBase_ctor_BSClonePool {
void BSTScatterTableBase_ctor_BSClonePool(void*);

void* BSTHashMapBase_ctor_BSClonePool(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSClonePool(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSClonePool

// @f4 0x1401cb420
namespace ns_BSTScatterTable_ctor_BSClonePool {
void BSTScatterTableBase_ctor_BSClonePool(void* apThis);

void* BSTScatterTable_ctor_BSClonePool(void* apThis)
{
	BSTScatterTableBase_ctor_BSClonePool(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSClonePool

// @f4 0x1401cb440
namespace ns_BSTScatterTableBase_ctor_BSClonePool {
extern char BSTScatterTableKernel_deadbeef_44;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_BSClonePool(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_44;
    Entry* entries;
    if (requested != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSClonePool

// @f4 0x1401cb620
namespace ns_BSClonePools_ClonePool_ctor {
// BSClonePools_ClonePool_ctor: constructs an object owning two 8-byte-element BSTArrays and
// a strong reference to a ref-counted provider (src: the allocator functor
// vtable and the inlined lock-add on the provider's +8 refcount).
extern "C" long _InterlockedIncrement(volatile long* addend);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

// One array: heap block plus element count (src: shared BSTArray layout).
struct OwnedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad;
};

// Ref-counted provider: vtable at +0, refcount at +8 (src: lock inc [reg+8]).
struct RefProvider {
    void* vftable;
    volatile long refCount;
};

struct TwoArrayOwner {
    uint32_t initialized;               // +0x00
    OwnedArray array1;                   // +0x08
    OwnedArray array2;                   // +0x20
    RefProvider* provider;               // +0x38
    uint32_t count;                      // +0x40
};

extern "C" TwoArrayOwner* BSClonePools_ClonePool_ctor(TwoArrayOwner* self, RefProvider* provider, uint32_t count)
{
    self->initialized = 0;

    OwnedArray* a1 = &self->array1;
    BSTArrayHeapAllocator_ctor(&a1->allocator);
    BSTArrayBase_ctor(&a1->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor1(&a1->allocator);
    BSTArrayBase_InitialReserve(&a1->base, &functor1, count, sizeof(void*));

    OwnedArray* a2 = &self->array2;
    BSTArrayHeapAllocator_ctor(&a2->allocator);
    BSTArrayBase_ctor(&a2->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor2(&a2->allocator);
    BSTArrayBase_InitialReserve(&a2->base, &functor2, count, sizeof(void*));

    self->provider = provider;
    if (provider)
        _InterlockedIncrement(&provider->refCount);
    self->count = count;
    return self;
}
}   // namespace ns_BSClonePools_ClonePool_ctor

// @f4 0x1401cb800
namespace ns_BSClonePools_ClonePool_dtor {
extern "C" void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* self);

struct BSClonePools_ClonePool_dtor_Ref {
    void* vtable;
    volatile long refCount;
};

struct BSClonePools_ClonePool_dtor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSClonePools_ClonePool_dtor_Ref* unk38;
};

extern "C" void BSClonePools_ClonePool_dtor(BSClonePools_ClonePool_dtor_Struct* self)
{
    BSClonePools_ClonePool_dtor_Ref* ref = self->unk38;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFunc)(BSClonePools_ClonePool_dtor_Ref*);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(reinterpret_cast<uint8_t*>(ref->vtable) + 8);
            func(ref);
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_BSClonePools_ClonePool_dtor

// @f4 0x1401cb850
namespace ns_BSTSmartPointer_operator_assign_BSClonePool {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_BSClonePool(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(oldObject);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSClonePool

// @f4 0x1401cb880
namespace ns_BSTSmartPointer_operator_assign_BSClonePools_ClonePool {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_BSClonePools_ClonePool(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(previous);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSClonePools_ClonePool

// @f4 0x1401cb960
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSClonePool {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// The object being destroyed: a link at +8 that is released, and a field at +0x10 that is cleared first.
struct ReleasedObject
{
    void* unk00;
    void* link;
    uint64_t unk10;
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(void* link);

// Clears the field, releases the link and frees the object through the default
// allocator when the low flag bit is set.
ReleasedObject* BSTScatterTableEntry_scalar_deleting_dtor_BSClonePool(ReleasedObject* object, int flags)
{
    object->unk10 = 0;
    BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(object->link);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSClonePool

// @f4 0x1401cba80
namespace ns_BSClonePools_ClonePool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-ins (Q5 flagged until include/ has the classes).
class Rel {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

class Cls {
public:
    void* unk00;        // +0x00
    uint64_t f08;       // +0x08
    uint64_t u10;       // +0x10
    uint64_t u18;       // +0x18
    uint64_t f20;       // +0x20
    uint64_t u28;       // +0x28
    uint64_t u30;       // +0x30
    void* f38;          // +0x38

    Cls* BSClonePools_ClonePool_scalar_deleting_dtor(int flags);
};

extern void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void*);

Cls* Cls::BSClonePools_ClonePool_scalar_deleting_dtor(int flags)
{
    void* p = f38;
    if (p != 0) {
        if (_InterlockedDecrement(&((Rel*)p)->refc) == 0) {
            ((Rel*)p)->Slot1();
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&f20);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&f08);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSClonePools_ClonePool_scalar_deleting_dtor

// @f4 0x1401cbb10
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSClonePool {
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

// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>>
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSClonePool(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSClonePool(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSClonePool

// @f4 0x1401cbbd0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSClonePool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSClonePool(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSClonePool

// @f4 0x1401cbc60
namespace ns_BSTHashMapBase_GetAt_BSClonePool {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSClonePool(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSClonePool(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_BSClonePool(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSClonePool

// @f4 0x1401cbcc0
namespace ns_BSTScatterTableKernel_GetAt_BSClonePool_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSClonePool_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSClonePool_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSClonePool_2

// @f4 0x1401cbd20
namespace ns_BSTScatterTableBase_GetAtImpl_BSClonePool {
struct MapEntry;
struct MapValue;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);

// CRC of a pointer key.
inline uint32_t HashKey(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl_BSClonePool(void* const* key, MapValue** value);
};

bool BSTScatterTableKernel_GetAt_BSClonePool(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue** value);

// Looks the key up, storing its value when found; returns whether it was.
bool PointerMap::BSTScatterTableBase_GetAtImpl_BSClonePool(void* const* key, MapValue** value)
{
    return BSTScatterTableKernel_GetAt_BSClonePool(this, entries, HashKey(*key), key, value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSClonePool

// @f4 0x1401cbd90
namespace ns_BSTScatterTableKernel_GetNewEntry_BSClonePool {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_BSClonePool(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_BSClonePool(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSClonePool

// @f4 0x1401cbe60
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1401cbec0
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x1401cbef0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSClonePool {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BSClonePool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSClonePool

// @f4 0x1401cbf90
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSClonePool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSClonePool_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BSClonePool(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSClonePool_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSClonePool
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401cc0a0
namespace ns_BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release {
extern "C" void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void* unk38;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    long old = _InterlockedDecrement(&self->refCount);
    if (old != 0) {
        return;
    }
    void* p = self->unk38;
    if (p != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(p);
        long o2 = _InterlockedDecrement(&rc->refCount);
        if (o2 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&self->unk20);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&self->unk08);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release

// @f4 0x1401cc110
namespace ns_BSTHashMapBase_Remove_BSClonePool {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSClonePool(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSClonePool

// @f4 0x1401cc160
namespace ns_BSTScatterTableKernel_Remove_BSClonePool {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSClonePool(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSClonePool

// @f4 0x1401cc180
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1401cc220
namespace ns_BSTScatterTableBase_RemoveImpl_BSClonePool {
struct HashEntry;
struct HashRemovalContext {};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, HashRemovalContext* context);

bool BSTScatterTableBase_RemoveImpl_BSClonePool(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashRemovalContext context;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(table, table->entries, hash, key, &context);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSClonePool

// @f4 0x1401cc270
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveLast {
struct Element
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Container
{
    Element** elements;
    uint8_t unknown008[8];
    uint32_t count;
};

void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveLast(Container* container)
{
    uint32_t index = container->count - 1;
    Element* element = container->elements[index];
    if (element != NULL)
    {
        if (_InterlockedDecrement(&element->refCount) == 0)
            element->unknown008();
    }
    --container->count;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveLast

// @f4 0x1401cc2e0
namespace ns_BSTScatterTableKernel_SetAt_BSClonePool_2 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSClonePool(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSClonePool_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSClonePool(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSClonePool_2

// @f4 0x1401cc430
namespace ns_BSTScatterTableBase_SetAtImpl_BSClonePool_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSClonePool(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSClonePool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSClonePool_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSClonePool(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSClonePool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSClonePool_2
