// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x1400571a0
namespace ns_BGSConveyorBelt_GetLinVelLocalSpace {
struct ReadWriteLock
{
    uint32_t writer;
    uint32_t state;
};

struct ExtraDataList;
struct ExtraValueList;
struct ExtraValue;

struct AlignedExtraValue
{
    void** dispatch;
    ExtraValue* next;
    uint64_t valueType;
    uint64_t valueFlags;
    __m128 value;
};

struct LockedExtraData
{
    void** dispatch;

    ExtraDataList& GetList()
    {
        return *reinterpret_cast<ExtraDataList*>(reinterpret_cast<char*>(this) + sizeof(dispatch));
    }

    ReadWriteLock& GetLock()
    {
        const size_t lockOffset = 0x20;
        return *reinterpret_cast<ReadWriteLock*>(reinterpret_cast<char*>(this) + lockOffset);
    }
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
ExtraValueList* BaseExtraList_GetExtraData(ExtraDataList* extras, uint8_t type);
AlignedExtraValue* ExtraInitActions_Find(ExtraValueList* values, uint32_t type);

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct ObjectReference
{
    LockedExtraData* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<LockedExtraData* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }

    bool BGSConveyorBelt_GetLinVelLocalSpace(__m128& result) const;
};

bool ObjectReference::BGSConveyorBelt_GetLinVelLocalSpace(__m128& result) const
{
    LockedExtraData* extras = GetExtraData();
    ReadLockScope scope;
    scope.Enter(&extras->GetLock());
    ExtraValueList* values = BaseExtraList_GetExtraData(&extras->GetList(), 0x16);
    scope.Leave();

    if (values)
    {
        AlignedExtraValue* entry = ExtraInitActions_Find(values, 2);
        if (entry)
        {
            result = entry->value;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_GetLinVelLocalSpace

// @f4 0x140057230
namespace ns_BGSConveyorBelt_SetLinVelLocalSpace {
class BSExtraData;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;

// src: PC_PDB_2019, read-lock methods and policy.
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, extra-data lookup.
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();

private:
    BSExtraData* head;
    BSExtraData** tail;
    const void* presenceBits;
};

// src: reasoned names from the reference count, list lookup, and read lock.
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019, reference layout with opaque subobjects.
class TESObjectREFR
{
    std::aligned_storage<32, 8>::type form;
    std::aligned_storage<16, 8>::type handle;
    std::aligned_storage<8, 8>::type activeGraphEventSink;
    std::aligned_storage<8, 8>::type animationGraphEventSink;
    std::aligned_storage<8, 8>::type inventoryListEventSink;
    std::aligned_storage<8, 8>::type animationGraphManagerHolder;
    std::aligned_storage<8, 8>::type keywordForm;
    std::aligned_storage<8, 8>::type actorValueOwner;
    std::aligned_storage<88, 8>::type actorValueEventSource;
    TESObjectCELL* pParentCell;
    std::aligned_storage<48, 8>::type data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;

public:
    ExtraDataList* spExtraList;
};

// src: RTTI and reasoned names from the action chain and surface-velocity update.
class InitActionI
{
public:
    virtual ~InitActionI();

private:
    InitActionI* next;
};

class ExtraInitActions
{
public:
    InitActionI* Find(unsigned int type) const throw();
};

class hknpLinearSurfaceVelocity : public hkReferencedObject
{
    std::aligned_storage<32, 8>::type surfaceVelocitySettings;

public:
    hkVector4f linearVelocity;
};

namespace BGSConveyorBelt
{
    class ConveyorBelt : public InitActionI
    {
    public:
        hknpLinearSurfaceVelocity* surfaceVelocity;
        const void* nodeName;
        hkVector4f linearVelocityLS;
        bool startsEnabled;
        bool reversed;
    };

    enum
    {
        kExtraInitActions = 0x16,
        kConveyorBeltAction = 2
    };

    bool SetLinVelLocalSpace(TESObjectREFR& arReference, const hkVector4f& arLinearVelocityLS);
}

// src: PC_PDB_2019 0x140057230
bool BGSConveyorBelt::SetLinVelLocalSpace(
    TESObjectREFR& arReference, const hkVector4f& arLinearVelocityLS)
{
    ExtraDataList* extraList = arReference.spExtraList;
    ExtraInitActions* actions;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraList->lock);
        actions = reinterpret_cast<ExtraInitActions*>(extraList->extraData.GetExtraData(kExtraInitActions));
    }

    if (actions)
    {
        InitActionI* action = actions->Find(kConveyorBeltAction);
        if (!action)
            return false;

        ConveyorBelt& belt = static_cast<ConveyorBelt&>(*action);
        const hkVector4f linearVelocityLS = arLinearVelocityLS;
        belt.linearVelocityLS = linearVelocityLS;
        if (hknpLinearSurfaceVelocity* surfaceVelocity = belt.surfaceVelocity)
        {
            const hkVector4f& direction = belt.reversed
                ? hkVector4f::getConstant<HK_QUADREAL_MINUS1>()
                : hkVector4f::getConstant<HK_QUADREAL_1>();
            surfaceVelocity->linearVelocity.setMul(direction, linearVelocityLS);
        }
        return true;
    }

    return false;
}
}   // namespace ns_BGSConveyorBelt_SetLinVelLocalSpace

// @f4 0x1400572f0
namespace ns_BGSConveyorBelt_SetOn {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct ExtraOwner;

struct ExtraEntry
{
    void BGSConveyorBelt_ConveyorBelt_SetOn(ExtraOwner* owner, bool flag);
};

struct ExtraData
{
    ExtraEntry* ExtraInitActions_Find(uint32_t index);
};

struct ExtraList
{
    ExtraData* BaseExtraList_GetExtraData(uint8_t type);
};

struct ExtraContainer
{
    uint64_t unk00;
    ExtraList list;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

struct ExtraOwner
{
    ExtraContainer* GetContainer() const { return *reinterpret_cast<ExtraContainer* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool BGSConveyorBelt_SetOn(bool flag);
};

bool ExtraOwner::BGSConveyorBelt_SetOn(bool flag)
{
    ExtraContainer* container = GetContainer();
    ReadLockScope scope = { &container->lock };
    scope.lock->BSReadWriteLock_LockForRead();
    ExtraData* data = container->list.BaseExtraList_GetExtraData(0x16);
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    if (data)
    {
        ExtraEntry* entry = data->ExtraInitActions_Find(2);
        if (entry)
        {
            entry->BGSConveyorBelt_ConveyorBelt_SetOn(this, flag);
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_SetOn

// @f4 0x140057400
namespace ns_BGSConveyorBelt_SetReverse {
// BGSConveyorBelt::SetReverse  // src: PDB 1.10.155

struct ReadLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct ExtraDataRecord;

struct ExtraDataList
{
    ExtraDataRecord* first;
    void* lastLink;
    const uint8_t* presence;
};

struct LockedExtraData
{
    uint64_t reserved00;
    ExtraDataList list;
    ReadLock lock;
};

struct ObjectReference
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    LockedExtraData* extraData;
};

extern __m128 g_vectorfConstants_1_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);
ExtraDataRecord* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
__m128* ExtraInitActions_Find(ExtraDataRecord* extra, uint32_t propertyType);

struct ReadGuard
{
    ReadLock* lock;

    void Enter(ReadLock& readLock)
    {
        lock = &readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock != nullptr)
            BSReadWriteLock_UnlockRead(lock);
    }
};

bool BGSConveyorBelt_SetReverse(ObjectReference* reference, bool enabled)
{
    LockedExtraData* extraData = reference->extraData;
    ReadGuard guard;
    guard.Enter(extraData->lock);
    ExtraDataRecord* extra = BaseExtraList_GetExtraData(&extraData->list, 0x16);
    guard.Leave();

    if (extra != nullptr)
    {
        __m128* action = ExtraInitActions_Find(extra, 2);
        __m128* colorSource = action;
        if (action == nullptr)
            return false;

        if (action[3].m128_u8[1] != (uint8_t)enabled)
        {
            __m128* state = (__m128*)action[1].m128_u64[0];
            action[3].m128_i8[1] = enabled;
            if (state != nullptr)
            {
                const __m128* scale;
                if (enabled)
                    scale = &g_vectorfConstants_1_m128_f32_0;
                else
                    scale = &g_vectorfConstants_3_m128_f32_0;
                state[3] = _mm_mul_ps(colorSource[2], *scale);
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_SetReverse

// @f4 0x1400574d0
namespace ns_lambda_378a527e_operator_call {
bool lambda_378a527e_operator_call(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[1])(b, *a);
    return true;
}
}   // namespace ns_lambda_378a527e_operator_call

// @f4 0x140057500
namespace ns_lambda_583494ea_operator_call {
struct Visitor
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object);
};

struct ObjectHolder
{
    void* object;
};

// Hands the held object to the visitor; always reports success.
bool lambda_583494ea_operator_call(ObjectHolder* holder, Visitor* visitor)
{
    visitor->Visit(holder->object);
    return true;
}
}   // namespace ns_lambda_583494ea_operator_call

// @f4 0x140057530
namespace ns_lambda_352a25d8_operator_call {
bool lambda_352a25d8_operator_call(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[5])(b, *a);
    return true;
}
}   // namespace ns_lambda_352a25d8_operator_call

// @f4 0x1400577d0
namespace ns_lambda_9ecf11c3_operator_call {
class Shared
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct Holder
{
    char pad[0x10];
    Shared* ref;
};

struct Ctx
{
    Holder* holder;
    int* status;
};

struct Arg;
void* bhkNPCollisionObject_AccessWorld(Arg* arg);
void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(Holder* holder, void* obj, Arg* arg, int flag);

int lambda_9ecf11c3_operator_call(Ctx* ctx, Arg* arg)
{
    void* obj = bhkNPCollisionObject_AccessWorld(arg);
    if (obj)
    {
        BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(ctx->holder, obj, arg, 0);
        Holder* h = ctx->holder;
        Shared* r = h->ref;
        if (r)
            r->Release();
        h->ref = 0;
        *ctx->status = 0;
        return 0;
    }
    *ctx->status = 3;
    return 0;
}
}   // namespace ns_lambda_9ecf11c3_operator_call

// @f4 0x140057890
namespace ns_lambda_1365669b_operator_call {
uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);
uint64_t BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t lambda_1365669b_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = bhkNPCollisionObject_AccessWorld(arg2);
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(value2, callResult1, arg2, 0);
    return 0;
}
}   // namespace ns_lambda_1365669b_operator_call

// @f4 0x140057a30
namespace ns_lambda_36ad8108_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_36ad8108_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_36ad8108_operator_call

// @f4 0x140057ab0
namespace ns_lambda_9d2ebbad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9d2ebbad_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_9d2ebbad_operator_call

// @f4 0x140057b40
namespace ns_lambda_d1f26e28_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1f26e28_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_d1f26e28_operator_call

// @f4 0x140057b90
namespace ns_lambda_d1f26e28_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1f26e28_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_d1f26e28_helper_func_cdecl

// @f4 0x140057c10
namespace ns_lambda_92d99a07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_92d99a07_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_92d99a07_operator_call

// @f4 0x140057c30
namespace ns_lambda_92d99a07_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_92d99a07_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_92d99a07_helper_func_cdecl

// @f4 0x140057c60
namespace ns_BSTScatterTableKernel_SetAt_BGSConveyorBelt {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt_BGSConveyorBelt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConveyorBelt

// @f4 0x140057dd0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConveyorBelt {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* out, uint32_t key, int zero);
extern "C" bool BSTScatterTableKernel_SetAt_BGSConveyorBelt(void* self, void* array, int value, void* a4, void* a5, void* a6);
extern "C" void BSTScatterTableBase_Rehash_BGSConveyorBelt(void* self);

struct Owner {
    char pad00[8];
    uint32_t field08;
    char pad0c[0x18c];
    void* array;
};

bool BSTScatterTableBase_SetAtImpl_BGSConveyorBelt(Owner* self, uint32_t* name, void* a3, void* a4)
{
    int value;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&value, *name, 0);
    int parsed = value;
    bool found = BSTScatterTableKernel_SetAt_BGSConveyorBelt(self, self->array, parsed, name, a3, a4);
    while (!found) {
        BSTScatterTableBase_Rehash_BGSConveyorBelt(self);
        found = BSTScatterTableKernel_SetAt_BGSConveyorBelt(self, self->array, parsed, name, a3, a4);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConveyorBelt

// @f4 0x140057e70
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1365669b {
class hknpBSWorld;
class hknpSurfaceVelocity;
struct NiAVObject;
struct NiNode;

class bhkNPCollisionObject
{
};

struct NiCollisionObject
{
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown0A() = 0;
    virtual void Unknown0B() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown0D() = 0;
    virtual void Unknown0E() = 0;
    virtual void Unknown0F() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Unknown12() = 0;
    virtual void Unknown13() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown15() = 0;
    virtual void Unknown16() = 0;
    virtual void Unknown17() = 0;
    virtual void Unknown18() = 0;
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject() = 0;
};

struct NiAVObject
{
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual NiNode* IsNode_2() = 0;

    char pad08[0xF8];
    NiCollisionObject* m_spCollisionObject; // 0x100
    char pad108[0x18];
};

struct NiNode : NiAVObject
{
    char pad120[8];
    NiAVObject** m_pChildren;       // 0x128
    unsigned short m_usCapacity;    // 0x130
    unsigned short m_usSize;        // 0x132
};

namespace BGSConveyorBelt
{
    class ConveyorBelt
    {
    public:
        void SetSurfaceVelocity(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity);
    };
}

struct TraverseVisitor
{
    BGSConveyorBelt::ConveyorBelt* m_pBelt;

    void operator()(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity) const
    {
        m_pBelt->SetSurfaceVelocity(world, object, velocity);
    }
};

extern "C" hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* object);

enum BSVisitControl
{
    VisitContinue = 0,
    VisitStop = 1
};

BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(NiAVObject* apAVObject, const TraverseVisitor& visitor)
{
    unsigned int visited = 0;
    BSVisitControl control = VisitContinue;
    if (apAVObject != nullptr)
    {
        NiCollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision != nullptr && collision->IsbhkNPCollisionObject() != nullptr)
        {
            bhkNPCollisionObject* npObject = reinterpret_cast<bhkNPCollisionObject*>(collision);
            hknpBSWorld* world = bhkNPCollisionObject_AccessWorld(npObject);
            if (world != nullptr)
                visitor(*world, *npObject, nullptr);
        }

        NiNode* node = apAVObject->IsNode_2();
        if (node != nullptr)
        {
            unsigned int childCount = node->m_usSize;
            if (childCount != 0)
            {
                unsigned __int64 childIndex = 0;
                do
                {
                    if (control == VisitStop)
                        break;
                    NiAVObject* child = node->m_pChildren[childIndex];
                    control = BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(child, visitor);
                    ++visited;
                    ++childIndex;
                } while (visited < childCount);
            }
        }
    }
    return control;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1365669b

// @f4 0x140057f50
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_35216c8d_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_35216c8d_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d

// @f4 0x140059010
namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_InitActionI {
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory  // src: PDB 1.10.155

struct BSTFactoryManagerInitAction // src: PDB 1.10.155
{
    char header[8];
    char factories; // scatter table begins at offset 8  // src: PDB 1.10.155
};

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
extern void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(void* aTable, const unsigned int* aKey, const void** aCreator);

char BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_InitActionI(BSTFactoryManagerInitAction* aThis, const unsigned int* arName, const void* apFactory)
{
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(&aThis->factories, arName, &apFactory);
    return 1;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_InitActionI

// @f4 0x140059030
namespace ns_BSTScatterTableBase_Rehash_BGSConveyorBelt {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    uint32_t unk04;
    void* value;
    ScatterEntry* next;
};

// Scatter table with a fixed inline buffer of 16 entries.
struct FixedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    ScatterEntry storage[16];
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_BGSConveyorBelt_2(ScatterEntry* table, uint32_t hash, const ScatterEntry& entry);
    void BSTScatterTableBase_Rehash_BGSConveyorBelt();
};

// Rebuilds the table in its buffer at the next capacity and re-inserts the old entries.
void FixedScatterTable::BSTScatterTableBase_Rehash_BGSConveyorBelt()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 16;
    ScatterEntry* newEntries = storage;
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            --remaining;
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSConveyorBelt_2(entries, hash, *entry);
            }
            ++entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConveyorBelt

// @f4 0x1400591c0
namespace ns_BGSConveyorBelt_ConveyorBelt_SaveGame {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    template <int I>
    float getComponent() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I))); }
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;    // slot 3

