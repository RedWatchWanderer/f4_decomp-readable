// Functions of Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>

// @f4 0x141a721c0
namespace ns_hknpCharacterRigidBody_findSupportingContacts_hkStepInfo_hkArray_int_hkContainerHeapAllocator {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hknpCharacterRigidBody_findSupportingContacts_hknpCharacterRigidBody(Object*, void*, void*, void*);

void hknpCharacterRigidBody_findSupportingContacts_hkStepInfo_hkArray_int_hkContainerHeapAllocator(Object* apArg1, void* apArg2, void* apArg3)
{
    hknpCharacterRigidBody_findSupportingContacts_hknpCharacterRigidBody(apArg1, apArg2, apArg3, &apArg1->m68);
}
}   // namespace ns_hknpCharacterRigidBody_findSupportingContacts_hkStepInfo_hkArray_int_hkContainerHeapAllocator

// @f4 0x141a721d0
namespace ns_hknpCharacterRigidBody_getGround_hknpCharacterRigidBody {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hknpCharacterRigidBody_getGround_hknpCharacterRigidBody_2(Object*, void*, void*, void*);

void hknpCharacterRigidBody_getGround_hknpCharacterRigidBody(Object* apArg1, void* apArg2, void* apArg3)
{
    hknpCharacterRigidBody_getGround_hknpCharacterRigidBody_2(apArg1, apArg2, apArg3, &apArg1->m68);
}
}   // namespace ns_hknpCharacterRigidBody_getGround_hknpCharacterRigidBody

// @f4 0x141a721e0
namespace ns_hknpCharacterRigidBody_setLinearAccelerationToMassModifier {
// An object holding a 16-byte vector at +0x50 (its earlier fields are not known here).
struct VectorHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	__m128 m_vector;  // 50

	void hknpCharacterRigidBody_setLinearAccelerationToMassModifier(const __m128& a_vector);
};

// Sets the vector.
void VectorHolder::hknpCharacterRigidBody_setLinearAccelerationToMassModifier(const __m128& a_vector)
{
	m_vector = a_vector;
}
}   // namespace ns_hknpCharacterRigidBody_setLinearAccelerationToMassModifier

// @f4 0x141a721f0
namespace ns_hknpCharacterRigidBody_setLinearVelocity {
class hknpShape;
class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpActionManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpConstraintAtomSolver;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSpaceSplitter;

struct hknpBodyIdBaseDiscriminant;

struct hknpMotionIdBaseDiscriminant;

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;                       // bit 0/1: static/dynamic (body in use), bit 3: active (guess)
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint64 uiAabb50;                      // hkAabb16 m_aabb (16 bytes), not used here
    hkUint64 uiAabb58;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
};

class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    // other body manager members, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // holds read access for one scope (name is a guess)
    struct ReadScope
    {
        hknpThreadSafetyCheck& m_check;
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
    };
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    // inertia, cage and solver fields, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;           // local space
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    void _getAngularVelocity(hkVector4f& angularVelocityOut) const
    {
        angularVelocityOut._setRotatedDir(m_orientation, m_angularVelocity);
    }
};

class hknpMotionManager
{
public:
    uint64_t uiUnknown0;                    // meaning unknown
    hkArray<hknpMotion, hkContainerHeapAllocator> motionStore;     // motion storage (name is a guess)
    // other motion manager members, not used here
    uint64_t uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
};

