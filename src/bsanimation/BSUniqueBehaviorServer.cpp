// Functions of bsanimation/BSUniqueBehaviorServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141718020
namespace ns_BSTArray_ConstructItems_u_int_u_int_hkRefPtr_hkbBehaviorGraph {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

struct RefSlot {
    hkReferencedObject* object;
};

void LoadedBehavior_ctor_hkbBehaviorGraph(RefSlot* slot, hkReferencedObject* object);

// A small array block: inline storage when the top capacity bit is set.
struct SmallRefArray {
    RefSlot* GetData() { return (capacity & 0x80000000) != 0 ? reinterpret_cast<RefSlot*>(&heap) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    RefSlot* heap;
};

// Fills count slots from index with object, then drops the caller's reference.
void BSTArray_ConstructItems_u_int_u_int_hkRefPtr_hkbBehaviorGraph(SmallRefArray* array, uint32_t index, uint32_t count, hkReferencedObject** object) {
    RefSlot* slot = &array->GetData()[index];
    if (count) {
        size_t remaining = count;
        do {
            if (slot) {
                LoadedBehavior_ctor_hkbBehaviorGraph(slot, *object);
            }
            ++slot;
        } while (--remaining);
    }
    if (*object) {
        (*object)->removeReference();
    }
    *object = 0;
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_hkRefPtr_hkbBehaviorGraph

// @f4 0x1417180d0
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer

// @f4 0x141718140
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_2 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_2(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_2

// @f4 0x1417181b0
namespace ns_BSTScatterTableBase_KillTable_void_hkbBehaviorGraph_hkbBehaviorGraph_bool {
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

void BSTScatterTableBase_KillTable_void_hkbBehaviorGraph_hkbBehaviorGraph_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_hkbBehaviorGraph_hkbBehaviorGraph_bool

// @f4 0x141718270
namespace ns_BSTScatterTableBase_KillTable_BSUniqueBehaviorServer {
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

void BSTScatterTableBase_KillTable_BSUniqueBehaviorServer(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSUniqueBehaviorServer

// @f4 0x141718330
namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer

// @f4 0x1417184a0
namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2

// @f4 0x141718610
namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer

// @f4 0x1417186a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_2

// @f4 0x141718a60
namespace ns_CleanupQueue_ctor_BSUniqueBehaviorServer {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_10;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_333;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_BSUniqueBehaviorServer();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_BSUniqueBehaviorServer()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_333 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_10;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_BSUniqueBehaviorServer

// @f4 0x141718b10
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSUniqueBehaviorServer {
void BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSUniqueBehaviorServer(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSUniqueBehaviorServer

// @f4 0x141718b30
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer {
struct BehaviorGraphQueueItem {
    void* object;

    BehaviorGraphQueueItem() : object(0) {}
};

struct BehaviorGraphPointerQueue {
    BehaviorGraphQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BehaviorGraphPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSUniqueBehaviorServer(BehaviorGraphPointerQueue* queue, BehaviorGraphQueueItem* item);

// src: Reasoned from the BehaviorGraphQueuePolicy caller and the BSTLocklessQueue object layout.
struct BehaviorGraphObjectQueue {
    BehaviorGraphQueueItem data[64];
    BehaviorGraphPointerQueue queued;
    BehaviorGraphPointerQueue free;

    BehaviorGraphObjectQueue();
};

BehaviorGraphObjectQueue::BehaviorGraphObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSUniqueBehaviorServer(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer

// @f4 0x141718d40
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSUniqueBehaviorServer {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSUniqueBehaviorServer(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSUniqueBehaviorServer

// @f4 0x141718d80
namespace ns_QueueWithOverflow_ctor_BSUniqueBehaviorServer {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer(void* self);

struct _141718d80_Base {
    _141718d80_Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSUniqueBehaviorServer(this); }
    uint8_t pad[0xe00];
};

struct _141718d80_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _141718d80_Lock() : threadId(0), lockCount(0) {}
};

struct _141718d80_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _141718d80_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _141718d80_Cls : public _141718d80_Base {
public:
    // src: reasoned name
    _141718d80_Cls();
private:
    _141718d80_Lock lock_;
    _141718d80_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_141718d80_Cls::_141718d80_Cls() : _141718d80_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_BSUniqueBehaviorServer

// @f4 0x141718e90
namespace ns_BSScrapArray_LoadedBehavior_dtor {
void BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_LoadedBehavior_dtor(void* apArg1)
{
    BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_LoadedBehavior_dtor

// @f4 0x141718eb0
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_dtor {
void BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_LoadedBehavior_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_dtor

// @f4 0x141718f30
namespace ns_BSTObjectArena_dtor_BSUniqueBehaviorServer {
// src: PC_PDB_2019 0x141718f30

class hkbBehaviorGraph : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    __forceinline static void Release(hkReferencedObject* p) {
        p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline ~BSTSmartPointer() {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align);
    void Deallocate(void* p);
};

class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = reinterpret_cast<char*>(page);
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

template <>
BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena() {
    ClearImpl(true);
}
}   // namespace ns_BSTObjectArena_dtor_BSUniqueBehaviorServer

// @f4 0x14171a040
namespace ns_BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_Destroy {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_332;
unsigned __int64 BSTScatterTableBase_dtor_BSUniqueBehaviorServer(void*);
unsigned __int64 BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(void*);

void BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_Destroy(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor_BSUniqueBehaviorServer(&apThis->k48);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(&apThis->k18);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_332 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_Destroy

// @f4 0x14171a090
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_DestructItems {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T> (data pointer at +8).  src: reasoned
struct hkRefPtrArray {
    void* unk00;
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start, as their destructors do)
void DestructReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
    }
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_DestructItems

// @f4 0x14171a140
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3

// @f4 0x14171a1a0
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4

// @f4 0x14171a200
namespace ns_BSTScatterTableBase_GetAtImpl_hkbBehaviorGraph_hkbBehaviorGraph {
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

bool BSTScatterTableBase_GetAtImpl_hkbBehaviorGraph_hkbBehaviorGraph(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_hkbBehaviorGraph_hkbBehaviorGraph

// @f4 0x14171a2a0
namespace ns_BSTScatterTableBase_GetAtImpl_BSUniqueBehaviorServer {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSUniqueBehaviorServer(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSUniqueBehaviorServer

// @f4 0x14171a340
namespace ns_CleanupQueue_GetName_BSUniqueBehaviorServer {
// Returns the string "DeferredDeleter:hkbBehaviorGraph".  src: STRING "DeferredDeleter:hkbBehaviorGraph"
const char* GetDeferredDeleterHkbBehaviorGraphName()
{
    return "DeferredDeleter:hkbBehaviorGraph";
}
}   // namespace ns_CleanupQueue_GetName_BSUniqueBehaviorServer

// @f4 0x14171a350
namespace ns_BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer {
// BSTScatterTableEntry<hkbBehaviorGraph*, hkbBehaviorGraph*>: one slot of the hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntry {
    void* key;
    void* value;
    HkbBehaviorGraphHkbBehaviorGraphEntry* next;
};

// BSTScatterTableKernel for keys hkbBehaviorGraph* and values hkbBehaviorGraph*: the counts of a hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    HkbBehaviorGraphHkbBehaviorGraphEntry* GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
HkbBehaviorGraphHkbBehaviorGraphEntry* HkbBehaviorGraphHkbBehaviorGraphEntryKernel::GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries)
{
    HkbBehaviorGraphHkbBehaviorGraphEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer

// @f4 0x14171a3b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2

// @f4 0x14171a940
namespace ns_CleanupQueue_HasItems_BSUniqueBehaviorServer {
// CleanupQueue<BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems
// src: PDB 1.10.155
struct BehaviorGraphCleanupQueue {
    unsigned char ignored[0x680];
    unsigned int uiQueueStart;                // 0x680  src: PDB 1.10.155
    unsigned char ignored684[0x780 - 0x684];
    unsigned int uiQueueEnd;                  // 0x780  src: PDB 1.10.155
    unsigned char ignored784[0xeb8 - 0x784];
    unsigned int overflowSize;                // 0xeb8  src: PDB 1.10.155

    bool HasItems();  // src: PDB 1.10.155
};

bool BehaviorGraphCleanupQueue::HasItems() {
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { uiQueueEnd, uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    signed int count;
    if (end >= start)
        count = end - start;
    else
        count = end - start + 128;
    const bool hasItems = count > 0;
    if (!hasItems) {
        const bool hasOverflow = overflowSize != 0;
        if (!hasOverflow)
            return hasItems != hasOverflow;
    }
    return true;
}
}   // namespace ns_CleanupQueue_HasItems_BSUniqueBehaviorServer

// @f4 0x14171a980
namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_BehaviorGraphQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_HasItems

// @f4 0x14171a990
namespace ns_QueueWithOverflow_HasItems_BSUniqueBehaviorServer {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_BSUniqueBehaviorServer

// @f4 0x14171a9d0
namespace ns_BSTScatterTableDefaultHashPolicy_hkbBehaviorGraph_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_hkbBehaviorGraph_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hkbBehaviorGraph_Hash

// @f4 0x14171aa90
namespace ns_BSTSingletonSDM_InitSDM_BSUniqueBehaviorServer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_209[];
extern void* BSTSingletonSDMBase_pinstanceS_333;
void* CleanupQueue_ctor_BSUniqueBehaviorServer(void*);

void BSTSingletonSDM_InitSDM_BSUniqueBehaviorServer()
{
    if (BSTSingletonSDMBase_pinstanceS_333 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_333 = CleanupQueue_ctor_BSUniqueBehaviorServer(BSTSingletonSDMOpStaticBuffer_cBuffer_209);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSUniqueBehaviorServer

// @f4 0x14171aad0
namespace ns_BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_209[];
extern void* BSTSingletonSDMBase_pinstanceS_333;
void* CleanupQueue_ctor_BSUniqueBehaviorServer(void*);

void BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer()
{
    if (BSTSingletonSDMBase_pinstanceS_333 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_333 = CleanupQueue_ctor_BSUniqueBehaviorServer(BSTSingletonSDMOpStaticBuffer_cBuffer_209);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer

// @f4 0x14171ab00
namespace ns_BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer_2 {
union SingletonState
{
    volatile uint64_t whole;
    struct
    {
        volatile uint32_t low;
        volatile uint32_t high;
    } parts;
};

extern void* BSTSingletonSDMBase_pinstanceS_332;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_QBuffer_cBuffer[];
extern SingletonState cBuffer_4_BSUniqueBehaviorServer;
extern volatile uint32_t cBuffer_8_BSUniqueBehaviorServer;
extern void* cBuffer_28_BSUniqueBehaviorServer;
extern void* cBuffer_40_BSUniqueBehaviorServer;
extern uint32_t cBuffer_36_BSUniqueBehaviorServer;
extern void* cBuffer_56_BSUniqueBehaviorServer;
extern void* cBuffer_76_BSUniqueBehaviorServer;
extern uint32_t cBuffer_84;
extern void* cBuffer_88;
extern void* cBuffer_104;
extern unsigned char BSTScatterTableKernel_deadbeef_345[];
extern unsigned char BSTScatterTableKernel_deadbeef_346[];

void BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer_2(void)
{
    if (BSTSingletonSDMBase_pinstanceS_332 != 0)
        return;

    void* instance = &BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_332 = instance;
    cBuffer_4_BSUniqueBehaviorServer.parts.low = 0;
    cBuffer_8_BSUniqueBehaviorServer = 0;
    uint64_t dead = cBuffer_4_BSUniqueBehaviorServer.whole;
    (void)dead;
    uint64_t firstTable = (uint64_t)&BSTScatterTableKernel_deadbeef_345;
    cBuffer_28_BSUniqueBehaviorServer = 0;
    cBuffer_40_BSUniqueBehaviorServer = (void*)firstTable;
    uint64_t secondTable = (uint64_t)&BSTScatterTableKernel_deadbeef_346;
    cBuffer_36_BSUniqueBehaviorServer = 0;
    cBuffer_56_BSUniqueBehaviorServer = 0;
    cBuffer_76_BSUniqueBehaviorServer = 0;
    cBuffer_84 = 0;
    cBuffer_88 = (void*)secondTable;
    cBuffer_104 = 0;
    BSTSingletonSDMBase_pinstanceS_332 = instance;
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer_2

// @f4 0x14171ab80
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve

// @f4 0x14171ac00
namespace ns_CleanupQueue_ItemCount_BSUniqueBehaviorServer {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_BSUniqueBehaviorServer() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_BSUniqueBehaviorServer() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_BSUniqueBehaviorServer

// @f4 0x14171ac30
namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ItemCount {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ItemCount()
{
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ItemCount

// @f4 0x14171ac40
namespace ns_QueueWithOverflow_ItemCount_BSUniqueBehaviorServer {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_BSUniqueBehaviorServer() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount_BSUniqueBehaviorServer() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_BSUniqueBehaviorServer

// @f4 0x14171ac70
namespace ns_BSTSingletonSDM_KillSDM_BSUniqueBehaviorServer {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_333;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSUniqueBehaviorServer() {
    if (BSTSingletonSDMBase_pinstanceS_333) {
        BSTSingletonSDMBase_pinstanceS_333->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_333 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSUniqueBehaviorServer

// @f4 0x14171aca0
namespace ns_BSTSingletonSDM_KillSDM_BSUniqueBehaviorServer_2 {
// A managed array block owned by the global registry.  The two release
// routines clear the slot count, the entry data and the backing store.
struct ManagedArray {
    uint32_t field00;
    uint32_t count;
    uint8_t  field08[0x18];
    void*    data;
    uint8_t  field28[8];
};

// The global registry holds two such blocks, reached at +0x18 and +0x48.
struct GlobalRegistry {
    uint8_t      field00[0x18];
    ManagedArray entries;
    ManagedArray misc;
};

extern GlobalRegistry* BSTSingletonSDMBase_pinstanceS_332;

void BSTScatterTableBase_dtor_BSUniqueBehaviorServer(ManagedArray* block);
void BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(ManagedArray* block);

// Drops the two managed blocks of the global registry and clears the pointer.
// src: reasoned name (global teardown / reset)
void BSTSingletonSDM_KillSDM_BSUniqueBehaviorServer_2()
{
    GlobalRegistry* registry = BSTSingletonSDMBase_pinstanceS_332;
    if (registry) {
        BSTScatterTableBase_dtor_BSUniqueBehaviorServer(&registry->misc);
        BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(&registry->entries);
        BSTSingletonSDMBase_pinstanceS_332 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSUniqueBehaviorServer_2

// @f4 0x14171ace0
namespace ns_BSTSingletonSDMBase_KillSDM_BSUniqueBehaviorServer {
// CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_333_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_333_global) {
        BSTSingletonSDMBase_pinstanceS_333_global->~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_333_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSUniqueBehaviorServer

// @f4 0x14171ad10
namespace ns_BSTSingletonSDMBase_KillSDM_BSUniqueBehaviorServer_2 {
struct Manager {
    char unk00[0x18];
    char first[0x30];   // 18
    char second[8];     // 48
};

extern Manager* BSTSingletonSDMBase_pinstanceS_332;

void BSTScatterTableBase_dtor_BSUniqueBehaviorServer(void* part);
void BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(void* part);

// src: reasoned; tears down the global manager two parts and clears the global. Name unknown.
void BSTSingletonSDMBase_KillSDM_BSUniqueBehaviorServer()
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_332;
    if (manager) {
        BSTScatterTableBase_dtor_BSUniqueBehaviorServer(manager->second);
        BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(manager->first);
        BSTSingletonSDMBase_pinstanceS_332 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSUniqueBehaviorServer_2

// @f4 0x14171ad50
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSUniqueBehaviorServer {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSUniqueBehaviorServer

// @f4 0x14171ae00
namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_hkbBehaviorGraph {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_hkbBehaviorGraph()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_hkbBehaviorGraph

// @f4 0x14171ae10
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSUniqueBehaviorServer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSUniqueBehaviorServer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSUniqueBehaviorServer

// @f4 0x14171ae20
namespace ns_BSTObjectArena_PageEnd_BSUniqueBehaviorServer {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSUniqueBehaviorServer(Obj* self) { return (Obj*)((char*)self + 0x800); }
}   // namespace ns_BSTObjectArena_PageEnd_BSUniqueBehaviorServer

// @f4 0x14171ae30
namespace ns_DoNothingPostCleanupPolicy_BehaviorGraphQueuePolicy_Pop {
// Always false (a trivial override).
bool DoNothingPostCleanupPolicy_BehaviorGraphQueuePolicy_Pop()
{
    return false;
}
}   // namespace ns_DoNothingPostCleanupPolicy_BehaviorGraphQueuePolicy_Pop

// @f4 0x14171ae40
namespace ns_QueueWithOverflow_Pop_BSUniqueBehaviorServer {
class hkbBehaviorGraph : public hkReferencedObject {
};

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbBehaviorGraph *p) throw() { p->addReference(); }
    static void Release(hkbBehaviorGraph *p) throw() {
        if (p) p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(_ptr); }
    const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) throw();
    BSTSmartPointer &operator=(T *apRhs) throw() {
        if (_ptr != apRhs) {
            T *old = _ptr;
            if (apRhs) RefCount::Acquire(apRhs);
            _ptr = apRhs;
            RefCount::Release(old);
        }
        return *this;
    }
    T *_ptr;
};

typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> GraphPtr;

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void *apBlock) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    Page *head;
    Page **nextLink;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
    char pad[0x78 - 0x34];

    __forceinline void PopFront() throw() {
        pBegin->~T();
        ++pBegin;
        if (pBegin >= head->items + N) {
            Page *n = head->next;
            if (head == tail) {
                pEnd = 0;
                pBegin = 0;
                nextLink = &head;
                tail = 0;
            } else {
                pBegin = reinterpret_cast<T *>(n);
            }
            this->Deallocate(head);
            head = n;
        }
        --size;
    }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
class PtrMultiProdCons {
public:
    T *Next() throw();
    void Add(T *apElement) throw();
    char storage[0x600];
};

template <class T, unsigned N, unsigned M>
class ObjMultiProdCons {
public:
    char items[N * sizeof(T)];
    PtrMultiProdCons<T, N * 2, M> Queue;
    PtrMultiProdCons<T, N * 2, M> FreeQueue;

    __forceinline bool Pop(T &arItem) throw() {
        T *p = Queue.Next();
        if (p) {
            arItem = *p;
            *p = 0;
            FreeQueue.Add(p);
            return true;
        }
        return false;
    }
};
}

template <class T, unsigned N>
class QueueWithOverflow {
public:
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;

    bool Pop(T &arItem) throw();
};

// src: PC_PDB_2019 0x14171ae40
template <>
bool QueueWithOverflow<GraphPtr, 64>::Pop(GraphPtr &arItem) throw() {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.size) {
            arItem = *OverflowA.pBegin;
            OverflowA.PopFront();
            popped = true;
        }
    }
    return popped;
}
}   // namespace ns_QueueWithOverflow_Pop_BSUniqueBehaviorServer

// @f4 0x14171aff0
namespace ns_CleanupQueue_PostCleanup_BSUniqueBehaviorServer {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back), a second copy. Name unknown.
void CleanupQueue_PostCleanup_BSUniqueBehaviorServer()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_CleanupQueue_PostCleanup_BSUniqueBehaviorServer

// @f4 0x142bfc9b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer
