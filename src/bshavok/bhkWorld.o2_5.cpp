// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141d6d0c0
namespace ns_hknpBSWorld_setBodyLinearVelocity {
// Sets a physics body's linear velocity through the Havok world, then, unless the new velocity is zero within
// epsilon, defers the body's activation until it is no longer pending.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl,
// hkSseVector4Comparison.inl, hkSseMathFuncs.inl, hkMathHeaderConstantDefinitions.h), SSE2 code paths; the constant
// table keeps its placeholder (g_vectorfConstants, src: PDB 1.10.155). From the PDB (src: PDB 1.10.155):
// hknpBSWorld with setBodyLinearVelocity and deferActivationForPendingBody (in a comment), hknpWorld's
// setBodyLinearVelocity (in a comment), hknpBodyId. The world types are private stand-ins.

typedef uint32_t hkUint32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef hkUint32 hkBool32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef __m128 hkQuadFloat32;        // src: Havok 2014.1.0 SDK (SSE)

// src: Havok 2014.1.0 SDK, hkMathHeaderConstantDefinitions.h (the entries used here, at their positions)
enum hkVectorConstant
{
    HK_QUADREAL_BEGIN,
    HK_QUADREAL_MINUS1,
    HK_QUADREAL_0,
    HK_QUADREAL_EPS = 35
};

extern const hkQuadFloat32 g_vectorfConstants_2[];   // g_vectorfConstants (src: PDB 1.10.155)

// src: Havok 2014.1.0 SDK
struct hkVector4ComparisonMask
{
    enum Mask
    {
        MASK_XYZ = 7
    };
};

// src: Havok 2014.1.0 SDK, hkSseVector4Comparison.inl
class hkVector4fComparison
{
public:
    template <int M>
    hkBool32 allAreSet() const { return (_mm_movemask_ps(m_mask) & M) == M; }

    __m128 m_mask;
};

// src: Havok 2014.1.0 SDK, hkSimdFloat32.h
class hkSimdFloat32
{
public:
    template <int vectorConstant>
    static const hkSimdFloat32 getConstant() { return *(const hkSimdFloat32*)(g_vectorfConstants_2 + vectorConstant); }

    hkQuadFloat32 m_real;
};

// src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl, hkSseMathFuncs.inl
class hkVector4f
{
public:
    template <int vectorConstant>
    static const hkVector4f& getConstant() { return *(const hkVector4f*)(g_vectorfConstants_2 + vectorConstant); }

    static const hkVector4f& getZero() { return getConstant<HK_QUADREAL_0>(); }

    void setSub(const hkVector4f& v0, const hkVector4f& v1) { m_quad = _mm_sub_ps(v0.m_quad, v1.m_quad); }

    void setAbs(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1));
    }

    void setAll(const hkSimdFloat32& a) { m_quad = a.m_real; }

    const hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return c;
    }

    template <int N>
    hkBool32 allEqual(const hkVector4f& v, const hkSimdFloat32& epsilon) const;

    hkQuadFloat32 m_quad;
};

template <>
inline hkBool32 hkVector4f::allEqual<3>(const hkVector4f& v, const hkSimdFloat32& epsilon) const
{
    // non-euclidean, manhattan based
    hkVector4f t;
    t.setSub(*this, v);
    t.setAbs(t);
    hkVector4f epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// src: PDB 1.10.155
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);   // hknpWorld::setBodyLinearVelocity
};

// src: PDB 1.10.155
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void hknpBSWorld_deferActivationForPendingBody(hknpBodyId bodyId);   // deferActivationForPendingBody
};

void hknpBSWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
    hknpWorld::setBodyLinearVelocity(bodyId, linearVelocity);
    if (!linearVelocity.allEqual<3>(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        hknpBSWorld_deferActivationForPendingBody(bodyId);
}
}   // namespace ns_hknpBSWorld_setBodyLinearVelocity

// @f4 0x141d6d120
namespace ns_hknpBSWorld_setBodyAngularVelocity {
struct TransformController;
struct BodyId { int32_t index; };
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_35_m128_f32_0;

void hknpWorld_setBodyAngularVelocity(TransformController* controller, BodyId body, const __m128& scale);
void hknpBSWorld_deferActivationForPendingBody(TransformController* controller, BodyId body);

struct TransformController
{
    void hknpBSWorld_setBodyAngularVelocity(BodyId body, const __m128& scale);
};

void TransformController::hknpBSWorld_setBodyAngularVelocity(BodyId body, const __m128& scale)
{
    hknpWorld_setBodyAngularVelocity(this, body, scale);
    const __m128 difference = _mm_sub_ps(scale, g_vectorfConstants_2_m128_f32_0);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    const int matchingAxes = _mm_movemask_ps(_mm_cmple_ps(absolute, g_vectorfConstants_35_m128_f32_0)) & 7;
    if (matchingAxes != 7)
        hknpBSWorld_deferActivationForPendingBody(this, body);
}
}   // namespace ns_hknpBSWorld_setBodyAngularVelocity

