// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141ffccc0
namespace ns_hkInt64Vector4Impl_vec2x64_max_hkcdPlanarGeometryWeldUtil {
// src: PC_PDB_2019 0x141ffccc0

extern "C" __m128i hkInt64Vector4Impl_vec2x64_max_hkcdPlanarGeometryWeldUtil(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}
}   // namespace ns_hkInt64Vector4Impl_vec2x64_max_hkcdPlanarGeometryWeldUtil

// @f4 0x141ffdc60
namespace ns_hkAlgorithm_binarySearch {
typedef int (*CompareFunc)(void* element, void* context);

int hkAlgorithm_binarySearch(void* context, void* base, int count, CompareFunc compare)
{
    int lo = 0;
    int hi = count - 1;

    while (hi > lo) {
        int mid = (lo + hi) >> 1;
        void* element = (char*)base + ((int64_t)mid << 4);
        if (compare(element, context))
            lo = mid + 1;
        else
            hi = mid;
    }

    if (lo == hi) {
        void* element = (char*)base + ((int64_t)lo << 4);
        if (!compare(element, context) && !compare(context, element))
            return lo;
    }

    return -1;
}
}   // namespace ns_hkAlgorithm_binarySearch

// @f4 0x141ffe300
namespace ns_hkcdPlaneWeldUtilImpl_vectorLess {
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer planes in hkcdPlanarGeometryWeldUtil::weldPlanes: by the third coordinate, then the second, then the first.
int hkcdPlaneWeldUtilImpl_vectorLess(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace ns_hkcdPlaneWeldUtilImpl_vectorLess
