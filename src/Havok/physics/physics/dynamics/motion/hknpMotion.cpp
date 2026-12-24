// Functions of Havok/physics/physics/dynamics/motion/hknpMotion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174f180
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setAngularVelocity_hknpMotion {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    void setAngularVelocity(hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174f180
void hknpMotion::setAngularVelocity(hkVector4f const& angVelocity){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angVelocity);
}
}   // namespace ns_hknpMotion_setAngularVelocity_hknpMotion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f210
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setVelocities {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    void setVelocities(hkVector4f const&,hkVector4f const&,hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174f210
void hknpMotion::setVelocities(hkVector4f const& linearVelocity,hkVector4f const& angularVelocity,hkVector4f const& centerOfLinearVelocityInWorld){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angularVelocity);
 hkVector4f offset,correction;
 offset.setSub(centerOfLinearVelocityInWorld,m_centerOfMassAndMassFactor);
 correction.setCross(offset,angularVelocity);
 m_linearVelocity.setAdd(correction,linearVelocity);
}
}   // namespace ns_hknpMotion_setVelocities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f2c0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setPreviousStepVelocities {
// The 0.5 constant the quaternion rotate uses lives at g_vectorfConstants_18_m128_f32_0 in the game;
// g_vectorfConstants[HK_QUADREAL_INV_2] = base + 0x120 lands exactly on it.
#define g_vectorfConstants g_vectorfConstants_2_global

// src: PC_PDB_2019 0x14174f2c0
// hknpMotion::setPreviousStepVelocities

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x00
    hkQuaternionf m_orientation;              // 0x10
    char m_pad[0x40];                         // 0x20..0x5f
    hkVector4f m_previousStepLinearVelocity;  // 0x60
    hkVector4f m_previousStepAngularVelocity; // 0x70
    void setPreviousStepVelocities(const hkVector4f& linearVelocity,
                                   const hkVector4f& angularVelocity,
                                   const hkVector4f& centerOfLinearVelocityInWorld);
};

void hknpMotion::setPreviousStepVelocities(const hkVector4f& linearVelocity,
                                           const hkVector4f& angularVelocity,
                                           const hkVector4f& centerOfLinearVelocityInWorld)
{
    // previous-step angular velocity = inverse-rotate angularVelocity by orientation
    hkVector4f ang;
    ang._setRotatedInverseDir(m_orientation, angularVelocity);
    m_previousStepAngularVelocity = ang;

    // previous-step linear velocity = (center - centerOfMass) x angularVelocity + linearVelocity
    hkVector4f diff;
    diff.setSub(centerOfLinearVelocityInWorld, m_centerOfMassAndMassFactor);
    hkVector4f lin;
    lin.setCross(diff, angularVelocity);
    lin.add(linearVelocity);
    m_previousStepLinearVelocity = lin;
}
}   // namespace ns_hknpMotion_setPreviousStepVelocities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f370
namespace ns_hknpMotion_reintegrate {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkQuaternionf {
public:
    __m128 m_vec;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

struct hkHalf {
    int16_t m_value;
};

class hknpMotion {
public:
    void reintegrate(const hkSimdFloat32& t, const hkSimdFloat32& deltaTime);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint32_t m_firstAttachedBodyId;
    uint32_t m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    uint16_t m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    uint8_t m_cellIndex;
    uint8_t m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionUtil {
    static void integrateMotionTransform(
        const hkVector4f& linVel,
        const hkVector4f& angVel,
        const hkSimdFloat32& deltaTime,
        hknpMotion* __restrict motion);
};

// src: PC_PDB_2019 0x14174f370
void hknpMotion::reintegrate(const hkSimdFloat32& t, const hkSimdFloat32& deltaTime) {
    hkVector4f linVel = m_previousStepLinearVelocity;
    hkVector4f angVel = m_previousStepAngularVelocity;

    union {
        int i;
        float f;
    } u;
    u.i = static_cast<int>(m_integrationFactor.m_value) << 16;
    __m128 factor = _mm_set_ss(u.f);
    factor = _mm_shuffle_ps(factor, factor, 0);
    __m128 scaled = _mm_mul_ps(factor, t.m_real);
    __m128i s = _mm_srai_epi32(_mm_castps_si128(scaled), 16);
    __m128i p = _mm_packs_epi32(s, s);
    float outF;
    _mm_store_ss(&outF, _mm_castsi128_ps(p));
    m_integrationFactor.m_value = *reinterpret_cast<const int16_t*>(&outF);

    hkSimdFloat32 tCopy = t;
    hkSimdFloat32 reverseTime;
    reverseTime.m_real = _mm_sub_ps(_mm_mul_ps(deltaTime.m_real, tCopy.m_real), deltaTime.m_real);

    m_previousStepLinearVelocity.m_quad = _mm_mul_ps(linVel.m_quad, tCopy.m_real);
    m_previousStepAngularVelocity.m_quad = _mm_mul_ps(angVel.m_quad, tCopy.m_real);

    hknpMotionUtil::integrateMotionTransform(linVel, angVel, reverseTime, this);
}
}   // namespace ns_hknpMotion_reintegrate

// @f4 0x14174f720
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpMotion_reduceKineticEnergy {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

class hknpMotion
{
public:
    void reduceKineticEnergy(const hkSimdFloat32& energyToRemove);

private:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    char m_motionProperties[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

// src: PC_PDB_2019
void hknpMotion::reduceKineticEnergy(const hkSimdFloat32& energyToRemove)
{
    hkVector4f inverseInertiaAndMass, inertiaAndMass, angularMomentum;
    inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
    inertiaAndMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(inverseInertiaAndMass);
    angularMomentum.setMul(m_angularVelocity, inertiaAndMass);

    const hkSimdFloat32 twiceEnergy =
        m_linearVelocity.lengthSquared<3>() * inertiaAndMass.getComponent<3>() +
        angularMomentum.dot<3>(m_angularVelocity);
    const hkSimdFloat32 twiceEnergyToRemove = energyToRemove + energyToRemove;
    if (!twiceEnergyToRemove.isGreaterEqual(twiceEnergy)) {
        hkSimdFloat32 removedFraction;
        removedFraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(twiceEnergyToRemove, twiceEnergy);
        const hkSimdFloat32 speedScale = (twiceEnergy - removedFraction).sqrt();
        m_linearVelocity.mul(speedScale);
        m_angularVelocity.mul(speedScale);
    } else {
        m_linearVelocity.setZero();
        m_angularVelocity.setZero();
    }
}
}   // namespace ns_hknpMotion_reduceKineticEnergy
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14174f880
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_getPointVelocity_hknpMotion_2 {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpSolverIdDiscriminant
{
};

struct hknpMotionPropertiesId
{
    unsigned short m_value;
};

class hknpMotion
{
public:
    void _getPointVelocity(hkVector4f const& position, hkVector4f& velOut) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174f880
void hknpMotion::_getPointVelocity(hkVector4f const& position, hkVector4f& velOut) const
{
    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f worldAngVel;
    worldAngVel._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f vel;
    vel.setCross(worldAngVel, relPos);
    velOut.setAdd(vel, m_linearVelocity);
}
}   // namespace ns_hknpMotion_getPointVelocity_hknpMotion_2
#pragma pop_macro("g_vectorfConstants")