// @f4 0x141d6d180
namespace ns_hknpBSWorld_applyBodyLinearImpulse {
// A 4-byte value passed by value.
struct Value {
    int value;
};
void hknpWorld_applyBodyLinearImpulse(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, Value value);

void hknpBSWorld_applyBodyLinearImpulse(void* object, Value value)
{
    hknpWorld_applyBodyLinearImpulse(object);
    hknpBSWorld_deferActivationForPendingBody(object, value);
}
}   // namespace ns_hknpBSWorld_applyBodyLinearImpulse

// @f4 0x141d6d1b0
namespace ns_hknpBSWorld_applyBodyAngularImpulse {
// A 4-byte value passed by value.
struct Value {
    int value;
};
void hknpWorld_applyBodyAngularImpulse(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, Value value);

void hknpBSWorld_applyBodyAngularImpulse(void* object, Value value)
{
    hknpWorld_applyBodyAngularImpulse(object);
    hknpBSWorld_deferActivationForPendingBody(object, value);
}
}   // namespace ns_hknpBSWorld_applyBodyAngularImpulse

// @f4 0x141d6d1e0
namespace ns_hknpBSWorld_applyBodyImpulseAt {
// A 4-byte value passed by value.
struct Value {
    int value;
};
void hknpWorld_applyBodyImpulseAt(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, Value value);

void hknpBSWorld_applyBodyImpulseAt(void* object, Value value)
{
    hknpWorld_applyBodyImpulseAt(object);
    hknpBSWorld_deferActivationForPendingBody(object, value);
}
}   // namespace ns_hknpBSWorld_applyBodyImpulseAt

