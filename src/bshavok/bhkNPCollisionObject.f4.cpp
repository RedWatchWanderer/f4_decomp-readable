// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <type_traits>
#include "NiPoint3.h"

// @f4 0x141d7f060
namespace ns_bhkNPCollisionObject_dtor {
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    hkUint8 pad00[0x88];
    hkUlong m_userData;   // 88
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint8 m_data[0x28];
};

struct WriteScope
{
    WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
    ~WriteScope() { m_pCheck->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_pCheck;
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld : public hkReferencedObject
{
public:
    __forceinline hknpBody& accessBody(hknpBodyId bodyId)
    {
        WriteScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead

    hkUint8 pad010[0x20 - 0x10];
    hkArray<hknpBody> m_bodies;                 // 20
    hkUint8 pad030[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkPhysicsSystem : public NiRefObject
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    hknpBSWorld* accessWorld();

    void* pad10;     // 10
    void* pSystem;   // 18
};

class NiAVObject;

class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    hkUint32 uiFlags;   // 18
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual ~bhkNPCollisionObject();

    NiPointer<bhkPhysicsSystem> spSystem;   // 20
    unsigned int uiSystemBodyIdx;           // 28
};

// src: PC_PDB_2019 0x141d7f060
bhkNPCollisionObject::~bhkNPCollisionObject()
{
    if (spSystem && spSystem->pSystem && spSystem->GetBodyId(uiSystemBodyIdx).isValid())
    {
        hkRefPtr<hknpBSWorld> spWorld;
        {
            bhkWorldLock lock(spSystem->accessWorld(), bhkWorldLock::kWrite);
            spWorld = spSystem->accessWorld();
            spSystem->accessWorld()->accessBody(spSystem->GetBodyId(uiSystemBodyIdx)).m_userData = 0;
            spSystem = 0;
        }
    }
}
}   // namespace ns_bhkNPCollisionObject_dtor

// @f4 0x141d7ffc0
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkNPCollisionObject_ApplyHardKeyframe {
#define g_vectorfConstants g_vectorfConstants_2

extern __declspec(thread) unsigned etMemContextS_2;

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(unsigned id) { m_value = id; }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMotionPropertiesId : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    char m_motionState[0x80 - 0x3a];
};
class __declspec(align(16)) hknpMotionProperties {
public:
    unsigned m_isExclusive, m_flags;
    float m_gravityFactor;
    float m_timeFactor, m_maxLinearSpeed, m_maxAngularSpeed;
    char m_propertiesState[0x40 - 24];
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
    const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.value()]; }
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    __forceinline hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const {
        ReadAccess read(m_threadSafetyCheck);
        hknpMotionPropertiesLibrary* library = m_motionPropertiesLibrary;
        return library;
    }
    void computeHardKeyFrame(hknpBodyId, const hkVector4f&, const hkQuaternionf&, float, hkVector4f&, hkVector4f&) const;
};
namespace hknpActivationBehavior { enum Enum { KEEP, ACTIVATE }; }
class hknpBSWorld : public hknpWorld {
public:
    void setBodyTransform(hknpBodyId, const hkTransformf&, hknpActivationBehavior::Enum);
    void setBodyVelocity(hknpBodyId, const hkVector4f&, const hkVector4f&);
};
class bhkPhysicsSystem {
public:
    const hknpBSWorld *getWorld() const;
    hknpBSWorld *accessWorld();
    hknpBodyId GetBodyId(unsigned) const;
};
class bhkNPCollisionObject {
public:
    char collisionObjectState[0x20];
    bhkPhysicsSystem *spSystem;
    unsigned uiSystemBodyIdx;
    hknpBodyId GetBodyId() const {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }
    bool ApplyHardKeyframe(const hkTransformf&, float);
};
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
// src: PC_PDB_2019 0x141d7ffc0
bool bhkNPCollisionObject::ApplyHardKeyframe(const hkTransformf& arTransf, float afDeltaTime) {
    MemoryContext context(0x41);
    bool applied = false;
    if (spSystem->getWorld() && afDeltaTime > 0.0f) {
        hkQuaternionf rot;
        rot.set(arTransf.getRotation());
        const hknpBody& body = spSystem->getWorld()->getBody(GetBodyId());
        const hknpMotion& motion = spSystem->getWorld()->getMotion(body.m_motionId);
        const hknpMotionProperties& properties = spSystem->getWorld()->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
        hkVector4f linVel, angVel;
        spSystem->accessWorld()->computeHardKeyFrame(body.m_id, arTransf.getTranslation(), rot, afDeltaTime, linVel, angVel);
        if (linVel.lengthSquared<3>().isGreater(hkSimdFloat32::convert(_mm_set1_ps(properties.m_maxLinearSpeed * properties.m_maxLinearSpeed))) ||
            angVel.lengthSquared<3>().isGreater(hkSimdFloat32::convert(_mm_set1_ps(properties.m_maxAngularSpeed * properties.m_maxAngularSpeed)))) {
            spSystem->accessWorld()->setBodyTransform(body.m_id, arTransf, hknpActivationBehavior::ACTIVATE);
            spSystem->accessWorld()->setBodyVelocity(body.m_id, hkVector4f::getZero(), hkVector4f::getZero());
        } else {
            spSystem->accessWorld()->setBodyVelocity(body.m_id, linVel, angVel);
        }
        applied = true;
    }
    return applied;
}
}   // namespace ns_bhkNPCollisionObject_ApplyHardKeyframe
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d80260
namespace ns_bhkNPCollisionObject_GetTransform {
class bhkPhysicsSystem;
class hknpBSWorld;

// src: modding community (NetImmerse smart pointer layout)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x141d80260
class bhkNPCollisionObjectBase
{
    std::aligned_storage<0x20, 8>::type collisionObjectState; // src: reasoned name for the base state
};

// src: PC_PDB_2019 0x14001f890
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    hknpBodyId() : hkHandle(InvalidValue) {}
};

