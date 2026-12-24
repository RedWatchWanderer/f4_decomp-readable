// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec9a10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_getMean {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation
{
    static hkVector4f getMean(const hkArray<hkVector4f>& P);
};

// src: PC_PDB_2019 0x141ec9a10
hkVector4f hkaSplineCompressedAnimation::getMean(const hkArray<hkVector4f>& P)
{
    const int count = P.getSize();
    hkVector4f mean = P[0];
    for (int i = 1; i < count; ++i)
        mean.add(P[i]);
    mean.mul(hkSimdFloat32::fromInt32(count).reciprocal());
    return mean;
}
}   // namespace ns_hkaSplineCompressedAnimation_getMean
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
