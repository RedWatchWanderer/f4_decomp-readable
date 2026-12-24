// Functions of Havok/common/base/types/geometry/aabb/hkAabbUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c43a0
namespace ns_hkSweptTransformf_approxTransformAt {
// src: PC_PDB_2019 0x1417c43a0 (hkSweptTransformf::_approxTransformAt; Havok vector types as stand-ins)

extern __m128 hkMath_hkSse_floatThree;   // hkVector4f constant 3.0
extern __m128 hkMath_hkSse_floatHalf;   // hkVector4f constant 0.5

// One Newton-Raphson step on the estimate: 0.5 * e * (3 - r * e * e)
inline __m128 quadReciprocalSquareRoot(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    return _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(e, r), e)), _mm_mul_ps(e, hkMath_hkSse_floatHalf));
}

struct hkVector4f1417c43a0
{
    __m128 m_quad;
};

struct hkQuaternionf1417c43a0
{
    hkVector4f1417c43a0 m_vec;
};

struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkRotationf1417c43a0
{
    hkVector4f1417c43a0 m_col0;
    hkVector4f1417c43a0 m_col1;
    hkVector4f1417c43a0 m_col2;
};

struct hkTransformf
{
    hkRotationf1417c43a0 m_rotation;
    hkVector4f1417c43a0 m_translation;
};

// hkRotationf::set(const hkQuaternionf&)
void hkRotationf_set(hkRotationf1417c43a0* self, const hkQuaternionf1417c43a0* q);

struct hkSweptTransformf1417c43a0
{
    hkVector4f1417c43a0 m_centerOfMass0;      // w: time 0
    hkVector4f1417c43a0 m_centerOfMass1;      // w: 1 / delta time
    hkQuaternionf1417c43a0 m_rotation0;
    hkQuaternionf1417c43a0 m_rotation1;
    hkVector4f1417c43a0 m_centerOfMassLocal;

    void hkSweptTransformf_approxTransformAt(const hkSimdFloat32& t, hkTransformf& transformOut) const;
};

void hkSweptTransformf1417c43a0::hkSweptTransformf_approxTransformAt(const hkSimdFloat32& t, hkTransformf& transformOut) const
{
    const __m128 dt = _mm_mul_ps(_mm_sub_ps(t.m_real, _mm_shuffle_ps(m_centerOfMass0.m_quad, m_centerOfMass0.m_quad, 0xff)),
                                 _mm_shuffle_ps(m_centerOfMass1.m_quad, m_centerOfMass1.m_quad, 0xff));

    hkQuaternionf1417c43a0 q;
    q.m_vec.m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(m_rotation1.m_vec.m_quad, m_rotation0.m_vec.m_quad), dt), m_rotation0.m_vec.m_quad);
    {
        const __m128 x2 = _mm_mul_ps(q.m_vec.m_quad, q.m_vec.m_quad);
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x4e), x2);
        const __m128 lenSq = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, 0xb1), sum0);
        const __m128 invLen = quadReciprocalSquareRoot(lenSq);
        q.m_vec.m_quad = _mm_mul_ps(q.m_vec.m_quad, invLen);
    }

    hkRotationf_set(&transformOut.m_rotation, &q);

    const __m128 pos = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(m_centerOfMass1.m_quad, m_centerOfMass0.m_quad), dt), m_centerOfMass0.m_quad);
    transformOut.m_translation.m_quad = pos;

    const __m128 local = m_centerOfMassLocal.m_quad;
    const hkRotationf1417c43a0& r = transformOut.m_rotation;
    const __m128 shift = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(local, local, 0x55), r.m_col1.m_quad),
                                               _mm_mul_ps(_mm_shuffle_ps(local, local, 0x00), r.m_col0.m_quad)),
                                    _mm_mul_ps(_mm_shuffle_ps(local, local, 0xaa), r.m_col2.m_quad));
    transformOut.m_translation.m_quad = _mm_sub_ps(pos, shift);
}
}   // namespace ns_hkSweptTransformf_approxTransformAt

// @f4 0x1417c4480
namespace ns_hkAabbUtil_calcAabb_hkTransformf_hkVector4f_hkVector4f_hkSimdFloat32_hkAabb {
namespace hkAabbUtil
{
    void __cdecl calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center,
                          const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// The world-space box of an oriented box: each half extent axis is rotated into world space and its absolute value
// summed, then the box is grown by the extra radius around the transformed center.
// src: PC_PDB_2019 0x1417c4480
void __cdecl hkAabbUtil::calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents,
                                  const hkVector4f& center, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f he0; he0.setBroadcast<0>(halfExtents);
    hkVector4f he1; he1.setBroadcast<1>(halfExtents);
    hkVector4f he2; he2.setBroadcast<2>(halfExtents);

    he0.mul(localToWorld.getColumn<0>());
    he1.mul(localToWorld.getColumn<1>());
    he2.mul(localToWorld.getColumn<2>());

    he0.setAbs(he0);
    he1.setAbs(he1);
    he2.setAbs(he2);

    he0.add(he1);
    he2.setAdd(he2, extraRadius);
    he0.add(he2);

    hkVector4f transformedCenter;
    transformedCenter._setTransformedPos(localToWorld, center);

    aabbOut.m_max.setAdd(transformedCenter, he0);
    hkVector4f negExtent; negExtent.setNeg<4>(he0);
    aabbOut.m_min.setAdd(negExtent, transformedCenter);
}
}   // namespace ns_hkAabbUtil_calcAabb_hkTransformf_hkVector4f_hkVector4f_hkSimdFloat32_hkAabb
