// Functions of Havok/physics/internal/dynamics/solver/integrator/hknpSolverIntegrator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14199cfc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpInternalMotionUtil_integrateMotionTransform_4 {
// src: f4decomp_symbols.json 0x14199cfc0 (hknpInternalMotionUtil::_integrateMotionTransform<4>)

extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
};

struct hknpInternalMotionUtil
{
    template <int N>
    static void _integrateMotionTransform(
        hkMxVector<N>& linearVelocities,
        hkMxVector<N>& angularVelocities,
        const hkSimdFloat32& deltaTime,
        hkMxVector<N>& positionsOut,
        hknpMotion* __restrict* motions);
};

template <int N>
void hknpInternalMotionUtil::_integrateMotionTransform(
    hkMxVector<N>& linearVelocities,
    hkMxVector<N>& angularVelocities,
    const hkSimdFloat32& deltaTime,
    hkMxVector<N>& positionsOut,
    hknpMotion* __restrict* motions)
{
    hkSimdFloat32 halfDt = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkMxSingle<N> halfDtSingle;
    halfDtSingle.setSimdReal(halfDt);

    hkMxQuaternion<N> deltaQ;
    deltaQ.setMul(angularVelocities, halfDtSingle);

    hkMxSingle<N> one;
    one.setConstant<HK_QUADREAL_1>();
    deltaQ.setW(one);

    const hkUint32 oriOffset = offsetof(hknpMotion, m_orientation);
    const hkUint32 comOffset = offsetof(hknpMotion, m_centerOfMass);

    hkMxQuaternion<N> orientations;
    orientations.gatherWithOffset<oriOffset>((const void**)motions);

    orientations.setMulQ(orientations, deltaQ);
    orientations.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();

    positionsOut.gatherWithOffset<comOffset>((const void**)motions);

    hkMxSingle<N> dtSingle;
    dtSingle.setSimdReal(deltaTime);
    positionsOut.addMul(linearVelocities, dtSingle);

    orientations.scatterWithOffset<oriOffset>((void**)motions);
    positionsOut.scatterWithOffset<comOffset>((void**)motions);
}

template void hknpInternalMotionUtil::_integrateMotionTransform<4>(
    hkMxVector<4>& linearVelocities,
    hkMxVector<4>& angularVelocities,
    const hkSimdFloat32& deltaTime,
    hkMxVector<4>& positionsOut,
    hknpMotion* __restrict* motions);
}   // namespace ns_hknpInternalMotionUtil_integrateMotionTransform_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1419a0160
namespace ns_hkMxVectorf_4_scatter_128 {
// src: PC_PDB_2019 0x1419a0160
void hkMxVectorf_4_scatter_128(hkMxVectorf<4>* self, hkVector4f* dst, const int* idx)
{
	self->scatter<128>(dst, idx);
}
}   // namespace ns_hkMxVectorf_4_scatter_128
