// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140426010
namespace ns_RemoveOutfitItemsFunctor_ctor {
extern char RemoveOutfitItemsFunctor_vftable;

struct VtableObject {
    void* vtable;
};

void TESObjectREFR_HandleOutfitItemsFunctor_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* RemoveOutfitItemsFunctor_ctor(VtableObject* object)
{
    TESObjectREFR_HandleOutfitItemsFunctor_ctor(object);
    object->vtable = &RemoveOutfitItemsFunctor_vftable;
    return object;
}
}   // namespace ns_RemoveOutfitItemsFunctor_ctor

// @f4 0x140426050
namespace ns_TESObjectREFRFactory_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char TESObjectREFRFactory_vftable[];

uint64_t TESObjectREFRFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESObjectREFRFactory_vftable);
    IFormFactory_RegisterFormFactory(0x40, arg1);
    return arg1;
}
}   // namespace ns_TESObjectREFRFactory_ctor

// @f4 0x140426080
namespace ns_bhkPickData_ctor_CFilter_NiPoint3_NiPoint3_float {
// The startup initializer computes this translation unit's fBS2HkScaleSC.
extern float fHk2BSScaleSC_TESObjectREFR;
static const float fBS2HkScaleSC_TESObjectREFR = 1.0f / fHk2BSScaleSC_TESObjectREFR;

class CFilter
{
public:
    unsigned int uiFilter;
};

// src: PC_PDB_2019 0x14005b300 and 0x14027bd40 (world base classes)
class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};
class hknpCollisionQueryCollector;

// src: PC_PDB_2019 0x1415e8300 (ray fields)
struct hkcdRay
{
    void setOriginDirection(const hkVector4f& origin, const hkVector4f& direction, const hkSimdFloat32& fraction);

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// @f4-second-body 0x14042fcf0
inline void hkcdRay::setOriginDirection(const hkVector4f& origin, const hkVector4f& direction,
    const hkSimdFloat32& fraction)
{
    hkVector4f rayDirection;
    rayDirection.setXYZ_W(direction, fraction);
    rayDirection.zeroIfTrue(rayDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(rayDirection);
    invDirection.setInt24W(rayDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_direction = rayDirection;
    m_invDirection = invDirection;
    m_origin = origin;
}

// Material handle type and tag are named in the PC PDB.
struct hknpMaterialIdBaseDiscriminant;

struct hknpMaterialId : hkHandle<uint16_t, 0xffff, hknpMaterialIdBaseDiscriminant>
{
    using hkHandle<uint16_t, 0xffff, hknpMaterialIdBaseDiscriminant>::operator=;
};

// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
    hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;  // meaning unknown
    hknpQueryFilterData filterData;  // name is a guess, from its type
    uint8_t ucUnknown18;   // meaning unknown
};

struct hkcdRayQueryFlags
{
    enum Enum {};
};

// src: PC_PDB_2019 0x1415227b0
struct hknpRayCastQuery : hknpCollisionQuery
{
    hknpRayCastQuery()
    {
        m_flags.clear();
    }

    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        kUnknown0 = 0  // name is a guess
    };
};

// src: PC_PDB_2019 0x14062f7a0
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    using hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>::operator=;
};

// src: PC_PDB_2019 0x1402515c0 (result fields)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId uiUnknown00;  // meaning unknown
        hknpMaterialId uiUnknown04;  // meaning unknown
        uint32_t uiUnknown08;  // meaning unknown
        uint32_t uiUnknown0C;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
    };

    hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = hknpCollisionQueryType::kUnknown0;
        m_hitResult = 0;
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_queryBodyInfo.uiUnknown08 = 0xffffffff;
        m_queryBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_queryBodyInfo.uiUnknown0C = 0;
        m_queryBodyInfo.uiUnknown10 = 0;
        m_hitBodyInfo.uiUnknown00 = hknpBodyId::invalid();
        m_hitBodyInfo.uiUnknown08 = 0xffffffff;
        m_hitBodyInfo.uiUnknown04 = hknpMaterialId::invalid();
        m_hitBodyInfo.uiUnknown0C = 0;
        m_hitBodyInfo.uiUnknown10 = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

struct hknpRayCastQueryResult : hknpCollisionResult
{
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        kUnknown3 = 3  // name is a guess
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PC_PDB_2019 0x140426080
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(kUnknown3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false)
{
    hkVector4f start;
    start(0) = arStart.x * fBS2HkScaleSC_TESObjectREFR;
    start(1) = arStart.y * fBS2HkScaleSC_TESObjectREFR;
    start(2) = arStart.z * fBS2HkScaleSC_TESObjectREFR;
    start(3) = 0.0f;

    hkVector4f dir;
    dir(0) = arDir.x;
    dir(1) = arDir.y;
    dir(2) = arDir.z;
    dir(3) = 0.0f;

    npCastQuery.m_ray.setOriginDirection(start, dir, hkSimdFloat32(afLen * fBS2HkScaleSC_TESObjectREFR));
    npCastQuery.filterData.m_collisionFilterInfo = aiFilter.uiFilter;
}
}   // namespace ns_bhkPickData_ctor_CFilter_NiPoint3_NiPoint3_float

