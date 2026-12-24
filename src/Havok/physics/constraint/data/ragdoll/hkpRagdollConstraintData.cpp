// Functions of Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14192f9f0
namespace ns_hkpRagdollConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkpRagdollMotorConstraintAtom
{
    hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag f) throw()
    {
        m_initializedOffset = -1;
        m_previousTargetAnglesOffset = -1;
        if (f.m_finishing)
        {
            m_initializedOffset = 0x90;
            m_previousTargetAnglesOffset = 0x94;
        }
    }
    char pad00[4];
    short m_initializedOffset;              // +0x04
    short m_previousTargetAnglesOffset;     // +0x06
    char pad08[0x60 - 8];
};

struct hkpRagdollConstraintData
{
    struct Atoms
    {
        Atoms(hkFinishLoadedObjectFlag f);

        char pad00[160];
        hkpRagdollMotorConstraintAtom m_ragdollMotors;      // 160
        char pad100[384 - 256];
    };
};

// src: PC_PDB_2019 0x14192f9f0
hkpRagdollConstraintData::Atoms::Atoms(hkFinishLoadedObjectFlag f)
    : m_ragdollMotors(f)
{
}
}   // namespace ns_hkpRagdollConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192fc40
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRagdollConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
struct hkpSetLocalTransformsConstraintAtom {
    hkUint16 m_type;
    hkTransformf m_transformA, m_transformB;
};
struct hkpRagdollMotorConstraintAtom {
    hkUint16 m_type;
    hkBool m_isEnabled;
    short m_initializedOffset, m_previousTargetAnglesOffset;
    hkMatrix3f m_target_bRca;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkUint8 m_setupStabilization[16];
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
    } m_atoms;
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&,
                         const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192fc40
void hkpRagdollConstraintData::setInWorldSpace(const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& twistAxisW,
    const hkVector4f& planeAxisW) {
    hkRotationf constraintBaseInW;
    constraintBaseInW.getColumn(0) = twistAxisW;
    constraintBaseInW.getColumn(0).normalize<3>();
    constraintBaseInW.getColumn(1) = planeAxisW;
    constraintBaseInW.getColumn(1).normalize<3>();
    constraintBaseInW.getColumn(2).setCross(constraintBaseInW.getColumn(0), constraintBaseInW.getColumn(1));
    hkVector4UtilImpl<float>::rotateInversePoints(bodyATransform.getRotation(), &constraintBaseInW.getColumn(0), 3, &m_atoms.m_transforms.m_transformA.getColumn(0));
    hkVector4UtilImpl<float>::rotateInversePoints(bodyBTransform.getRotation(), &constraintBaseInW.getColumn(0), 3, &m_atoms.m_transforms.m_transformB.getColumn(0));
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
    m_atoms.m_ragdollMotors.m_target_bRca = m_atoms.m_transforms.m_transformB.getRotation();
}
}   // namespace ns_hkpRagdollConstraintData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192fea0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRagdollConstraintData_setInBodySpace {
extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: RTTI .?AVhkpRagdollConstraintData@@, Havok 2014.1 hkpRagdollConstraintData::setInBodySpace
struct LocalHkpRagdollConstraintData : public hkReferencedObject
{
    struct Atoms
    {
        struct SetLocalTransforms
        {
            hkUint8 m_header[0x10];
            hkTransformf m_transformA;
            hkTransformf m_transformB;
        } m_transforms;
        hkUint8 m_setupStabilization[0x10];
        struct RagdollMotor
        {
            hkUint8 m_header[0x10];
            hkMatrix3f m_target_bRca;
        } m_ragdollMotors;
    };

    hkUlong m_userData;
    __declspec(align(16)) Atoms m_atoms;

    void setInBodySpace(
        const hkVector4f& pivotA,
        const hkVector4f& pivotB,
        const hkVector4f& planeAxisA,
        const hkVector4f& planeAxisB,
        const hkVector4f& twistAxisA,
        const hkVector4f& twistAxisB);
};