// src: PC_PDB_2019 0x1414b2500
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess(); // src: PC_PDB_2019 0x1414b2640

    // src: reasoned name for the read access guard
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019 0x1414b9980
class hknpBody
{
public:
    hkTransformf m_transform; // src: reasoned name for the body transform

private:
    std::aligned_storage<0x50, 16>::type m_bodyState; // src: reasoned name for the remaining body state
};

// src: PC_PDB_2019 0x14063acc0
class hknpWorld
{
public:
    __forceinline const hkTransformf& getBodyTransform(hknpBodyId id) const // src: PC_PDB_2019 0x14063acc0
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return getBody(id).m_transform;
    }

private:
    __forceinline const hknpBody& getBody(hknpBodyId id) const // src: PC_PDB_2019 0x140067ee0
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[static_cast<int>(id.value())];
    }

    // src: reasoned names for the body buffer and surrounding world state
    std::aligned_storage<0x20, 8>::type m_worldHeader;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0x660, 8>::type m_worldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x141d83de0
class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const; // src: PC_PDB_2019 0x141d83d10
};

// src: PC_PDB_2019 0x141d80260
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bool GetTransform(hkTransformf& arTransf) const;

private:
    hknpBodyId GetBodyId() const // src: PC_PDB_2019 0x141d7f7c0
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80260
bool bhkNPCollisionObject::GetTransform(hkTransformf& arTransf) const
{
    bool transformed = false;
    if (spSystem->getWorld()) {
        const hknpBodyId bodyId = GetBodyId();
        const hknpWorld* world = spSystem->getWorld();
        arTransf = world->getBodyTransform(bodyId);
        transformed = true;
    }
    return transformed;
}
}   // namespace ns_bhkNPCollisionObject_GetTransform

// @f4 0x141d81170
namespace ns_bhkNPCollisionObject_UpdateWorldData {
// Scene-graph side (NetImmerse). Layouts as used by this function.
class NiUpdateData {
public:
    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 entry[3];
};

class __declspec(align(16)) NiTransform {
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void UpdateWorldData(NiUpdateData* pkData);  // slot 52

