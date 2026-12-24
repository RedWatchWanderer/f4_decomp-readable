// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include <math.h>
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "NiExtraData.h"
#include "BSFixedString.h"

// @f4 0x1404064a0
namespace ns_TESObjectREFR_InitHavokForPrimitiveTrigger {
extern __declspec(thread) unsigned etMemContextS_2; // thread memory context

struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
};

class hknpShape : public hkReferencedObject
{
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags
{
    TRIGGER_BODY_FLAG = 0x10
};

struct hknpBodyCinfo
{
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

struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    char materialState[0x3e];
};

class hknpMotionCinfo
{
  public:
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
        m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo*, int);
};
class EngineAllocated
{
  public:
    // The caller tests for null before invoking each constructor.
    static void* operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem : public EngineAllocated
{
  public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct bhkWorld;
struct NiAVObject;

struct hknpBodyId
{
    unsigned value;
};
class bhkNPCollisionObject : public EngineAllocated
{
  public:
    bhkNPCollisionObject(unsigned, bhkPhysicsSystem&);
    hknpBodyId GetBodyId() const;
    struct Methods
    {
        void* destroy;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* objectMethods[38];
        void (*SetSceneObject)(bhkNPCollisionObject*, NiAVObject*);
        void* bodyMethods[4];
        void (*CreateInstance)(bhkNPCollisionObject*, bhkWorld*);
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    }* methods;
    long refCount;
    NiAVObject* sceneObject;
    char collisionState[0x30 - 0x18];
};

struct hknpEventHandlerInput;
struct hknpEvent;
namespace ActiveTriggers
{
void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
}
struct hknpEventSignal;
class hknpWorld
{
};
struct hknpBSWorld : hknpWorld
{
};
struct bhkWorld
{
    char state[0x60];
    hknpBSWorld* world;
};
class NiExtraData : public EngineAllocated
{
    char state[24];
};
struct BSXFlags : NiExtraData
{
    BSXFlags(int);
    unsigned flags;
    unsigned reserved;
};
class NiObjectNET
{
};
struct NiAVObject : NiObjectNET
{
    char transform[0x6c];
    float scale;
};
struct NiUpdateData
{
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

struct BGSPrimitive
{
    enum PrimitiveType
    {
        None,
        Box,
        Sphere
    };
    void* methods;
    PrimitiveType eType;
    NiPoint3 Radii;
};
struct CollisionData
{
    unsigned layer;
};
class hknpConvexShape : public hknpShape
{
  public:
    struct BuildConfig
    {
        char settings[56];
        BuildConfig();
    };
};

// The primary virtual table supplies Get3D at slot 140.
struct ReferenceMethods
{
    void* baseMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
static inline ReferenceMethods* GetMethods(TESObjectREFR* ref)
{
    return *reinterpret_cast<ReferenceMethods**>(ref);
}
extern float fBS2HkScaleSC_TESObjectREFR; // World units to physics units.
extern hkVector4f g_vectorfConstants_2_m128_f32_0;

extern double real_3ff0000000000000;
extern BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList*);
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern void TESObjectREFR_SetScale(TESObjectREFR*, float);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f&, float, const hknpConvexShape::BuildConfig&);
class hknpSphereShape : public hknpConvexShape
{
};
extern hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f&, float);
extern CollisionData* ExtraDataList_GetCollisionData(const ExtraDataList*);
extern bool NiObjectNET_AddExtraData_NiExtraData(NiObjectNET*, NiExtraData*);
// Event type zero selects the contact signal.
extern hknpEventSignal& hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(hknpWorld*, int, hknpBodyId);
typedef void (*ContactHandler)(const hknpEventHandlerInput&, const hknpEvent&);
// The signal passes the same two-argument callback to both subscription operations.
extern bool hkSignal2_hasSubscription(hknpEventSignal*, void*, ContactHandler);
// The subscription slot returned here is unused.
extern void* hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(hknpEventSignal*, ContactHandler, const char*);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock
{
    enum Mode
    {
        Read,
        Write,
        None
    };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            world = owner->world;
            if (world)
                hknpBSWorld_markForWrite(world);
        }
        else
        {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world)
        {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// The shared class lacks this method. The first argument is the reference used for Get3D.
// src: PC_PDB_2019 0x1404064a0
void InitHavokForPrimitiveTrigger(TESObjectREFR* self)
{
    MemoryContextScope context(50);
    BGSPrimitive* primitive = ExtraDataList_GetPrimitive(self->spExtraList.pPtr);
    if (!self->pParentCell)
        return;
    bhkWorld* world = TESObjectCELL_GetbhkWorld(self->pParentCell);
    if (!world || !primitive)
        return;
    TESObjectREFR_SetScale(self, 1.0f);
    GetMethods(self)->Get3D(self)->scale = (float)fabs(real_3ff0000000000000);
    NiUpdateData UpdateData;
    NiAVObject_Update(GetMethods(self)->Get3D(self), UpdateData);
    hknpShape* shape = 0;
    bool box = false;
    {
        MemoryContextScope shapeContext(55);
        const NiPoint3& bounds = primitive->Radii;
        if (primitive->eType == BGSPrimitive::Box && bounds.x > 0.0f && bounds.y > 0.0f && bounds.z > 0.0f)
        {
            hkVector4f halfExt;
            const NiPoint3& radii = primitive->Radii;
            halfExt(0) = radii.x * fBS2HkScaleSC_TESObjectREFR;
            halfExt(1) = radii.y * fBS2HkScaleSC_TESObjectREFR;
            halfExt(2) = radii.z * fBS2HkScaleSC_TESObjectREFR;
            halfExt(3) = 0;
            shape = hknpConvexShape_createFromHalfExtents(halfExt, 0.01f, hknpConvexShape::BuildConfig());
            box = true;
        }
        else if (primitive->eType == BGSPrimitive::Sphere && bounds.x > 0.0f)
        {
            shape = hknpSphereShape_createSphereShape(g_vectorfConstants_2_m128_f32_0, primitive->Radii.x * fBS2HkScaleSC_TESObjectREFR);
        }
        if (!shape)
            shape = hknpSphereShape_createSphereShape(g_vectorfConstants_2_m128_f32_0, fBS2HkScaleSC_TESObjectREFR);
    }
    CollisionData* collision = ExtraDataList_GetCollisionData(self->spExtraList.pPtr);
    hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = (collision ? collision->layer : 22) | 0x50000;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = shape;
    body.m_flags.orWith(TRIGGER_BODY_FLAG);
    body.m_materialId = hknpMaterialId(systemData->m_materials.getSize());
    hknpMaterial& material = systemData->m_materials.expandOne();
    material.m_triggerType = 1;
    if (!box || NiPoint3::ZERO.x != self->data.Angle.x || NiPoint3::ZERO.y != self->data.Angle.y ||
        NiPoint3::ZERO.z != self->data.Angle.z)
    {
        material.m_triggerType = 2;
        material.m_triggerManifoldTolerance = 0.1f;
    }
    material.synchronizeFlags();
    systemData->m_referencedObjects.pushBack(shape);
    shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
    systemData->removeReference();
    {
        MemoryContextScope flagContext(60);
        BSXFlags* flags = new BSXFlags(2);
        NiObjectNET_AddExtraData_NiExtraData(GetMethods(self)->Get3D(self), flags);
    }
    MemoryContextScope objectContext(65);
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0, *system);
    object->methods->SetSceneObject(object, GetMethods(self)->Get3D(self));
    object->methods->SetWorld(object, world);
    WorldLock lock(world);
    hknpBSWorld* physicsWorld = world->world;
    hknpEventSignal& event = hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(physicsWorld, 0, object->GetBodyId());
    if (!hkSignal2_hasSubscription(&event, 0, ActiveTriggers::ContactEvent))
        hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(&event, ActiveTriggers::ContactEvent, "TrapListener");
}
}   // namespace ns_TESObjectREFR_InitHavokForPrimitiveTrigger