// @f4 0x141d6d210
namespace ns_hknpBSWorld_applyHardKeyFrame {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_35_m128_f32_0;

struct hknpBodyId
{
public:
    int m_value;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpWorld
{
public:
    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime, hkVector4f& angularVelocity, hkVector4f& linearVelocity) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hkVector4f m_angularVelocity;
    hkVector4f m_linearVelocity;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

static __forceinline bool isNearlyZero(const hkVector4f& v)
{
    __m128 diff = _mm_sub_ps(v.m_quad, g_vectorfConstants_2_m128_f32_0);
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    __m128 cmp = _mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0);
    return (_mm_movemask_ps(cmp) & 7) == 7;
}

// src: PC_PDB_2019 0x141d6d210
void hknpBSWorld::applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime)
{
    hkVector4f angularVelocity;
    hkVector4f linearVelocity;
    computeHardKeyFrame(bodyId, targetPosition, targetOrientation, deltaTime, angularVelocity, linearVelocity);

    if (!hknpBSWorld_ShouldDeferCmds)
    {
        setBodyVelocity(bodyId, angularVelocity, linearVelocity);
    }
    else
    {
        hknpApiCommand command;
        __m128 av = angularVelocity.m_quad;
        __m128 lv = linearVelocity.m_quad;
        command.m_type = 0x0100;
        command.m_flags = 0x0009;
        command.m_size = 0x30;
        command.m_bodyId = bodyId;
        _mm_store_ps((float*)&command.m_angularVelocity, av);
        _mm_store_ps((float*)&command.m_linearVelocity, lv);
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!isNearlyZero(angularVelocity) || !isNearlyZero(linearVelocity))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace ns_hknpBSWorld_applyHardKeyFrame

// @f4 0x141d6d460
namespace ns_hknpBSWorld_setBodyCollisionFilterInfo {
// hknpBSWorld_setBodyCollisionFilterInfo: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyCollisionFilterInfo. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void hknpWorld_setBodyCollisionFilterInfo(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_setBodyCollisionFilterInfo(void* a_first, void* a_last, Less a_pred)
{
    hknpWorld_setBodyCollisionFilterInfo(a_first, a_last, a_pred);
}
}   // namespace ns_hknpBSWorld_setBodyCollisionFilterInfo

// @f4 0x141d6d480
namespace ns_hknpBSWorld_accessMotion {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, unsigned int INVALID, class D>
struct hkHandle
{
    unsigned int value() const { return m_value; }
    T m_value;
};
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {};

template <class T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpMotion
{
public:
    char data[0x80];
};

class hknpWorld
{
public:
    char pad00[0xe0];
    hkArray<hknpMotion> m_motions;          // 0xe0
    char pad0f0[0x690 - 0xf0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

};

class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x141d6d480
hknpMotion& hknpBSWorld::accessMotion(hknpMotionId motionId)
{
    hknpMotionId id = motionId;
    WriteAccessGuard writeCheck(m_threadSafetyCheck);
    {
        ReadAccessGuard readCheck(m_threadSafetyCheck);
    }
    return m_motions[id.value()];
}
}   // namespace ns_hknpBSWorld_accessMotion

// @f4 0x141d6d4f0
namespace ns_hknpBSWorld_createMotion {
void hknpWorld_createMotion(void*, void*);

void* hknpBSWorld_createMotion(void* apArg1, void* apArg2)
{
    hknpWorld_createMotion(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hknpBSWorld_createMotion

// @f4 0x141d6d510
namespace ns_hknpBSWorld_setBodyMotion {
// hknpBSWorld_setBodyMotion: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyMotion. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void hknpWorld_setBodyMotion(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_setBodyMotion(void* a_first, void* a_last, Less a_pred)
{
    hknpWorld_setBodyMotion(a_first, a_last, a_pred);
}
}   // namespace ns_hknpBSWorld_setBodyMotion

// @f4 0x141d6d590
namespace ns_hknpBSWorld_setBodyKeyframed {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;

struct hknpBodyId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMass(hknpBodyId bodyId, float mass);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    float m_mass;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d590
void hknpBSWorld::setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        setBodyMass(bodyId, 0.0f);
        m_threadSafetyCheck.releaseWriteAccess();
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0012;
    command.m_size = 0x10;
    command.m_bodyId = bodyId;
    command.m_mass = 0.0f;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace ns_hknpBSWorld_setBodyKeyframed

// @f4 0x141d6d630
namespace ns_hknpBSWorld_setBodyMass {
// hknpBSWorld_setBodyMass: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyMass. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void hknpWorld_setBodyMass(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_setBodyMass(void* a_first, void* a_last, Less a_pred)
{
    hknpWorld_setBodyMass(a_first, a_last, a_pred);
}
}   // namespace ns_hknpBSWorld_setBodyMass

// @f4 0x141d6d650
namespace ns_hknpBSWorld_setScaledConvexShapeScale {
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, struct hknpBodyIdBaseDiscriminant> {};
struct hknpShapeType {
    enum Enum : int;
};
template <class T> class hkSignal1 {
public:
    void fire(T);
};
class hknpShapeSignals {
public:
    hkSignal1<unsigned char> uiUnknown00; // meaning unknown
};
class hkRefCountedProperties;
struct hknpCollisionDispatchType {
    enum Enum : int;
};
class hknpShape : public hkReferencedObject {
public:
    virtual void deleteThisReferencedObject() const;
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    enum FlagsEnum : int;
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};
class hkcdVertex;
template <class T> class hkRelArray {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned short uiUnknown02; // meaning unknown
};
class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpDecoratorShape : public hknpShape {
public:
    __declspec(align(16)) const hknpConvexShape* uiUnknown30; // meaning unknown
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    hkVector4f m_scale;
    hkVector4f m_translation;
};
class hknpScaledConvexShape : public hknpScaledConvexShapeBase {};
class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};
class hknpBSWorld {
public:
    void setScaledConvexShapeScale(hknpBodyId, hknpScaledConvexShape*, hkVector4f const&, hknpShape::ScaleMode);
};
class hknpApiCommand {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned char uiUnknown02; // meaning unknown
    unsigned char uiUnknown03; // meaning unknown
    unsigned short uiUnknown04; // meaning unknown
    hknpBodyId uiUnknown08; // meaning unknown
};
namespace DeferredPhysicsWorld {
    void AddCommand(hknpApiCommand const&, hknpBSWorld*);
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f uiUnknown10; // meaning unknown
        hknpScaledConvexShape* uiUnknown20; // meaning unknown
        hknpShape::ScaleMode uiUnknown28; // meaning unknown
    };
}

// src: PC_PDB_2019 0x141d6d650
void hknpBSWorld::setScaledConvexShapeScale(hknpBodyId aBodyId, hknpScaledConvexShape* apScaledConvexShape,
    hkVector4f const& arScale, hknpShape::ScaleMode aMode)
{
    if (!hknpBSWorld_ShouldDeferCmds) {
        const hknpConvexShape* child = apScaledConvexShape->uiUnknown30;
        apScaledConvexShape->m_scale = arScale;
        apScaledConvexShape->m_convexRadius = child->m_convexRadius;
        const hkRelArray<hkcdVertex>& vertices = child->m_vertices;
        int count = vertices.uiUnknown00;
        const hkcdVertex* data = reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(&vertices) + vertices.uiUnknown02);
        hknpShapeUtil::calcScalingParameters(child->getType(), data, count, aMode,
            &apScaledConvexShape->m_scale, &apScaledConvexShape->m_convexRadius, &apScaledConvexShape->m_translation);
        hkVector4f first;
        first.setBroadcast<0>(apScaledConvexShape->m_scale);
        const bool uniformScale = first.equal(apScaledConvexShape->m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
        apScaledConvexShape->m_scale.setInt24W(uniformScale);
        if (apScaledConvexShape->getMutationSignals())
            apScaledConvexShape->getMutationSignals()->uiUnknown00.fire(3);
    } else {
        DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand command;
        command.uiUnknown00 = sizeof(command);
        command.uiUnknown02 = 0;
        command.uiUnknown03 = 1;
        command.uiUnknown04 = 44;
        command.uiUnknown08 = aBodyId;
        command.uiUnknown10 = arScale;
        if (apScaledConvexShape)
            apScaledConvexShape->addReference();
        command.uiUnknown20 = apScaledConvexShape;
        command.uiUnknown28 = aMode;
        DeferredPhysicsWorld::AddCommand(command, this);
        if (command.uiUnknown20 && command.uiUnknown20->getMemorySizeAndFlags() != 0) {
            long* word = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(command.uiUnknown20) + 8);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | (((oldVal & 0xffff) - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
                command.uiUnknown20->deleteThisReferencedObject();
        }
    }
}
}   // namespace ns_hknpBSWorld_setScaledConvexShapeScale

// @f4 0x141d6d830
namespace ns_hknpBSWorld_attachBodies {
struct Arg5
{
    uint32_t value;
};

uint32_t hknpWorld_attachBodies(void* a, void* b, void* c, void* d, Arg5 e);

uint32_t hknpBSWorld_attachBodies(void* a, void* b, void* c, void* d, Arg5 e)
{
    return hknpWorld_attachBodies(a, b, c, d, e);
}
}   // namespace ns_hknpBSWorld_attachBodies

// @f4 0x141d6d850
namespace ns_hknpBSWorld_detachBodies {
void hknpWorld_detachBodies();

void hknpBSWorld_detachBodies(void)
{
    hknpWorld_detachBodies();
    return;
}
}   // namespace ns_hknpBSWorld_detachBodies

// @f4 0x141d6d860
namespace ns_hknpBSWorld_rebuildBodyCollisionCaches {
// hknpBSWorld_rebuildBodyCollisionCaches: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_rebuildBodyCollisionCaches. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void hknpWorld_rebuildBodyCollisionCaches(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_rebuildBodyCollisionCaches(void* a_first, void* a_last, Less a_pred)
{
    hknpWorld_rebuildBodyCollisionCaches(a_first, a_last, a_pred);
}
}   // namespace ns_hknpBSWorld_rebuildBodyCollisionCaches

// @f4 0x141d6d880
namespace ns_hknpBSWorld_getActionManager {
void hknpWorld_getActionManager();

void hknpBSWorld_getActionManager(void)
{
    hknpWorld_getActionManager();
    return;
}
}   // namespace ns_hknpBSWorld_getActionManager

// @f4 0x141d6d890
namespace ns_hknpBSWorld_markForWrite {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_LockForWrite(void*);

void hknpBSWorld_markForWrite(Object* apArg1)
{
    BSReadWriteLock_LockForWrite(&apArg1->m6d8);
}
}   // namespace ns_hknpBSWorld_markForWrite

// @f4 0x141d6d8b0
namespace ns_hknpBSWorld_unmarkForWrite {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_UnlockWrite(void*);

void hknpBSWorld_unmarkForWrite(Object* apArg1)
{
    BSReadWriteLock_UnlockWrite(&apArg1->m6d8);
}
}   // namespace ns_hknpBSWorld_unmarkForWrite

// @f4 0x141d6d8d0
namespace ns_hknpBSWorld_markForRead {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_LockForRead(void*);

void hknpBSWorld_markForRead(Object* apArg1)
{
    BSReadWriteLock_LockForRead(&apArg1->m6d8);
}
}   // namespace ns_hknpBSWorld_markForRead

// @f4 0x141d6d8f0
namespace ns_hknpBSWorld_unmarkForRead {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_UnlockRead(void*);

void hknpBSWorld_unmarkForRead(Object* apArg1)
{
    BSReadWriteLock_UnlockRead(&apArg1->m6d8);
}
}   // namespace ns_hknpBSWorld_unmarkForRead

// @f4 0x141d6d910
namespace ns_hknpBSWorld_registerForSignals {
class hknpWorld;
class hknpSolverData;
class hknpConstraintCinfo;

struct hknpBodyId
{
    uint32_t value;
};

struct hknpConstraintId
{
    uint32_t value;
};

template <class EventArgument>
struct WorldSignal2
{
    uintptr_t taggedSlots;
};

struct ConstraintAddedSignal
{
    uintptr_t taggedSlots;
};

class hknpBSWorld
{
public:
    void registerForSignals();
    void activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);
    void addBodyManageConstrainedActivation(hknpWorld* world, hknpBodyId body);
    void hknpBSWorld_addConstraintBodyMapEntry(hknpWorld* world, const hknpConstraintCinfo* info, hknpConstraintId constraint);
    void removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId constraint);

private:
    enum SignalOffset
    {
        BodyAdded = 0x4d8,
        ConstraintAdded = 0x550,
        ConstraintRemoved = 0x558,
        PostCollide = 0x580
    };

    template <class SignalType>
    SignalType* SignalAt(SignalOffset offset)
    {
        return reinterpret_cast<SignalType*>(reinterpret_cast<char*>(this) + offset);
    }
};

typedef void (hknpBSWorld::*PostCollideHandler)(hknpWorld*, hknpSolverData*);
typedef void (hknpBSWorld::*BodyAddedHandler)(hknpWorld*, hknpBodyId);
typedef void (hknpBSWorld::*ConstraintAddedHandler)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);
typedef void (hknpBSWorld::*ConstraintRemovedHandler)(hknpWorld*, hknpConstraintId);

void hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char(WorldSignal2<hknpSolverData*>* signal, hknpBSWorld* receiver, PostCollideHandler handler, const char* name);
void hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char(WorldSignal2<hknpBodyId>* signal, hknpBSWorld* receiver, BodyAddedHandler handler, const char* name);
void hkSignal3_subscribe_bhkWorld(ConstraintAddedSignal* signal, hknpBSWorld* receiver, ConstraintAddedHandler handler, const char* name);
void hkSignal2_subscribe_bhkWorld_2(WorldSignal2<hknpConstraintId>* signal, hknpBSWorld* receiver, ConstraintRemovedHandler handler, const char* name);

void hknpBSWorld::registerForSignals()
{
    hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char(SignalAt<WorldSignal2<hknpSolverData*> >(PostCollide), this, &hknpBSWorld::activatePendingBodiesPostCollide,
                  "hknpBSWorld::activatePendingBodiesPostCollide");
    hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char(SignalAt<WorldSignal2<hknpBodyId> >(BodyAdded), this, &hknpBSWorld::addBodyManageConstrainedActivation,
                  "hknpBSWorld::addBodyManageConstrainedActivation");
    hkSignal3_subscribe_bhkWorld(SignalAt<ConstraintAddedSignal>(ConstraintAdded), this, &hknpBSWorld::hknpBSWorld_addConstraintBodyMapEntry,
                  "hknpBSWorld::addConstraintBodyMapEntry");
    hkSignal2_subscribe_bhkWorld_2(SignalAt<WorldSignal2<hknpConstraintId> >(ConstraintRemoved), this, &hknpBSWorld::removeConstraintBodyMapEntry,
                  "hknpBSWorld::removeConstraintBodyMapEntry");
}
}   // namespace ns_hknpBSWorld_registerForSignals

// @f4 0x141d6d9a0
namespace ns_hknpBSWorld_deferActivationForPendingBody {
// Private stand-ins for Havok types the shared headers do not define yet.
struct hknpBodyId {
    int value;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();   // 0x1414b2500
    void releaseReadAccess();   // 0x1414b2640
};

struct hknpBody {
    char pad0[0x40];
    uint32_t flags;             // 0x40
    char pad1[0x28];
    int motionId;               // 0x6c
    char pad2[0x20];
};

struct BodyIdSet {
    char pad0[0x20];
    void* entries;              // 0x20
};

class hknpBSWorld {
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);   // src: PC_PDB_2019 0x141d6d9a0

    int isBodyValid(int index);

    char pad0[0x20];
    hknpBody* bodies;           // 0x20
    char pad1[0x4];
    uint32_t bodyCapacityAndFlags;   // 0x2c
    char pad2[0x660];
    hknpThreadSafetyCheck threadSafetyCheck;   // 0x690
    char pad3[0x57];
    BodyIdSet activateBodyPostCollideSet;      // 0x6e8
    BSSpinLock activateBodyPostCollideLock;    // 0x710
};

struct BSCRC32Dummy;
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t data, uint32_t seed) throw();   // Q14
bool BSTScatterTableKernel_SetAt_LoadedAreaBound(BodyIdSet* set, void* entries, uint32_t hash, const hknpBodyId& key, const hknpBodyId& value, void* functor) throw();   // Q14: nothrow so no unwind frame
void BSTScatterTableBase_Rehash_LoadedAreaBound(BodyIdSet* set) throw();   // Q14

__forceinline int hknpBSWorld::isBodyValid(int index)
{
    threadSafetyCheck.acquireReadAccess();
    int valid = (index != 0x7fffffff && (uint32_t)index < (bodyCapacityAndFlags & 0x3fffffff) && (bodies[index].flags & 3)) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    return valid;
}

void hknpBSWorld::deferActivationForPendingBody(hknpBodyId aBodyId)
{
    const int index = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    int hasMotion = (isBodyValid(index) && bodies[index].motionId + 1 != 0) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    if (hasMotion)
        return;

    const int64_t bodyIndex = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    const hknpBody& body = bodies[bodyIndex];
    threadSafetyCheck.releaseReadAccess();
    const uint8_t bodyFlag = (uint8_t)(body.flags >> 18) & 1;
    if (!bodyFlag)
        return;

    BSAutoLock<BSSpinLock> lock(activateBodyPostCollideLock);
    BodyIdSet* set = &activateBodyPostCollideSet;
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, aBodyId.value, 0);
    uint32_t hash = crc;
    char functor[1];
    while (!BSTScatterTableKernel_SetAt_LoadedAreaBound(set, set->entries, hash, aBodyId, aBodyId, functor))
        BSTScatterTableBase_Rehash_LoadedAreaBound(set);
}
}   // namespace ns_hknpBSWorld_deferActivationForPendingBody