    char pad08[0x70 - 0x08];
    NiTransform m_kWorld;  // 70
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Havok physics side (hknp). Layouts as used by this function.
struct hknpBodyId {
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 uiValue) : m_serialAndIndex(uiValue) {}
    hkUint32 value() const { return m_serialAndIndex; }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    bool operator==(const hknpBodyId& kOther) const { return m_serialAndIndex == kOther.m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

struct hknpMotionId {
    hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

struct hknpActivationBehavior {
    enum Enum { KEEP_DEACTIVATED, ACTIVATE, KEEP_ACTIVATION };
};

class __declspec(align(16)) hknpBody {
public:
    enum { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };

    char pad00[0x40];
    hkUint32 m_flags;           // 40
    char pad44[0x68 - 0x44];
    hknpMotionId m_motionId;    // 68
    char pad6c[0x90 - 0x6c];
};

class __declspec(align(16)) hknpMotion {
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;  // 28
    char pad2c[0x80 - 0x2c];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope {
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& kCheck) : m_kCheck(kCheck) { m_kCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_kCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_kCheck;
};

class hknpWorld {
public:
    void predictBodyTransform(hknpBodyId bodyId, float fDeltaTime, hkTransformf& kTransformOut) const;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    char pad00[0x20];
    hkArray<hknpBody> m_bodies;     // 20
    char pad30[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;  // E0
    char padf0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

class hknpBSWorld : public hknpWorld {
public:
    void markForWrite();  // write mark
    void unmarkForWrite();  // write unmark
    void unmarkForRead();  // read unmark
    void markForRead();

    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& kPosition, const hkQuaternionf& kOrientation,
                           float fInvDeltaTime);
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& kTransform,
                          hknpActivationBehavior::Enum eActivation);
};

// Thread-local flag: while it is set, the access scope below skips marking the world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpBSWorldAccess {
public:
    enum { READ, WRITE, NONE };

    hknpBSWorldAccess(hknpBSWorld* pWorld, int iMode) : m_pWorld(pWorld), m_iMode(iMode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (m_pWorld) {
                if (m_iMode == READ)
                    m_pWorld->markForRead();
                else
                    m_pWorld->markForWrite();
            }
        } else {
            m_pWorld = 0;
            m_iMode = NONE;
        }
    }

    ~hknpBSWorldAccess()
    {
        if (m_pWorld) {
            if (m_iMode == READ)
                m_pWorld->unmarkForRead();
            else
                m_pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* m_pWorld;
    int m_iMode;
};

class bhkWorld {
public:
    bool IsBodyAdded(hknpBodyId bodyId) const;
};

class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int uiIndex) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
    const bhkWorld* getBhkWorld() const;
};

extern __m128 vHk2BSScaleSC_bhkNPCollisionObject;  // vHk2BSScaleSC
extern __m128 vBS2HkScaleSC_bhkNPCollisionObject;  // vBS2HkScaleSC
extern const __m128 DirectX_g_XMMask3;  // keeps x, y, z
extern const __m128 DirectX_g_XMMaskW;  // keeps w
extern const __m128 DirectX_g_XMIdentityR3;  // (0, 0, 0, 1)
extern float bhkWorld_fPhysicsUpdateTimeS;
extern float bhkWorld_fPhysicsUpdateRemainderS;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();

    unsigned int m_uiRefCount;    // 08
    NiAVObject* m_pSceneObject;   // 10
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsInWorld() const { return (m_usFlags >> 7) & 1; }
    bool NeedsWorldUpdate() const { return (m_usFlags >> 6) & 1; }

    unsigned short m_usFlags;  // 18

protected:
    void SetSceneGraphTransformAndNotify(const NiTransform& kTransform);
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    virtual void UpdateWorldData(NiUpdateData&);
    bool ApplyHardKeyframe(const hkTransformf& kTransform, float fInvDeltaTime);

    NiPointer<bhkPhysicsSystem> spSystem;  // 20
    unsigned int uiSystemBodyIdx;          // 28
};

static inline void NiToHkTransform(const NiTransform& kIn, hkTransformf& kOut)
{
    kOut.getRotation().getColumn<0>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[0], DirectX_g_XMMask3);
    kOut.getRotation().getColumn<1>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[1], DirectX_g_XMMask3);
    kOut.getRotation().getColumn<2>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[2], DirectX_g_XMMask3);
    _mm_store_si128(reinterpret_cast<__m128i*>(&kOut.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(*reinterpret_cast<const __m128*>(&kIn.m_Translate),
                                                             vBS2HkScaleSC_bhkNPCollisionObject)),
                                 _mm_castps_si128(DirectX_g_XMIdentityR3)));
    kOut.getRotation().renormalize();
}