void LocalHkpRagdollConstraintData::setInBodySpace(
    const hkVector4f& pivotA,
    const hkVector4f& pivotB,
    const hkVector4f& planeAxisA,
    const hkVector4f& planeAxisB,
    const hkVector4f& twistAxisA,
    const hkVector4f& twistAxisB)
{
    hkRotationf& bodyA = m_atoms.m_transforms.m_transformA.getRotation();
    hkRotationf& bodyB = m_atoms.m_transforms.m_transformB.getRotation();

    bodyA.getColumn<0>() = twistAxisA;
    bodyA.getColumn<0>().normalize<3>();
    bodyA.getColumn<1>() = planeAxisA;
    bodyA.getColumn<1>().normalize<3>();
    bodyA.getColumn<2>().setCross(bodyA.getColumn<0>(), bodyA.getColumn<1>());
    m_atoms.m_transforms.m_transformA.setTranslation(pivotA);

    bodyB.getColumn<0>() = twistAxisB;
    bodyB.getColumn<0>().normalize<3>();
    bodyB.getColumn<1>() = planeAxisB;
    bodyB.getColumn<1>().normalize<3>();
    bodyB.getColumn<2>().setCross(bodyB.getColumn<0>(), bodyB.getColumn<1>());
    m_atoms.m_transforms.m_transformB.setTranslation(pivotB);

    m_atoms.m_ragdollMotors.m_target_bRca = bodyB;
}
}   // namespace ns_hkpRagdollConstraintData_setInBodySpace
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141930100
namespace ns_hkpRagdollConstraintData_setConeLimitStabilization {
struct Object
{
    uint8_t unk000[0x156];
    uint8_t field156;
};

void hkpRagdollConstraintData_setConeLimitStabilization(Object* object, bool flag)
{
    uint8_t value = 0x38;
    uint8_t nonzero = flag != 0;
    object->field156 = (uint8_t)(value * nonzero);
}
}   // namespace ns_hkpRagdollConstraintData_setConeLimitStabilization

