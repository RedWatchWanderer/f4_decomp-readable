// Functions of Havok/common/base/types/geometry/aabb/hkAabbUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>

// @f4 0x1417c39f0
namespace ns_hkAabbUtil_calcAabb_hkAabbUtil {
namespace hkAabbUtil
{
// src: PC_PDB_2019 0x1417c39f0
void calcAabb(hkVector4f const* vertexArray, int numVertices, hkAabb& aabbOut)
{
    aabbOut.m_min.setConstant<HK_QUADREAL_MAX>();
    aabbOut.m_max.setNeg<4>(aabbOut.m_min);
    if (numVertices > 0)
    {
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex)
        {
            const hkVector4f& vertex = vertexArray[vertexIndex];
            aabbOut.m_min.setMin(aabbOut.m_min, vertex);
            aabbOut.m_max.setMax(aabbOut.m_max, vertex);
        }

        aabbOut.m_min.zeroComponent<3>();
        aabbOut.m_max.zeroComponent<3>();
    }
}
}
}   // namespace ns_hkAabbUtil_calcAabb_hkAabbUtil

// @f4 0x1417c3a70
namespace ns_hkAabbUtil_calcAabb_hkAabbUtil_2 {
struct hkVector4f
{
    __m128 m_quad;
};

extern "C" extern const hkVector4f g_vectorfConstants_33_m128_f32_0[]; // g_vectorfConstants[33]

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkAabbUtil
{
    static void calcAabb(hkVector4f const* const* vectorArray, int numVertices, hkAabb& aabbOut); // src: PC_PDB_2019 0x1417c3a70
};

void hkAabbUtil_calcAabb_hkAabbUtil_2(hkVector4f const* const* vectorArray, int numVertices, hkAabb& aabbOut) // src: PC_PDB_2019 0x1417c3a70
{
    __m128 v4;

    aabbOut.m_min.m_quad = g_vectorfConstants_33_m128_f32_0[0].m_quad;
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
    v4 = _mm_xor_ps(aabbOut.m_min.m_quad, _mm_castsi128_ps(mask));
    aabbOut.m_max.m_quad = v4;

    if (numVertices > 0)
    {
        __int64 count = numVertices;
        __int64 i = 0;
        if (count > 0)
        {
            __m128 m_quad = _mm_load_ps((const float*)&aabbOut.m_min.m_quad);
            do
            {
                const hkVector4f* vertex = vectorArray[i++];
                m_quad = _mm_min_ps(m_quad, vertex->m_quad);
                aabbOut.m_min.m_quad = m_quad;
                v4 = _mm_max_ps(v4, vertex->m_quad);
                aabbOut.m_max.m_quad = v4;
            } while (i < count);
        }
        _mm_store_si128((__m128i*)&aabbOut.m_min.m_quad, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbOut.m_min.m_quad), 4), 4));
        _mm_store_si128((__m128i*)&aabbOut.m_max.m_quad, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbOut.m_max.m_quad), 4), 4));
    }
}
}   // namespace ns_hkAabbUtil_calcAabb_hkAabbUtil_2

// @f4 0x1417c3ca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkAabbUtil_calcAabb_hkQsTransformf_hkAabb_hkAabb {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkAabbUtil {
void calcAabb(const hkQsTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

// src: PC_PDB_2019 0x1417c3ca0
void hkAabbUtil::calcAabb(const hkQsTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut) {
    hkTransformf transform;
    bvToWorld.copyToTransformNoScale(transform);
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    center.mul(half);
    halfExtents.mul(half);
    center.mul(bvToWorld.m_scale);
    halfExtents.mul(bvToWorld.m_scale);
    halfExtents.setAbs(halfExtents);
    const hkRotationf &r = transform.getRotation();
    hkVector4f x, y, z;
    x.setBroadcast<0>(halfExtents);
    y.setBroadcast<1>(halfExtents);
    z.setBroadcast<2>(halfExtents);
    x.mul(r.getColumn<0>());
    z.mul(r.getColumn<2>());
    y.mul(r.getColumn<1>());
    x.setAbs(x);
    z.setAbs(z);
    y.setAbs(y);
    hkVector4f extents;
    extents.setAdd(y, x);
    extents.add(z);
    hkVector4f worldCenter;
    worldCenter._setTransformedPos(transform, center);
    aabbOut.m_max.setAdd(worldCenter, extents);
    hkVector4f negExtents;
    negExtents.setNeg<4>(extents);
    aabbOut.m_min.setAdd(negExtents, worldCenter);
}
}   // namespace ns_hkAabbUtil_calcAabb_hkQsTransformf_hkAabb_hkAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417c3db0
namespace ns_hkAabbUtil_calcAabb_hkQTransform_hkAabb_hkAabb {
namespace hkAabbUtil {
inline void calcAabbTransform(const hkTransformf& bvToWorld, const hkAabb& aabb, hkAabb& aabbOut) {
    hkVector4f center;
    aabb.getCenter(center);
    hkVector4f halfExtents;
    aabb.getHalfExtents(halfExtents);
    halfExtents.setAbs(halfExtents);

    hkVector4f extentX;
    extentX.setMul(bvToWorld.getRotation().getColumn<0>(), halfExtents.getComponent<0>());
    hkVector4f extentY;
    extentY.setMul(bvToWorld.getRotation().getColumn<1>(), halfExtents.getComponent<1>());
    hkVector4f extentZ;
    extentZ.setMul(bvToWorld.getRotation().getColumn<2>(), halfExtents.getComponent<2>());
    extentX.setAbs(extentX);
    extentY.setAbs(extentY);
    extentZ.setAbs(extentZ);
    hkVector4f worldExtents;
    worldExtents.setAdd(extentY, extentX);
    worldExtents.add(extentZ);

    hkVector4f worldCenter;
    worldCenter._setTransformedPos(bvToWorld, center);
    aabbOut.m_max.setAdd(worldCenter, worldExtents);
    hkVector4f negativeExtents;
    negativeExtents.setNeg<4>(worldExtents);
    aabbOut.m_min.setAdd(negativeExtents, worldCenter);
}

// src: PC_PDB_2019 0x1417c3db0
void calcAabb(const hkQTransform& bvToWorld, const hkAabb& aabb, hkAabb& aabbOut) {
    hkTransformf bBvToWorldNoScale;
    bBvToWorldNoScale.setRotation(bvToWorld.getRotation());
    bBvToWorldNoScale.setTranslation(bvToWorld.getTranslation());
    calcAabbTransform(bBvToWorldNoScale, aabb, aabbOut);
}
}
}   // namespace ns_hkAabbUtil_calcAabb_hkQTransform_hkAabb_hkAabb