static inline void HkToNiTransform(const hkTransformf& kIn, NiTransform& kOut)
{
    const __m128 kMask = DirectX_g_XMMask3;
    kOut.m_Rotate.entry[0] = _mm_and_ps(kIn.getRotation().getColumn<0>().m_quad, kMask);
    kOut.m_Rotate.entry[1] = _mm_and_ps(kIn.getRotation().getColumn<1>().m_quad, kMask);
    kOut.m_Rotate.entry[2] = _mm_and_ps(kIn.getRotation().getColumn<2>().m_quad, kMask);
    __m128& kTranslate = *reinterpret_cast<__m128*>(&kOut.m_Translate);
    kTranslate = _mm_castsi128_ps(_mm_or_si128(
        _mm_castps_si128(_mm_and_ps(kTranslate, DirectX_g_XMMaskW)),
        _mm_castps_si128(_mm_mul_ps(kIn.getTranslation().m_quad, vHk2BSScaleSC_bhkNPCollisionObject))));
}

// src: PC_PDB_2019 0x141d81170
void bhkNPCollisionObject::UpdateWorldData(NiUpdateData&)
{
    NiAVObject* pkObject = m_pSceneObject;
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    if (!pkObject)
        return;

    if (!spSystem || !bodyId.isValid() || !IsInWorld()) {
        pkObject->UpdateWorldData(0);
        return;
    }

    hknpBSWorldAccess kAccess(spSystem->accessWorld(), hknpBSWorldAccess::WRITE);
    const hknpBody& kBody = spSystem->getWorld()->getBody(bodyId);
    const hknpMotion& kMotion = spSystem->getWorld()->getMotion(kBody.m_motionId);

    if (spSystem->getBhkWorld() && spSystem->getBhkWorld()->IsBodyAdded(bodyId) && !NeedsWorldUpdate()) {
        if (kBody.m_flags & hknpBody::IS_KEYFRAMED) {
            pkObject->UpdateWorldData(0);
            if (kMotion.m_firstAttachedBodyId == bodyId) {
                hkTransformf worldTransf;
                NiToHkTransform(pkObject->m_kWorld, worldTransf);
                ApplyHardKeyframe(worldTransf, bhkWorld_fPhysicsUpdateTimeS);
            }
        } else if (kBody.m_flags & hknpBody::IS_DYNAMIC) {
            const hknpBSWorld* pkWorld = spSystem->getWorld();
            float fDeltaTime = bhkWorld_fPhysicsUpdateRemainderS;
            hkTransformf bodyWorldTransf;
            spSystem->getWorld()->predictBodyTransform(bodyId, fDeltaTime, bodyWorldTransf);
            NiTransform worldTransf;
            worldTransf.m_fScale = 1.0f;
            HkToNiTransform(bodyWorldTransf, worldTransf);
            SetSceneGraphTransformAndNotify(worldTransf);
        }
    } else {
        pkObject->UpdateWorldData(0);
        if ((kBody.m_flags & hknpBody::IS_STATIC) || kMotion.m_firstAttachedBodyId == bodyId) {
            hkTransformf worldTransf;
            NiToHkTransform(m_pSceneObject->m_kWorld, worldTransf);
            if ((kBody.m_flags & hknpBody::IS_DYNAMIC) && bhkWorld_fPhysicsUpdateTimeS > 0.0f && !NeedsWorldUpdate()) {
                hkQuaternionf worldOrientation;
                worldOrientation.set(worldTransf.getRotation());
                spSystem->accessWorld()->applyHardKeyFrame(bodyId, worldTransf.getTranslation(), worldOrientation,
                                                           bhkWorld_fPhysicsUpdateTimeS);
            }
            spSystem->accessWorld()->setBodyTransform(bodyId, worldTransf, hknpActivationBehavior::ACTIVATE);
        }
        m_usFlags &= ~0x40;
    }
}
}   // namespace ns_bhkNPCollisionObject_UpdateWorldData