// @f4 0x141930120
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpRagdollConstraintData_setAsymmetricConeAngle {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkQuaternionf;
class hkVector4f {
public:
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    // src: PC_PDB_2019 (bound name)
    void setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
    // src: modding community (Havok headers)
    HK_FORCE_INLINE void setCross(const hkVector4f& v1, const hkVector4f& v2)
    {
        const __m128 cross0 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v2.m_quad, v2.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross1 = _mm_mul_ps(_mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), v2.m_quad);
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
    }
    __m128 m_quad;
};
// A rotation as a unit quaternion.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    // src: PC_PDB_2019 (bound name)
    void setAxisAngle(const hkVector4f& axis, float angle);
    hkVector4f m_vec;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkMatrix3f {
    HK_FORCE_INLINE void setIdentity()
    {
        m_col0.m_quad = g_vectorfConstants_29_m128_f32_0;
        m_col1.m_quad = g_vectorfConstants_30_m128_f32_0;
        m_col2.m_quad = g_vectorfConstants_31_m128_f32_0;
    }
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct hkRotationf : public hkMatrix3f {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    unsigned short m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool m_enabled;                // +02
    unsigned char m_padding[13];
};
struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom {
    hkBool m_isEnabled;                      // +02
    short m_initializedOffset;               // +04
    short m_previousTargetAnglesOffset;      // +06
    hkMatrix3f m_target_bRca;                // +10
    hkpConstraintMotor* m_motors[3];         // +40
};
struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    unsigned char m_isEnabled;               // +02
    unsigned char m_firstFrictionAxis;       // +03
    unsigned char m_numFrictionAxes;         // +04
    float m_maxFrictionTorque;               // +08
    unsigned char m_padding[4];
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom {
    unsigned char m_isEnabled;               // +02
    unsigned char m_twistAxis;               // +03
    unsigned char m_refAxis;                 // +04
    float m_minAngle;                        // +08
    float m_maxAngle;                        // +0C
    float m_angularLimitsTauFactor;          // +10
    unsigned char m_padding[12];
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum MeasurementMode { ZERO_WHEN_VECTORS_ALIGNED = 0, ZERO_WHEN_VECTORS_PERPENDICULAR = 1 };
    unsigned char m_isEnabled;               // +02
    unsigned char m_twistAxisInA;            // +03
    unsigned char m_refAxisInB;              // +04
    unsigned char m_angleMeasurementMode;    // +05
    unsigned char m_memOffsetToAngleOffset;  // +06
    float m_minAngle;                        // +08
    float m_maxAngle;                        // +0C
    float m_angularLimitsTauFactor;          // +10
    unsigned char m_padding[12];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    unsigned char m_padding[14];
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A ragdoll joint: a ball socket with twist and cone limits, friction and motors.
// src: PC_PDB_2019 (class name, field names and types of 0x14192fa20)
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    // The atoms of the joint, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        // src: PC_PDB_2019 (bound name)
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpRagdollMotorConstraintAtom m_ragdollMotors;        // +A0
        hkpAngFrictionConstraintAtom m_angFriction;           // +100
        hkpTwistLimitConstraintAtom m_twistLimit;             // +110
        hkpConeLimitConstraintAtom m_coneLimit;               // +130
        hkpConeLimitConstraintAtom m_planesLimit;             // +150
        hkpBallSocketConstraintAtom m_ballSocket;             // +170
    };

    hkpRagdollConstraintData();

    // src: PC_PDB_2019 (bound name)
    void setConeLimitStabilization(hkBool enable);

    // src: PC_PDB_2019 (bound name)
    void setAsymmetricConeAngle(float cone_min, float cone_max);

    Atoms m_atoms;    // +20
};

// Turns the cone so it spans cone_min..cone_max about the plane axis: the twist axis in B is rotated to the middle
// of the range and the cone limit is set to half its width.  src: PC_PDB_2019 0x141930120
void hkpRagdollConstraintData::setAsymmetricConeAngle(float cone_min, float cone_max)
{
    const float center_cone = (cone_max + cone_min) * 0.5f;
    const float diff_cone = (cone_max - cone_min) * 0.5f;

    hkVector4f& twistAxisInB = m_atoms.m_transforms.m_transformB.m_rotation.m_col0;
    hkVector4f& planeAxisInB = m_atoms.m_transforms.m_transformB.m_rotation.m_col1;
    hkVector4f& coneAxisInB = m_atoms.m_transforms.m_transformB.m_rotation.m_col2;
    hkQuaternionf rotation;
    rotation.setAxisAngle(planeAxisInB, -center_cone);
    twistAxisInB.setRotatedDir(rotation, twistAxisInB);
    coneAxisInB.setCross(twistAxisInB, planeAxisInB);

    m_atoms.m_coneLimit.m_maxAngle = diff_cone;
}
}   // namespace ns_hkpRagdollConstraintData_setAsymmetricConeAngle
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419301f0
namespace ns_hkpRagdollConstraintData_setMotor {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkpRagdollConstraintData_setMotor(void* apArg1, int apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    Object* sub = (Object*)((uint8_t*)apArg1 + (__int64)apArg2 * 8);
    if (sub->m100 != 0)
    {
        HkRemoveReference(sub->m100);
    }
    sub->m100 = apArg3;
}
}   // namespace ns_hkpRagdollConstraintData_setMotor

// @f4 0x141930290
namespace ns_hkpRagdollConstraintData_setTwistMotor {
void hkpRagdollConstraintData_setMotor(void*, int, void*);

void hkpRagdollConstraintData_setTwistMotor(void* apArg1, void* apArg2)
{
    hkpRagdollConstraintData_setMotor(apArg1, 0, apArg2);
}
}   // namespace ns_hkpRagdollConstraintData_setTwistMotor