// @f4 0x141d6db40
namespace ns_hknpBSWorld_activatePendingBodiesPostCollide {
// src: PC_PDB_2019 0x141d6db40
// hknpBSWorld::activatePendingBodiesPostCollide
//
// Activates the bodies the collide step left pending: the set of pending body ids is
// walked while the post-collide lock is held (the guard takes it and releases it), and
// the set is emptied afterwards.

class hknpWorld;
class hknpSolverData;

struct hknpBodyId {
    unsigned int m_value;
};

// The set walker and the scatter table's trivial element destructor, both compiled out of
// line in this build.
extern "C" void BSTScatterTableBase_ForEachImpl_bhkWorld(const void* table, const void* shim);
extern "C" void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(const hknpBodyId& key, const hknpBodyId& value);

// One slot of the pending-body set: the id is both the key and the value of the set, and
// the chain link is null while the slot is unused.
struct BodyIdSetEntry {
    hknpBodyId m_id;      // 0x00
    void* m_next;         // 0x08
};

// The storage of BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>.
class BodyIdSetTable {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        const Functor* pFunctor = &functor;
        BSTScatterTableBase_ForEachImpl_bhkWorld(this, &pFunctor);
    }

    unsigned int m_size;          // 0x00
    unsigned int m_capacity;      // 0x04  slot count, a power of two
    unsigned int m_freeCount;     // 0x08  filled back up by a clear
    unsigned int m_probeLimit;    // 0x0c  restored to the capacity by a clear
    void* m_chainEnd;             // 0x10
    unsigned char m_pad18[8];     // 0x18
    BodyIdSetEntry* m_entries;    // 0x20  slot array
};

