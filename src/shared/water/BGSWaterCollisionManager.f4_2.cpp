// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1407d8760
namespace ns_BGSWaterCollisionManager_bhkWaterfall_dtor {
struct hknpEventHandlerInput;
struct hknpEvent;
struct bhkWorld;

struct hkBool
{
    char m_bool;
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

template <class P0, class P1>
class hkSignal2;

class hknpWorld
{
public:
    hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>* hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(int32_t eventType, hknpBodyId bodyId);
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId();
    bhkWorld* GetWorld();
    hknpWorld* AccessWorld();
};

struct BSIntrusiveRefCounted
{
    uint32_t refCount;
};

class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted
    {
    public:
        virtual ~BGSWaterUpdateI();

        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        bhkNPCollisionObject* collisionObject;
    };

    class bhkWaterfall : public BGSWaterUpdateI
    {
    public:
        virtual ~bhkWaterfall();
        void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
    };
};

template <class P0, class P1>
class hkSignal2
{
public:
    hkBool unsubscribe(BGSWaterCollisionManager::bhkWaterfall* object, void (BGSWaterCollisionManager::BGSWaterUpdateI::*method)(P0, P1));
};

BGSWaterCollisionManager::bhkWaterfall::~bhkWaterfall()  // src: RTTI
{
    if (collisionObject && collisionObject->GetWorld())
    {
        bhkNPCollisionObject* object = collisionObject;
        object->AccessWorld()->hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(0, object->GetBodyId())
            ->unsubscribe(this, static_cast<void (BGSWaterUpdateI::*)(const hknpEventHandlerInput&, const hknpEvent&)>(&bhkWaterfall::BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent));
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_dtor

// @f4 0x1407d8950
#pragma push_macro("g_vectorfConstants")
namespace ns_BGSWaterCollisionManager_AutoWater_ctor {
#define g_vectorfConstants g_vectorfConstants_2

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;       // thread is inside a physics step

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);

static inline void* AllocateFromManager(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
class hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        char m_massConfig[16];
        hkTransformf *m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
        BuildConfig();
    };
    static hknpConvexShape* createFromAabb(const hkAabb&, float, const BuildConfig&);
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial {
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    char materialState[0x3f];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct hknpBodyId {
    hkUint32 m_value;
};

class bhkNPCollisionObject {
public:
    struct VTable {
        void* destructor;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* methods[0x170 / 8 - 2];
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    };
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);
    hknpBodyId GetBodyId() const;

    VTable* vtable;
    long refCount;
    char objectState[0x24];
};

struct hknpEventHandlerInput;
struct hknpEvent;
struct hknpEventSignal;
extern hknpEventSignal& hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(hknpBSWorld*, int, hknpBodyId);

class BSIntrusiveRefCounted { protected: unsigned refCount; };
namespace BGSWaterCollisionManager { class BGSWaterUpdateI; }
typedef void (BGSWaterCollisionManager::BGSWaterUpdateI::*WaterHandler)(const hknpEventHandlerInput&,const hknpEvent&);
namespace BGSWaterCollisionManager {
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        BGSWaterUpdateI();
        virtual ~BGSWaterUpdateI();
        void onTriggerEvent(const hknpEventHandlerInput&, const hknpEvent&);
        unsigned uiFlags;
        char ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        bhkNPCollisionObject* spColObj;
        char RemovePostUpdate[48];
    };
    class AutoWater : public BGSWaterUpdateI {
    public:
        AutoWater(const hkAabb&, bhkWorld&);
        virtual ~AutoWater();
        hkAabb Aabb;
    };
}

extern void* hkSignal2_subscribe_BGSWaterCollisionManager(hknpEventSignal*, BGSWaterCollisionManager::AutoWater*, WaterHandler, const char*);

// src: PC_PDB_2019 0x1407d8950
BGSWaterCollisionManager::AutoWater::AutoWater(const hkAabb& arAabb, bhkWorld& arPhysicsWorld) : Aabb(arAabb) {
    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 0x2000b;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = hknpConvexShape::createFromAabb(arAabb, 0.01f, hknpConvexShape::BuildConfig());
    body.m_flags.orWith(HKNP_BODY_FLAG_BOUND);
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    hknpMaterial& material = data->m_materials.expandOne();
    material.m_triggerType = 2;
    material.synchronizeFlags();
    data->m_referencedObjects.pushBack(body.m_shape);
    body.m_shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
    data->removeReference();
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0,*system);
    bhkNPCollisionObject* previous = spColObj;
    if (previous != object) {
        if (object) _InterlockedIncrement(&object->refCount);
        spColObj = object;
        if (previous) {
            unsigned count = _InterlockedDecrement(&previous->refCount);
            if (!count) previous->vtable->DeleteThis(previous);
        }
    }
    spColObj->vtable->SetWorld(spColObj, &arPhysicsWorld);
    WorldLock lock(&arPhysicsWorld);
    hknpBSWorld* world = arPhysicsWorld.world;
    hkSignal2_subscribe_BGSWaterCollisionManager(&hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(world,0,spColObj->GetBodyId()),this,&BGSWaterUpdateI::onTriggerEvent,"AutoWater");
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_ctor
#pragma pop_macro("g_vectorfConstants")