// @f4 0x1419302a0
namespace ns_hkpRagdollConstraintData_getTwistMotor {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};


void* hkpRagdollConstraintData_getTwistMotor(Object* apArg1)
{
    return apArg1->m100;
}
}   // namespace ns_hkpRagdollConstraintData_getTwistMotor

// @f4 0x1419302b0
namespace ns_hkpRagdollConstraintData_setPlaneMotor {
void hkpRagdollConstraintData_setMotor(void*, int, void*);

void hkpRagdollConstraintData_setPlaneMotor(void* apArg1, void* apArg2)
{
    hkpRagdollConstraintData_setMotor(apArg1, 1, apArg2);
}
}   // namespace ns_hkpRagdollConstraintData_setPlaneMotor

// @f4 0x1419302d0
namespace ns_hkpRagdollConstraintData_getPlaneMotor {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
};


void* hkpRagdollConstraintData_getPlaneMotor(Object* apArg1)
{
    return apArg1->m108;
}
}   // namespace ns_hkpRagdollConstraintData_getPlaneMotor

// @f4 0x1419302e0
namespace ns_hkpRagdollConstraintData_setConeMotor {
void hkpRagdollConstraintData_setMotor(void*, int, void*);

void hkpRagdollConstraintData_setConeMotor(void* apArg1, void* apArg2)
{
    hkpRagdollConstraintData_setMotor(apArg1, 2, apArg2);
}
}   // namespace ns_hkpRagdollConstraintData_setConeMotor

// @f4 0x141930300
namespace ns_hkpRagdollConstraintData_getConeMotor {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* hkpRagdollConstraintData_getConeMotor(Object* apArg1)
{
    return apArg1->m110;
}
}   // namespace ns_hkpRagdollConstraintData_getConeMotor

// @f4 0x141930310
namespace ns_hkpRagdollConstraintData_setMotorsEnabled {
struct Owner
{
    char pad00[0xc2];
    uint8_t flagC2;
    char padC3[0x5f];
    uint8_t flag122;
};

struct Object
{
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint64_t slot38;
    uint64_t slot40;
    uint64_t slot48;
    uint64_t slot50;
    uint64_t slot58;
};

void hkpRagdollConstraintData_setMotorsEnabled(Owner* owner, Object* buffer, uint8_t value)
{
    bool isZero = (value == 0);
    owner->flagC2 = value;
    owner->flag122 = isZero;

    if (buffer != 0)
    {
        uint64_t zero = 0;
        buffer->slot30 = zero;
        buffer->slot38 = zero;
        buffer->slot40 = zero;
        buffer->slot48 = zero;
        buffer->slot50 = zero;
        buffer->slot58 = zero;
        buffer->slot00 = zero;
        buffer->slot08 = zero;
        buffer->slot10 = zero;
        buffer->slot18 = zero;
        buffer->slot20 = zero;
        buffer->slot28 = zero;
    }
}
}   // namespace ns_hkpRagdollConstraintData_setMotorsEnabled

// @f4 0x141930370
namespace ns_hkpRagdollConstraintData_setTarget {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
    uint8_t pad71[0x5f];
    unsigned char md0; // +0xd0
};

void hkMatrix3f_setMul(void*, void*, void*);

void hkpRagdollConstraintData_setTarget(Object* apArg1, void* apArg2)
{
    hkMatrix3f_setMul(&apArg1->md0, &apArg1->m70, apArg2);
}
}   // namespace ns_hkpRagdollConstraintData_setTarget

// @f4 0x141930390
namespace ns_hkpRagdollConstraintData_setTargetRelativeOrientationOfBodies {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x9f];
    unsigned char md0; // +0xd0
};

void hkMatrix3f_setMul(void*, void*, void*);