// A BSTSet<hknpBodyId, ...>: the hash policy object, then the scatter table.
class BodyIdSet {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        m_table.ForEach(functor);
    }

    unsigned __int64 m_hashSeed;  // 0x00
    BodyIdSetTable m_table;       // 0x08
};

// The part of the world the block world is built on. Only its size matters here; the
// per-body work happens in the out-of-line walker.
class hknpWorld {
public:
    unsigned char m_fields[0x6D0];
};

// The functor the walker hands every pending body id to; it carries the world whose
// bodies are activated.
struct ActivatePendingBody {
    hknpWorld* m_world;
};

class hknpBSWorld : public hknpWorld {
public:
    void activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);

private:
    void* m_userData;                        // 0x6D0
    unsigned char m_worldLock[8];            // 0x6D8  BSReadWriteLock
    BodyIdSet ActivateBodyPostCollideSet;    // 0x6E0
    BSSpinLock ActivateBodyPostCollideLock;  // 0x710
};

void hknpBSWorld::activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData)
{
    BSAutoLock<BSSpinLock> lock(ActivateBodyPostCollideLock);
    ActivatePendingBody visitor = { this };
    ActivateBodyPostCollideSet.ForEach(visitor);

    BodyIdSetTable& table = ActivateBodyPostCollideSet.m_table;
    if (table.m_entries) {
        unsigned int remaining = table.m_capacity;
        BodyIdSetEntry* slot = table.m_entries;
        while (remaining != 0) {
            --remaining;
            if (slot->m_next) {
                BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(slot->m_id, slot->m_id);
                slot->m_next = 0;
            }
            ++slot;
        }
    } else {
        table.m_capacity = 0;
    }
    table.m_freeCount = table.m_capacity;
    table.m_probeLimit = table.m_capacity;
}
}   // namespace ns_hknpBSWorld_activatePendingBodiesPostCollide