    uint8_t pad08[0x10 - 0x08];
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x1400591c0
void BGSConveyorBelt::ConveyorBelt::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    InitActionI::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(Target.QString(), 0);
    float x = LinVelLS.getComponent<0>();
    float y = LinVelLS.getComponent<1>();
    float z = LinVelLS.getComponent<2>();
    float w = LinVelLS.getComponent<3>();
    apSaveGameBuffer->Write(x);
    apSaveGameBuffer->Write(y);
    apSaveGameBuffer->Write(z);
    apSaveGameBuffer->Write(w);
    apSaveGameBuffer->Write(On);
    apSaveGameBuffer->Write(Reverse);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_SaveGame

// @f4 0x140059330
namespace ns_BSTScatterTableKernel_SetAt_BGSConveyorBelt_2 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSConveyorBelt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConveyorBelt(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConveyorBelt_2

// @f4 0x140059480
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem;
struct BSTScatterTableEntry;
struct NoOpPreviousValueFunctor {};

class BSTScatterTableBase_140df2ed0;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_BGSConveyorBelt(BSTScatterTableBase_140df2ed0* self, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem* const& value, NoOpPreviousValueFunctor& functor);
extern void BSTScatterTableBase_Rehash_BGSConveyorBelt(BSTScatterTableBase_140df2ed0* self);

class BSTScatterTableBase_140df2ed0 {
public:
    void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(const uint32_t& aKey, RawMessageHandlerElem* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry* entries;
};

void BSTScatterTableBase_140df2ed0::BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI(const uint32_t& aKey, RawMessageHandlerElem* const& aValue)
{
    const uint32_t hash = CalculateHash(aKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BGSConveyorBelt(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash_BGSConveyorBelt(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_InitActionI

// @f4 0x140059550
namespace ns_BGSConveyorBelt_ConveyorBelt_SetOn {
struct RefCountedHandle
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct SmartPointer
{
    RefCountedHandle* ptr;
    int unk08;
};

struct SourceObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();
};

struct TargetObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t flag30;
};

bool BSFlattenedBoneTree_GetBoneByName(void* object, void* out, SmartPointer* result);
void BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(RefCountedHandle* handle, TargetObject** arg);

void BGSConveyorBelt_ConveyorBelt_SetOn(TargetObject* target, SourceObject* source, uint8_t value)
{
    if (target->flag30 == value)
        return;

    target->flag30 = value;

    if (target->unk10 == 0)
        return;

    void* found = source->unk460();
    if (found == 0)
        return;

    SmartPointer sp;
    sp.ptr = 0;
    sp.unk08 = -1;

    if (BSFlattenedBoneTree_GetBoneByName(found, &target->unk18, &sp))
    {
        TargetObject* arg = target;
        BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(sp.ptr, &arg);
    }

    RefCountedHandle* handle = sp.ptr;
    if (handle != 0)
    {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_SetOn

// @f4 0x140059620
namespace ns_BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity {
// addr: 0x140059620
// src: PC_PDB_2019 0x140059620
// src: public symbol name, PC_PDB_2019 0x140059620

// hkStringPtr
struct hkStringPtr_140059620
{
    const char* m_stringAndFlag;

    ~hkStringPtr_140059620() { hkStringPtr_dtor(); }

    // destructor body
    void hkStringPtr_dtor() throw();
};

// hknpMaterialId
struct hknpMaterialId_140059620
{
    unsigned short m_value;
};

struct hknpSurfaceVelocity;

// hknpMaterial
struct hknpMaterial_140059620
{
    hkStringPtr_140059620 m_name;                       // 0x00
    char pad08[0x28];
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    char pad38[0x18];

    hknpMaterial_140059620(const hknpMaterial_140059620& other) { hknpMaterial_ctor_hknpMaterial(other); }

    // copy constructor body
    void hknpMaterial_ctor_hknpMaterial(const hknpMaterial_140059620& other) throw();
};

// hknpMaterialLibrary
struct hknpMaterialLibrary_140059620
{
    char pad00[0x28];
    hknpMaterial_140059620* m_entries;                  // 0x28

    hknpMaterial_140059620& getEntry(hknpMaterialId_140059620 id) { return m_entries[id.m_value]; }

    // updateEntry
    void hknpMaterialLibrary_updateEntry(hknpMaterialId_140059620 id, const hknpMaterial_140059620& material) throw();
};

// hknpThreadSafetyCheck
struct hknpThreadSafetyCheck_140059620
{
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
    // acquireWriteAccess
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    // releaseWriteAccess
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
};

// hknpBodyId
struct hknpBodyId_140059620
{
    hknpBodyId_140059620() throw() {}
    unsigned int m_value;
};

// hknpCollisionFlags
struct hknpCollisionFlags_140059620
{
    unsigned int m_value;
};

// hknpBody
struct hknpBody_140059620
{
    char pad00[0x70];
    hknpMaterialId_140059620 m_materialId;              // 0x70
};

// scoped read access
struct hknpReadLock
{
    hknpThreadSafetyCheck_140059620& m_check;

    hknpReadLock(hknpThreadSafetyCheck_140059620& check) : m_check(check) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
    ~hknpReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
};

// hknpWorld::RebuildCachesMode
enum RebuildCachesMode_140059620
{
    REBUILD_BROAD_PHASE_CACHES,
    DONT_REBUILD_CACHES
};

// hknpBSWorld
struct hknpBSWorld_140059620
{
    char pad0[0x5c8];
    hknpMaterialLibrary_140059620* m_materialLibrary;   // 0x5c8
    char pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck_140059620 m_threadSafetyCheck; // 0x690

    hknpMaterialLibrary_140059620* getMaterialLibrary()
    {
        hknpReadLock lock(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    hknpMaterialLibrary_140059620* accessMaterialLibrary()
    {
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireWriteAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireReadAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseReadAccess();
        hknpMaterialLibrary_140059620* lib = m_materialLibrary;
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseWriteAccess();
        return lib;
    }

    // enableBodyFlags
    void hknpWorld_enableBodyFlags(hknpBodyId_140059620 id, hknpCollisionFlags_140059620 flags, RebuildCachesMode_140059620 mode) throw();
    // disableBodyFlags
    void hknpWorld_disableBodyFlags(hknpBodyId_140059620 id, hknpCollisionFlags_140059620 flags, RebuildCachesMode_140059620 mode) throw();
};

// bhkNPCollisionObject
struct bhkNPCollisionObject_140059620
{
    // GetBody
    const hknpBody_140059620* bhkNPCollisionObject_GetBody() const throw();
    // GetBodyId
    hknpBodyId_140059620 bhkNPCollisionObject_GetBodyId() const throw();
};

// BGSConveyorBelt::ConveyorBelt
struct ConveyorBelt_140059620
{
    // SetSurfaceVelocity
    void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(hknpBSWorld_140059620& arWorld, const bhkNPCollisionObject_140059620& arColObj, hknpSurfaceVelocity* apSurfaceVel);
};

void ConveyorBelt_140059620::BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(hknpBSWorld_140059620& arWorld, const bhkNPCollisionObject_140059620& arColObj, hknpSurfaceVelocity* apSurfaceVel)
{
    hknpMaterialId_140059620 id = arColObj.bhkNPCollisionObject_GetBody()->m_materialId;
    hknpMaterial_140059620 material(arWorld.getMaterialLibrary()->getEntry(id));
    material.m_surfaceVelocity = apSurfaceVel;
    arWorld.accessMaterialLibrary()->hknpMaterialLibrary_updateEntry(id, material);
    hknpCollisionFlags_140059620 flags;
    flags.m_value = 0x2000000;
    if (apSurfaceVel)
        arWorld.hknpWorld_enableBodyFlags(arColObj.bhkNPCollisionObject_GetBodyId(), flags, REBUILD_BROAD_PHASE_CACHES);
    else
        arWorld.hknpWorld_disableBodyFlags(arColObj.bhkNPCollisionObject_GetBodyId(), flags, REBUILD_BROAD_PHASE_CACHES);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity

// @f4 0x140059740
namespace ns_bhkAutoWorldMark_UnmarkWorld {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);

struct S_140059740 { void* f0; int f8; };

void bhkAutoWorldMark_UnmarkWorld(S_140059740* self)
{
    void* p = self->f0;
    if (!p)
        return;
    if (self->f8 == 0)
        hknpBSWorld_unmarkForRead(p);
    else
        hknpBSWorld_unmarkForWrite(p);
    self->f0 = 0;
    self->f8 = 2;
}
}   // namespace ns_bhkAutoWorldMark_UnmarkWorld

// @f4 0x140059780
namespace ns_hknpWorld_accessMaterialLibrary {
// The first sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct Sub {
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x5c8];
    void* m_pField5c8;   // +0x5c8
    uint8_t m_pad5d0[0xc0];
    Sub m_sub690;        // +0x690
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle {
    Sub* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* hknpWorld_accessMaterialLibrary(Self* self)
{
    SubHandle handle;
    handle.m_pSub = &self->m_sub690;

    hknpThreadSafetyCheck_acquireWriteAccess(handle.m_pSub);
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);

    void* r = self->m_pField5c8;

    hknpThreadSafetyCheck_releaseWriteAccess(handle.m_pSub);
    return r;
}
}   // namespace ns_hknpWorld_accessMaterialLibrary

// @f4 0x1400597d0
namespace ns_hkReferencedObject_addReference {
struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
};

void hkReferencedObject_addReference(Object* object)
{
    if (((object->unknown008 >> 16) & 0xFFFF) != 0)
    {
        _m_prefetchw(&object->unknown008);
        long* address = reinterpret_cast<long*>(&object->unknown008);
        uint32_t previous;
        uint32_t updated;
        do
        {
            previous = object->unknown008;
            updated = previous ^ ((previous ^ (previous + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(address, updated, previous) != static_cast<long>(previous));
    }
}
}   // namespace ns_hkReferencedObject_addReference

// @f4 0x140059800
namespace ns_hknpWorld_checkNotInSimulation {
extern "C" {
    void hknpThreadSafetyCheck_acquireReadAccess(void* p);
    void hknpThreadSafetyCheck_releaseReadAccess(void* p);
}

void hknpWorld_checkNotInSimulation(char* self)
{
    char* p = self + 0x690;
    hknpThreadSafetyCheck_acquireReadAccess(p);
    hknpThreadSafetyCheck_releaseReadAccess(p);
}
}   // namespace ns_hknpWorld_checkNotInSimulation

// @f4 0x140059840
namespace ns_hknpWorld_getMaterialLibrary {
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};

struct ReadAccessGuard {
  hknpThreadSafetyCheck* check;

  ReadAccessGuard(hknpThreadSafetyCheck* value) : check(value) {
    check->acquireReadAccess();
  }
  ~ReadAccessGuard() {
    check->releaseReadAccess();
  }
};

uint64_t hknpWorld_getMaterialLibrary(int64_t argument1)
{
  ReadAccessGuard guard((hknpThreadSafetyCheck*)(argument1 + 0x690));
  return *(uint64_t*)(argument1 + 0x5c8);
}
}   // namespace ns_hknpWorld_getMaterialLibrary

// @f4 0x140059890
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_setAndDontIncrementRefCount {
struct VT_140059890 { char pad[0x18]; void (*dtor)(void*); };
struct Obj { VT_140059890* vt; uint32_t ref; };

void hkRefPtr_hknpLinearSurfaceVelocity_setAndDontIncrementRefCount(Obj** self, Obj* p)
{
    Obj* old = *self;
    if (old && old != p && (uint16_t)(old->ref >> 16) != 0) {
        uint32_t o, n;
        do {
            o = old->ref;
            n = (o & 0xffff0000u) | ((o - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)&old->ref, n, o) != o);
        if ((uint16_t)n == 0)
            old->vt->dtor(old);
    }
    *self = p;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_setAndDontIncrementRefCount