void hkpRagdollConstraintData_setTargetRelativeOrientationOfBodies(Object* apArg1, void* apArg2)
{
    hkMatrix3f_setMul(&apArg1->md0, apArg2, &apArg1->m30);
}
}   // namespace ns_hkpRagdollConstraintData_setTargetRelativeOrientationOfBodies

// @f4 0x1419303b0
namespace ns_hkpRagdollConstraintData_getTarget {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
    uint8_t pad71[0x5f];
    unsigned char md0; // +0xd0
};

void hkMatrix3f_setMulInverseMul(void*, void*, void*);

void hkpRagdollConstraintData_getTarget(Object* apArg1, void* apArg2)
{
    hkMatrix3f_setMulInverseMul(apArg2, &apArg1->m70, &apArg1->md0);
}
}   // namespace ns_hkpRagdollConstraintData_getTarget

// @f4 0x1419303d0
namespace ns_hkpRagdollConstraintData_getType {
struct Obj
{
    int hkpRagdollConstraintData_getType();
};

int Obj::hkpRagdollConstraintData_getType()
{
    return 7;
}
}   // namespace ns_hkpRagdollConstraintData_getType

// @f4 0x1419304c0
namespace ns_hkpRagdollConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRagdollConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x180, apArg2);
}
}   // namespace ns_hkpRagdollConstraintData_getConstraintInfo

// @f4 0x1419304e0
namespace ns_hkpRagdollConstraintData_setBreachImpulse {
// Ragdoll constraint data: the impulse the solver applies when the constraint
// is breached.
class hkpRagdollConstraintData
{
public:
    virtual void setBreachImpulse(float value);
};

// src: RTTI (the vtable slot the constraint data overrides; the store lands on
// the breach-impulse field the base class keeps for it)
void hkpRagdollConstraintData::setBreachImpulse(float value)
{
    *(float*)((char*)this + 0x198) = value;
}
}   // namespace ns_hkpRagdollConstraintData_setBreachImpulse

// @f4 0x1419304f0
namespace ns_hkpRagdollConstraintData_getBreachImpulse {
struct Object;

struct Object
{
    uint8_t pad0[0x198];
    float m198; // +0x198
};


float hkpRagdollConstraintData_getBreachImpulse(Object* apArg1)
{
    return apArg1->m198;
}
}   // namespace ns_hkpRagdollConstraintData_getBreachImpulse

// @f4 0x141930500
namespace ns_hkpRagdollConstraintData_setBodyToNotify {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpRagdollConstraintData
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();

    uint8_t unknown008data[0x18b];
    uint8_t bodyToNotify;
};

void hkpRagdollConstraintData_setBodyToNotify(hkpRagdollConstraintData* object, int bodyIndex)
{
    uint8_t flag = 1;
    flag <<= bodyIndex;
    object->bodyToNotify = flag;
}
}   // namespace ns_hkpRagdollConstraintData_setBodyToNotify

// @f4 0x141930520
namespace ns_hkpRagdollConstraintData_getNotifiedBodyIndex {
struct Object
{
    uint8_t unk000[0x193];
    uint8_t flags;
};

uint32_t hkpRagdollConstraintData_getNotifiedBodyIndex(Object* object)
{
    return object->flags >> 1;
}
}   // namespace ns_hkpRagdollConstraintData_getNotifiedBodyIndex

// @f4 0x141930530
namespace ns_hkpRagdollConstraintData_setSolvingMethod {
// src: PC_PDB_2019 0x141930530
// hkpRagdollConstraintData::setSolvingMethod
// Selects the solving mode by setting the two atom bytes.

class hkpConstraintAtom
{
public:
	enum SolvingMethod
	{
		SOLVING_METHOD_0 = 0,
		SOLVING_METHOD_1 = 1
	};
};

class hkpRagdollConstraintData
{
public:
	virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);

	char m_prefix[0xaa];        // 0x8 .. 0xb1
	unsigned char m_atomByte;   // 0xb2
	char m_gap[0xdf];           // 0xb3 .. 0x191
	unsigned char m_flagByte;   // 0x192
};

void hkpRagdollConstraintData::setSolvingMethod(hkpConstraintAtom::SolvingMethod method)
{
	switch (method)
	{
	case hkpConstraintAtom::SOLVING_METHOD_0:
		m_atomByte = 1;
		m_flagByte = 0;
		break;
	case hkpConstraintAtom::SOLVING_METHOD_1:
		m_atomByte = 0;
		m_flagByte = 1;
		break;
	}
}
}   // namespace ns_hkpRagdollConstraintData_setSolvingMethod

// @f4 0x141930560
namespace ns_hkpRagdollConstraintData_getInertiaStabilizationFactor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x19c];
    int m19c; // +0x19c
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpRagdollConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->m19c;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace ns_hkpRagdollConstraintData_getInertiaStabilizationFactor

// @f4 0x141930580
namespace ns_hkpRagdollConstraintData_setInertiaStabilizationFactor {
extern float real_3f800000;

struct State
{
    char unk00[0x19c];
    float weight;
};

uint32_t* hkpRagdollConstraintData_setInertiaStabilizationFactor(State* state, uint32_t* counter, float value)
{
    float low;
    float high;
    float current;

    high = real_3f800000;
    low = 0.0f;
    current = value;

    *counter = 0;

    __m128 clamped = _mm_load_ss(&current);
    clamped = _mm_max_ss(clamped, _mm_load_ss(&low));
    clamped = _mm_min_ss(clamped, _mm_load_ss(&high));

    state->weight = _mm_cvtss_f32(clamped);
    return counter;
}
}   // namespace ns_hkpRagdollConstraintData_setInertiaStabilizationFactor

// @f4 0x1419305d0
namespace ns_hkpRagdollConstraintData_getRuntimeInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpRagdollConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 0x12;
    apArg3->m0 = 0xb0;
}
}   // namespace ns_hkpRagdollConstraintData_getRuntimeInfo

