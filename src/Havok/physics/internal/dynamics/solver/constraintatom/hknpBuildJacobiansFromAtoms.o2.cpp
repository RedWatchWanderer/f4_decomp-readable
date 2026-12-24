// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpBuildJacobiansFromAtoms in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419d80a0
namespace ns_NpJacobianBuilder_buildJacobianFromLinAtom {
struct NpLinAtom
{
    uint8_t pad00[2];
    uint8_t selector;
};

struct NpMatrix
{
    __m128 col[3];
    __m128 translation;
};

class NpJacobianBuilder
{
public:
    static void buildJacobianFromLinAtom(const NpLinAtom* atom, const void* in,
        const NpMatrix* baseA, const NpMatrix* baseB, void* out);
};

extern "C" void hk1dLinearBilateralConstraintBuildJacobian(void* bp, const void* in, void* out);

// src: PC_PDB_2019 0x1419d80a0
void NpJacobianBuilder::buildJacobianFromLinAtom(const NpLinAtom* atom, const void* in,
    const NpMatrix* baseA, const NpMatrix* baseB, void* out)
{
    __m128 bp[3];
    bp[0] = baseA->translation;
    bp[1] = baseB->translation;
    bp[2] = baseB->col[atom->selector];
    hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinAtom

// @f4 0x1419d80f0
namespace ns_NpJacobianBuilder_buildJacobianFromLinSoftAtom {
struct Vec4Array {
    __m128 entries[4];
};

struct Control {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t index;
    uint8_t unk03;
    float unk04;
    float unk08;
};

struct CallData {
    __m128 first;
    __m128 second;
    __m128 third;
    float unk30;
    float unk34;
};

void hk1dLinearBilateralConstraintUserTauBuildJacobian_hkp1dBilateralConstraintBuildJacobian(CallData* data, void* arg2, void* arg5, const Vec4Array* transforms);

void NpJacobianBuilder_buildJacobianFromLinSoftAtom(const Control* control, void* arg2, const Vec4Array* source, const Vec4Array* transforms, void* arg5)
{
    CallData data;
    data.first = source->entries[3];
    data.second = transforms->entries[3];
    data.third = transforms->entries[control->index];
    data.unk30 = control->unk04;
    data.unk34 = control->unk08;
    hk1dLinearBilateralConstraintUserTauBuildJacobian_hkp1dBilateralConstraintBuildJacobian(&data, arg2, arg5, transforms);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinSoftAtom

// @f4 0x1419d8150
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_NpJacobianBuilder_setupStabilizationFromAtom {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

// src: reasoned names from the stabilization limits and solver input.
struct NpSetupStabilizationAtom
{
    hkUint16 m_type;
    hkUint8 m_enabled;
    hkFloat32 m_maxLinearImpulse;
    hkFloat32 m_maxAngularImpulse;
    hkFloat32 m_maxAngle;
};

struct NpSolverBody
{
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_centerOfMass;
    hkVector4 m_inverseInertia;
    hkTransform m_coreFromWorld;

    const hkRotation& getCoreFromWorldMatrix() const { return m_coreFromWorld.getRotation(); }
};

struct NpStabilizationInput
{
    hkFloat32 m_deltaTime;
    hkFloat32 m_substepDeltaTime;
    hkFloat32 m_invH;
    hkFloat32 m_invSubstepDeltaTime;
    hkVector4 m_virtualMassFactor;
    hkVector4 m_impulseFactor;
    const NpSolverBody* m_bodyA;
    const NpSolverBody* m_bodyB;
};

class NpJacobianBuilder
{
public:
    static void setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                           const hkTransform& baseA, const hkTransform& baseB,
                                           hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                           hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void* noOut);
};

// src: PC_PDB_2019 0x1419d8150
void NpJacobianBuilder::setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                                  const hkTransform& baseA, const hkTransform& baseB,
                                                  hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                                  hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void*)
{
    const hkTransform& coreFromWorldA = in.m_bodyA->m_coreFromWorld;
    const hkTransform& coreFromWorldB = in.m_bodyB->m_coreFromWorld;
    hkVector4 vArmA;
    hkVector4 vArmB;
    vArmA.setSub(baseA.getTranslation(), coreFromWorldA.getTranslation());
    vArmB.setSub(baseB.getTranslation(), coreFromWorldB.getTranslation());
    vLocalArmA._setRotatedDir(coreFromWorldA.getRotation(), vArmA);
    vLocalArmB._setRotatedDir(coreFromWorldB.getRotation(), vArmB);

    const hkVector4& invInertiaA = in.m_bodyA->m_inverseInertia;
    const hkVector4& invInertiaB = in.m_bodyB->m_inverseInertia;
    const hkSimdReal maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdReal maxInvInertiaB = invInertiaB.horizontalMax<3>();
    hkSimdReal maxInvInertiaAB;
    maxInvInertiaAB.setMax(maxInvInertiaA, maxInvInertiaB);

    const hkSimdReal invArmTimesInertiaA = vLocalArmA.lengthInverse<3>() * maxInvInertiaA;
    const hkSimdReal invArmTimesInertiaB = vLocalArmB.lengthInverse<3>() * maxInvInertiaB;
    hkSimdReal maxInvArmTimesInertia;
    maxInvArmTimesInertia.setMax(invArmTimesInertiaA, invArmTimesInertiaB);

    const hkSimdReal minimumInvInertia = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    maxInvInertiaAB.setMax(maxInvInertiaAB, minimumInvInertia);
    maxInvArmTimesInertia.setMax(maxInvArmTimesInertia, minimumInvInertia);

    const hkSimdReal invH = hkSimdReal::fromFloat(in.m_invH);
    const hkSimdReal maxAngle = hkSimdReal::fromFloat(atom.m_maxAngle);
    const hkSimdReal maxOmega = maxAngle * invH;
    maxAngularImpulse.setMin(maxOmega / maxInvInertiaAB, hkSimdReal::fromFloat(atom.m_maxAngularImpulse));
    maxLinearImpulse.setMin(maxOmega / maxInvArmTimesInertia, hkSimdReal::fromFloat(atom.m_maxLinearImpulse));
}
}   // namespace ns_NpJacobianBuilder_setupStabilizationFromAtom
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419d8780
namespace ns_NpJacobianBuilder_buildJacobianFromLinLimitAtom {
struct Input {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t index;
    uint8_t unk03;
    float unk04;
    float unk08;
};

struct Local {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    float unk30;
    float unk34;
};

void hk1dLinearLimitBuildJacobian_hkp1dBilateralConstraintBuildJacobian(Local* local, void* context, void* result, __m128* vectors);

void NpJacobianBuilder_buildJacobianFromLinLimitAtom(Input* input, void* context, __m128* first, __m128* vectors, void* result)
{
    Local local;
    local.unk00 = first[3];
    local.unk10 = vectors[3];
    local.unk30 = input->unk04;
    local.unk34 = input->unk08;
    local.unk20 = vectors[input->index];
    hk1dLinearLimitBuildJacobian_hkp1dBilateralConstraintBuildJacobian(&local, context, result, vectors);
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromLinLimitAtom

// @f4 0x1419d8890
namespace ns_NpJacobianBuilder_buildJacobianFromAngAtom {
extern uint8_t modulo3Table[];

struct BlendVector
{
    __m128 value;
};

struct BlendItem
{
    BlendVector first;
    BlendVector second;
    BlendVector third;
};

struct Control
{
    uint16_t unk00;
    uint8_t first;
    uint8_t count;
};

void hk1dAngularBilateralConstraintBuildJacobian_hkp1dBilateralConstraintBuildJacobian(BlendItem* item, void* context, void* output);

void NpJacobianBuilder_buildJacobianFromAngAtom(const Control* control, void* context,
                   const uint8_t* firstBuffer, const uint8_t* secondBuffer,
                   void* output)
{
    uint8_t mode = control->count;
    BlendItem item;

    if (mode != 2)
    {
        int32_t index = control->first;
        for (; index < control->count + control->first; ++index)
        {
            uint8_t t0 = modulo3Table[index];
            uint8_t t1 = modulo3Table[index + 1];
            uint8_t t2 = modulo3Table[index + 2];

            item.second.value = *reinterpret_cast<const __m128*>(firstBuffer + t0);
            item.first.value = *reinterpret_cast<const __m128*>(firstBuffer + t1);
            item.third.value = *reinterpret_cast<const __m128*>(secondBuffer + t2);
            hk1dAngularBilateralConstraintBuildJacobian_hkp1dBilateralConstraintBuildJacobian(&item, context, output);
        }
    }
    else
    {
        uint8_t first = control->first;
        uint8_t packed = modulo3Table[first + 2];
        uint8_t index = packed >> 4;
        uint8_t i1 = modulo3Table[index + 1];
        uint8_t i2 = modulo3Table[index + 2];

        const BlendVector* vectors =
            reinterpret_cast<const BlendVector*>(firstBuffer);

        (&item.first.value)[0] = vectors[index].value;
        (&item.third.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i1);
        (&item.second.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i2);
        hk1dAngularBilateralConstraintBuildJacobian_hkp1dBilateralConstraintBuildJacobian(&item, context, output);

        (&item.third.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i2);
        __m128 zero = _mm_setzero_ps();
        __m128i signBits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
        __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0));
        (&item.second.value)[0] = _mm_xor_ps(mask, *reinterpret_cast<const __m128*>(secondBuffer + i1));
        hk1dAngularBilateralConstraintBuildJacobian_hkp1dBilateralConstraintBuildJacobian(&item, context, output);
    }
}
}   // namespace ns_NpJacobianBuilder_buildJacobianFromAngAtom
