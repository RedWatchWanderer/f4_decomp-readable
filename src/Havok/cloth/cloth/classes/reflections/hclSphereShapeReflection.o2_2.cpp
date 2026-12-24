// Functions of Havok/cloth/cloth/classes/reflections/hclSphereShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02060
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclSphereShape_getClosestPointVirtual {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

struct hkSphere { hkVector4f pos; };

class hclSphereShape
{
public:
    virtual void getClosestPointVirtual(
        hkVector4f const& localPos, hkSimdFloat32 const& particleRadius,
        unsigned short particleIndex,
        hkVector4f& pointOnSurface, hkVector4f& normal,
        hkSimdFloat32& signedDistance) const;
private:
    char m_pad0[24];
public:
    hkSphere m_sphere;
};

// src: PC_PDB_2019 0x141e02060
void hclSphereShape::getClosestPointVirtual(
    hkVector4f const& localPos, hkSimdFloat32 const& particleRadius,
    unsigned short particleIndex,
    hkVector4f& pointOnSurface, hkVector4f& normal,
    hkSimdFloat32& signedDistance) const
{
    hkSimdFloat32 radius(m_sphere.pos(3));
    hkVector4f delta; delta.setSub(localPos, m_sphere.pos);
    hkSimdFloat32 lenSq = delta.dot<3>(delta);

    hkVector4fComparison isZero = lenSq.lessEqualZero();
    hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>();
    invLen.zeroIfTrue(isZero);

    hkVector4f nrm; nrm.setMul(delta, invLen);
    hkVector4f scaled; scaled.setMul(nrm, radius);
    hkSimdFloat32 sd; sd.setSub(hkSimdFloat32::convert(_mm_mul_ps(invLen.m_real, lenSq.m_real)), radius);
    hkVector4f pos; pos.setAdd(scaled, m_sphere.pos);

    pointOnSurface = pos; normal = nrm; signedDistance = sd;
}
}   // namespace ns_hclSphereShape_getClosestPointVirtual
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
