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
#include "shared/HkReferencedObject.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/PoolState.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/ScatterEntry.h"
#include "TESForm.h"
#include "shared/ReadWriteLock.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "MemoryManager.h"
#include "fields/hknpWorld.h"
#include "types/InitActionI.h"
#include "types/ExtraInitActions.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/LOADED_REF_DATA.h"
#include "types/bhkAutoWorldMark.h"
#include "enums/BSVisit.h"
#include "enums/BGSConveyorBelt.h"
#include "enums/EXTRA_DATA_TYPE.h"

// @f4 0x140056dc0  shared/havok/BGSConveyorBelt.cpp:427
namespace ns_BGSConveyorBelt_ContainsConveyorBelt {
extern "C" void* BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d);
extern "C" char ConveyorBeltsNodeNameSC;
bool BGSConveyorBelt_ContainsConveyorBelt(void* ar3d)
{
    void* r = BSUtilities_GetObjectByName(ar3d, &ConveyorBeltsNodeNameSC, true, true);
    return r != nullptr;
}
}   // namespace ns_BGSConveyorBelt_ContainsConveyorBelt

// @f4 0x140056df0  shared/havok/BGSConveyorBelt.cpp:449
namespace ns_BGSConveyorBelt_Add_NiAVObject {
class NiAVObject { public: char unk00[0x60]; float m_kLocal_m_Translate_x, m_kLocal_m_Translate_y, m_kLocal_m_Translate_z; };
class hkVector4f { public: __m128 v; };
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
    NiAVObject* pconveyor3d = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltsNodeNameSC, true, true);
    NiAVObject* pconveyorVelocity3d = BSUtilities::GetObjectByName(&ar3d, ConveyorBeltVelocityNodeNameSC, true, true);
    if (pconveyor3d)
    {
        hkVector4f linVel; linVel.v = _mm_load_ps((const float*)&g_vectorfConstants_2_m128_f32_0);
        if (pconveyorVelocity3d)
        {
            float* f = (float*)&linVel;
            f[0] = fBS2HkScaleSC_BGSConveyorBelt * pconveyorVelocity3d->m_kLocal_m_Translate_x;
            f[1] = fBS2HkScaleSC_BGSConveyorBelt * pconveyorVelocity3d->m_kLocal_m_Translate_y;
            f[2] = fBS2HkScaleSC_BGSConveyorBelt * pconveyorVelocity3d->m_kLocal_m_Translate_z;
            f[3] = 0.0f;
        }
        if (!ExtraInitActions::GetOrCreate(arReference)->Find(2))
            return Add(arReference, ConveyorBeltsNodeNameSC, linVel, true, false);
    }
    return (Errors)::BGSConveyorBelt::ERR_OK;
}
}
}   // namespace ns_BGSConveyorBelt_Add_NiAVObject

// @f4 0x1400571a0  shared/havok/BGSConveyorBelt.cpp:530
namespace ns_BGSConveyorBelt_GetLinVelLocalSpace {

struct ExtraDataList;
struct ExtraValueList;
struct ExtraValue;

struct AlignedExtraValue
{
    void** dispatch;
    ExtraValue* upNext;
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

struct TESObjectREFR
{
    LockedExtraData* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<LockedExtraData* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }

