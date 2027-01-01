// Functions of shared/havok/FOCollisionListener in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#include <intrin.h>
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpEvent.h"
#include "types/GrenadeProjectile.h"

// @f4 0x140630c70  shared/havok/FOCollisionListener.cpp:141
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_FOCollisionListener_OnContactImpulseEvent {
#define HK_DISABLE_MATH_CONSTRUCTORS
extern void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck*);
extern void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck*);
struct CollisionFilterInfo
{
    unsigned bits;
    unsigned group() const { return bits >> 16; }
    unsigned layer() const { return bits & 0x7f; }
    bool isCharacter() const
    {
        unsigned id = layer();
        return id == 8 || id == 32 || id == 33;
    }
    bool hasGroup17() const { return (bits & 0x1f00) == 0x1100; }
};
class hknpBody
{
  public:
    hkVector4f m_transform[4];
    unsigned m_flags;
    CollisionFilterInfo m_collisionFilterInfo;
    const hknpShape* m_shape;
    char m_aabb[16];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    char bodyData[0x90 - 0x6c];
};
class hknpMotion
{
  public:
    hkVector4f m_centerOfMassAndMassFactor, m_orientation;
    hkHalf m_inverseInertia[4];
    char velocityData[0x80 - 0x28];
    hkSimdFloat32 getInverseMass() const
    {
        hkVector4f inertia;
        inertia.load<4>(m_inverseInertia);
        return inertia.getComponent<3>();
    }
    hkSimdFloat32 getMass() const
    {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};
class hknpWorld
{
  public:
    char worldSettings[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;
    char bodyManager[0xe0 - 0x28];
    hknpMotion* m_motionManager_m_motions_m_data;
    char motionManager[0x690 - 0xe8];
    hknpThreadSafetyCheck threadSafety;
    struct ReadAccess
    {
        hknpThreadSafetyCheck* check;
        ReadAccess(hknpThreadSafetyCheck* object) : check(object) { hknpThreadSafetyCheck_acquireReadAccess(check); }
        ~ReadAccess() { hknpThreadSafetyCheck_releaseReadAccess(check); }
    };
    hknpThreadSafetyCheck* access() { return &threadSafety; }
    const hknpBody& getBody(hknpBodyId id)
    {
        ReadAccess lock(access());
        const hknpBody& result = m_bodyManager_m_bodies_m_data[int(id.value())];
        return result;
    }
    const hknpMotion& getMotion(hknpMotionId id)
    {
        ReadAccess lock(access());
        const hknpMotion& result = m_motionManager_m_motions_m_data[int(id.value())];
        return result;
    }
};
struct hknpEventHandlerInput
{
    hknpWorld* m_world;
};
struct hknpStreamContactJacobian
{
    unsigned short flags;
    unsigned char m_numPoints;
};
struct ManifoldHeader
{
    char solverData[16];
    unsigned shapeKey[2];
    char materialData[4];
    unsigned char m_numContactPoints;
    char properties[19];
};
namespace hknpStreamContactSolverTypes
{
struct JacModMfoldData
{
    unsigned shapeKey[2];
};
struct JacModHdr;
}
extern hknpStreamContactSolverTypes::JacModHdr* hknpStreamContactJacobianUtil_getJacModHdr(const hknpStreamContactJacobian*);
// The stream returns the two shape keys in the first fields of its manifold data.
extern hknpStreamContactSolverTypes::JacModMfoldData* hknpStreamContactJacobianUtil_getJacModMfoldData(
    const hknpStreamContactSolverTypes::JacModHdr*);
class hknpContactSolverEvent : public hknpEvent
{
  public:
    hknpBodyId m_bodyIds[2];
    union {
        const ManifoldHeader* manifolds;
        const hknpStreamContactJacobian* stream;
    } m_contactJacobian;
    unsigned char m_manifoldIndex, m_contactSolverType;
    char solverStatus[0x30 - 0x1a];
};
struct hknpContactImpulseEvent : hknpContactSolverEvent
{
    float m_contactImpulses[4];
    unsigned getShapeKey(int body) const
    {
        if (m_contactSolverType == hknpContactSolverType::MX)
            return m_contactJacobian.manifolds[m_manifoldIndex].shapeKey[body];
        return hknpStreamContactJacobianUtil_getJacModMfoldData(hknpStreamContactJacobianUtil_getJacModHdr(m_contactJacobian.stream))->shapeKey[body];
    }
};
class bhkNPCollisionObject
{
  public:
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    char collisionData[16];
    NiAVObject* m_pkSceneObject;
    NiAVObject* GetTarget() const { return m_pkSceneObject; }
};
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);
// The primary table supplies the two type tests at slots 182 and 199.
struct ReferenceQueries
{
    void* formMethods[182];
    void* (*AsProjectile)(TESObjectREFR*);
    void* projectileMethods[16];
    bool (*IsGrenade)(TESObjectREFR*);
};
static inline const ReferenceQueries* queries(TESObjectREFR* ref)
{
    return *reinterpret_cast<const ReferenceQueries* const*>(ref);
}
template <class T> class NiPointer
{
  public:
    T* m_pObject;
    explicit NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct BGSCollisionSoundEvent
{
    unsigned materialA, materialB;
    NiPoint3 position;
    float velocity;
};
struct ImpactEvents
{
    char manager[16];
    struct Sink
    {
        virtual ~Sink();
        virtual void Notify(const BGSCollisionSoundEvent&, void*);
    } sink;
};
extern ImpactEvents* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern const float fHk2BSScaleSC_FOCollisionListener;
extern const hkVector4f vHk2BSScaleSC_FOCollisionListener;
extern void hknpContactSolverEvent_calculateContactPointPositions(const hknpContactSolverEvent*, hknpWorld*, hkcdManifold4*);
extern unsigned bhkUtilFunctions_GetMaterialForShape(const hknpShape*, unsigned);

extern void GrenadeProjectile_ReportCollision(GrenadeProjectile*, const hknpContactImpulseEvent&, const NiPoint3A&,
                          const NiPoint3A&);
class FOCollisionListener
{
  public:
    void OnContactImpulseEvent(const hknpEventHandlerInput&, const hknpEvent&);

  protected:
    void StoreObjectDamageHelper(float, bhkNPCollisionObject*, bhkNPCollisionObject*, TESObjectREFR*,
                                 TESObjectREFR*);
};
// src: PC_PDB_2019 0x140630c70
void FOCollisionListener::OnContactImpulseEvent(const hknpEventHandlerInput& input, const hknpEvent& event)
{
    const hknpContactImpulseEvent& impulseEvent = static_cast<const hknpContactImpulseEvent&>(event);
    hkcdManifold4 manifold;
    hknpContactSolverEvent_calculateContactPointPositions(&impulseEvent, input.m_world, &manifold);
    hkVector4f sum;
    sum.setZero();
    float ftotalImpulseHK = 0;
    for (int i = 0; i < (impulseEvent.m_contactSolverType == 1
                             ? int(impulseEvent.m_contactJacobian.manifolds[impulseEvent.m_manifoldIndex].m_numContactPoints)
                             : int(impulseEvent.m_contactJacobian.stream->m_numPoints));
         ++i)
    {
        float fpointImpulse = impulseEvent.m_contactImpulses[i];
        if (fpointImpulse > 0)
        {
            sum.m_quad =
                _mm_add_ps(sum.m_quad, _mm_mul_ps(_mm_set1_ps(fpointImpulse), manifold.m_positions[i].m_quad));
            ftotalImpulseHK += fpointImpulse;
        }
    }
    __declspec(align(16)) NiPoint3A location;
    _mm_store_ps(&location.x,
                 _mm_mul_ps(_mm_mul_ps(_mm_set1_ps(1.0f / ftotalImpulseHK), sum.m_quad), vHk2BSScaleSC_FOCollisionListener.m_quad));
    const hknpBody& a = input.m_world->getBody(impulseEvent.m_bodyIds[0]);
    const hknpBody& b = input.m_world->getBody(impulseEvent.m_bodyIds[1]);
    const hknpMotion& ma = input.m_world->getMotion(a.m_motionId);
    const hknpMotion& mb = input.m_world->getMotion(b.m_motionId);
    float maxVelocity = 0;
    if (!(a.m_flags & 5))
        maxVelocity = ftotalImpulseHK / ma.getMass().getReal();
    if (!(b.m_flags & 5))
    {
        const float speedA = maxVelocity;
        const float speedB = ftotalImpulseHK / mb.getMass().getReal();
        maxVelocity = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&speedA), _mm_load_ss(&speedB)));
    }
    float velocity = fHk2BSScaleSC_FOCollisionListener * maxVelocity;
    if (velocity >= 30)
    {
        CollisionFilterInfo fa = a.m_collisionFilterInfo, fb = b.m_collisionFilterInfo;
        if (fa.group() == fb.group())
        {
            if (fa.isCharacter())
                return;
        }
        else if (fa.isCharacter())
        {
            if (fa.hasGroup17())
                return;
        }
        else if (fb.isCharacter() && fb.hasGroup17())
            return;
        if (a.m_shape && b.m_shape)
        {
            unsigned iska = impulseEvent.getShapeKey(0);
            unsigned iskb = impulseEvent.getShapeKey(1);
            unsigned materialA = bhkUtilFunctions_GetMaterialForShape(a.m_shape, iska);
            unsigned materialB = bhkUtilFunctions_GetMaterialForShape(b.m_shape, iskb);
            BGSCollisionSoundEvent evt;
            evt.materialA = materialA;
            evt.materialB = materialB;
            evt.position.x = location.x;
            evt.position.y = location.y;
            evt.position.z = location.z;
            evt.velocity = velocity;
            BSTSingletonSDMBase_pinstanceS_BGSImpactManager->sink.Notify(evt, 0);
        }
    }
    bhkNPCollisionObject* pcolA = bhkNPCollisionObject::Getbhk(a);
    NiAVObject* nodeA = pcolA ? pcolA->GetTarget() : 0;
    bhkNPCollisionObject* pcolB = bhkNPCollisionObject::Getbhk(b);
    NiAVObject* pavB = pcolB ? pcolB->GetTarget() : 0;
    NiPointer<TESObjectREFR> sprefA(0);
    NiPointer<TESObjectREFR> refB(0);
    if (nodeA)
    {
        TESObjectREFR* obj = TESObjectREFR_FindReferenceFor3D(nodeA);
        if (obj)
        {
            obj->IncRefCount();
            sprefA.m_pObject = obj;
        }
    }
    if (pavB)
    {
        TESObjectREFR* obj = TESObjectREFR_FindReferenceFor3D(pavB);
        if (obj)
        {
            obj->IncRefCount();
            refB.m_pObject = obj;
        }
    }
    velocity = fabsf(velocity);
    if (velocity >= 500)
    {
        StoreObjectDamageHelper(velocity, pcolA, pcolB, sprefA.m_pObject, refB.m_pObject);
        StoreObjectDamageHelper(velocity, pcolB, pcolA, refB.m_pObject, sprefA.m_pObject);
    }
    __declspec(align(16)) NiPoint3A contactNormal;
    _mm_store_ps(&contactNormal.x, manifold.m_normal.m_quad);
    if (sprefA.m_pObject && queries(sprefA.m_pObject)->AsProjectile(sprefA.m_pObject) &&
        queries(sprefA.m_pObject)->IsGrenade(sprefA.m_pObject))
        GrenadeProjectile_ReportCollision(static_cast<GrenadeProjectile*>(sprefA.m_pObject), impulseEvent, location, contactNormal);
    if (refB.m_pObject && queries(refB.m_pObject)->AsProjectile(refB.m_pObject) &&
        queries(refB.m_pObject)->IsGrenade(refB.m_pObject))
        GrenadeProjectile_ReportCollision(static_cast<GrenadeProjectile*>(refB.m_pObject), impulseEvent, location, contactNormal);
}
}   // namespace ns_FOCollisionListener_OnContactImpulseEvent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1406314d0  shared/havok/FOCollisionListener.cpp:108
namespace ns_FOCollisionListener_StoreObjectDamageHelper {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    bool DropReference() { return _InterlockedDecrement(&refCount) == 0; }

private:
    volatile long refCount;
};

