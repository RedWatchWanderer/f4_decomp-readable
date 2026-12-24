// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"

// @f4 0x140056dc0
namespace ns_BGSConveyorBelt_ContainsConveyorBelt {
extern "C" void* BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d);
extern "C" char ConveyorBeltsNodeNameSC;
bool BGSConveyorBelt_ContainsConveyorBelt(void* a)
{
    void* r = BSUtilities_GetObjectByName(a, &ConveyorBeltsNodeNameSC, true, true);
    return r != nullptr;
}
}   // namespace ns_BGSConveyorBelt_ContainsConveyorBelt

// @f4 0x140056df0
namespace ns_BGSConveyorBelt_Add_NiAVObject {
class BSFixedString { public: const char* p; };
class NiAVObject { public: char unk00[0x60]; float tx, ty, tz; };
class hkVector4f { public: __m128 v; };
class InitActionI;
class ExtraInitActions
{
public:
    static ExtraInitActions* GetOrCreate(TESObjectREFR& r);
    InitActionI* Find(unsigned int id) const;
};
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b); };
extern BSFixedString ConveyorBeltsNodeNameSC;
extern BSFixedString ConveyorBeltVelocityNodeNameSC;
extern float fBS2HkScaleSC_BGSConveyorBelt;
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
namespace BGSConveyorBelt
{
enum Errors { E0 };
Errors Add(TESObjectREFR& r, const BSFixedString& n, const hkVector4f& v, bool a, bool b);
// src: PC_PDB_2019 0x140056df0
Errors Add(TESObjectREFR& arReference, NiAVObject& ar3d)
{
    NiAVObject* belt = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltsNodeNameSC, true, true);
    NiAVObject* dir = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltVelocityNodeNameSC, true, true);
    if (belt)
    {
        hkVector4f linVel; linVel.v = _mm_load_ps((const float*)&g_vectorfConstants_2_m128_f32_0);
        if (dir)
        {
            float* f = (float*)&linVel;
            f[0] = fBS2HkScaleSC_BGSConveyorBelt * dir->tx;
            f[1] = fBS2HkScaleSC_BGSConveyorBelt * dir->ty;
            f[2] = fBS2HkScaleSC_BGSConveyorBelt * dir->tz;
            f[3] = 0.0f;
        }
        if (!ExtraInitActions::GetOrCreate(arReference)->Find(2))
            return Add(arReference, ConveyorBeltsNodeNameSC, linVel, true, false);
    }
    return (Errors)0;
}
}
}   // namespace ns_BGSConveyorBelt_Add_NiAVObject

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
namespace ns_BGSConveyorBelt_lambda_378a527e_operator_call {
bool BGSConveyorBelt_lambda_378a527e_operator_call(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[1])(b, *a);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_378a527e_operator_call

// @f4 0x140057500
namespace ns_BGSConveyorBelt_lambda_583494ea_operator_call {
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
bool BGSConveyorBelt_lambda_583494ea_operator_call(ObjectHolder* holder, Visitor* visitor)
{
    visitor->Visit(holder->object);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_583494ea_operator_call

// @f4 0x140057530
namespace ns_BGSConveyorBelt_lambda_352a25d8_operator_call {
bool BGSConveyorBelt_lambda_352a25d8_operator_call(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[5])(b, *a);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_352a25d8_operator_call

// @f4 0x1400577d0
namespace ns_BGSConveyorBelt_lambda_9ecf11c3_operator_call {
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

int BGSConveyorBelt_lambda_9ecf11c3_operator_call(Ctx* ctx, Arg* arg)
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
}   // namespace ns_BGSConveyorBelt_lambda_9ecf11c3_operator_call

// @f4 0x140057890
namespace ns_BGSConveyorBelt_lambda_1365669b_operator_call {
uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);
uint64_t BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t BGSConveyorBelt_lambda_1365669b_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = bhkNPCollisionObject_AccessWorld(arg2);
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(value2, callResult1, arg2, 0);
    return 0;
}
}   // namespace ns_BGSConveyorBelt_lambda_1365669b_operator_call

// @f4 0x140057a30
namespace ns_BGSConveyorBelt_lambda_36ad8108_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConveyorBelt_lambda_36ad8108_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_lambda_36ad8108_operator_call

// @f4 0x140057ab0
namespace ns_BGSConveyorBelt_lambda_9d2ebbad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConveyorBelt_lambda_9d2ebbad_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_lambda_9d2ebbad_operator_call

// @f4 0x140057b40
namespace ns_BGSConveyorBelt_lambda_d1f26e28_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConveyorBelt_lambda_d1f26e28_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_d1f26e28_operator_call

// @f4 0x140057b90
namespace ns_BGSConveyorBelt_lambda_d1f26e28_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConveyorBelt_lambda_d1f26e28_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_d1f26e28_helper_func_cdecl

// @f4 0x140057c10
namespace ns_BGSConveyorBelt_lambda_92d99a07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSConveyorBelt_lambda_92d99a07_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_92d99a07_operator_call

// @f4 0x140057c30
namespace ns_BGSConveyorBelt_lambda_92d99a07_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSConveyorBelt_lambda_92d99a07_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_92d99a07_helper_func_cdecl

// @f4 0x140057c60
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_InitActionI(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_InitActionI(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt

// @f4 0x140057dd0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt {
extern "C" void BSCRC32_GenerateCRC_2(int* out, uint32_t key, int zero);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(void* self, void* array, int value, void* a4, void* a5, void* a6);
extern "C" void BSTScatterTableBase_Rehash_InitActionI(void* self);

struct Owner {
    char pad00[8];
    uint32_t field08;
    char pad0c[0x18c];
    void* array;
};

bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt(Owner* self, uint32_t* name, void* a3, void* a4)
{
    int value;
    BSCRC32_GenerateCRC_2(&value, *name, 0);
    int parsed = value;
    bool found = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(self, self->array, parsed, name, a3, a4);
    while (!found) {
        BSTScatterTableBase_Rehash_InitActionI(self);
        found = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(self, self->array, parsed, name, a3, a4);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt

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

int BGSConveyorBelt_lambda_35216c8d_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSConveyorBelt_lambda_35216c8d_operator_call(context, child);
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

// @f4 0x140058030
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3 {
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

int BGSConveyorBelt_lambda_9ecf11c3_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSConveyorBelt_lambda_9ecf11c3_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3

// @f4 0x140058110
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda {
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

int BGSConveyorBelt_lambda_fc2cdbda_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSConveyorBelt_lambda_fc2cdbda_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda

// @f4 0x140058260
namespace ns_hknpThreadSafetyCheck_Accessor_1_ctor {
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void*);
struct S { void* field0; };
S* hknpThreadSafetyCheck_Accessor_1_ctor(S* self, void* p)
{
    self->field0 = p;
    hknpThreadSafetyCheck_acquireWriteAccess(p);
    return self;
}
}   // namespace ns_hknpThreadSafetyCheck_Accessor_1_ctor

// @f4 0x140058280
namespace ns_hknpThreadSafetyCheck_Accessor_0_ctor {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void*);
struct S { void* field0; };
S* hknpThreadSafetyCheck_Accessor_0_ctor(S* self, void* p)
{
    self->field0 = p;
    hknpThreadSafetyCheck_acquireReadAccess(p);
    return self;
}
}   // namespace ns_hknpThreadSafetyCheck_Accessor_0_ctor

// @f4 0x1400582a0
namespace ns_AutoRegisterCreator_ctor_BGSConveyorBelt {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterFactory_vftable_BGSConveyorBelt;
// vtable of AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterCreator_vftable_BGSConveyorBelt;

void* BSTSingletonImplicit_QInstance_InitActionI();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSConveyorBelt::ConveyorBelt, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSConveyorBelt;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(static_cast<char*>(BSTSingletonImplicit_QInstance_InitActionI()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSConveyorBelt;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSConveyorBelt

// @f4 0x1400582f0
namespace ns_AutoRegisterFactory_ctor_BGSConveyorBelt {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterFactory_vftable_BGSConveyorBelt;

void* BSTSingletonImplicit_QInstance_InitActionI();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSConveyorBelt;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(static_cast<char*>(BSTSingletonImplicit_QInstance_InitActionI()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSConveyorBelt

// @f4 0x140058430
namespace ns_BGSConveyorBelt_ConveyorBelt_ctor {
// src: PC_PDB_2019 0x140058430 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char BGSConveyorBelt_ConveyorBelt_vftable[];

extern __m128 xmm_00000000000000003f80000000000000;
void* BSFixedString_ctor(void* self);

namespace BGSConveyorBelt {
class ConveyorBelt
{
public:
    ConveyorBelt();

    void* vtable00;
    uint64_t unk08;   // 08
    struct { uint64_t unk00; } spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    uint8_t Target[0x8];   // 18 BSFixedString
    struct { __m128 unk00; } LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)BGSConveyorBelt_ConveyorBelt_vftable;
    spSurfVel.unk00 = 0;
    BSFixedString_ctor(&Target);
    (&LinVelLS.unk00)[0] = xmm_00000000000000003f80000000000000;
    On = false;
    Reverse = false;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_ctor

// @f4 0x140058490
namespace ns_bhkAutoWorldMark_ctor_hknpBSWorld {
uint64_t hknpBSWorld_markForWrite(uint64_t);
uint64_t hknpBSWorld_markForRead(uint64_t);

extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

uint64_t bhkAutoWorldMark_ctor_hknpBSWorld(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg3);
    const uint8_t value411 = bhkAutoWorldMark_UseEmptyMarks;
    if (!(value411 != 0)) {
        if (!(arg2 == 0)) {
            if (!(static_cast<uint32_t>(arg3) != 0)) {
                hknpBSWorld_markForRead(arg2);
            } else {
                hknpBSWorld_markForWrite(arg2);
            }
        }
    } else {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 2;
    }
    return arg1;
}
}   // namespace ns_bhkAutoWorldMark_ctor_hknpBSWorld

// @f4 0x140058590
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_dtor

// @f4 0x140058610
namespace ns_BGSConveyorBelt_ConveyorBelt_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};


extern unsigned char InitActionI_vftable[];
void* BSFixedString_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BGSConveyorBelt_ConveyorBelt_dtor(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&apArg1->m0)[0] = InitActionI_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
        return;
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_dtor

// @f4 0x1400586c0
namespace ns_bhkAutoWorldMark_dtor {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);
struct S { void* field0; uint32_t field8; };
void bhkAutoWorldMark_dtor(S* self)
{
    void* p = self->field0;
    if (p) {
        if (self->field8 == 0) hknpBSWorld_unmarkForRead(p);
        else hknpBSWorld_unmarkForWrite(p);
        self->field0 = nullptr;
        self->field8 = 2;
    }
}
}   // namespace ns_bhkAutoWorldMark_dtor

// @f4 0x140058710
namespace ns_BGSConveyorBelt_ConveyorBelt_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSConveyorBelt_ConveyorBelt_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_operator_new

// @f4 0x140058760
namespace ns_hknpLinearSurfaceVelocity_operator_new_BGSConveyorBelt {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpLinearSurfaceVelocity_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpLinearSurfaceVelocity_operator_new_BGSConveyorBelt

// @f4 0x140058790
namespace ns_BGSConveyorBelt_ConveyorBelt_operator_delete {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag set.
void FreeAlignedAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, true);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_operator_delete

// @f4 0x1400587e0
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_operator_assign {
struct RefObj {
    void** vt;
    volatile long ref;
};

struct Holder {
    RefObj* ptr;
};

void hkRefPtr_hknpLinearSurfaceVelocity_operator_assign(Holder* self, RefObj* obj)
{
    if (obj && *(uint16_t*)((char*)obj + 0xa) != 0) {
        long old, nv;
        for (;;) {
            old = obj->ref;
            nv = (long)(((((uint32_t)old + 1u) ^ (uint32_t)old) & 0xffffu) ^ (uint32_t)old);
            if (_InterlockedCompareExchange(&obj->ref, nv, old) == old)
                break;
        }
    }
    RefObj* old = self->ptr;
    if (old && *(uint16_t*)((char*)old + 0xa) != 0) {
        long o, nv;
        for (;;) {
            o = old->ref;
            nv = (long)(((((uint32_t)o - 1u) ^ (uint32_t)o) & 0xffffu) ^ (uint32_t)o);
            if (_InterlockedCompareExchange(&old->ref, nv, o) == o)
                break;
        }
        if ((uint16_t)nv == 0) {
            void** vt = old->vt;
            ((void(*)(RefObj*))vt[3])(old);
        }
    }
    self->ptr = obj;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_operator_assign

// @f4 0x1400588f0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058940
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt {
class InitActionI;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct ConveyorBeltActionRegistrar : IBSTCreator<InitActionI>
{
    ConveyorBeltActionRegistrar* AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ConveyorBeltActionRegistrar* ConveyorBeltActionRegistrar::AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt(uint32_t deletionFlags)
{
    IBSTCreator<InitActionI>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSConveyorBelt

// @f4 0x140058990
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSConveyorBelt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* BSTDerivedCreator_scalar_deleting_dtor_BGSConveyorBelt(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSConveyorBelt
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400589e0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_IBSTCreator_InitActionI_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* IBSTCreator_InitActionI_scalar_deleting_dtor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_InitActionI_scalar_deleting_dtor
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140058a30
namespace ns_BGSConveyorBelt_ConveyorBelt_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSConveyorBelt_ConveyorBelt_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSConveyorBelt_ConveyorBelt_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSConveyorBelt_ConveyorBelt_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_scalar_deleting_dtor

// @f4 0x140058a90
namespace ns_InitActionI_scalar_deleting_dtor {
// InitActionI_scalar_deleting_dtor: InitActionI, virtual function slot 0 (the deleting destructor). Deletes the
// owned action, then returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class OwnedAction
{
public:
    virtual ~OwnedAction();
};

class InitActionI
{
public:
    virtual ~InitActionI()
    {
        delete action;
    }

    InitActionI* InitActionI_scalar_deleting_dtor(unsigned int a_flags);

    OwnedAction* action;
};

InitActionI* InitActionI::InitActionI_scalar_deleting_dtor(unsigned int a_flags)
{
    this->InitActionI::~InitActionI();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_InitActionI_scalar_deleting_dtor

// @f4 0x140058bd0
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy(void*, InitActionI* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x140058bf0
namespace ns_NiAVObject_GetCollisionObject {
// An object holding a pointer member at offset 0x100.
struct Object {
    uint8_t unk000[0x100];
    void* unk100;

    void* NiAVObject_GetCollisionObject();
};

// Returns the pointer stored at 0x100.
void* Object::NiAVObject_GetCollisionObject()
{
    return unk100;
}
}   // namespace ns_NiAVObject_GetCollisionObject

// @f4 0x140058c00
namespace ns_LOADED_REF_DATA_GetFlag {
struct Obj {
    char pad[0x20];
    uint16_t flags;
};

bool LOADED_REF_DATA_GetFlag(const Obj* self, uint32_t mask)
{
    return (mask & self->flags) != 0;
}
}   // namespace ns_LOADED_REF_DATA_GetFlag

// @f4 0x140058c10
namespace ns_TESObjectREFR_GetLoadedDataFlag {
struct Sub58c10 {
    char pad[0x20];
    uint16_t flags;
};
struct T58c10 {
    char pad[0xf0];
    Sub58c10* sub;
};

bool TESObjectREFR_GetLoadedDataFlag(T58c10* self, uint32_t mask) {
    Sub58c10* s = self->sub;
    bool result = false;
    if (s)
        result = (mask & s->flags) != 0;
    return result;
}
}   // namespace ns_TESObjectREFR_GetLoadedDataFlag

// @f4 0x140058c30
namespace ns_NiAVObject_GetLocalTransform {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* NiAVObject_GetLocalTransform(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_NiAVObject_GetLocalTransform

// @f4 0x140058c40
namespace ns_BSTScatterTableKernel_GetNewEntry_InitActionI {
// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<InitActionI>*: the counts of a hash table.
struct UintIBSTCreatorInitActionIEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableKernel_GetNewEntry_InitActionI(UintIBSTCreatorInitActionIEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntryKernel::BSTScatterTableKernel_GetNewEntry_InitActionI(UintIBSTCreatorInitActionIEntry* entries)
{
    UintIBSTCreatorInitActionIEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_InitActionI

// @f4 0x140058cb0
namespace ns_BGSConveyorBelt_ConveyorBelt_GetType {
// BGSConveyorBelt_ConveyorBelt_GetType: returns the constant 2.
// src: reasoned â€” immediate-return shape.
int BGSConveyorBelt_ConveyorBelt_GetType(void* self) { return 2; }
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_GetType

// @f4 0x140058cc0
namespace ns_InitActionI_GetType {
class InitActionI {
public:
    uint32_t GetType() const;
};

uint32_t InitActionI::GetType() const
{
    return 0;
}
}   // namespace ns_InitActionI_GetType

// @f4 0x140058cd0
namespace ns_BSTScatterTableKernel_HashToEntry_InitActionI {
struct T58cd0 {
    char pad[4];
    uint32_t count;
};

void* BSTScatterTableKernel_HashToEntry_InitActionI(T58cd0* self, void* base, uint32_t arg) {
    uint64_t idx = (uint64_t)(self->count - 1) & (uint64_t)arg;
    return (char*)base + idx * 24;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_InitActionI

// @f4 0x140058cf0
namespace ns_BSTScatterTableKernel_InitializeTable_InitActionI {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_InitActionI(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_InitActionI

// @f4 0x140058d10
namespace ns_BGSConveyorBelt_ConveyorBelt_LoadGame {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class ExtraInitActions;

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);   // slot 2

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions
{
public:
    InitActionI* Find(uint32_t type) const;
    bool Remove(InitActionI* action);

    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSConveyorBelt
{
    // src: PC_PDB_2019 (BGSConveyorBelt::ConveyorBelt)
    class ConveyorBelt : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        void* spSurfVel;        // 10
        BSFixedString Target;   // 18
        hkVector4f LinVelLS;    // 20
        bool On;                // 30
        bool Reverse;           // 31
    };
}

// src: PC_PDB_2019 0x140058d10
void BGSConveyorBelt::ConveyorBelt::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    while (InitActionI* action = arActions.Find(2))
        arActions.Remove(action);
    apLoadGameBuffer->LoadStringA(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    LinVelLS.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&On, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&Reverse, 1, 1);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_LoadGame

// @f4 0x140058e20
namespace ns_InitActionI_LoadGame {
// Does nothing (an empty override or callback).
void InitActionI_LoadGame()
{
}
}   // namespace ns_InitActionI_LoadGame

// @f4 0x140058e30
namespace ns_bhkAutoWorldMark_MarkWorld {
void hknpBSWorld_markForRead(void* p);
void hknpBSWorld_markForWrite(void* p);

struct T58e30 {
    void* ptr;
    uint32_t flag;
};

void bhkAutoWorldMark_MarkWorld(T58e30* self) {
    void* p = self->ptr;
    if (!p)
        return;
    if (self->flag == 0)
        return hknpBSWorld_markForRead(p);
    return hknpBSWorld_markForWrite(p);
}
}   // namespace ns_bhkAutoWorldMark_MarkWorld

// @f4 0x140058e50
namespace ns_BGSConveyorBelt_ConveyorBelt_OnDetach {
// addr: 0x140058e50
// src: public PC_PDB_2019 0x140058e50

class LocalBSFixedString {
public:
    void* pData;
};

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    volatile long m_refCount;  // 0x08
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spNode(0), unk08(-1) {}
    ~BSFlattenedBoneRef() throw()
    {
        NiAVObject* pObject = spNode;
        if (pObject && _InterlockedDecrement(&pObject->m_refCount) == 0)
            pObject->DeleteThis();
    }

    NiAVObject* spNode;  // 0x00
    int unk08;                     // 0x08
};

class TESObjectREFR {
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual NiAVObject* Get3D() throw();
};

class ConveyorBelt {
public:
    unsigned int BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR& arReference);
    virtual void unk00();
    virtual void unk08();
    void* unk08_pad;                       // 0x08
    void* spSurfVel;                       // 0x10
    LocalBSFixedString Target;        // 0x18
    __m128 LinVelLS;                       // 0x20
    bool On;                               // 0x30
    bool Reverse;                          // 0x31
};

struct CollisionFunctor {
    ConveyorBelt* pBelt;
    unsigned int* pResult;

    CollisionFunctor(ConveyorBelt* apBelt, unsigned int* apResult)
        : pBelt(apBelt), pResult(apResult) {}
    void operator()(NiAVObject* apObject) const;
};

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject* apRoot, LocalBSFixedString const& arName, BSFlattenedBoneRef& arRef) throw();
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(NiAVObject* apRoot, CollisionFunctor& arFunctor) throw();

unsigned int ConveyorBelt::BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR& arReference)
{
    unsigned int res = 5;
    if (spSurfVel)
    {
        NiAVObject* pRoot = arReference.Get3D();
        if (pRoot)
        {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree_GetBoneByName(pRoot, Target, refData))
            {
                CollisionFunctor functor(this, &res);
                BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(refData.spNode, functor);
            }
            else
            {
                res = 2;
            }
        }
        else
        {
            res = 1;
        }
    }
    return res;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_OnDetach

// @f4 0x140058f10
namespace ns_BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame {
struct SubData {
    uint8_t pad0[0x20];
    uint8_t flags;
};

struct Target {
    uint8_t pad0[0xf0];
    SubData* subData;
};

class Handler {
public:
    virtual void VFunc0();
    virtual void Process(Target* target);
};

static inline bool HasFlag(Target* target)
{
    SubData* sub = target->subData;
    if (sub) {
        return sub->flags & 1;
    }
    return false;
}

void BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame(Handler* handler, Target* target)
{
    if (HasFlag(target)) {
        handler->Process(target);
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame

// @f4 0x140059010
namespace ns_BSTFactoryManager_RegisterFactory_InitActionI {
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::RegisterFactory  // src: PDB 1.10.155

struct BSTFactoryManagerInitAction // src: PDB 1.10.155
{
    char header[8];
    char factories; // scatter table begins at offset 8  // src: PDB 1.10.155
};

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
extern void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(void* aTable, const unsigned int* aKey, const void** aCreator);

char BSTFactoryManager_RegisterFactory_InitActionI(BSTFactoryManagerInitAction* aThis, const unsigned int* arName, const void* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(&aThis->factories, arName, &apFactory);
    return 1;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_InitActionI

// @f4 0x140059030
namespace ns_BSTScatterTableBase_Rehash_InitActionI {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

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

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2(ScatterEntry* table, uint32_t hash, const ScatterEntry& entry);
    void BSTScatterTableBase_Rehash_InitActionI();
};

// Rebuilds the table in its buffer at the next capacity and re-inserts the old entries.
void FixedScatterTable::BSTScatterTableBase_Rehash_InitActionI()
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
                BSCRC32_GenerateCRC_2(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2(entries, hash, *entry);
            }
            ++entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_InitActionI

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
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_InitActionI(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_InitActionI(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2

// @f4 0x140059480
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem;
struct BSTScatterTableEntry;
struct NoOpPreviousValueFunctor {};

class LocalBSTScatterTableBase;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(LocalBSTScatterTableBase* self, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem* const& value, NoOpPreviousValueFunctor& functor);
extern void BSTScatterTableBase_Rehash_InitActionI(LocalBSTScatterTableBase* self);

class LocalBSTScatterTableBase {
public:
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(const uint32_t& aKey, RawMessageHandlerElem* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry* entries;
};

void LocalBSTScatterTableBase::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(const uint32_t& aKey, RawMessageHandlerElem* const& aValue)
{
    const uint32_t hash = CalculateHash(aKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash_InitActionI(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2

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
struct LocalHkStringPtr
{
    const char* m_stringAndFlag;

    ~LocalHkStringPtr() { hkStringPtr_dtor(); }

    // destructor body
    void hkStringPtr_dtor() throw();
};

// hknpMaterialId
struct LocalHknpMaterialId
{
    unsigned short m_value;
};

struct hknpSurfaceVelocity;

// hknpMaterial
struct LocalHknpMaterial
{
    LocalHkStringPtr m_name;                       // 0x00
    char pad08[0x28];
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    char pad38[0x18];

    LocalHknpMaterial(const LocalHknpMaterial& other) { hknpMaterial_ctor_2(other); }

    // copy constructor body
    void hknpMaterial_ctor_2(const LocalHknpMaterial& other) throw();
};

// hknpMaterialLibrary
struct LocalHknpMaterialLibrary
{
    char pad00[0x28];
    LocalHknpMaterial* m_entries;                  // 0x28

    LocalHknpMaterial& getEntry(LocalHknpMaterialId id) { return m_entries[id.m_value]; }

    // updateEntry
    void hknpMaterialLibrary_updateEntry(LocalHknpMaterialId id, const LocalHknpMaterial& material) throw();
};

// hknpThreadSafetyCheck
struct LocalHknpThreadSafetyCheck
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
struct LocalHknpBodyId
{
    LocalHknpBodyId() throw() {}
    unsigned int m_value;
};

// hknpCollisionFlags
struct LocalHknpCollisionFlags
{
    unsigned int m_value;
};

// hknpBody
struct LocalHknpBody
{
    char pad00[0x70];
    LocalHknpMaterialId m_materialId;              // 0x70
};

// scoped read access
struct hknpReadLock
{
    LocalHknpThreadSafetyCheck& m_check;

    hknpReadLock(LocalHknpThreadSafetyCheck& check) : m_check(check) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
    ~hknpReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
};

// hknpWorld::RebuildCachesMode
enum LocalRebuildCachesMode
{
    REBUILD_BROAD_PHASE_CACHES,
    DONT_REBUILD_CACHES
};

// hknpBSWorld
struct LocalHknpBSWorld
{
    char pad0[0x5c8];
    LocalHknpMaterialLibrary* m_materialLibrary;   // 0x5c8
    char pad1[0x690 - 0x5d0];
    LocalHknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    LocalHknpMaterialLibrary* getMaterialLibrary()
    {
        hknpReadLock lock(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    LocalHknpMaterialLibrary* accessMaterialLibrary()
    {
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireWriteAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireReadAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseReadAccess();
        LocalHknpMaterialLibrary* lib = m_materialLibrary;
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseWriteAccess();
        return lib;
    }

    // enableBodyFlags
    void hknpWorld_enableBodyFlags(LocalHknpBodyId id, LocalHknpCollisionFlags flags, LocalRebuildCachesMode mode) throw();
    // disableBodyFlags
    void hknpWorld_disableBodyFlags(LocalHknpBodyId id, LocalHknpCollisionFlags flags, LocalRebuildCachesMode mode) throw();
};

// bhkNPCollisionObject
struct LocalBhkNPCollisionObject
{
    // GetBody
    const LocalHknpBody* bhkNPCollisionObject_GetBody() const throw();
    // GetBodyId
    LocalHknpBodyId bhkNPCollisionObject_GetBodyId() const throw();
};

// BGSConveyorBelt::ConveyorBelt
struct LocalConveyorBelt
{
    // SetSurfaceVelocity
    void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(LocalHknpBSWorld& arWorld, const LocalBhkNPCollisionObject& arColObj, hknpSurfaceVelocity* apSurfaceVel);
};

void LocalConveyorBelt::BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(LocalHknpBSWorld& arWorld, const LocalBhkNPCollisionObject& arColObj, hknpSurfaceVelocity* apSurfaceVel)
{
    LocalHknpMaterialId id = arColObj.bhkNPCollisionObject_GetBody()->m_materialId;
    LocalHknpMaterial material(arWorld.getMaterialLibrary()->getEntry(id));
    material.m_surfaceVelocity = apSurfaceVel;
    arWorld.accessMaterialLibrary()->hknpMaterialLibrary_updateEntry(id, material);
    LocalHknpCollisionFlags flags;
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

struct LocalS { void* f0; int f8; };

void bhkAutoWorldMark_UnmarkWorld(LocalS* self)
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
struct LocalVT { char pad[0x18]; void (*dtor)(void*); };
struct Obj { LocalVT* vt; uint32_t ref; };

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

// @f4 0x1429a2a70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt

// @f4 0x1429a2a80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt

// @f4 0x1429a2a90
namespace ns_init_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC {
struct BSFixedString;
extern BSFixedString ConveyorBeltVelocityNodeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "ConveyorBeltVelocityNode" string and schedules its release.  src: STRING "ConveyorBeltVelocityNode"
int init_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC()
{
    BSFixedString_ctor_char(&ConveyorBeltVelocityNodeNameSC, "ConveyorBeltVelocityNode");
    return atexit_atonexit(atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC);
}
}   // namespace ns_init_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC

// @f4 0x1429a2ac0
namespace ns_init_BGSConveyorBelt_ConveyorBeltsNodeNameSC {
struct BSFixedString;
extern BSFixedString ConveyorBeltsNodeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "ConveyorBeltsNode" string and schedules its release.  src: STRING "ConveyorBeltsNode"
int init_BGSConveyorBelt_ConveyorBeltsNodeNameSC()
{
    BSFixedString_ctor_char(&ConveyorBeltsNodeNameSC, "ConveyorBeltsNode");
    return atexit_atonexit(atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC);
}
}   // namespace ns_init_BGSConveyorBelt_ConveyorBeltsNodeNameSC

// @f4 0x1429a2af0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt {
extern unsigned char EmptyIdentifierSC_BGSConveyorBelt[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSConveyorBelt, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt

// @f4 0x1429a2b00
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt {
extern float fHk2BSScaleSC_BGSConveyorBelt;
extern float fBS2HkScaleSC_BGSConveyorBelt;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt()
{
    fBS2HkScaleSC_BGSConveyorBelt = 1.0f / fHk2BSScaleSC_BGSConveyorBelt;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt

// @f4 0x1429a2b20
namespace ns_init_BGSConveyorBelt_registerConveyorBelt {
struct BSTScatterTable {
    uint8_t pad[0x198];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* BGSConveyorBelt_registerConveyorBelt;
    extern const uint32_t BGSConveyorBelt_ConveyorBelt_TypeC;
    extern const void* AutoRegisterCreator_vftable_BGSConveyorBelt[];
    void atexit_BGSConveyorBelt_registerConveyorBelt();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_InitActionI();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_InitActionI(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(table, table->entries, hh, keyRef, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_InitActionI(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2b20
int InitCreator() {
    {
        void* creator = &BGSConveyorBelt_registerConveyorBelt;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_InitActionI();
        InsertEntry(&mgr.table, 2, BGSConveyorBelt_ConveyorBelt_TypeC, creator);
        BGSConveyorBelt_registerConveyorBelt = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSConveyorBelt));
    }
    return atexit(atexit_BGSConveyorBelt_registerConveyorBelt);
}
}   // namespace ns_init_BGSConveyorBelt_registerConveyorBelt

// @f4 0x1429a2bf0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConveyorBelt {
extern "C" float fBS2HkScaleSC_BGSConveyorBelt;
extern "C" float vBS2HkScaleSC_BGSConveyorBelt;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSConveyorBelt;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSConveyorBelt;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSConveyorBelt()
{
    float v = fBS2HkScaleSC_BGSConveyorBelt;
    vBS2HkScaleSC_BGSConveyorBelt = v;
    vBS2HkScaleSC_m128_f32_1_BGSConveyorBelt = v;
    vBS2HkScaleSC_m128_f32_2_BGSConveyorBelt = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConveyorBelt

// @f4 0x1429a2c20
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConveyorBelt {
extern "C" float fHk2BSScaleSC_BGSConveyorBelt;
extern "C" float vHk2BSScaleSC_BGSConveyorBelt;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSConveyorBelt;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSConveyorBelt;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSConveyorBelt()
{
    float v = fHk2BSScaleSC_BGSConveyorBelt;
    vHk2BSScaleSC_BGSConveyorBelt = v;
    vHk2BSScaleSC_m128_f32_1_BGSConveyorBelt = v;
    vHk2BSScaleSC_m128_f32_2_BGSConveyorBelt = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConveyorBelt

// @f4 0x142b52990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt

// @f4 0x142b529a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt

// @f4 0x142b529b0
namespace ns_atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConveyorBeltVelocityNodeNameSC;
void BSFixedString_dtor(void *object);

void atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC() { BSFixedString_dtor(&ConveyorBeltVelocityNodeNameSC); }
}   // namespace ns_atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC

// @f4 0x142b529c0
namespace ns_atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConveyorBeltsNodeNameSC;
void BSFixedString_dtor(void *object);

void atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC() { BSFixedString_dtor(&ConveyorBeltsNodeNameSC); }
}   // namespace ns_atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC

// @f4 0x142b529d0
namespace ns_atexit_BGSConveyorBelt_registerConveyorBelt {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_InitActionI_vftable;
extern void* BGSConveyorBelt_registerConveyorBelt;

void atexit_BGSConveyorBelt_registerConveyorBelt()
{
    BGSConveyorBelt_registerConveyorBelt = &IBSTCreator_InitActionI_vftable;
}
}   // namespace ns_atexit_BGSConveyorBelt_registerConveyorBelt