// @f4 0x140426240
namespace ns_HandleDetail_AsKeyStorage_dtor_TESObjectREFR {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Shared heap block whose first field is its reference count.
struct SharedBlock
{
    long refCount;
};

// Holder of a reference to a shared block.
struct SharedBlockHolder
{
    uint64_t header;
    SharedBlock* block;  // 0x08

    void HandleDetail_AsKeyStorage_dtor_TESObjectREFR();
};

// Drops the reference; the last one returns the block to the game heap.
void SharedBlockHolder::HandleDetail_AsKeyStorage_dtor_TESObjectREFR()
{
    SharedBlock* shared = block;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_TESObjectREFR

// @f4 0x140426290
namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor {
struct BSTEventSourceBSAnimationGraphEvent;  // BSTEventSource<BSAnimationGraphEvent>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTEventSource<BSAnimationGraphEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSAnimationGraphEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTEventSourceBSAnimationGraphEventPtrArrayScrap::BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_dtor

// @f4 0x1404262c0
namespace ns_BSScrapArray_NiAVObject_dtor {
struct NiAVObject;  // NiAVObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiAVObject*, BSScrapArrayAllocator>
struct NiAVObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiAVObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiAVObjectPtrArrayScrap::BSScrapArray_NiAVObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiAVObject_dtor

// @f4 0x1404262f0
namespace ns_BSScrapArray_TESBoundObject_dtor {
struct TESBoundObject;  // TESBoundObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
struct TESBoundObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESBoundObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESBoundObjectPtrArrayScrap::BSScrapArray_TESBoundObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESBoundObject_dtor

// @f4 0x140426320
namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor {
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObject;  // BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<bhkNPCollisionObject*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBhkNPCollisionObjectBhkNPCollisionObjectArrayScrap::BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_dtor

// @f4 0x140426350
namespace ns_BSScrapArray_ColObjSaveLoad_dtor {
struct Anonymous_namespace_ColObjSaveLoad;  // `anonymous_namespace'::ColObjSaveLoad
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ColObjSaveLoad, BSScrapArrayAllocator>
struct Anonymous_namespace_ColObjSaveLoadArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_ColObjSaveLoad_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ColObjSaveLoadArrayScrap::BSScrapArray_ColObjSaveLoad_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_ColObjSaveLoad_dtor

// @f4 0x140426380
namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor

// @f4 0x1404263b0
namespace ns_BSScrapArray_dtor_TESObjectREFR {
void BSTArray_Clear_TESObjectREFR_4(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_TESObjectREFR(void* apArg1)
{
    BSTArray_Clear_TESObjectREFR_4(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_dtor_TESObjectREFR

// @f4 0x140426410
namespace ns_BSTArray_dtor_TESObjectREFR {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESObjectREFR();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::BSTArray_dtor_TESObjectREFR()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR

// @f4 0x140426450
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActivation_EventPtrArray::BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140426490
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_dtor

// @f4 0x1404264c0
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiAVObject_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiAVObject_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_dtor

// @f4 0x1404264f0
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor {
// BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray::BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_dtor

// @f4 0x140426530
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_dtor

// @f4 0x140426560
namespace ns_BSTArray_dtor_TESObjectREFR_2 {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESObjectREFR_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::BSTArray_dtor_TESObjectREFR_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_2

// @f4 0x1404265a0
namespace ns_BSTArray_dtor_TESObjectREFR_3 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_TESObjectREFR_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_TESObjectREFR_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_3

// @f4 0x1404265d0
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_dtor

// @f4 0x140426600
namespace ns_BSTArray_dtor_TESObjectREFR_4 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_TESObjectREFR_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_TESObjectREFR_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_4

// @f4 0x140426630
namespace ns_BSTArray_dtor_TESObjectREFR_5 {
void BSTArray_Clear_TESObjectREFR_4(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_TESObjectREFR_5(void* apArg1)
{
    BSTArray_Clear_TESObjectREFR_4(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_5

// @f4 0x140426830
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor {
struct ActorValueEvents_ActorValueChangedEventSink;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct ActorValueEvents_ActorValueChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
struct ActorValueEvents_ActorValueChangedEventSource {
    BSSpinLock lock;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray sinks;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pendingRegisters;
    ActorValueEvents_ActorValueChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ActorValueEvents_ActorValueChangedEventSource::BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_dtor

// @f4 0x1404268d0
namespace ns_BSTEventSource_Activation_Event_dtor {
struct Activation_EventSink;  // BSTEventSink<Activation::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct Activation_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Activation::Event>
struct Activation_EventSource {
    BSSpinLock lock;
    Activation_EventSinkPtrArray sinks;
    Activation_EventSinkPtrArray pendingRegisters;
    Activation_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Activation_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Activation_EventSource::BSTEventSource_Activation_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Activation_Event_dtor

// @f4 0x1404269d0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint8_t data[56];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining 56-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140426b10
namespace ns_BSTScatterTableBase_dtor_TESObjectREFR {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_u_short_bool(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_TESObjectREFR(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 8)) {
                BSTScatterTableKernel_NoOpFunctor_u_short_bool(entries, entries + 2);
                *reinterpret_cast<void**>(entries + 8) = nullptr;
            }
            entries += 16;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectREFR

// @f4 0x140426bf0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR {
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" int32_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR(BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, refCount, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESObjectREFR

// @f4 0x140426c50
namespace ns_BSTScatterTableEntry_dtor_TESObjectREFR {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableEntry_dtor_TESObjectREFR(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_TESObjectREFR

// @f4 0x140426ce0
namespace ns_BSTScatterTableKernel_dtor_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_TESObjectREFR

// @f4 0x140426cf0
namespace ns_BSTSmallArray_TBO_InstanceData_64_dtor {
// BSTSmallArray_TBO_InstanceData_64_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_TBO_InstanceData_64_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray::BSTSmallArray_TBO_InstanceData_64_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_TBO_InstanceData_64_dtor

// @f4 0x140426d30
namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_TESObjectREFR {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void ExtraDataList_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_TESObjectREFR(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    ExtraDataList_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_TESObjectREFR

// @f4 0x140426d90
namespace ns_BSTSmartPointer_dtor_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer  // src: PDB 1.10.155
void BSTSmartPointer_dtor_TESObjectREFR(long** smartPtr)
{
    long* pPtr = *smartPtr;                 // intrusive ref count lives at the start of the pointed-to object
    if (pPtr != nullptr && _InterlockedDecrement(pPtr) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_TESObjectREFR

// @f4 0x140426e30
namespace ns_NiTMap_dtor_TESObjectREFR {
// NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_140426e30 {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_vftable_2[];
extern const void* const NiTMapBase_vftable_3[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_TESObjectREFR(NiTMap_140426e30* map);
// NiFree
void NiFree_void(void* memory);

// src: RTTI: destructor of NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> (NiTMapBase destructor inlined)
void DestroyNiTMap(NiTMap_140426e30* map)
{
    map->vtable = NiTMap_vftable_2;
    NiTMapBase_RemoveAll_TESObjectREFR(map);
    map->vtable = NiTMapBase_vftable_3;
    NiTMapBase_RemoveAll_TESObjectREFR(map);
    NiFree_void(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_dtor_TESObjectREFR

// @f4 0x140426e70
namespace ns_NiTMapBase_dtor_TESObjectREFR {
uint64_t NiTMapBase_RemoveAll_TESObjectREFR();
uint64_t NiFree_void(uint64_t);

extern unsigned char NiTMapBase_vftable_3[];

uint64_t NiTMapBase_dtor_TESObjectREFR(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_3);
    NiTMapBase_RemoveAll_TESObjectREFR();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_void(value3);
}
}   // namespace ns_NiTMapBase_dtor_TESObjectREFR

// @f4 0x140426ed0
namespace ns_BSAnimationGraphEvent_dtor {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void BSFixedString_dtor(RefSlot* slot);

// Releases both held references, the second one in tail position.
void BSAnimationGraphEvent_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace ns_BSAnimationGraphEvent_dtor

// @f4 0x140426f10
namespace ns_BSTextureExtra_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void NiExtraData_dtor(Object* apThis);

void BSTextureExtra_dtor(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	NiExtraData_dtor(apThis);
}
}   // namespace ns_BSTextureExtra_dtor

// @f4 0x140426f80
namespace ns_CurrentPlaneCollector_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct CurrentPlaneCollector_dtor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern "C" void CurrentPlaneCollector_dtor(CurrentPlaneCollector_dtor_Struct* self)
{
    void* ref = self->unk20;
    if (ref != nullptr) {
        long* counter = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(counter) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vtable[1])(ref);
        }
    }
    if (self->unk08 != 0) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x18);
}
}   // namespace ns_CurrentPlaneCollector_dtor