class bhkNPCollisionObject : public NiRefObject {};

class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }

private:
    void* source;
    void* target;
    unsigned iActorCauseID;
    volatile long iRefCount;
};

class TESFileArray;
class TESObjectREFR
{
public:
    bool IsDestructible() const { return (static_cast<unsigned char>(iFormFlags >> 24) & 1) != 0; }
    bool IsDestroyed() const { return (static_cast<unsigned char>(iFormFlags >> 23) & 1) != 0; }

    void* GetDamageBlocker()
    {
        typedef void* (*Query)(TESObjectREFR*);
        return reinterpret_cast<Query>(dispatch[0x5b0 / sizeof(void*)])(this);
    }

    ActorCause* GetActorCause()
    {
        typedef ActorCause* (*Query)(TESObjectREFR*);
        return reinterpret_cast<Query>(dispatch[0x330 / sizeof(void*)])(this);
    }

private:
    void** dispatch;
    TESFileArray* SourceFiles;
    unsigned iFormFlags;
};

extern "C" float bhkNPCollisionObject_GetMass(const bhkNPCollisionObject* body);
extern "C" float TESHavokUtilities_GetDamageForImpact(float mass, float velocity);
extern "C" void ActorCause_DecRefCount(ActorCause* cause);

class CollisionObjectPtr
{
public:
    CollisionObjectPtr() : object(0) {}

