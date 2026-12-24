// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dbc050
namespace ns_BSTScatterTableBase_GetAtImpl_BSHavok {
uint64_t BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint64_t, uint64_t, uint32_t);
uint64_t BSTScatterTableKernel_GetAt_BSHavok(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_GetAtImpl_BSHavok(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1018);
    const uint64_t callResult2 = BSTScatterTableKernel_GetAt_BSHavok(arg1, value4, value3, arg2, arg3);
    return callResult2;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSHavok

// @f4 0x141dbc0b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSHavok {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSHavok(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSHavok

// @f4 0x141dbc100
namespace ns_BSTScatterTableDefaultHashPolicy_BSThread_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSThread_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSThread_Hash

// @f4 0x141dbc170
namespace ns_BSTSingletonSDM_InitSDM_BSHavok {
extern unsigned char BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_354;
void* HavokThreadMemorySink_ctor(void*);

void BSTSingletonSDM_InitSDM_BSHavok()
{
    if (BSTSingletonSDMBase_pinstanceS_354 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_354 = HavokThreadMemorySink_ctor(BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSHavok

// @f4 0x141dbc1a0
namespace ns_BSTSingletonSDMBase_InitSDM_BSHavok {
extern unsigned char BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_354;
void* HavokThreadMemorySink_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSHavok()
{
    if (BSTSingletonSDMBase_pinstanceS_354 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_354 = HavokThreadMemorySink_ctor(BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSHavok

// @f4 0x141dbc1f0
namespace ns_BSTSingletonSDM_KillSDM_BSHavok {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_354;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSHavok() {
    if (BSTSingletonSDMBase_pinstanceS_354) {
        BSTSingletonSDMBase_pinstanceS_354->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_354 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSHavok

// @f4 0x141dbc220
namespace ns_BSTSingletonSDMBase_KillSDM_BSHavok {
// `anonymous_namespace'::HavokThreadMemorySink: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_HavokThreadMemorySink {
public:
    virtual ~Anonymous_namespace_HavokThreadMemorySink();
};

extern Anonymous_namespace_HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_354_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::HavokThreadMemorySink>>>
struct Anonymous_namespace_HavokThreadMemorySinkSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_HavokThreadMemorySinkSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_354_global) {
        BSTSingletonSDMBase_pinstanceS_354_global->~Anonymous_namespace_HavokThreadMemorySink();
        BSTSingletonSDMBase_pinstanceS_354_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSHavok

// @f4 0x141dbc250
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSHavok {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSHavok()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSHavok

// @f4 0x141dbc650
namespace ns_BSTScatterTableBase_Rehash_BSHavok {
struct BSTScatterTableBase_Rehash_BSHavok_Bucket {
    void* key;
    void* unknown8;
    void* unknown10;
    void* used;
};

struct BSTScatterTableBase_Rehash_BSHavok_Table {
    uint32_t unknown0;
    uint32_t capacity;
    uint32_t unknown8;
    uint32_t unknownC;
    char unknown10[8];
    BSTScatterTableBase_Rehash_BSHavok_Bucket inlineBuckets[0x80];
    BSTScatterTableBase_Rehash_BSHavok_Bucket* buckets;

    void BSTScatterTableBase_Rehash_BSHavok();
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int seed);
void BSTScatterTableKernel_SetAt_BSHavok_2(BSTScatterTableBase_Rehash_BSHavok_Table* table, BSTScatterTableBase_Rehash_BSHavok_Bucket* buckets, uint32_t hash, BSTScatterTableBase_Rehash_BSHavok_Bucket* source);

// Doubles the bucket count (starting at 128, in the inline storage) and reinserts every used entry of the old buckets.
void BSTScatterTableBase_Rehash_BSHavok_Table::BSTScatterTableBase_Rehash_BSHavok()
{
    uint32_t oldCount = capacity;
    BSTScatterTableBase_Rehash_BSHavok_Bucket* old = buckets;
    uint32_t newCount = oldCount ? oldCount * 2 : 0x80;
    BSTScatterTableBase_Rehash_BSHavok_Bucket* fresh = inlineBuckets;
    capacity = newCount;
    unknown8 = newCount;
    buckets = fresh;
    unknownC = newCount;
    if (fresh && newCount) {
        uint32_t remaining = newCount;
        do {
            fresh->used = 0;
            fresh++;
            remaining--;
        } while (remaining);
    }
    if (old && oldCount) {
        uint32_t remaining = oldCount;
        do {
            remaining--;
            if (old->used) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, old->key, 0);
                BSTScatterTableKernel_SetAt_BSHavok_2(this, buckets, hash, old);
            }
            old++;
        } while (remaining);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSHavok

// @f4 0x141dbc700
namespace ns_BSTSmartPointerIntrusiveRefCount_bhkThreadMemoryRouter_Release {
class MemoryManager;

struct ReferencedResourceStorag {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void bhkThreadMemoryRouter_dtor(ReferencedResourceStorag* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorag* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        bhkThreadMemoryRouter_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_bhkThreadMemoryRouter_Release

// @f4 0x141dbc750
namespace ns_BSTHashMapBase_RemoveAt_BSHavok {
struct Sub
{
    char pad00[0x1018];
    void* table;   // 0x1018
};

class Owner
{
public:
    void* BSTHashMapBase_RemoveAt_BSHavok(void** key, void* value);

    char pad00[8];
    Sub sub;   // 0x08
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, void* key, int flag);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(Sub* self, void* table, uint32_t hash, void** key, void** value);

void* Owner::BSTHashMapBase_RemoveAt_BSHavok(void** key, void* value)
{
    Sub* s = &sub;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    void* v = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(s, s->table, hash, key, &v);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSHavok

// @f4 0x141dbc7b0
namespace ns_BSTScatterTableKernel_RemoveAt_BSHavok {
// src: PDB 1.10.155
struct AlwaysMatchExtractValueFunctor {
    void* value;
    AlwaysMatchExtractValueFunctor(void* v) : value(v) {}
};

__int64 BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(void* self, void* apTable, unsigned int auiHashValue, void* aKey, AlwaysMatchExtractValueFunctor& functor);

// BSTScatterTableKernel<...>::RemoveAt // src: PDB 1.10.155
__int64 BSTScatterTableKernel_RemoveAt_BSHavok(void* self, void* apTable, unsigned int auiHashValue, void* aKey, void* aValue)
{
    return BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(self, apTable, auiHashValue, aKey, AlwaysMatchExtractValueFunctor(aValue));
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSHavok

// @f4 0x141dbc7e0
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSHavok {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint64_t, uint64_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_RemoveAtImpl_BSHavok(int64_t argument1,uint64_t *argument2,uint64_t argument3)

{

  uint32_t auStackX_8 [2];

  uint64_t uStackX_18;

  BSCRC32_GenerateCRC_u_int_u_int64_u_int((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  uStackX_18 = argument3;

  BSTScatterTableKernel_ConditionalRemoveAt_BSHavok((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x1018)),(uint64_t)(auStackX_8[0]),(uint64_t)(argument2),(uint64_t)(&uStackX_18));

  return;

}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSHavok

// @f4 0x141dbc840
namespace ns_BSTTuple_Set {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

void BSTSmartPointer_operator_assign_BSHavok();

void BSTTuple_Set(Object* apThis, Arg1* apArg1)
{
	BSTSmartPointer_operator_assign_BSHavok();
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace ns_BSTTuple_Set

// @f4 0x141dbc880
namespace ns_BSTScatterTableKernel_SetAt_BSHavok_2 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSHavok_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSHavok_2

// @f4 0x141dbca20
namespace ns_BSTScatterTableBase_SetAtImpl_BSHavok_2 {
struct BSThread;
struct bhkThreadMemoryRouter;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
struct BSTSmartPointer
{
    T* ptr;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T, class V, class S> struct BSTScatterTableEntry;
template <class T, class V, int N, class H> struct BSTStaticHashMapBase;

struct NoOpPreviousValueFunctor
{
    char unused;
};

struct BSThreadValue
{
    BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount> router;
    uint32_t index;
};

struct ScatterTableTraits
{
    const BSThread* key;
    BSThreadValue value;
    BSTScatterTableDefaultKVStorage* storage;
    BSTScatterTableDefaultHashPolicy<const BSThread*>* hashPolicy;
};

struct ScatterTableAllocator
{
    BSTScatterTableEntry<const BSThread*, BSThreadValue, BSTScatterTableDefaultKVStorage>* entry;
};

struct ScatterTableKernel
{
    char pad00[0x1018];
    void* entries;
};

struct ScatterTableBase
{
    char pad00[0x1018];
    void* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSHavok(ScatterTableKernel* table, void* entries, uint32_t hash,
                          const BSThread* const* key, const BSThreadValue* value,
                          NoOpPreviousValueFunctor* functor);
extern void BSTScatterTableBase_Rehash_BSHavok(ScatterTableBase* table);

template <class Traits, int Capacity>
struct BSTScatterTableBase
{
    bool SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue);
};

// src: PC_PDB_2019 0x141dbca20
bool BSTScatterTableBase<ScatterTableTraits, 128>::SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue)
{
    uint32_t hashOut;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashOut, aKey, 0);
    uint32_t hash = hashOut;
    NoOpPreviousValueFunctor functor;
    bool inserted = BSTScatterTableKernel_SetAt_BSHavok(reinterpret_cast<ScatterTableKernel*>(this),
                                  reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                  hash, &aKey, &aValue, &functor);
    while (!inserted) {
        BSTScatterTableBase_Rehash_BSHavok(reinterpret_cast<ScatterTableBase*>(this));
        inserted = BSTScatterTableKernel_SetAt_BSHavok(reinterpret_cast<ScatterTableKernel*>(this),
                                 reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                 hash, &aKey, &aValue, &functor);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSHavok_2

// @f4 0x141dbcac0
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSHavok {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Assigns the source to the object's member at +0x8 (BSTSmartPointer_operator_assign_BSHavok plus its 32-bit value at +0x8), unless it is that
// member already.
void BSTScatterTableDefaultKVStorage_SetValue_BSHavok(char* object, const char* source)
{
    char* member = object + 8;
    if (source != member) {
        BSTSmartPointer_operator_assign_BSHavok(member, source);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSHavok

// @f4 0x141dbcaf0
namespace ns_BSTScatterTableEntry_SetValue_BSHavok {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Copies the source into the object's member at +0x8 (BSTSmartPointer_operator_assign_BSHavok and the 32-bit value at +0x8), unless it is that
// member already.
void BSTScatterTableEntry_SetValue_BSHavok(char* object, const char* source)
{
    char* member = object + 8;
    if (source != member) {
        BSTSmartPointer_operator_assign_BSHavok(member, source);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSHavok
