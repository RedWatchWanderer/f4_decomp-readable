// Functions of Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416a2c50
namespace ns_hkcdTriangleUtil_calcBarycentricCoordinates {
extern const hkQuadFloat32 hkMath_hkSse_floatTwo;
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_2[16];
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;

namespace {

inline hkQuadFloat32 refinedReciprocal(hkQuadFloat32 value)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(value);
    const hkQuadFloat32 product = _mm_mul_ps(value, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    return _mm_mul_ps(estimate, correction);
}

}

namespace hkcdTriangleUtil {

// src: PC_PDB_2019 0x1416a2c50
void calcBarycentricCoordinates(const hkVector4f& point, const hkVector4f& a,
                                const hkVector4f& b, const hkVector4f& c,
                                hkVector4f& coordinates)
{
    hkVector4f ab, ac, normal, pa, pb, pc;
    ab.setSub(b, a);
    ac.setSub(c, a);
    normal.setCross(ab, ac);

    pa.setSub(a, point);
    pb.setSub(b, point);
    pc.setSub(c, point);

    hkVector4f pcCross, paCross, pbCross, areas;
    hkVector4fUtil::cross_3vs1(pc, pa, pb, normal, pcCross, paCross, pbCross);
    hkVector4fUtil::dot3_3vs3(pcCross, pb, paCross, pc, pbCross, pa, areas);
    const hkSimdFloat32 total = areas.horizontalAdd<3>();
    if (total.isNotEqualZero()) {
        const hkSimdFloat32 inverse = hkSimdFloat32::convert(refinedReciprocal(total.m_real));
        coordinates.setMul(inverse, areas);
    } else {
        // Project onto the longest edge of a degenerate triangle.
        hkVector4f bc, ca, ap, bp, cp;
        bc.setSub(c, b);
        ca.setSub(a, c);
        ap.setSub(point, a);
        bp.setSub(point, b);
        cp.setSub(point, c);

        hkVector4f projections, lengthsSquared;
        hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengthsSquared);

        const hkSimdFloat32 longest = lengthsSquared.horizontalMax<3>();
        hkVector4f longestVector;
        longestVector.setAll(longest);
        const int longestMask = lengthsSquared.equal(longestVector).getMask();
        const int edge = (longestMask & hkVector4ComparisonMask::MASK_XYZ) ? hkVector4Comparison_maskToFirstIndex_2[longestMask] : -1;

        hkVector4f denominators, fractions, complements, zero;
        denominators.setMax(lengthsSquared, g_vectorfConstants_35_m128_f32_0);
        const hkQuadFloat32 estimate = _mm_rcp_ps(denominators.m_quad);
        const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(denominators.m_quad, estimate));
        fractions.m_quad = _mm_mul_ps(_mm_mul_ps(correction, estimate), projections.m_quad);
        complements.setSub(g_vectorfConstants_3_m128_f32_0, fractions);
        zero.setZero();

        hkVector4f lastEdge = zero;
        hkVector4fUtil::transpose(complements, fractions, lastEdge);
        hkVector4f yz, zx;
        yz.setPermutation<hkVectorPermutation::ZXYZ>(fractions);
        zx.setPermutation<hkVectorPermutation::YZXZ>(lastEdge);
        hkIntVector edgeCoordinates[3];
        edgeCoordinates[2].loadAsFloat32BitRepresentation(zx);
        edgeCoordinates[1].loadAsFloat32BitRepresentation(yz);
        edgeCoordinates[0].loadAsFloat32BitRepresentation(complements);
        hkVector4f edgeWeights;
        edgeCoordinates[edge].storeAsFloat32BitRepresentation(edgeWeights);
        coordinates.setSelect(longest.greaterZero(), edgeWeights, zero);
    }
}

}
}   // namespace ns_hkcdTriangleUtil_calcBarycentricCoordinates