    void Reset(bhkNPCollisionObject* body)
    {
        if (body != object)
        {
            if (body)
                body->IncRefCount();
            if (object && object->DropReference())
                object->DeleteThis();
            object = body;
        }
    }

    ~CollisionObjectPtr()
    {
        if (object && object->DropReference())
            object->DeleteThis();
    }

private:
    bhkNPCollisionObject* object;
};

class ActorCausePtr
{
public:
    ActorCausePtr() : cause(0) {}
    void Reset(ActorCause* source)
    {
        if (source != cause)
        {
            if (source)
                source->IncRefCount();
            if (cause)
                ActorCause_DecRefCount(cause);
            cause = source;
        }
    }
    ~ActorCausePtr()
    {
        if (cause)
            ActorCause_DecRefCount(cause);
    }

private:
    ActorCause* cause;
};

class FOCollisionListener
{
    struct ObjectDamageImpactData
    {
        CollisionObjectPtr body;
        ActorCausePtr cause;
        float damage;
    };

protected:
    void StoreObjectDamageHelper(float velocity, bhkNPCollisionObject* bodyA,
        bhkNPCollisionObject* bodyB, TESObjectREFR* refA, TESObjectREFR* refB);
};

// src: PC_PDB_2019 0x1406314d0
void FOCollisionListener::StoreObjectDamageHelper(float fvelocity, bhkNPCollisionObject* apBodyA,
    bhkNPCollisionObject* apBodyB, TESObjectREFR* apRefA, TESObjectREFR* apRefB)
{
    if (!apRefA || !apRefA->IsDestructible() || apRefA->IsDestroyed() || apRefA->GetDamageBlocker())
        return;

    if (apRefB && apRefB->GetDamageBlocker())
        return;

    float fmass = apBodyB ? bhkNPCollisionObject_GetMass(apBodyB) : 0.0f;
    if (fmass == 0.0f)
        fmass = 10000.0f;
    const float fdamage = TESHavokUtilities_GetDamageForImpact(fmass, fvelocity);
    if (fdamage > 0.0f)
    {
        ObjectDamageImpactData data;
        data.body.Reset(apBodyA);
        if (apRefB)
            data.cause.Reset(apRefB->GetActorCause());
        data.damage = fdamage;
    }
}
}   // namespace ns_FOCollisionListener_StoreObjectDamageHelper
