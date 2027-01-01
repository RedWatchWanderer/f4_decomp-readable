// Functions of Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/hknpQueryAabbNmpUtil.h"

// @f4 0x1417c4590  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:28
namespace ns_hknpQueryAabbNmpUtil_resetNmp {
extern __m128 g_vectorfConstants_33_m128_f32_0;

struct hkAabb {
    __m128 m_min;
    __m128 m_max;
};

void hknpQueryAabbNmpUtil_resetNmp(hkAabb* nmp) {
    __m128 a = g_vectorfConstants_33_m128_f32_0;
    __m128i mask = _mm_setzero_si128();
    nmp->m_max = a;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 b = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    nmp->m_min = _mm_xor_ps(b, nmp->m_max);
}
}   // namespace ns_hknpQueryAabbNmpUtil_resetNmp

// @f4 0x1417c45c0  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:45
struct Bounds
{
    float m_min[4];
    float m_max[4];
};

bool hknpQueryAabbNmpUtil_checkNmpStillValid(const Bounds* aabb, const Bounds* nmp, uint8_t* nmpTimeToLive)
{
    __m128 innerUpper = _mm_load_ps(aabb->m_max);
    __m128 outerLower = _mm_load_ps(nmp->m_min);
    int cacheTtl = *nmpTimeToLive;
    __m128 upperOk = _mm_cmple_ps(innerUpper, _mm_load_ps(nmp->m_max));
    __m128 lowerOk = _mm_cmple_ps(outerLower, _mm_load_ps(aabb->m_min));
    __m128 combined = _mm_and_ps(upperOk, lowerOk);

    if ((_mm_movemask_ps(combined) & 7) == 7 && cacheTtl != 0)
    {
        uint8_t remaining = (uint8_t)cacheTtl;
        --remaining;
        *nmpTimeToLive = remaining;
        return true;
    }

    *nmpTimeToLive = 0xff;
    return false;
}

// @f4 0x1417c4600  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:33
// src: PC_PDB_2019 0x1417c4600


unsigned int hknpQueryAabbNmpUtil::checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut)
{
	return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(targetAabb, *nmpInOut);
}

// @f4 0x1417c4670  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:23
extern __m128 g_vectorfConstants_33_m128_f32_0;

void hknpQueryAabbNmpUtil_clearNmp(__m128* nmp)
{
    hkAabb* pHkAabb = reinterpret_cast<hkAabb*>(nmp);
    __m128 v = g_vectorfConstants_33_m128_f32_0;
    __m128i mask = _mm_setzero_si128();
    reinterpret_cast<__m128&>(pHkAabb->m_min) = v;
    mask = _mm_insert_epi16(mask, 0x8000, 1);
    __m128 shuffled = _mm_castsi128_ps(_mm_shuffle_epi32(mask, 0));
    reinterpret_cast<__m128&>(pHkAabb->m_max) = _mm_xor_ps(shuffled, reinterpret_cast<__m128&>(pHkAabb->m_min));
}

// @f4 0x1417c46a0  Havok/physics/internal/collide/query/hknpQueryAabbNmpUtil.cpp:38
namespace ns_hknpQueryAabbNmpUtil_calcTIMWithNmp {
struct hkAabb
{
    __m128 m_min;
    __m128 m_max;
};

__m128* hknpQueryAabbNmpUtil_calcTIMWithNmp(__m128* result, const hkAabb* innerAabb, const hkAabb* nmpOuterAabb)
{
    __m128* out = result;
    __m128 xmm0 = nmpOuterAabb->m_max;
    __m128 xmm2 = innerAabb->m_min;
    xmm0 = _mm_sub_ps(xmm0, innerAabb->m_max);
    xmm2 = _mm_sub_ps(xmm2, nmpOuterAabb->m_min);
    xmm2 = _mm_min_ps(xmm2, xmm0);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace ns_hknpQueryAabbNmpUtil_calcTIMWithNmp

// @f4 0x1417c46e0  Havok/common/base/types/geometry/aabb/hkAabbUtil.inl:173
namespace ns_hkAabbUtil_calcMinGap {
struct hkAabb
{
    __m128 m_min;
    __m128 m_max;
};

__m128* hkAabbUtil_calcMinGap(__m128* result, const hkAabb* innerAabb, const hkAabb* outerAabb)
{
    __m128* out = result;
    __m128 ma = outerAabb->m_max;
    __m128 xmm2 = innerAabb->m_min;
    ma = _mm_sub_ps(ma, innerAabb->m_max);
    xmm2 = _mm_sub_ps(xmm2, outerAabb->m_min);
    xmm2 = _mm_min_ps(xmm2, ma);
    __m128 xmm1 = xmm2;
    __m128 xmm0copy = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0copy = _mm_shuffle_ps(xmm0copy, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_min_ps(xmm1, xmm0copy);
    xmm2 = _mm_min_ps(xmm2, xmm1);
    *out = xmm2;
    return out;
}
}   // namespace ns_hkAabbUtil_calcMinGap