// @f4 0x1404070d0
namespace ns_TESObjectREFR_InitHavokForAcousticSpace {
extern __declspec(thread) unsigned etMemContextS_2; // thread memory context

struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
};

class hknpShape : public hkReferencedObject
{
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>
{
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags
{
    TRIGGER_BODY_FLAG = 0x10
};

struct hknpBodyCinfo
{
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

struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    char materialState[0x3e];
};

class hknpMotionCinfo;

class EngineAllocated
{
  public:
    // The caller tests for null before invoking each constructor.
    static void* operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem : public EngineAllocated
{
  public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct bhkWorld;
struct NiAVObject;

struct hknpBodyId
{
    unsigned value;
};
class bhkNPCollisionObject : public EngineAllocated
{
  public:
    bhkNPCollisionObject(unsigned, bhkPhysicsSystem&);
    hknpBodyId GetBodyId() const;
    struct Methods
    {
        void* destroy;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* objectMethods[38];
        void (*SetSceneObject)(bhkNPCollisionObject*, NiAVObject*);
        void* bodyMethods[4];
        void (*CreateInstance)(bhkNPCollisionObject*, bhkWorld*);
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    }* methods;
    long refCount;
    NiAVObject* sceneObject;
    char collisionState[0x30 - 0x18];
};

struct hknpEventHandlerInput;
struct hknpEvent;
namespace BGSAcousticSpaceListener
{
void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
}
struct hknpEventSignal;
class hknpWorld
{
};
struct hknpBSWorld : hknpWorld
{
};
struct bhkWorld
{
    char state[0x60];
    hknpBSWorld* world;
};
struct BSXFlags : NiExtraData
{
    unsigned flags;
    unsigned reserved;
};
class NiObjectNET
{
};
struct NiAVObject : NiObjectNET
{
    char transform[0x6c];
    float scale;
};
struct NiUpdateData
{
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

struct BGSPrimitive
{
    enum PrimitiveType
    {
        None,
        Box,
        Sphere
    };
    void* methods;
    PrimitiveType eType;
    NiPoint3 Radii;
};
class hknpConvexShape : public hknpShape
{
  public:
    struct BuildConfig
    {
        char settings[56];
        BuildConfig();
    };
};

// The primary virtual table supplies Get3D at slot 140.
struct ReferenceMethods
{
    void* baseMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
static inline ReferenceMethods* GetMethods(TESObjectREFR* ref)
{
    return *reinterpret_cast<ReferenceMethods**>(ref);
}
extern float fBS2HkScaleSC_TESObjectREFR; // World units to physics units.

extern double real_3ff0000000000000;
extern BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList*);
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern void TESObjectREFR_SetScale(TESObjectREFR*, float);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f&, float, const hknpConvexShape::BuildConfig&);

struct CreateFlags
{
    CreateFlags() {}
};
extern BSFixedString BSXFlags_TagS;
// The returned extra data supplies the flags field. The factory has no captures.
extern BSXFlags* NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4(NiObjectNET*, const BSFixedString&, const CreateFlags&);
// Event type zero selects the contact signal.
extern hknpEventSignal& hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(hknpWorld*, int, hknpBodyId);
typedef void (*ContactHandler)(const hknpEventHandlerInput&, const hknpEvent&);
// The subscription slot returned here is unused.
extern void* hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(hknpEventSignal*, ContactHandler, const char*);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock
{
    enum Mode
    {
        Read,
        Write,
        None
    };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            world = owner->world;
            if (world)
                hknpBSWorld_markForWrite(world);
        }
        else
        {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world)
        {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

static __forceinline hkVector4f MakeHalfExtents(NiPoint3 radii)
{
    hkVector4f halfExt;
    const float scale = fBS2HkScaleSC_TESObjectREFR;
    halfExt(0) = radii.x * scale;
    halfExt(1) = radii.y * scale;
    halfExt(3) = 0.0f;
    halfExt(2) = radii.z * scale;
    return halfExt;
}

// The shared class lacks this method. The first argument is the reference used for Get3D.
// src: PC_PDB_2019 0x1404070d0
void InitHavokForAcousticSpace(TESObjectREFR* self)
{
    MemoryContextScope context(54);
    BGSPrimitive* primitive = ExtraDataList_GetPrimitive(self->spExtraList.pPtr);
    if (!self->pParentCell)
        return;
    bhkWorld* world = TESObjectCELL_GetbhkWorld(self->pParentCell);
    if (!world || !primitive)
        return;
    TESObjectREFR_SetScale(self, 1.0f);
    GetMethods(self)->Get3D(self)->scale = (float)fabs(real_3ff0000000000000);
    NiUpdateData UpdateData;
    NiAVObject_Update(GetMethods(self)->Get3D(self), UpdateData);

    hknpShape* shape = hknpConvexShape_createFromHalfExtents(
        MakeHalfExtents(primitive->Radii), 0.01f, hknpConvexShape::BuildConfig());
    hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 21 | 0x50000;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = shape;
    body.m_flags.orWith(TRIGGER_BODY_FLAG);
    body.m_materialId = hknpMaterialId(systemData->m_materials.getSize());

    hknpMaterial& material = systemData->m_materials.expandOne();
    material.m_triggerType = 1;
    if (NiPoint3::ZERO.x != self->data.Angle.x || NiPoint3::ZERO.y != self->data.Angle.y ||
        NiPoint3::ZERO.z != self->data.Angle.z)
    {
        material.m_triggerType = 2;
        material.m_triggerManifoldTolerance = 0.1f;
    }
    material.synchronizeFlags();

    systemData->m_referencedObjects.pushBack(shape);
    shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
    systemData->removeReference();

    BSXFlags* flags = NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4(GetMethods(self)->Get3D(self), BSXFlags_TagS, CreateFlags());
    flags->flags |= 2;
    bhkNPCollisionObject* object;
    {
        MemoryContextScope objectContext(65);
        object = new bhkNPCollisionObject(0, *system);
        object->methods->SetSceneObject(object, GetMethods(self)->Get3D(self));
        object->methods->SetWorld(object, world);
    }
    if (object->GetBodyId().value != 0x7fffffff)
    {
        WorldLock lock(world);
        hknpBSWorld* physicsWorld = world->world;
        hknpEventSignal& event = hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(physicsWorld, 0, object->GetBodyId());
        hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(&event, BGSAcousticSpaceListener::ContactEvent, "AcousticSpace");
    }
}
}   // namespace ns_TESObjectREFR_InitHavokForAcousticSpace
