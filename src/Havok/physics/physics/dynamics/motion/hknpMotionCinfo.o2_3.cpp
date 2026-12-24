// Functions of Havok/physics/physics/dynamics/motion/hknpMotionCinfo in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141723460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatHigh")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpMotionCinfo_setOrientationAndInertiaLocal {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatHigh xmm_5f7ffff05f7ffff05f7ffff05f7ffff0
#undef hkSse_floatThree
#undef hkSse_floatHalf
#undef hkSse_floatHigh

struct hknpMotionCinfo
{
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;

    void setOrientationAndInertiaLocal(const hkQuaternionf& bodyOrientation, const hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x141723460
void hknpMotionCinfo::setOrientationAndInertiaLocal(const hkQuaternionf& bodyOrientation,
                                                  const hkMatrix3f& inertia)
{
    hkRotationf eigenVec;
    hkVector4f eigenVal;
    inertia.diagonalizeSymmetricApproximation(eigenVec, eigenVal, 10);
    hkVector4f inverseInertia;
    inverseInertia.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(eigenVal);
    inverseInertia.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    m_inverseInertiaLocal = inverseInertia;
    hkQuaternionf bodyQmotion;
    bodyQmotion.set(eigenVec);
    bodyQmotion.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_orientation.setMul(bodyOrientation, bodyQmotion);
}


}   // namespace ns_hknpMotionCinfo_setOrientationAndInertiaLocal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatHigh")
#pragma pop_macro("hkSse_floatThree")