class hknpWorld : public hkReferencedObject
{
public:
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void activateBody(hknpBodyId bodyId);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_motionManager.motionStore[motionId.value()];
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    // hknpConstraintManager m_constraintManager, not used here
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    // hkIntSpaceUtil m_intSpaceUtil, not used here
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    // padding
    hkUint8 uiUnknown209;
    hkUint8 uiUnknown20A;
    hkUint8 uiUnknown20B;
    hkUint32 uiUnknown20C;
    // hkBlockStream<char> m_lastFrameContactData, not used here
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308;
    hkUint32 uiUnknown310;                  // m_contactSolverType (enum)
    hkUint32 uiUnknown314;                  // padding
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    // padding or unknown
    uint64_t uiUnknown328;
    // hknpSolverInfo m_solverInfo, not used here
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468;
    hkBool m_enableSolverDynamicScheduling;
    // padding
    hkUint8 uiUnknown471;
    hkUint8 uiUnknown472;
    hkUint8 uiUnknown473;
    hkUint32 uiUnknown474;
    // hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities, not used here
    uint64_t uiUnknown478, uiUnknown480;
    // hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities, not used here
    uint64_t uiUnknown488, uiUnknown490;
    hkBool m_deactivationEnabled;
    // padding
    hkUint8 uiUnknown499;
    hkUint8 uiUnknown49A;
    hkUint8 uiUnknown49B;
    hkUint32 uiUnknown49C;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    // padding
    hkUint8 uiUnknown4A9;
    hkUint8 uiUnknown4AA;
    hkUint8 uiUnknown4AB;
    hkUint32 uiUnknown4AC;
    // hknpWorldSignals m_signals, not used here
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    // hkBitField m_dirtyMaterials, not used here
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    // hkBitField m_dirtyQualities, not used here
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608;
    // hknpShapeManager m_shapeManager, not used here
    uint64_t uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    // padding
    hkUint8 uiUnknown659;
    hkUint8 uiUnknown65A;
    hkUint8 uiUnknown65B;
    hkUint32 uiUnknown65C;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    hkUint32 uiUnknown670;                  // m_simulationStage (enum)
    hkUint32 uiUnknown674;                  // padding
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    hkUint8 uiUnknown688;                   // m_simulationType (enum)
    hkBool m_mergeEventsBeforeDispatch;
    hkUint8 uiUnknown68A;                   // m_leavingBroadPhaseBehavior (enum)
    // padding
    hkUint8 uiUnknown68B;
    hkUint32 uiUnknown68C;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate);
    void setLinearAccelerationToMassModifier(const hkVector4f& newAcc);

    hknpBodyId m_bodyId;
    const hknpShape* m_shape;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141a721f0
void hknpCharacterRigidBody::setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate)
{
    const hknpMotion& motion = m_world->getMotion(m_world->getBody(m_bodyId).m_motionId);

    if (!newVel.allEqual<3>(motion.m_linearVelocity, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        {
            hkVector4f currentAcc;
            currentAcc.setSub(newVel, motion.m_linearVelocity);
            currentAcc.mul(timestep.reciprocal());
            setLinearAccelerationToMassModifier(currentAcc);
        }
        {
            hkVector4f angVel;
            motion._getAngularVelocity(angVel);
            m_world->setBodyVelocity(m_bodyId, newVel, angVel);
        }
    }
    else if (forceActivate)
    {
        m_world->activateBody(m_bodyId);
    }
}
}   // namespace ns_hknpCharacterRigidBody_setLinearVelocity

// @f4 0x141a724e0
namespace ns_hknpCharacterRigidBody_setPosition {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* self);
extern "C" void hknpWorld_setBodyTransform(void* self, uint32_t a, void* b, uint32_t c);

struct Cls {
    uint8_t unk00[0x10];
    int32_t unk10;
    uint8_t unk14[0xc];
    void* unk20;
};

struct Sub {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void hknpCharacterRigidBody_setPosition(Cls* self, void* src)
{
    Sub* sub = static_cast<Sub*>(self->unk20);
    int64_t idx = self->unk10;
    hknpThreadSafetyCheck_acquireReadAccess(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t* base = static_cast<uint8_t*>(sub->unk20);
    uint8_t* elem = base + (idx + idx * 8) * 0x10;
    hknpThreadSafetyCheck_releaseReadAccess(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t buf[0x40];
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    _mm_store_ps(reinterpret_cast<float*>(buf), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x20), v2);
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x30), v3);
    __m128 v4 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x30), v4);
    hknpWorld_setBodyTransform(self->unk20, static_cast<uint32_t>(self->unk10), buf, 1);
}
}   // namespace ns_hknpCharacterRigidBody_setPosition

// @f4 0x141a725c0
namespace ns_hknpCharacterRigidBody_onPreCollideSignal {
// Same code as 0x141f6acc0 (matched). Original name unknown.
struct Obj {
    char m_pad_0x0[0x70];
    int m_value;
};

void hknpCharacterRigidBody_onPreCollideSignal(Obj* self) { self->m_value = 0; }
}   // namespace ns_hknpCharacterRigidBody_onPreCollideSignal

// @f4 0x141a72890
namespace ns_hknpCharacterRigidBody_onPostSolveSignal {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void hknpCharacterRigidBody_onPostSolveSignal(Object* apArg1)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf6(apArg1);
        return;
    }
}
}   // namespace ns_hknpCharacterRigidBody_onPostSolveSignal

// @f4 0x141a728b0
namespace ns_hknpCharacterRigidBody_onCollisionDetectedForwarder {
// Same code as 0x1400d9800 (matched). Original name unknown.
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};