// @f4 0x1419305e0
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkpRagdollConstraintData_Atoms_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkMatrix3f {
    HK_FORCE_INLINE void setIdentity()
    {
        m_col0.m_quad = g_vectorfConstants_29_m128_f32_0;
        m_col1.m_quad = g_vectorfConstants_30_m128_f32_0;
        m_col2.m_quad = g_vectorfConstants_31_m128_f32_0;
    }
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct hkRotationf : public hkMatrix3f {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
class hkpConstraintMotor;

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
// An unsigned float packed into one byte.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};

// The largest float value Havok uses as "no limit", and the square root of it.  src: modding community (Havok
// headers)
#define HK_REAL_MAX 3.40282e+38f
#define HK_REAL_HIGH 1.8446726e+19f

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    HK_FORCE_INLINE hkEnum& operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); return *this; }
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_BALL_SOCKET = 5,
        TYPE_TWIST_LIMIT = 15,
        TYPE_CONE_LIMIT = 16,
        TYPE_ANG_FRICTION = 17,
        TYPE_RAGDOLL_MOTOR = 19,
        TYPE_SETUP_STABILIZATION = 23
    };
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION)
    {
        m_enabled = false;
        m_maxLinImpulse = HK_REAL_MAX;
        m_maxAngImpulse = HK_REAL_MAX;
        m_maxAngle = HK_REAL_HIGH;
    }
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct __declspec(align(16)) hkpRagdollMotorConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpRagdollMotorConstraintAtom() : hkpConstraintAtom(TYPE_RAGDOLL_MOTOR)
    {
        m_isEnabled = true;
        m_initializedOffset = -1;
        m_previousTargetAnglesOffset = -1;
    }
    hkBool m_isEnabled;                      // +02
    short m_initializedOffset;               // +04
    short m_previousTargetAnglesOffset;      // +06
    hkMatrix3f m_target_bRca;                // +10
    hkpConstraintMotor* m_motors[3];         // +40
};
struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpAngFrictionConstraintAtom() : hkpConstraintAtom(TYPE_ANG_FRICTION)
    {
        m_isEnabled = true;
        m_numFrictionAxes = 1;
    }
    unsigned char m_isEnabled;               // +02
    unsigned char m_firstFrictionAxis;       // +03
    unsigned char m_numFrictionAxes;         // +04
    float m_maxFrictionTorque;               // +08
    unsigned char m_padding[4];
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpTwistLimitConstraintAtom() : hkpConstraintAtom(TYPE_TWIST_LIMIT) { m_isEnabled = true; }
    unsigned char m_isEnabled;               // +02
    unsigned char m_twistAxis;               // +03
    unsigned char m_refAxis;                 // +04
    float m_minAngle;                        // +08
    float m_maxAngle;                        // +0C
    float m_angularLimitsTauFactor;          // +10
    unsigned char m_padding[12];
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpConeLimitConstraintAtom() : hkpConstraintAtom(TYPE_CONE_LIMIT)
    {
        m_isEnabled = true;
        m_memOffsetToAngleOffset = 0;
    }
    unsigned char m_isEnabled;               // +02
    unsigned char m_twistAxisInA;            // +03
    unsigned char m_refAxisInB;              // +04
    unsigned char m_angleMeasurementMode;    // +05
    unsigned char m_memOffsetToAngleOffset;  // +06
    float m_minAngle;                        // +08
    float m_maxAngle;                        // +0C
    float m_angularLimitsTauFactor;          // +10
    unsigned char m_padding[12];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET)
    {
        m_solvingMethod = METHOD_OLD;
        m_bodiesToNotify = 0;
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = HK_REAL_MAX;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkEnum<SolvingMethod, unsigned char> m_solvingMethod;   // +02
    unsigned char m_bodiesToNotify;                         // +03
    hkUFloat8 m_velocityStabilizationFactor;                // +04
    hkBool m_enableLinearImpulseLimit;                      // +05
    float m_breachImpulse;                                  // +08
    float m_inertiaStabilizationFactor;                     // +0C
};

// A ragdoll joint: a ball socket with twist and cone limits, friction and motors.  src: PC_PDB_2019 (class name)
class hkpRagdollConstraintData {
public:
    // The atoms of the joint, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpRagdollMotorConstraintAtom m_ragdollMotors;        // +A0
        hkpAngFrictionConstraintAtom m_angFriction;           // +100
        hkpTwistLimitConstraintAtom m_twistLimit;             // +110
        hkpConeLimitConstraintAtom m_coneLimit;               // +130
        hkpConeLimitConstraintAtom m_planesLimit;             // +150
        hkpBallSocketConstraintAtom m_ballSocket;             // +170
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x1419305e0
hkpRagdollConstraintData::Atoms::Atoms()
{
}
}   // namespace ns_hkpRagdollConstraintData_Atoms_ctor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x141930720
namespace ns_hkpRagdollConstraintData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkpRagdollConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpRagdollConstraintData_operator_delete

// @f4 0x141930770
namespace ns_hkpRagdollConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkpConstraintData : public hkReferencedObject {
public:
    uint8_t m_pad10[0x10];
};

class hkpRagdollConstraintData : public hkpConstraintData {
public:
    uint8_t m_atoms[0x180];
    virtual ~hkpRagdollConstraintData();
};

// src: PC_PDB_2019 0x141930770
void* hkpRagdollConstraintData_scalar_deleting_dtor(hkpRagdollConstraintData* self, unsigned int flags) {
    self->hkpRagdollConstraintData::~hkpRagdollConstraintData();
    if (flags & 1) {
        int size = (self->m_memSizeAndFlags == 0xFFFF)
                       ? static_cast<int>(sizeof(hkpRagdollConstraintData))
                       : static_cast<int>(self->m_memSizeAndFlags);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkpRagdollConstraintData_scalar_deleting_dtor