    bool BGSConveyorBelt_GetLinVelLocalSpace(__m128& result) const;
};

bool TESObjectREFR::BGSConveyorBelt_GetLinVelLocalSpace(__m128& arLinearVelocityLS) const
{
    LockedExtraData* extras = GetExtraData();
    ReadLockScope scope;
    scope.Enter(&extras->GetLock());
    ExtraValueList* values = BaseExtraList_GetExtraData(&extras->GetList(), EXTRA_INITACTIONS);
    scope.Leave();

    if (values)
    {
        AlignedExtraValue* entry = ExtraInitActions_Find(values, 2);
        if (entry)
        {
            arLinearVelocityLS = entry->value;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_GetLinVelLocalSpace

// @f4 0x140057230  shared/havok/BGSConveyorBelt.cpp:543
namespace ns_BGSConveyorBelt_SetLinVelLocalSpace {
class TESObjectCELL;
class BGSInventoryList;


// src: PC_PDB_2019, extra-data lookup.
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();

private:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    const void* pFlags;
};

// src: reasoned names from the reference count, list lookup, and read lock.
class ExtraDataList
{
public:
    uint32_t uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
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
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraList->ExtraRWLock);
        actions = reinterpret_cast<ExtraInitActions*>(extraList->ExtraData.GetExtraData(kExtraInitActions));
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

// @f4 0x1400572f0  shared/havok/BGSConveyorBelt.cpp:556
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

struct TESObjectREFR;

struct ExtraEntry
{
    void BGSConveyorBelt_ConveyorBelt_SetOn(TESObjectREFR* owner, bool flag);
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

struct TESObjectREFR
{
    ExtraContainer* GetContainer() const { return *reinterpret_cast<ExtraContainer* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool BGSConveyorBelt_SetOn(bool flag);
};

bool TESObjectREFR::BGSConveyorBelt_SetOn(bool aOn)
{
    ExtraContainer* container = GetContainer();
    ReadLockScope scope = { &container->lock };
    scope.lock->BSReadWriteLock_LockForRead();
    ExtraData* data = container->list.BaseExtraList_GetExtraData(EXTRA_INITACTIONS);
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    if (data)
    {
        ExtraEntry* entry = data->ExtraInitActions_Find(2);
        if (entry)
        {
            entry->BGSConveyorBelt_ConveyorBelt_SetOn(this, aOn);
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_SetOn

// @f4 0x140057400  shared/havok/BGSConveyorBelt.cpp:576
namespace ns_BGSConveyorBelt_SetReverse {
// BGSConveyorBelt::SetReverse  // src: PDB 1.10.155

struct BSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct ExtraDataRecord;

struct ExtraDataList
{
    ExtraDataRecord* first;
    BSExtraData* lastLink;
    const uint8_t* presence;
};

struct LockedExtraData
{
    uint64_t reserved00;
    ExtraDataList list;
    BSReadWriteLock ExtraRWLock;
};

struct TESObjectREFR
{
    uint64_t reserved00;
    uint64_t SourceFiles;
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
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t pParentCell;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t data_pObjectReference;
    uint64_t reservede8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    LockedExtraData* spExtraList;
};

extern __m128 g_vectorfConstants_1_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
ExtraDataRecord* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
__m128* ExtraInitActions_Find(ExtraDataRecord* extra, uint32_t propertyType);

struct ReadGuard
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& readLock)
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

bool BGSConveyorBelt_SetReverse(TESObjectREFR& arReference, bool aReverse)
{
    LockedExtraData* extraData = arReference.spExtraList;
    ReadGuard guard;
    guard.Enter(extraData->ExtraRWLock);
    ExtraDataRecord* extra = BaseExtraList_GetExtraData(&extraData->list, EXTRA_INITACTIONS);
    guard.Leave();

    if (extra != nullptr)
    {
        __m128* action = ExtraInitActions_Find(extra, 2);
        __m128* colorSource = action;
        if (action == nullptr)
            return false;

        if (action[3].m128_u8[1] != (uint8_t)aReverse)
        {
            __m128* state = (__m128*)(action[1].m128_u64[0]);
            action[3].m128_i8[1] = aReverse;
            if (state != nullptr)
            {
                const __m128* scale;
                if (aReverse)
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

// @f4 0x1400574d0  shared/extradata/ExtraInitActions.h:136
namespace ns_BGSConveyorBelt_lambda_378a527e_operator_call {
bool BGSConveyorBelt_lambda_378a527e_operator_call(void** a, void* arAction)
{
    ((InitActionI *)arAction)->OnInit(*(TESObjectREFR *)*a);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_378a527e_operator_call

// @f4 0x140057500  shared/extradata/ExtraInitActions.h:139
struct Visitor
{
    virtual void Unk00();
    virtual void Unk01();
    virtual unsigned int OnDetach(void* object);
};

struct ObjectHolder
{
    void* object;
};

// Hands the held object to the visitor; always reports success.
bool BGSConveyorBelt_lambda_583494ea_operator_call(ObjectHolder* holder, Visitor* arAction)
{
    arAction->OnDetach(holder->object);
    return true;
}

// @f4 0x140057530  shared/extradata/ExtraInitActions.h:150
namespace ns_BGSConveyorBelt_lambda_352a25d8_operator_call {
bool BGSConveyorBelt_lambda_352a25d8_operator_call(void** a, void* arAction)
{
    ((InitActionI *)arAction)->OnFinishLoadGame(*(TESObjectREFR *)*a);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_352a25d8_operator_call

// @f4 0x1400577d0  shared/havok/BGSConveyorBelt.cpp:196
namespace ns_BGSConveyorBelt_lambda_9ecf11c3_operator_call {
class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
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

struct BGSConveyorBelt_ConveyorBelt
{
    char pad[0x10];
    hkReferencedObject* spSurfVel;
};

struct Ctx
{
    BGSConveyorBelt_ConveyorBelt* __this;
    int* res;
};

struct Arg;
void* bhkNPCollisionObject_AccessWorld(Arg* arg);
void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(BGSConveyorBelt_ConveyorBelt* holder, void* obj, Arg* arg, int flag);

int BGSConveyorBelt_lambda_9ecf11c3_operator_call(Ctx* ctx, Arg* apColObj)
{
    void* obj = bhkNPCollisionObject_AccessWorld(apColObj);
    if (obj)
    {
        BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(ctx->__this, obj, apColObj, 0);
        BGSConveyorBelt_ConveyorBelt* h = ctx->__this;
        hkReferencedObject* r = h->spSurfVel;
        if (r)
            r->Release();
        h->spSurfVel = 0;
        *ctx->res = 0;
        return BSVisit::Continue;
    }
    *ctx->res = 3;
    return BSVisit::Continue;
}
}   // namespace ns_BGSConveyorBelt_lambda_9ecf11c3_operator_call

// @f4 0x140057890  shared/havok/BGSConveyorBelt.cpp:250
uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);
uint64_t BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t BGSConveyorBelt_lambda_1365669b_operator_call(uint64_t self, uint64_t apColObj)
{
    const uint64_t pworld = bhkNPCollisionObject_AccessWorld(apColObj);
    if (pworld == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(value2, pworld, apColObj, 0);
    return 0;
}

// @f4 0x140057a30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConveyorBelt_lambda_36ad8108_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConveyorBelt_lambda_36ad8108_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_lambda_36ad8108_operator_call

// @f4 0x140057ab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConveyorBelt_lambda_9d2ebbad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConveyorBelt_lambda_9d2ebbad_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_lambda_9d2ebbad_operator_call

// @f4 0x140057b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConveyorBelt_lambda_d1f26e28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConveyorBelt_lambda_d1f26e28_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_d1f26e28_operator_call

// @f4 0x140057b90  bsmain/BSQueuedResourceCollection.h:251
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

// @f4 0x140057c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConveyorBelt_lambda_92d99a07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSConveyorBelt_lambda_92d99a07_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_92d99a07_operator_call

// @f4 0x140057c30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConveyorBelt_lambda_92d99a07_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSConveyorBelt_lambda_92d99a07_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSConveyorBelt_lambda_92d99a07_helper_func_cdecl

// @f4 0x140057c60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt {
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* BSTScatterTableKernel_GetNewEntry_InitActionI(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* entry, BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_InitActionI(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(freeEntry, phead->pNext, aKey, aValue);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                        pcoll->pNext = freeEntry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt

// @f4 0x140057dd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt {
extern "C" void BSCRC32_GenerateCRC_2(int* out, uint32_t key, int zero);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(void* self, void* array, int value, void* a4, void* a5, void* a6);
extern "C" void BSTScatterTableBase_Rehash_InitActionI(void* self);

struct BSTScatterTableBase {
    char pad00[8];
    uint32_t uiFree;
    char pad0c[0x18c];
    void* pTable;
};

bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt(BSTScatterTableBase* self, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    int value;
    BSCRC32_GenerateCRC_2(&value, *aKey, 0);
    int parsed = value;
    bool bresult = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(self, self->pTable, parsed, aKey, aValue, arPreviousValue);
    while (!bresult) {
        BSTScatterTableBase_Rehash_InitActionI(self);
        bresult = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(self, self->pTable, parsed, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt

// @f4 0x140057e70  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1365669b {
class hknpBSWorld;
struct NiAVObject;
struct NiNode;


struct NiCollisionObject
{
    virtual void Unknown00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject() = 0;
};

struct NiAVObject
{
    virtual void Unknown00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void Unknown03() = 0;
    virtual NiNode* IsNode() = 0;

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
    BGSConveyorBelt::ConveyorBelt* __this;

    void operator()(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity) const
    {
        __this->SetSurfaceVelocity(world, object, velocity);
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
    unsigned int i = 0;
    BSVisitControl econtrol = VisitContinue;
    if (apAVObject != nullptr)
    {
        NiCollisionObject* pcolObj = apAVObject->m_spCollisionObject;
        if (pcolObj != nullptr && pcolObj->IsbhkNPCollisionObject() != nullptr)
        {
            bhkNPCollisionObject* npObject = reinterpret_cast<bhkNPCollisionObject*>(pcolObj);
            hknpBSWorld* world = bhkNPCollisionObject_AccessWorld(npObject);
            if (world != nullptr)
                visitor(*world, *npObject, nullptr);
        }

        NiNode* pnode = apAVObject->IsNode();
        if (pnode != nullptr)
        {
            unsigned int icount = pnode->m_usSize;
            if (icount != 0)
            {
                unsigned __int64 childIndex = 0;
                do
                {
                    if (econtrol == VisitStop)
                        break;
                    NiAVObject* child = pnode->m_pChildren[childIndex];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(child, visitor);
                    ++i;
                    ++childIndex;
                } while (i < icount);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1365669b

// @f4 0x140057f50  bsmain/bsnodevisitation.h:241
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
int BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->queryChild(pcolObj)) {
            econtrol = BGSConveyorBelt_lambda_35216c8d_operator_call(visitor, pcolObj);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            Node* pnode = apAVObject->vtable->getOwner(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    Node* item = pnode->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d

// @f4 0x140058030  bsmain/bsnodevisitation.h:241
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
int BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSConveyorBelt_lambda_9ecf11c3_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3

// @f4 0x140058110  bsmain/bsnodevisitation.h:241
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
int BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSConveyorBelt_lambda_fc2cdbda_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda

// @f4 0x140058260  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.h:51
namespace ns_hknpThreadSafetyCheck_Accessor_1_ctor {
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void*);
struct hknpThreadSafetyCheck_Accessor_1 { void* m_owner; };
hknpThreadSafetyCheck_Accessor_1* hknpThreadSafetyCheck_Accessor_1_ctor(hknpThreadSafetyCheck_Accessor_1* self, void* owner)
{
    self->m_owner = owner;
    hknpThreadSafetyCheck_acquireWriteAccess(owner);
    return self;
}
}   // namespace ns_hknpThreadSafetyCheck_Accessor_1_ctor

// @f4 0x140058280  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.h:51
namespace ns_hknpThreadSafetyCheck_Accessor_0_ctor {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void*);
struct hknpThreadSafetyCheck_Accessor_0 { void* m_owner; };
hknpThreadSafetyCheck_Accessor_0* hknpThreadSafetyCheck_Accessor_0_ctor(hknpThreadSafetyCheck_Accessor_0* self, void* owner)
{
    self->m_owner = owner;
    hknpThreadSafetyCheck_acquireReadAccess(owner);
    return self;
}
}   // namespace ns_hknpThreadSafetyCheck_Accessor_0_ctor

// @f4 0x1400582a0  bssystem/bstcreatefactory.h:124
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
const void** AutoRegisterCreator_BGSConveyorBeltConveyorBelt(const void** creator, const unsigned int& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSConveyorBelt;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(static_cast<char*>(BSTSingletonImplicit_QInstance_InitActionI()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSConveyorBelt;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSConveyorBelt

// @f4 0x1400582f0  bssystem/bstfactory.h:205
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

// @f4 0x140058430  shared/havok/BGSConveyorBelt.cpp:61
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
    uint64_t upNext;   // 08
    struct { uint64_t unk00; } spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    uint8_t Target[0x8];   // 18 BSFixedString
    struct { __m128 unk00; } LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt()
{
    upNext = 0;
    ((void**)this)[0] = BGSConveyorBelt_ConveyorBelt_vftable;
    spSurfVel.unk00 = 0;
    BSFixedString_ctor(&Target);
    (&LinVelLS.unk00)[0] = xmm_00000000000000003f80000000000000;
    On = false;
    Reverse = false;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_ctor

// @f4 0x140058490  bshavok/bhkAutoWorldMark.h:65
namespace ns_bhkAutoWorldMark_ctor_hknpBSWorld {
uint64_t hknpBSWorld_markForWrite(uint64_t);
uint64_t hknpBSWorld_markForRead(uint64_t);

extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

uint64_t bhkAutoWorldMark_ctor_hknpBSWorld(bhkAutoWorldMark* self, uint64_t apWorld, uint64_t aeMark)
{
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self)) = apWorld;
    self->eMark = static_cast<uint32_t>(aeMark);
    const uint8_t value411 = bhkAutoWorldMark_UseEmptyMarks;
    if (!(value411 != 0)) {
        if (!(apWorld == 0)) {
            if (!(static_cast<uint32_t>(aeMark) != 0)) {
                hknpBSWorld_markForRead(apWorld);
            } else {
                hknpBSWorld_markForWrite(apWorld);
            }
        }
    } else {
        self->pWorld = 0;
        self->eMark = bhkAutoWorldMark::Empty;
    }
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_bhkAutoWorldMark_ctor_hknpBSWorld

// @f4 0x140058590  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void deleteThisReferencedObject();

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
            object->deleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_dtor

// @f4 0x140058610
namespace ns_BGSConveyorBelt_ConveyorBelt_dtor {
struct ConveyorBelt;
struct InitActionI;

struct ConveyorBelt
{
    void* m0; // +0x0
    InitActionI* m8; // +0x8
    void* spSurfVel; // +0x10
    void* Target; // +0x18
};

struct InitActionI
{
    virtual ~InitActionI();
};

extern unsigned char InitActionI_vftable[];
void* BSFixedString_dtor(void*);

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
            o->deleteThisReferencedObject();
        }
    }
}

void BGSConveyorBelt_ConveyorBelt_dtor(ConveyorBelt* apArg1)
{
    BSFixedString_dtor(&apArg1->Target);
    if (apArg1->spSurfVel != 0)
    {
        HkRemoveReference(apArg1->spSurfVel);
    }
    apArg1->spSurfVel = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&apArg1->m0)[0] = InitActionI_vftable;
    if (apArg1->m8 != 0)
    {
        delete apArg1->m8;
        return;
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_dtor

// @f4 0x1400586c0  bshavok/bhkAutoWorldMark.h:101
namespace ns_bhkAutoWorldMark_dtor {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);
struct bhkAutoWorldMark { void* pWorld; uint32_t eMark; };
void bhkAutoWorldMark_dtor(bhkAutoWorldMark* self)
{
    void* p = self->pWorld;
    if (p) {
        if (self->eMark == 0) hknpBSWorld_unmarkForRead(p);
        else hknpBSWorld_unmarkForWrite(p);
        self->pWorld = nullptr;
        self->eMark = 2;
    }
}
}   // namespace ns_bhkAutoWorldMark_dtor

// @f4 0x140058710  shared/havok/BGSConveyorBelt.cpp:53
namespace ns_BGSConveyorBelt_ConveyorBelt_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSConveyorBelt_ConveyorBelt_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_operator_new

// @f4 0x140058760  Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity.h:29
namespace ns_hknpLinearSurfaceVelocity_operator_new_BGSConveyorBelt {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void blockAlloc(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpLinearSurfaceVelocity_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->blockAlloc(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpLinearSurfaceVelocity_operator_new_BGSConveyorBelt

// @f4 0x140058790  shared/havok/BGSConveyorBelt.cpp:53
namespace ns_BGSConveyorBelt_ConveyorBelt_operator_delete {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag set.
void FreeAlignedAllocation(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_operator_delete

// @f4 0x1400587e0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_operator_assign {
struct hknpLinearSurfaceVelocity {
    void** vt;
    volatile long m_memSizeAndRefCount;
};

struct hkRefPtr_hknpLinearSurfaceVelocity {
    hknpLinearSurfaceVelocity* m_pntr;
};

void hkRefPtr_hknpLinearSurfaceVelocity_operator_assign(hkRefPtr_hknpLinearSurfaceVelocity* self, hknpLinearSurfaceVelocity* e)
{
    if (e && *(uint16_t*)((char*)e + 0xa) != 0) {
        long old, nv;
        for (;;) {
            old = e->m_memSizeAndRefCount;
            nv = (long)(((((uint32_t)old + 1u) ^ (uint32_t)old) & 0xffffu) ^ (uint32_t)old);
            if (_InterlockedCompareExchange(&e->m_memSizeAndRefCount, nv, old) == old)
                break;
        }
    }
    hknpLinearSurfaceVelocity* old = self->m_pntr;
    if (old && *(uint16_t*)((char*)old + 0xa) != 0) {
        long o, nv;
        for (;;) {
            o = old->m_memSizeAndRefCount;
            nv = (long)(((((uint32_t)o - 1u) ^ (uint32_t)o) & 0xffffu) ^ (uint32_t)o);
            if (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, nv, o) == o)
                break;
        }
        if ((uint16_t)nv == 0) {
            void** vt = old->vt;
            ((void(*)(hknpLinearSurfaceVelocity*))vt[3])(old);
        }
    }
    self->m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_operator_assign

// @f4 0x1400588f0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSConveyorBelt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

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

// @f4 0x140058a90
namespace ns_InitActionI_scalar_deleting_dtor {
// InitActionI_scalar_deleting_dtor: InitActionI, virtual function slot 0 (the deleting destructor). Deletes the
// owned action, then returns the object to its pool when bit 0 of a_flags asks for it.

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
        delete upNext;
    }

    InitActionI* InitActionI_scalar_deleting_dtor(unsigned int a_flags);

    OwnedAction* upNext;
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

// @f4 0x140058bd0  bssystem/bstcreatefactory.h:111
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

void BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy(void*, InitActionI* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Destroy
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x140058bf0  gamebryo/corelibs/nimain/NiAVObject.inl:448
namespace ns_NiAVObject_GetCollisionObject {
// An object holding a pointer member at offset 0x100.
class NiCollisionObject;
struct NiAVObject {
    uint8_t unk000[0x100];
    NiCollisionObject* m_spCollisionObject;

    NiCollisionObject* NiAVObject_GetCollisionObject();
};

// Returns the pointer stored at 0x100.
NiCollisionObject* NiAVObject::NiAVObject_GetCollisionObject()
{
    return m_spCollisionObject;
}
}   // namespace ns_NiAVObject_GetCollisionObject

// @f4 0x140058c00  shared/tesforms/world/TESObjectREFR.h:330
namespace ns_LOADED_REF_DATA_GetFlag {
struct LOADED_REF_DATA {
    char pad[0x20];
    uint16_t iFlags;
    bool GetFlag(uint32_t mask) const;
};

bool LOADED_REF_DATA::GetFlag(uint32_t aiFlag) const
{
    return (aiFlag & iFlags) != 0;
}
}   // namespace ns_LOADED_REF_DATA_GetFlag

// @f4 0x140058c10  shared/tesforms/world/TESObjectREFR.h:1526
namespace ns_TESObjectREFR_GetLoadedDataFlag {
struct TESObjectREFR {
    char pad[0xf0];
    LOADED_REF_DATA* pLoadedData;
    bool GetLoadedDataFlag(uint32_t mask);
};

bool TESObjectREFR::GetLoadedDataFlag(uint32_t aiFlag) {
    LOADED_REF_DATA* s = pLoadedData;
    bool result = false;
    if (s)
        result = (aiFlag & s->iFlags) != 0;
    return result;
}
}   // namespace ns_TESObjectREFR_GetLoadedDataFlag

// @f4 0x140058c30  gamebryo/corelibs/nimain/NiAVObject.inl:361
namespace ns_NiAVObject_GetLocalTransform {
struct NiAVObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint8_t unk30;
    void* GetLocalTransform();
};

void* NiAVObject::GetLocalTransform() {
    return &unk30;
}
}   // namespace ns_NiAVObject_GetLocalTransform

// @f4 0x140058c40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_InitActionI {
// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<InitActionI>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* BSTScatterTableKernel_GetNewEntry_InitActionI(BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_InitActionI(BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_IBSTCreator_InitActionI__ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_InitActionI

// @f4 0x140058cb0  shared/havok/BGSConveyorBelt.cpp:403
// BGSConveyorBelt_ConveyorBelt_GetType: returns the constant 2.
// src: reasoned â€” immediate-return shape.
int BGSConveyorBelt_ConveyorBelt_GetType(void* self) { return 2; }

// @f4 0x140058cc0  shared/extradata/ExtraInitActions.h:70

uint32_t InitActionI::GetType() const
{
    return 0;
}

// @f4 0x140058cd0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_InitActionI {
struct BSTScatterTableKernel {
    char pad[4];
    uint32_t uiSize;
};

void* BSTScatterTableKernel_HashToEntry_InitActionI(BSTScatterTableKernel* self, void* apTable, uint32_t auiHashValue) {
    uint64_t idx = (uint64_t)(self->uiSize - 1) & (uint64_t)auiHashValue;
    return (char*)apTable + idx * 24;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_InitActionI

// @f4 0x140058cf0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t uiSize;
};

void BSTScatterTableKernel_InitializeTable_InitActionI(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->uiSize == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    int uisize = obj->uiSize;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x140058d10  shared/havok/BGSConveyorBelt.cpp:370
namespace ns_BGSConveyorBelt_ConveyorBelt_LoadGame {


class ExtraInitActions;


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
    while (InitActionI* pbeltAction = arActions.Find(2))
        arActions.Remove(pbeltAction);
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

// @f4 0x140058e20  shared/extradata/ExtraInitActions.h:66
// Does nothing (an empty override or callback).
void InitActionI_LoadGame()
{
}

// @f4 0x140058e30  bshavok/bhkAutoWorldMark.h:111
namespace ns_bhkAutoWorldMark_MarkWorld {
void hknpBSWorld_markForRead(void* p);
void hknpBSWorld_markForWrite(void* p);

class hknpBSWorld;
struct bhkAutoWorldMark {
    hknpBSWorld* pWorld;
    uint32_t eMark;
    void MarkWorld();
};

void bhkAutoWorldMark::MarkWorld() {
    void* p = pWorld;
    if (!p)
        return;
    if (eMark == ::bhkAutoWorldMark::Read)
        return hknpBSWorld_markForRead(p);
    return hknpBSWorld_markForWrite(p);
}
}   // namespace ns_bhkAutoWorldMark_MarkWorld

// @f4 0x140058e50  shared/havok/BGSConveyorBelt.cpp:180
namespace ns_BGSConveyorBelt_ConveyorBelt_OnDetach {
// addr: 0x140058e50
// src: public PC_PDB_2019 0x140058e50

class BSFixedString {
public:
    void* pData;
};

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;  // 0x08
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spBaseObj(0), iBone(-1) {}
    ~BSFlattenedBoneRef() throw()
    {
        NiAVObject* pObject = spBaseObj;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }

    NiAVObject* spBaseObj;  // 0x00
    int iBone;                     // 0x08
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
    void* upNext;                       // 0x08
    void* spSurfVel;                       // 0x10
    BSFixedString Target;        // 0x18
    __m128 LinVelLS;                       // 0x20
    bool On;                               // 0x30
    bool Reverse;                          // 0x31
};

struct CollisionFunctor {
    ConveyorBelt* __this;
    unsigned int* pResult;

    CollisionFunctor(ConveyorBelt* apBelt, unsigned int* apResult)
        : __this(apBelt), pResult(apResult) {}
    void operator()(NiAVObject* apObject) const;
};

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject* apRoot, BSFixedString const& arName, BSFlattenedBoneRef& arRef) throw();
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(NiAVObject* apRoot, CollisionFunctor& arFunctor) throw();

unsigned int ConveyorBelt::BGSConveyorBelt_ConveyorBelt_OnDetach(TESObjectREFR& arReference)
{
    unsigned int res = 5;
    if (spSurfVel)
    {
        NiAVObject* p3d = arReference.Get3D();
        if (p3d)
        {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree_GetBoneByName(p3d, Target, refData))
            {
                CollisionFunctor functor(this, &res);
                BSVisit_TraverseScenegraphNPCollision_lambda_9ecf11c3(refData.spBaseObj, functor);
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

// @f4 0x140058f10  shared/havok/BGSConveyorBelt.cpp:396
namespace ns_BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame {
struct LOADED_REF_DATA {
    uint8_t pad0[0x20];
    uint8_t flags;
};

struct TESObjectREFR {
    uint8_t pad0[0xf0];
    LOADED_REF_DATA* pLoadedData;
};

class ConveyorBelt {
public:
    virtual void VFunc0();
    virtual unsigned int OnInit(TESObjectREFR* target);
};

static inline bool HasFlag(TESObjectREFR* target)
{
    LOADED_REF_DATA* sub = target->pLoadedData;
    if (sub) {
        return sub->flags & 1;
    }
    return false;
}

void BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame(ConveyorBelt* handler, TESObjectREFR& arReference)
{
    if (HasFlag(&arReference)) {
        handler->OnInit(&arReference);
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_OnFinishLoadGame

// @f4 0x140059010  bssystem/bstfactory.h:100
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

// @f4 0x140059030  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_InitActionI {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);


// Scatter table with a fixed inline buffer of 16 entries.
struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    ScatterEntry Buffer[16];
    ScatterEntry* pTable;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2(ScatterEntry* table, uint32_t hash, const ScatterEntry& entry);
    void BSTScatterTableBase_Rehash_InitActionI();
};

// Rebuilds the table in its buffer at the next capacity and re-inserts the old entries.
void BSTScatterTableBase::BSTScatterTableBase_Rehash_InitActionI()
{
    uint32_t oldCapacity = uiSize;
    ScatterEntry* oldEntries = pTable;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 16;
    ScatterEntry* newEntries = Buffer;
    uiSize = newCapacity;
    uiFree = newCapacity;
    pTable = newEntries;
    uiLastFree = newCapacity;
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
        uint32_t uioldsize = oldCapacity;
        while (uioldsize) {
            --uioldsize;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2(pTable, hash, *entry);
            }
            ++entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_InitActionI

// @f4 0x1400591c0  shared/havok/BGSConveyorBelt.cpp:346
namespace ns_BGSConveyorBelt_ConveyorBelt_SaveGame {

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


// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void OnInit();
    virtual void OnDetach();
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

// @f4 0x140059330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_InitActionI(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_InitActionI(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt_2

// @f4 0x140059480  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem;
struct BSTScatterTableEntry;

class BSTScatterTableBase;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(BSTScatterTableBase* self, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem* const& value, NoOpPreviousValueFunctor& functor);
extern void BSTScatterTableBase_Rehash_InitActionI(BSTScatterTableBase* self);

class BSTScatterTableBase {
public:
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(const uint32_t& aKey, RawMessageHandlerElem* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(const uint32_t& aKey, RawMessageHandlerElem* const& aValue)
{
    const uint32_t hash = CalculateHash(aKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(this, pTable, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash_InitActionI(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2

// @f4 0x140059550  shared/havok/BGSConveyorBelt.cpp:286
namespace ns_BGSConveyorBelt_ConveyorBelt_SetOn {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSFlattenedBoneRef
{
    NiRefObject* spBaseObj;
    int iBone;
};

struct TESObjectREFR
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unk260();
    virtual void unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unk380();
    virtual void unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unk458();
    virtual void* Get3D();
};

struct ConveyorBelt
{
    uint64_t unk00;
    uint64_t upNext;
    void* spSurfVel;
    uint64_t Target;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t On;
    void SetOn(TESObjectREFR* source, bool value);
};

bool BSFlattenedBoneTree_GetBoneByName(void* object, void* out, BSFlattenedBoneRef* result);
void BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(NiRefObject* handle, ConveyorBelt** arg);

void ConveyorBelt::SetOn(TESObjectREFR* arReference, bool aOn)
{
    if (On == aOn)
        return;

    On = aOn;

    if (spSurfVel == 0)
        return;

    void* p3d = arReference->Get3D();
    if (p3d == 0)
        return;

    BSFlattenedBoneRef refData;
    refData.spBaseObj = 0;
    refData.iBone = -1;

    if (BSFlattenedBoneTree_GetBoneByName(p3d, &Target, &refData))
    {
        ConveyorBelt* arg = this;
        BSVisit_TraverseScenegraphNPCollision_lambda_35216c8d(refData.spBaseObj, &arg);
    }

    NiRefObject* handle = refData.spBaseObj;
    if (handle != 0)
    {
        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
            handle->DeleteThis();
    }
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_SetOn

// @f4 0x140059620  shared/havok/BGSConveyorBelt.cpp:84
namespace ns_BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity {
// addr: 0x140059620
// src: PC_PDB_2019 0x140059620
// src: public symbol name, PC_PDB_2019 0x140059620

// hkStringPtr
struct hknpMaterial
{
    const char* m_name;

    ~hknpMaterial() { hkStringPtr_dtor(); }

    // destructor body
    void hkStringPtr_dtor() throw();
};

// hknpMaterialId
struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpSurfaceVelocity;

// hknpMaterial
struct LocalHknpMaterial
{
    hknpMaterial m_name;                       // 0x00
    char pad08[0x28];
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    char pad38[0x18];

    LocalHknpMaterial(const LocalHknpMaterial& other) { hknpMaterial_ctor_2(other); }

    // copy constructor body
    void hknpMaterial_ctor_2(const LocalHknpMaterial& other) throw();
};

// hknpMaterialLibrary
struct hknpMaterialLibrary
{
    char pad00[0x28];
    LocalHknpMaterial* m_entries_m_elements_m_data;                  // 0x28

    LocalHknpMaterial& getEntry(hknpMaterialId id) { return m_entries_m_elements_m_data[id.m_value]; }

    // updateEntry
    void hknpMaterialLibrary_updateEntry(hknpMaterialId id, const LocalHknpMaterial& material) throw();
};

// hknpThreadSafetyCheck
struct hknpThreadSafetyCheck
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
struct hknpCollisionFlags
{
    unsigned int m_storage;
};

// hknpBody
struct hknpBody
{
    char pad00[0x70];
    hknpMaterialId m_materialId;              // 0x70
};

// scoped read access
struct hknpReadLock
{
    hknpThreadSafetyCheck& m_check;

    hknpReadLock(hknpThreadSafetyCheck& check) : m_check(check) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
    ~hknpReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
};

// hknpWorld::RebuildCachesMode
enum LocalRebuildCachesMode
{
    REBUILD_BROAD_PHASE_CACHES,
    DONT_REBUILD_CACHES
};

// hknpBSWorld
struct hknpBSWorld
{
    char pad0[0x5c8];
    hknpMaterialLibrary* m_materialLibrary;   // 0x5c8
    char pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    hknpMaterialLibrary* getMaterialLibrary()
    {
        hknpReadLock lock(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    hknpMaterialLibrary* accessMaterialLibrary()
    {
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireWriteAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_acquireReadAccess();
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseReadAccess();
        hknpMaterialLibrary* lib = m_materialLibrary;
        m_threadSafetyCheck.hknpThreadSafetyCheck_releaseWriteAccess();
        return lib;
    }

    // enableBodyFlags
    void hknpWorld_enableBodyFlags(LocalHknpBodyId id, hknpCollisionFlags flags, LocalRebuildCachesMode mode) throw();
    // disableBodyFlags
    void hknpWorld_disableBodyFlags(LocalHknpBodyId id, hknpCollisionFlags flags, LocalRebuildCachesMode mode) throw();
};

// bhkNPCollisionObject
struct bhkNPCollisionObject
{
    // GetBody
    const hknpBody* bhkNPCollisionObject_GetBody() const throw();
    // GetBodyId
    LocalHknpBodyId bhkNPCollisionObject_GetBodyId() const throw();
};

// BGSConveyorBelt::ConveyorBelt
struct ConveyorBelt
{
    // SetSurfaceVelocity
    void BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(hknpBSWorld& arWorld, const bhkNPCollisionObject& arColObj, hknpSurfaceVelocity* apSurfaceVel);
};

void ConveyorBelt::BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity(hknpBSWorld& arWorld, const bhkNPCollisionObject& arColObj, hknpSurfaceVelocity* apSurfaceVel)
{
    hknpMaterialId materialId = arColObj.bhkNPCollisionObject_GetBody()->m_materialId;
    LocalHknpMaterial material(arWorld.getMaterialLibrary()->getEntry(materialId));
    material.m_surfaceVelocity = apSurfaceVel;
    arWorld.accessMaterialLibrary()->hknpMaterialLibrary_updateEntry(materialId, material);
    hknpCollisionFlags flags;
    flags.m_storage = 0x2000000;
    if (apSurfaceVel)
        arWorld.hknpWorld_enableBodyFlags(arColObj.bhkNPCollisionObject_GetBodyId(), flags, REBUILD_BROAD_PHASE_CACHES);
    else
        arWorld.hknpWorld_disableBodyFlags(arColObj.bhkNPCollisionObject_GetBodyId(), flags, REBUILD_BROAD_PHASE_CACHES);
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_SetSurfaceVelocity

// @f4 0x140059740  bshavok/bhkAutoWorldMark.h:126
namespace ns_bhkAutoWorldMark_UnmarkWorld {
extern "C" void hknpBSWorld_unmarkForRead(void*);
extern "C" void hknpBSWorld_unmarkForWrite(void*);

    struct bhkAutoWorldMark { void* pWorld; int eMark;
    void UnmarkWorld();
};

void bhkAutoWorldMark::UnmarkWorld()
{
    void* p = pWorld;
    if (!p)
        return;
    if (eMark == 0)
        hknpBSWorld_unmarkForRead(p);
    else
        hknpBSWorld_unmarkForWrite(p);
    pWorld = 0;
    eMark = 2;
}
}   // namespace ns_bhkAutoWorldMark_UnmarkWorld

// @f4 0x140059780  Havok/physics/physics/dynamics/world/hknpWorld.inl:298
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
struct hknpThreadSafetyCheck {
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
class hknpMaterialLibrary;
struct hknpWorld {
    uint8_t m_pad000[0x5c8];
    hknpMaterialLibrary* m_materialLibrary;   // +0x5c8
    uint8_t m_pad5d0[0xc0];
    hknpThreadSafetyCheck m_threadSafetyCheck;        // +0x690
    void* accessMaterialLibrary();
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle {
    hknpThreadSafetyCheck* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* hknpWorld::accessMaterialLibrary()
{
    SubHandle handle;
    handle.m_pSub = &m_threadSafetyCheck;

    hknpThreadSafetyCheck_acquireWriteAccess(handle.m_pSub);
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);

    void* r = m_materialLibrary;

    hknpThreadSafetyCheck_releaseWriteAccess(handle.m_pSub);
    return r;
}
}   // namespace ns_hknpWorld_accessMaterialLibrary

// @f4 0x1400597d0  Havok/common/base/object/HkReferencedObject.inl:118
namespace ns_hkReferencedObject_addReference {
struct hkReferencedObject
{
    uint8_t unknown000[0x8];
    uint32_t m_memSizeAndRefCount;
    void addReference();
};

void hkReferencedObject::addReference()
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) != 0)
    {
        _m_prefetchw(&m_memSizeAndRefCount);
        long* address = reinterpret_cast<long*>(&m_memSizeAndRefCount);
        uint32_t oldVal;
        uint32_t updated;
        do
        {
            oldVal = m_memSizeAndRefCount;
            updated = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(address, updated, oldVal) != static_cast<long>(oldVal));
    }
}
}   // namespace ns_hkReferencedObject_addReference

// @f4 0x140059800  Havok/physics/physics/dynamics/world/hknpWorld.inl:402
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

// @f4 0x140059840  Havok/physics/physics/dynamics/world/hknpWorld.inl:289
struct ReadAccessGuard {
  hknpThreadSafetyCheck* check;

  ReadAccessGuard(hknpThreadSafetyCheck* value) : check(value) {
    check->acquireReadAccess();
  }
  ~ReadAccessGuard() {
    check->releaseReadAccess();
  }
};

uint64_t hknpWorld_getMaterialLibrary(int64_t self)
{
  ReadAccessGuard guard((hknpThreadSafetyCheck*)(self + 0x690));
  return *(uint64_t *)&((fields::hknpWorld *)self)->m_materialLibrary_m_pntr;
}

// @f4 0x140059890  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_setAndDontIncrementRefCount {
struct LocalVT { char pad[0x18]; void (*dtor)(void*); };
struct hknpLinearSurfaceVelocity { LocalVT* vt; uint32_t m_memSizeAndRefCount; };

void hkRefPtr_hknpLinearSurfaceVelocity_setAndDontIncrementRefCount(hknpLinearSurfaceVelocity** self, hknpLinearSurfaceVelocity* e)
{
    hknpLinearSurfaceVelocity* old = *self;
    if (old && old != e && (uint16_t)(old->m_memSizeAndRefCount >> 16) != 0) {
        uint32_t o, n;
        do {
            o = old->m_memSizeAndRefCount;
            n = (o & 0xffff0000u) | ((o - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)&old->m_memSizeAndRefCount, n, o) != o);
        if ((uint16_t)n == 0)
            old->vt->dtor(old);
    }
    *self = e;
}
}   // namespace ns_hkRefPtr_hknpLinearSurfaceVelocity_setAndDontIncrementRefCount

// @f4 0x1429a2a70  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt);
}

// @f4 0x1429a2a80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConveyorBelt

// @f4 0x1429a2a90  shared/havok/BGSConveyorBelt.cpp:419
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

// @f4 0x1429a2ac0  shared/havok/BGSConveyorBelt.cpp:418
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

// @f4 0x1429a2af0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSConveyorBelt[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSConveyorBelt, 0);
}

// @f4 0x1429a2b00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt {
extern float fHk2BSScaleSC_BGSConveyorBelt;
extern float fBS2HkScaleSC_BGSConveyorBelt;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt()
{
    fBS2HkScaleSC_BGSConveyorBelt = 1.0f / fHk2BSScaleSC_BGSConveyorBelt;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt

// @f4 0x1429a2b20  shared/havok/BGSConveyorBelt.cpp:416
namespace ns_init_BGSConveyorBelt_registerConveyorBelt {
struct BSTScatterTableBase {
    uint8_t pad[0x198];
    void* pTable;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTableBase table;
};

extern "C" {
    extern void* BGSConveyorBelt_registerConveyorBelt;
    extern const uint32_t BGSConveyorBelt_ConveyorBelt_TypeC;
    extern const void* AutoRegisterCreator_vftable_BGSConveyorBelt[];
    void atexit_BGSConveyorBelt_registerConveyorBelt();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_InitActionI();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(BSTScatterTableBase* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_InitActionI(BSTScatterTableBase* tbl);
}

static inline void InsertEntry(BSTScatterTableBase* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(table, table->pTable, hh, keyRef, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_InitActionI(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(table, table->pTable, hh, keyRef, value, functor));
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

// @f4 0x1429a2bf0  bshavok/bhkconvert.h:61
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

// @f4 0x1429a2c20  bshavok/bhkconvert.h:55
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
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConveyorBelt()
{
}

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
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_InitActionI_vftable;
extern void* BGSConveyorBelt_registerConveyorBelt;

void atexit_BGSConveyorBelt_registerConveyorBelt()
{
    BGSConveyorBelt_registerConveyorBelt = &IBSTCreator_InitActionI_vftable;
}