void hknpCharacterRigidBody_onCollisionDetectedForwarder(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_hknpCharacterRigidBody_onCollisionDetectedForwarder

// @f4 0x141a74020
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate

// @f4 0x141a74080
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_expandOne {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_hkSurfaceConstraintInfo_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_hkSurfaceConstraintInfo_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_expandOne

// @f4 0x141a740d0
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack(hkMemoryAllocator& a_allocator, const Matrix4& a_item);

    Matrix4* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array::hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack(hkMemoryAllocator& a_allocator, const Matrix4& a_item)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&a_allocator, this, sizeof(Matrix4));
    new (m_data + m_size) Matrix4(a_item);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack

// @f4 0x141a74140
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_reserve

// @f4 0x141a74190
namespace ns_hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpEvent_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpEvent_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpEvent_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpEvent_hknpCharacterRigidBody

// @f4 0x141a741a0
namespace ns_hkSignal1_MemberSlot_call_hknpCharacterRigidBody {
struct Object
{
    void hkSignal1_MemberSlot_call_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal1_MemberSlot_call_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpCharacterRigidBody

// @f4 0x141a741b0
namespace ns_hkSignal2_MemberSlot_call_hknpWorld_hknpStepInput_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpWorld_hknpStepInput_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpWorld_hknpStepInput_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpWorld_hknpStepInput_hknpCharacterRigidBody

// @f4 0x141a741c0
namespace ns_hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_hknpCharacterRigidBody

// @f4 0x141a741d0
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear {
// hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear();
};

void Object::hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear

// @f4 0x141a741e0
namespace ns_hkArray_clearAndDeallocate_hknpCharacterRigidBody {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator141a741e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 64-byte elements; the top bit of the capacity marks storage it does not own.
struct Array141a741e0 {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<Allocator141a741e0*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 64);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void hkArray_clearAndDeallocate_hknpCharacterRigidBody();
};

// Empties the array and releases its buffer when it owns one.
void Array141a741e0::hkArray_clearAndDeallocate_hknpCharacterRigidBody()
{
    size = 0;
    FreeBuffer();
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterRigidBody

// @f4 0x141a74240
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_expandOne {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_expandOne

// @f4 0x141a742d0
namespace ns_hknpPaddedManifold_0_init {
extern "C" {
extern __declspec(align(16)) const __m128 g_vectorfConstants_2_m128_f32_0;
extern __declspec(align(16)) const __m128 g_vectorfConstants_3_m128_f32_0;
}

struct Vec4 { __m128 m_quad; };

struct hknpPaddedManifold0
{
    int m_numPoints;                           // 0x00
    float m_minimumDistance;                   // 0x04
    unsigned char pad08[8];                    // 0x08
    Vec4 m_normal;                       // 0x10
    unsigned char pad20[0x10];                 // 0x20
    float m_distances[4];                      // 0x30
    Vec4 m_positions[4];                 // 0x40
    Vec4 m_gskPosition;                  // 0x80
    unsigned char m_manifoldType;              // 0x90
    unsigned char pad91[1];                    // 0x91
    unsigned char m_isNewSurface;              // 0x92
    unsigned char m_isNewManifold;             // 0x93
    int m_numVerticesOfQuad;                   // 0x94
    const void* m_materialB;                   // 0x98
    unsigned int m_shapeKeyA;                  // 0xa0
    unsigned int m_shapeKeyB;                  // 0xa4
    void* m_collisionCache;                    // 0xa8
    void* m_collisionCacheInMainMemory;        // 0xb0
    unsigned char padB8[0x28];                 // 0xb8
    Vec4 m_invInertiaAndMassFactorA;     // 0xe0
    Vec4 m_invInertiaAndMassFactorB;     // 0xf0

    void init(const Vec4& normal, const Vec4& position, float distance);
};

// src: PC_PDB_2019 0x141a742d0
void hknpPaddedManifold0::init(const Vec4& normal, const Vec4& position, float distance)
{
    __m128 fill = g_vectorfConstants_2_m128_f32_0;
    __m128* current = reinterpret_cast<__m128*>(this);
    for (int index = 15; index >= 0; --index)
    {
        __m128* destination = current;
        ++current;
        *destination = fill;
    }

    int* numPoints = &m_numPoints;
    m_isNewSurface = 1;
    m_isNewManifold = 1;
    m_shapeKeyA = 0xFFFFFFFF;
    m_shapeKeyB = 0xFFFFFFFF;
    m_invInertiaAndMassFactorA.m_quad = g_vectorfConstants_3_m128_f32_0;
    m_invInertiaAndMassFactorB.m_quad = g_vectorfConstants_3_m128_f32_0;
    *numPoints = 1;

    m_distances[0] = distance;
    m_distances[1] = distance;
    m_distances[2] = distance;
    m_distances[3] = distance;
    m_minimumDistance = distance;

    __m128 positionQuad = position.m_quad;
    m_positions[0].m_quad = positionQuad;
    m_positions[1].m_quad = positionQuad;
    m_positions[2].m_quad = positionQuad;
    m_positions[3].m_quad = positionQuad;
    m_normal.m_quad = normal.m_quad;
}
}   // namespace ns_hknpPaddedManifold_0_init

// @f4 0x141a74360
namespace ns_hknpPaddedManifold_0_initCommon {
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

union Blk {
    __m128 slot[16];
    struct {
        uint8_t pad0[0x92];
        bool enabledA;
        bool enabledB;
        uint8_t pad1[0xc];
        uint64_t key;
        uint8_t pad2[0x38];
        __m128 colorA;
        __m128 colorB;
    };
};

extern "C" void hknpPaddedManifold_0_initCommon(Blk* self)
{
    const __m128 zero = g_vectorfConstants_2_m128_f32_0;
    __m128* p = self->slot;
    for (int i = 15; i >= 0; --i)
        _mm_store_ps((float*)p++, zero);
    self->enabledA = true;
    self->enabledB = true;
    self->key = (uint64_t)-1;
    self->colorA = g_vectorfConstants_3_m128_f32_0;
    self->colorB = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hknpPaddedManifold_0_initCommon

// @f4 0x141a743b0
namespace ns_hknpManifoldProcessedEvent_involvesTriggerMaterial {
struct Record {
    char unk00[0x24];
    unsigned int flags;  // 24
};

struct View {
    char unk00[0x20];
    Record* record;  // 20
};

// src: reasoned; the record flag bit 21 (0x200000). Name unknown.
unsigned int hknpManifoldProcessedEvent_involvesTriggerMaterial(const View* view)
{
    return view->record->flags & 0x200000;
}
}   // namespace ns_hknpManifoldProcessedEvent_involvesTriggerMaterial

// @f4 0x141a743c0
namespace ns_hknpCharacterRigidBody_isActive {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x478];
    Object4* m4a0; // +0x4a0
    uint8_t pad4a8[0x1e8];
    unsigned char m690; // +0x690
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x37];
    int m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
};

struct Object6
{
    unsigned char m0; // +0x0
};

void hknpThreadSafetyCheck_acquireReadAccess(void*, void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpCharacterRigidBody_isActive(Object* apArg1, Object6* apArg2)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m10;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m20->m690, apArg2);
    Object3* value3 = (Object3*)((uint8_t*)value->m20 + (value2 * 144));
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    if ((value3->m40 & 8) == 0)
    {
        Object5* sub = (Object5*)((void**)apArg1->m20->m4a0->m18)[(__int64)value3->m78];
        if (sub->m59 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
        apArg2->m0 = 0;
    }
    else
    {
        apArg2->m0 = 1;
    }
    return apArg2;
}
}   // namespace ns_hknpCharacterRigidBody_isActive

// @f4 0x141a74470
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody {
int hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody

// @f4 0x141a74490
namespace ns_hkSignal1_MemberSlot_matchMethod_hknpCharacterRigidBody {
int hkSignal1_MemberSlot_matchMethod_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal1_MemberSlot_matchMethod_hknpCharacterRigidBody

// @f4 0x141a744b0
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody_2 {
int hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody_2

// @f4 0x141a744d0
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody_3 {
int hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody_3(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpCharacterRigidBody_3

// @f4 0x141a744f0
namespace ns_hkArray_pushBack_hknpCharacterRigidBody_ContactPointInfo {
struct Matrix
{
    __m128 columns[4];
};

struct MatrixArray
{
    Matrix* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HeapAllocator* allocator, MatrixArray* array, uint32_t elementSize);

void hkArray_pushBack_hknpCharacterRigidBody_ContactPointInfo(MatrixArray* array, const Matrix& value)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(Matrix));
    }
    new (array->entries + array->count) Matrix(value);
    ++array->count;
}
}   // namespace ns_hkArray_pushBack_hknpCharacterRigidBody_ContactPointInfo

// @f4 0x141a74560
namespace ns_hkArray_reserve_hknpCharacterRigidBody {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_hknpCharacterRigidBody(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserve_hknpCharacterRigidBody