// @f4 0x141d6dfb0
namespace ns_hknpBSWorld_addConstraintBodyMapEntry {
struct Pair
{
    uint8_t  unk00[8];
    uint32_t a; // 0x08
    uint32_t b; // 0x0c
};

void hkMultiMap_insert_u_int_u_int(void* links, uint32_t from, uint32_t to);

// An 8-byte value passed by value (unused here).
struct Arg
{
    void* value;
};

struct Object
{
    void hknpBSWorld_addConstraintBodyMapEntry(Arg unused, const Pair* pair);

    uint8_t unk000[0x718];
    uint8_t links[8]; // 0x718
};

// Links the pair both ways.
void Object::hknpBSWorld_addConstraintBodyMapEntry(Arg unused, const Pair* pair)
{
    hkMultiMap_insert_u_int_u_int(links, pair->a, pair->b);
    hkMultiMap_insert_u_int_u_int(links, pair->b, pair->a);
}
}   // namespace ns_hknpBSWorld_addConstraintBodyMapEntry

// @f4 0x141d73040
namespace ns_bhkPickData_GetHitFraction_hknpRayCastQueryResult {
extern "C" __m128 hkMath_hkSse_floatTwo;

struct Source
{
    uint8_t unknown000[0x20];
    float numerator;
};

struct Object
{
    uint8_t unknown000[0x30];
    __m128 denominator;
};

__m128 bhkPickData_GetHitFraction_hknpRayCastQueryResult(Object* object, Source* source)
{
    float numerator = source->numerator;
    __m128 denominator = object->denominator;
    __m128 numeratorVector = _mm_load_ss(&numerator);
    __m128 zero = _mm_setzero_ps();
    denominator = _mm_shuffle_ps(denominator, denominator, 0xff);
    numeratorVector = _mm_shuffle_ps(numeratorVector, numeratorVector, 0);
    __m128 denominatorForMask = denominator;
    __m128 reciprocal = _mm_rcp_ps(denominator);
    __m128 isZero = _mm_cmpeq_ps(denominatorForMask, zero);
    __m128 product = _mm_mul_ps(reciprocal, denominator);
    __m128 refined = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    refined = _mm_mul_ps(refined, reciprocal);
    refined = _mm_mul_ps(refined, numeratorVector);
    return _mm_andnot_ps(isZero, refined);
}
}   // namespace ns_bhkPickData_GetHitFraction_hknpRayCastQueryResult