// @f4 0x1417c3ec0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkAabbUtil_initOffsetAabbInput {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkSweptTransformf
{
public:
    hkVector4f m_centerOfMass0;
    hkVector4f m_centerOfMass1;
    hkQuaternionf m_rotation0;
    hkQuaternionf m_rotation1;
    hkVector4f m_centerOfMassLocal;

    __forceinline void _approxTransformAt(hkSimdFloat32Parameter time, hkTransformf& transform) const
    {
        hkSimdFloat32 fraction;
        fraction.setSub(time, m_centerOfMass0.getComponent<3>());
        fraction.mul(m_centerOfMass1.getComponent<3>());
        hkQuaternionf rotation;
        rotation.m_vec.setInterpolate(m_rotation0.m_vec, m_rotation1.m_vec, fraction);
        rotation.normalize();
        transform.setRotation(rotation);
        transform.getTranslation().setInterpolate(m_centerOfMass0, m_centerOfMass1, fraction);
        hkVector4f rotatedCenter;
        rotatedCenter._setRotatedDir(transform.getRotation(), m_centerOfMassLocal);
        transform.getTranslation().sub(rotatedCenter);
    }
};

class hkMotionState
{
public:
    hkTransformf m_transform;
    hkSweptTransformf m_sweptTransform;
    hkVector4f m_deltaAngle;
};

namespace hkAabbUtil
{
struct OffsetAabbInput
{
    const hkMotionState* m_motionState;
    hkTransformf m_transforms[4];
    int m_numTransforms;
    hkTransformf m_startTransform;
    hkTransformf m_endTransformInv;
};

// src: PC_PDB_2019 0x1417c3ec0
void initOffsetAabbInput(const hkMotionState* motionState, OffsetAabbInput& input)
{
    input.m_motionState = motionState;
    input.m_endTransformInv.setInverse(motionState->m_transform);

    const hkSweptTransformf& swept = motionState->m_sweptTransform;
    swept._approxTransformAt(swept.m_centerOfMass0.getComponent<3>(), input.m_startTransform);
    hkVector4f endCenter;
    endCenter.load<4>(&swept.m_centerOfMass1(0));
    const hkSimdFloat32 invDeltaTime = endCenter.getComponent<3>();
    if (invDeltaTime.isNotEqualZero())
    {
        const hkSimdFloat32 angle = motionState->m_deltaAngle.getComponent<3>();
        hkSimdFloat32 deltaTime;
        deltaTime.setReciprocal(invDeltaTime);
        const hkSimdFloat32 smallAngle = hkSimdFloat32::fromFloat(0.3926990817f);
        if (angle.isLessEqual(smallAngle))
        {
            hkSimdFloat32 expansion;
            expansion.setReciprocal(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                    (angle * angle) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            input.m_transforms[0] = input.m_startTransform;
            input.m_transforms[0].getTranslation().setComponent<3>(expansion);
            input.m_numTransforms = 1;
            return;
        }

        if (angle.isLessEqual(hkSimdFloat32::getConstant<HK_QUADREAL_PI_QUARTER>()))
        {
            hkVector4f startCenter;
            startCenter.load<4>(&swept.m_centerOfMass0(0));
            hkSimdFloat32 midpoint;
            midpoint.setAddMul(startCenter.getComponent<3>(), deltaTime,
                              hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            swept._approxTransformAt(midpoint, input.m_transforms[0]);
            const hkSimdFloat32 halfAngleSquared =
                (angle * angle) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
            hkSimdFloat32 expansion;
            expansion.setReciprocal(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                    halfAngleSquared * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            input.m_transforms[0].getTranslation().setComponent<3>(expansion);
            input.m_numTransforms = 1;
            return;
        }
        const hkSimdFloat32 steps = (smallAngle + angle) / smallAngle;
        hkSimdFloat32 stepFraction;
        stepFraction.setReciprocal(steps);
        input.m_numTransforms = 0;
        hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        const hkSimdFloat32 expansion = hkSimdFloat32::fromFloat(1.0824f);
        for (; step.isLess(steps); step.add(hkSimdFloat32::getConstant<HK_QUADREAL_2>()))
        {
            const hkSimdFloat32 time =
                (stepFraction * step) * deltaTime + swept.m_centerOfMass0.getComponent<3>();
            hkTransformf& sample = input.m_transforms[input.m_numTransforms++];
            swept._approxTransformAt(time, sample);
            sample.getTranslation().setComponent<3>(expansion);
        }
    }
    else
    {
        input.m_numTransforms = 0;
    }
}
}
}   // namespace ns_hkAabbUtil_initOffsetAabbInput
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