// @f4 0x141d73090
namespace ns_bhkPickData_IsHitTriggerVolume {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpMaterial
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char m_triggerType;
    unsigned char unk11;
    unsigned short unk12;
    unsigned int unk14;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
};

struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

class hknpWorld
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpMaterialPalette* getMaterialPalette() const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    Block64 blk00;
    unsigned int unk40;
    struct hknpMaterialId { unsigned short v; bool isValid() const { return v != 0xffff; } } m_materialId;
    unsigned short unk46;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
};

class bhkPickData
{
public:
    bool IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const;

    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    const hknpBSWorld* spCastWorld;
};

// src: PC_PDB_2019 0x141d73090
bool bhkPickData::IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const
{
    bool bResult = false;
    if (spCastWorld)
    {
        hknpRayCastQueryResult::hknpMaterialId matId = arResult.m_materialId;
        if (matId.isValid())
        {
            bResult = spCastWorld->getMaterialPalette()->m_entries[matId.v].m_triggerType != 0;
        }
    }
    return bResult;
}
}   // namespace ns_bhkPickData_IsHitTriggerVolume

// @f4 0x141d73120
namespace ns_bhkPickData_IsMotionDynamic {
struct hknpRayCastQueryResult {
    char pad00[0x40];
    int32_t index;
};

struct hknpThreadSafetyCheck {
    char pad00[0x690];
};

struct hknpMotion {
    char pad00[0x40];
    uint32_t flags;
};

struct hknpBSWorld {
    char pad00[0x20];
    hknpMotion* motions;
    char pad28[0x668];
    hknpThreadSafetyCheck threadSafetyCheck;
};

class bhkPickData {
public:
    char pad00[0xc0];
    hknpBSWorld* spCastWorld;
    bool IsMotionDynamic(hknpRayCastQueryResult const& arResult) const;
};

void hknpThreadSafetyCheck_acquireReadAccess(void* check);
void hknpThreadSafetyCheck_releaseReadAccess(void* check);

// src: PC_PDB_2019 0x141d73120
bool bhkPickData::IsMotionDynamic(hknpRayCastQueryResult const& arResult) const
{
    hknpBSWorld* world = spCastWorld;
    bool result = false;
    if (world) {
        int64_t motionIndex = arResult.index;
        void* check = (uint8_t*)world + 0x690;
        hknpThreadSafetyCheck_acquireReadAccess(check);
        int64_t offset = motionIndex + motionIndex * 8;
        offset <<= 4;
        hknpMotion* motion = (hknpMotion*)((uint8_t*)world->motions + offset);
        hknpThreadSafetyCheck_releaseReadAccess(check);
        result = (uint8_t)(motion->flags >> 1) & 1;
    }
    return result;
}
}   // namespace ns_bhkPickData_IsMotionDynamic

// @f4 0x141d73190
namespace ns_onBodyBufferFullSignal {
// The record the query runs against.  src: reasoned name
struct QueryRecord
{
    char pad0[0x58];
    int m_iField58;  // +0x58
};

// Runs the query for the record.  src: reasoned name
void hknpBodyManager_relocateBodyBuffer(QueryRecord* aRecord, int* aOut, unsigned int aFlags, int aLimit);

// Starts the query for the record with the raised limit.  src: reasoned name
void onBodyBufferFullSignal_hknpWorld_hknpBodyManager(void* aUnused, QueryRecord* aRecord)
{
    int out;
    hknpBodyManager_relocateBodyBuffer(aRecord, &out, 0, aRecord->m_iField58 + 0x1000);
}
}   // namespace ns_onBodyBufferFullSignal

// @f4 0x141d731c0
namespace ns_onMotionBufferFullSignal {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
};

struct Local10
{
	char pad00[0x8];
};

void hknpMotionManager_relocateMotionBuffer(Arg1*, void*, unsigned int, unsigned int);

void onMotionBufferFullSignal_hknpWorld_hknpMotionManager(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	hknpMotionManager_relocateMotionBuffer(apArg1, &kLocal10, 0, apArg1->u24 + 0x1000);
}
}   // namespace ns_onMotionBufferFullSignal

// @f4 0x141d731f0
namespace ns_onConstarintBufferFullSignal {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
};

struct Local10
{
	char pad00[0x8];
};

void hknpConstraintManager_relocateConstraintBuffer(Arg1*, void*, unsigned int, unsigned int);

void onConstarintBufferFullSignal_hknpWorld_hknpConstraintManager(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	hknpConstraintManager_relocateConstraintBuffer(apArg1, &kLocal10, 0, apArg1->u20 + 0x1000);
}
}   // namespace ns_onConstarintBufferFullSignal

// @f4 0x141d73220
namespace ns_onBreakableConstraintForceExceeded {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant> ConstraintHandle;
class hknpWorld { public: void disableConstraint(ConstraintHandle); };
struct ConstraintEntry { unsigned char unknown[8]; ConstraintHandle id; };

void onBreakableConstraintForceExceeded_hknpEventHandlerInput_hknpEvent(hknpWorld** world, const ConstraintEntry* entry)
{
    (*world)->disableConstraint(entry->id);
}
}   // namespace ns_onBreakableConstraintForceExceeded

// @f4 0x141d73240
namespace ns_ProcessTaskScheduleFn {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkTaskSchedule_Process();

void ProcessTaskScheduleFn(void)
{
    bhkTaskSchedule_Process();
    return;
}
}   // namespace ns_ProcessTaskScheduleFn

// @f4 0x141d73250
namespace ns_BSClothJobs_KillSDM {
// src: PC_PDB_2019 0x141d73250
// void BSClothJobs::KillSDM()
// Original source file: BSHavok/bhkWorld.cpp

// The cloth system object: a vtable pointer at [0], the kill routine at slot 4.
class BSClothSystem
{
public:
	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Kill(void* pJobData, unsigned int uiCount);
};

extern char         hkContainerHeapAllocator_s_alloc;
extern void*        BSClothJobs_ClothJobA;
extern int          BSClothJobs_ClothJobA_m_size;
extern int          BSClothJobs_ClothJobA_m_capacityAndFlags;

namespace BSClothJobs
{
	struct JobFlags
	{
		unsigned int uiCount : 30;
		unsigned int uiKill  : 2;
	};

	void KillSDM();
}

void BSClothJobs::KillSDM()
{
	int iFlags = BSClothJobs_ClothJobA_m_capacityAndFlags;
	BSClothJobs_ClothJobA_m_size = 0;
	if (iFlags >= 0) {
		((BSClothSystem*)&hkContainerHeapAllocator_s_alloc)->Kill(BSClothJobs_ClothJobA, (iFlags & 0x3fffffff) * 64);
	}
	BSClothJobs_ClothJobA = 0;
	BSClothJobs_ClothJobA_m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_BSClothJobs_KillSDM

// @f4 0x141d739d0
namespace ns_bhkSystemFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkSystemFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_bhkSystemFree

// @f4 0x141d73f30
namespace ns_lambda_d08994a9_operator_call {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
    void* owner;
};

struct Object {
    uint8_t unk00[0x100];
    RefCounted* ptr;
};

typedef void (*FUN_VTABLE_DTOR)(void*);
typedef void (*FUN_VTABLE_DETACH)(void*, void*);

extern "C" int32_t lambda_d08994a9_operator_call(Object* self, Object* param)
{
    RefCounted* obj = param->ptr;
    if (obj != nullptr) {
        param->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[1]);
            dtor(obj);
        }
    }
    RefCounted* obj2 = param->ptr;
    if (obj2 != nullptr && obj2->owner != param) {
        FUN_VTABLE_DETACH detach =
            reinterpret_cast<FUN_VTABLE_DETACH>(
                reinterpret_cast<void**>(obj2->vtable)[0x140 / 8]);
        detach(obj2, param);
    }
    return 0;
}
}   // namespace ns_lambda_d08994a9_operator_call

// @f4 0x141d73f90
namespace ns_lambda_d08994a9_helper_func_cdecl {
struct Cls;

struct RefCounted {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140(Cls* obj);

    volatile long refCount;
    uint32_t unk0c;
    Cls* owner;
};

struct Cls {
    uint8_t unk00[0x100];
    RefCounted* ptr100;
};

extern "C" uint32_t lambda_d08994a9_helper_func_cdecl(Cls* self)
{
    RefCounted* p = self->ptr100;
    if (p != nullptr) {
        self->ptr100 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Unk08();
        }
    }
    RefCounted* q = self->ptr100;
    if (q != nullptr && q->owner != self) {
        q->Unk140(self);
    }
    return 0;
}
}   // namespace ns_lambda_d08994a9_helper_func_cdecl
