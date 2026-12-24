// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGskImpl in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417fd4d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdGskBase_processEdgeTriangle_hkcdGskImpl {
// src: PC_PDB_2019 0x1417fd4d0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (hkcdGskBase layout; hkcdVertex is a 16-byte vertex derived from hkVector4f)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (class, members, offsets and size 0xc0)
class hkcdGskBase
{
protected:
    // src: REASONED, based on the three return values and simplex updates.
    enum NextCase
    {
        NEXT_POINT_TRIANGLE = 0,
        NEXT_PENETRATION = 1,
        NEXT_EDGE_EDGE = 2
    };

    // PDB signature uses PEIAVhkVector4f for the three restricted pointers.
    NextCase processEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                  unsigned int comingFromEdgeEdge, hkVector4f* __restrict supportOut);
    // src: REASONED, inline the common classification and simplex updates.
    __forceinline NextCase classifyEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                                unsigned int comingFromEdgeEdge, hkVector4f* __restrict supportOut);

    hkVector4f m_checkTriangleDots;      // 0x00
    hkPadSpu<int> m_lastDimB;            // 0x10
    hkcdVertex m_verticesA[4];           // 0x20
    hkcdVertex m_verticesBinA[4];        // 0x60
    hkVector4f m_support;                // 0xa0
    hkVector4f m_closestPointOnEdgeA;    // 0xb0
};

// src: REASONED, compare the two changes relative to their old triangle dots.
template <int First, int Second>
static inline bool closerToFirstEdge(hkVector4Parameter oldDots, hkVector4Parameter newDots)
{
    const hkSimdReal oldDot0 = oldDots.getComponent<First>();
    const hkSimdReal oldDot1 = oldDots.getComponent<Second>();
    const hkSimdReal dd0 = newDots.getComponent<First>() - oldDot0;
    const hkSimdReal dd1 = newDots.getComponent<Second>() - oldDot1;
    return dd0 * oldDot1 > dd1 * oldDot0;
}

// src: SDK hkSimdFloat32::setClamped, including its behavior on unordered inputs.
static __forceinline void clampSegment(hkSimdReal& result, hkSimdRealParameter x, hkSimdRealParameter lower, hkSimdRealParameter upper)
{
    const hkQuadFloat32 mask = _mm_cmplt_ps(x.m_real, upper.m_real);
    const hkQuadFloat32 capped = _mm_andnot_ps(mask, upper.m_real);
    const hkQuadFloat32 value = _mm_and_ps(mask, x.m_real);
    result.m_real = _mm_max_ps(lower.m_real, _mm_or_ps(capped, value));
}

// Q14: Load the unit constant via hkSimdReal::getConstant so the clamp selects match the first segment pass.
static __forceinline void clampUnitConv(hkSimdReal& result, hkSimdRealParameter x)
{
    const hkSimdReal one = hkSimdReal::getConstant<HK_QUADREAL_1>();
    const __m128 below = _mm_cmplt_ps(x.m_real, one.m_real);
    result.m_real = _mm_max_ps(_mm_setzero_ps(), _mm_or_ps(_mm_and_ps(below, x.m_real), _mm_andnot_ps(below, one.m_real)));
}

static __forceinline void clampUnit(hkSimdReal& result, hkSimdRealParameter x)
{
    const hkQuadFloat32 one = g_vectorfConstants[HK_QUADREAL_1];
    const hkQuadFloat32 below = _mm_cmplt_ps(x.m_real, one);
    result.m_real = _mm_max_ps(_mm_setzero_ps(), _mm_or_ps(_mm_and_ps(below, x.m_real), _mm_andnot_ps(below, one)));
}

static __forceinline hkSimdReal reciprocalDeterminant(hkSimdRealParameter arg)
{
    hkSimdReal value;
    value.m_real = hkMath::quadReciprocal(arg.m_real);
    return value;
}

// Q14: Sum the three components directly without an intermediate xySum local in the second segment pass.
static __forceinline hkSimdReal sumXYZNoLocal(hkVector4Parameter v)
{
    hkSimdReal r;
    r.m_real = _mm_add_ps(
        _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa),
        _mm_add_ps(_mm_shuffle_ps(v.m_quad, v.m_quad, 0x55), _mm_shuffle_ps(v.m_quad, v.m_quad, 0x00)));
    return r;
}

static __forceinline hkSimdReal sumXYZ(hkVector4Parameter v)
{
    return v.horizontalAdd<3>();
}

// src: PC_PDB_2019 hkcdClosestPointSegmentSegment, first edge. Return the squared separation.
static __forceinline hkSimdReal closestSegmentsFirst(const hkVector4& A, const hkVector4& dA, const hkVector4& B, const hkVector4& dB)
{
    hkVector4 d12; d12.setSub(B, A);
    // Q14: Form the component products before reducing the three coordinates.
    hkVector4 prodR; prodR.setMul(dA, dB);
    const hkSimdReal R = sumXYZ(prodR);
    hkVector4 prodS1; prodS1.setMul(dA, d12);
    const hkSimdReal S1 = sumXYZ(prodS1);
    hkVector4 prodS2; prodS2.setMul(dB, d12);
    const hkSimdReal S2 = sumXYZ(prodS2);
    hkVector4 prodD1; prodD1.setMul(dA, dA);
    const hkSimdReal D1 = sumXYZ(prodD1);
    hkVector4 prodD2; prodD2.setMul(dB, dB);
    const hkSimdReal D2 = sumXYZ(prodD2);
    const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    hkSimdReal denom = D1 * D2 - R * R;
    denom.setMax(denom, eps);
    const hkSimdReal invDenom = reciprocalDeterminant(denom);
    hkSimdReal invD2; invD2.setReciprocal(D2);
    hkSimdReal invD1; invD1.setReciprocal(D1);
    hkSimdReal t = S1 * D2; t.subMul(S2, R);
    hkSimdReal rInvD1 = R; rInvD1.mul(invD1);
    hkSimdReal s1InvD1 = S1; s1InvD1.mul(invD1);
    clampSegment(t, t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom);
    t = t * invDenom;
    t.setSelect(denom.lessEqual(eps), hkSimdReal::getConstant<HK_QUADREAL_1>(), t);
    hkSimdReal u = t * (R * invD2); u.sub(S2 * invD2);
    clampUnitConv(u, u);
    t = s1InvD1; t.addMul(u, rInvD1);
    clampUnitConv(t, t);
    hkVector4 closestA; closestA.setAddMul(A, dA, t);
    hkVector4 closestB; closestB.setAddMul(B, dB, u);
    hkVector4 diff; diff.setSub(closestA, closestB);
    return diff.dot<3>(diff);
}

// src: PC_PDB_2019 hkcdClosestPointSegmentSegment, second edge. Return the squared separation.
static __forceinline hkSimdReal closestSegmentsSecond(const hkVector4& A, const hkVector4& dA, const hkVector4& B, const hkVector4& dB)
{
    hkVector4 d12; d12.setSub(B, A);
    // Q14: Form the component products before reducing the three coordinates.
    hkVector4 prodR; prodR.setMul(dA, dB);
    const hkSimdReal R = sumXYZNoLocal(prodR);
    hkVector4 prodS1; prodS1.setMul(dA, d12);
    const hkSimdReal S1 = sumXYZNoLocal(prodS1);
    hkVector4 prodS2; prodS2.setMul(dB, d12);
    const hkSimdReal S2 = sumXYZNoLocal(prodS2);
    hkVector4 prodD1; prodD1.setMul(dA, dA);
    const hkSimdReal D1 = sumXYZNoLocal(prodD1);
    hkVector4 prodD2; prodD2.setMul(dB, dB);
    const hkSimdReal D2 = sumXYZNoLocal(prodD2);
    const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    // Q14: Accumulate the determinant with subMul so the clamp mask operand order matches the binary.
    hkSimdReal denom = D1 * D2;
    denom.subMul(R, R);
    denom.setMax(denom, eps);
    const hkSimdReal invDenom = reciprocalDeterminant(denom);
    hkSimdReal invD2; invD2.setReciprocal(D2);
    hkSimdReal invD1; invD1.setReciprocal(D1);
    hkSimdReal t = S1 * D2; t.subMul(S2, R);
    hkSimdReal rInvD1 = R; rInvD1.mul(invD1);
    hkSimdReal s1InvD1 = S1; s1InvD1.mul(invD1);
    clampSegment(t, t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom);
    t = t * invDenom;
    t.setSelect(denom.lessEqual(eps), hkSimdReal::getConstant<HK_QUADREAL_1>(), t);
    hkSimdReal u = t * (R * invD2); u.sub(S2 * invD2);
    clampUnit(u, u);
    t = s1InvD1; t.addMul(u, rInvD1);
    clampUnit(t, t);
    hkVector4 closestA; closestA.setAddMul(A, dA, t);
    hkVector4 closestB; closestB.setAddMul(B, dB, u);
    hkVector4 diff; diff.setSub(closestA, closestB);
    return diff.dot<3>(diff);
}

__forceinline hkcdGskBase::NextCase hkcdGskBase::classifyEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                                        unsigned int comingFromEdgeEdge,
                                                        hkVector4f* __restrict supportOut)
{
    hkVector4Parameter va0 = vertexA[0];
    if (comingFromEdgeEdge)
    {
        hkVector4 normal;
        const hkVector4 b2 = vertexB[2];
        hkVector4 edge0; edge0.setSub(vertexB[1], b2);
        hkVector4 edge1; edge1.setSub(vertexB[0], b2);
        normal.setCross(edge0, edge1);

        hkVector4 diff0; diff0.setSub(va0, vertexB[0]);
        hkVector4 diff1; diff1.setSub(vertexA[1], vertexB[0]);
        const hkSimdReal dot0 = diff0.dot<3>(normal);
        const hkSimdReal dot1 = diff1.dot<3>(normal);
        const hkSimdReal dot0Sqrd = dot0 * dot0;
        const hkSimdReal dot1Sqrd = dot1 * dot1;

        if ((dot0 * dot1).isLessZero())
        {
            const hkSimdReal a = dot0 / (dot0 - dot1);
            hkVector4 pointOnSurface; pointOnSurface.setInterpolate(va0, vertexA[1], a);

            hkVector4 ab; ab.setSub(vertexB[1], vertexB[0]);
            hkVector4 ac; ac.setSub(b2, vertexB[0]);
            hkVector4 n; n.setCross(ab, ac);
            hkVector4 pb; pb.setSub(vertexB[1], pointOnSurface);
            hkVector4 pa; pa.setSub(vertexB[0], pointOnSurface);
            hkVector4 pc; pc.setSub(vertexB[2], pointOnSurface);
            hkVector4 an, bn, cn;
            hkVector4Util::cross_3vs1(pa, pb, pc, n, an, bn, cn);
            hkVector4 dots;
            hkVector4Util::dot3_3vs3(cn, pb, an, pc, bn, pa, dots);
            hkVector4 zero; zero.setZero();
            if (dots.greater(zero).allAreSet(hkVector4ComparisonMask::MASK_XYZ))
            {
                return NEXT_PENETRATION;
            }
        }
        else
        {
            hkVector4 closerVertexA; closerVertexA.setSelect(dot0Sqrd.less(dot1Sqrd), va0, vertexA[1]);

            const hkVector4 vb1 = vertexB[1];
            const hkVector4 vb2 = vertexB[2];
            hkVector4 e0; e0.setSub(vb2, vb1);
            hkVector4 e1; e1.setSub(vertexB[0], vb2);
            hkVector4 e2; e2.setSub(vb1, vertexB[0]);
            normal.setCross(e0, e1);
            hkVector4 d0; d0.setSub(closerVertexA, vb1);
            hkVector4 d1; d1.setSub(closerVertexA, vb2);
            hkVector4 d2; d2.setSub(closerVertexA, vertexB[0]);
            hkVector4 c0; c0.setCross(d0, e0);
            hkVector4 c1; c1.setCross(d1, e1);
            hkVector4 c2; c2.setCross(d2, e2);
            hkVector4 checkDots;
            hkVector4Util::dot3_3vs3(c0, normal, c1, normal, c2, normal, checkDots);
            hkVector4 zero; zero.setZero();
            const int mask = checkDots.less(zero).getMask(hkVector4ComparisonMask::MASK_XYZ);

            if (mask == hkVector4ComparisonMask::MASK_XYZ)
            {
                hkVector4 aToB; aToB.setSub(m_verticesA[0], m_verticesBinA[0]);
                if (aToB.dot<3>(normal).isLessZero())
                {
                    normal.setNeg<4>(normal);
                    hkMath::swap(vertexB[0], vertexB[1]);
                    checkDots.setPermutation<hkVectorPermutation::YXZW>(checkDots);
                }
            }
            m_checkTriangleDots = checkDots;
            *supportOut = normal;
            if (mask == hkVector4ComparisonMask::MASK_XYZ)
            {
                vertexA[0] = closerVertexA;
                return NEXT_POINT_TRIANGLE;
            }
        }

        hkVector4 edgeA; edgeA.setSub(vertexA[1], va0);
        hkSimdReal distSqr0 = closestSegmentsFirst(va0, edgeA, b2, edge0);
        hkSimdReal distSqr1 = closestSegmentsSecond(va0, edgeA, b2, edge1);

        vertexB[0].setSelect(distSqr1.less(distSqr0), vertexB[0], vertexB[1]);
        vertexB[1] = b2;
        return NEXT_EDGE_EDGE;
    }

    hkVector4 normal = *supportOut;
    hkVector4 diff0; diff0.setSub(vertexA[0], vertexB[0]);
    hkVector4 diff1; diff1.setSub(vertexA[1], vertexB[0]);
    const hkVector4 oldDots = m_checkTriangleDots;
    const hkSimdReal dot0 = diff0.dot<3>(normal);
    const hkSimdReal dot1 = diff1.dot<3>(normal);
    if ((dot0 * dot1).isLessZero())
    {
        hkSimdReal denom; denom.setSub(dot0, dot1);
        hkSimdReal a = dot0; a.div(denom);
        hkVector4 pointOnSurface; pointOnSurface.setInterpolate(va0, vertexA[1], a);

        hkVector4 ab; ab.setSub(vertexB[1], vertexB[0]);
        hkVector4 ac; ac.setSub(vertexB[2], vertexB[0]);
        hkVector4 n; n.setCross(ab, ac);
        hkVector4 pb; pb.setSub(vertexB[1], pointOnSurface);
        hkVector4 pa; pa.setSub(vertexB[0], pointOnSurface);
        hkVector4 pc; pc.setSub(vertexB[2], pointOnSurface);
        hkVector4 an, bn, cn;
        hkVector4Util::cross_3vs1(pa, pb, pc, n, an, bn, cn);
        hkVector4 dots;
        hkVector4Util::dot3_3vs3(cn, pb, an, pc, bn, pa, dots);
        hkVector4 zero; zero.setZero();
        if (dots.greater(zero).allAreSet(hkVector4ComparisonMask::MASK_XYZ))
        {
            return NEXT_PENETRATION;
        }
    }

    const hkVector4 b1 = vertexB[1];
    const hkVector4 b2 = vertexB[2];
    hkVector4 e0; e0.setSub(b2, b1);
    hkVector4 e1; e1.setSub(vertexB[0], b2);
    hkVector4 e2; e2.setSub(b1, vertexB[0]);
    // Q14: Reuse each YZX edge permutation for the corresponding point-edge cross product.
    hkVector4 e0Rot; e0Rot.m_quad = _mm_shuffle_ps(e0.m_quad, e0.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 e1Rot; e1Rot.m_quad = _mm_shuffle_ps(e1.m_quad, e1.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 e2Rot; e2Rot.m_quad = _mm_shuffle_ps(e2.m_quad, e2.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 triangleNormal; triangleNormal.setCross(e0, e1);
    hkVector4 d0; d0.setSub(vertexA[1], b1);
    hkVector4 d1; d1.setSub(vertexA[1], b2);
    hkVector4 d2; d2.setSub(vertexA[1], vertexB[0]);
    hkVector4 d0Rot; d0Rot.m_quad = _mm_shuffle_ps(d0.m_quad, d0.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 c0; c0.setMul(d0, e0Rot);
    c0.subMul(e0, d0Rot);
    c0.m_quad = _mm_shuffle_ps(c0.m_quad, c0.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 d1Rot; d1Rot.m_quad = _mm_shuffle_ps(d1.m_quad, d1.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 c1; c1.setMul(d1, e1Rot);
    c1.subMul(e1, d1Rot);
    c1.m_quad = _mm_shuffle_ps(c1.m_quad, c1.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 d2Rot; d2Rot.m_quad = _mm_shuffle_ps(d2.m_quad, d2.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4 c2; c2.setMul(d2, e2Rot);
    c2.subMul(e2, d2Rot);
    c2.m_quad = _mm_shuffle_ps(c2.m_quad, c2.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
    hkVector4Util::dot3_3vs3(c0, triangleNormal, c1, triangleNormal, c2, triangleNormal, m_checkTriangleDots);
    const hkVector4& newDots = m_checkTriangleDots;
    hkVector4 zero; zero.setZero();
    const int mask = newDots.less(zero).getMask(hkVector4ComparisonMask::MASK_XYZ);

    if (mask == hkVector4ComparisonMask::MASK_XYZ)
    {
        vertexA[0] = vertexA[1];
        return NEXT_POINT_TRIANGLE;
    }
    if (mask == hkVector4ComparisonMask::MASK_YZ)
    {
        vertexB[0] = vertexB[2];
    }
    else if (mask == hkVector4ComparisonMask::MASK_XZ)
    {
        // These cases share the same second-vertex update.
        goto replaceSecond;
    }
    else if (mask == hkVector4ComparisonMask::MASK_XY)
    {
        // Keep the current pair of B vertices.
    }
    else if (mask == hkVector4ComparisonMask::MASK_X)
    {
        const hkSimdReal oldDot0 = oldDots.getComponent<1>();
        const hkSimdReal oldDot1 = oldDots.getComponent<2>();
        const hkSimdReal dd0 = newDots.getComponent<1>() - oldDot0;
        const hkSimdReal dd1 = newDots.getComponent<2>() - oldDot1;
        if (!(dd0 * oldDot1 > dd1 * oldDot0))
        {
            vertexB[1] = vertexB[2];
        }
    }
    else if (mask == hkVector4ComparisonMask::MASK_Y)
    {
        const hkSimdReal oldDot0 = oldDots.getComponent<2>();
        const hkSimdReal oldDot1 = oldDots.getComponent<0>();
        const hkSimdReal dd0 = newDots.getComponent<2>() - oldDot0;
        const hkSimdReal dd1 = newDots.getComponent<0>() - oldDot1;
        if (dd0 * oldDot1 > dd1 * oldDot0)
        {
            vertexB[0] = vertexB[2];
        }
    }
    else if (mask == hkVector4ComparisonMask::MASK_Z)
    {
        if (closerToFirstEdge<0, 1>(oldDots, newDots))
        {
        replaceSecond:
            vertexB[1] = vertexB[2];
        }
        else
        {
            vertexB[0] = vertexB[2];
        }
    }
    else
    {
        vertexB[0] = vertexB[2];
    }
    return NEXT_EDGE_EDGE;
}

hkcdGskBase::NextCase hkcdGskBase::processEdgeTriangle(hkVector4f* __restrict vertexA, hkVector4f* __restrict vertexB,
                                                      unsigned int comingFromEdgeEdge,
                                                      hkVector4f* __restrict supportOut)
{
    return classifyEdgeTriangle(vertexA, vertexB, comingFromEdgeEdge, supportOut);
}
}   // namespace ns_hkcdGskBase_processEdgeTriangle_hkcdGskImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418005e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdConvexPenetrationUtil_case0To1 {
// src: hkcdConvexPenetrationUtil::case0To1 rebuilt from the listing, PDB layouts and PDB inline records (no SDK source for this function)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdConvexPenetrationUtil::case0To1 (0x1418005e0, 461 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?case0To1@hkcdConvexPenetrationUtil@@IEAA?AVhkBool@@AEAUGetClosestPointOutput@hkcdGsk@@@Z
// signature:  protected: class hkBool __cdecl hkcdConvexPenetrationUtil::case0To1(struct hkcdGsk::GetClosestPointOutput &)
// params:     hkcdGsk::GetClosestPointOutput & output
// locals:     goodInitialDirection, p, dist  (names only: the PDB facts carry no local types)
// inlined:    setNeg, lengthSquared, operator<=, addPointToSimplex, setConstant, isLessEqual, {ctor}, operator=, normalize, length
// callee:     0x141946f00 hkcdConvexPenetrationUtil::getPointForSimplex
// lines:      32 statement groups from the dev PDB line table (1.10.155 rva 0x18005d0, relocations only)
//   +0x00..+0x0c hkcdconvexpenetrationutil.h:129  3 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x0d..+0x13 hkcdconvexpenetrationutil.h:131  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x14..+0x18 hkcdconvexpenetrationutil.h:132  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x19..+0x23 hkcdconvexpenetrationutil.h:131  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x24..+0x26 hkcdconvexpenetrationutil.h:129  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x27..+0x2b hkcdconvexpenetrationutil.h:132  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x2c..+0x31 hkcdconvexpenetrationutil.h:129  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x32..+0x34 hkcdconvexpenetrationutil.h:131  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x35..+0x3c hkcdconvexpenetrationutil.h:132  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x3d..+0x43 hkcdconvexpenetrationutil.h:131  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x44..+0x48 hkcdconvexpenetrationutil.h:132  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x49..+0x59 hkcdconvexpenetrationutil.h:131  5 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x5a..+0x5f hkcdconvexpenetrationutil.h:136  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x60..+0x6b hkcdconvexpenetrationutil.h:140  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x6c..+0x7a hkcdconvexpenetrationutil.h:146  3 ins  calls ?getPointForSimplex@hkcdConvexPenetrationUtil@@QEAAXAEBVhkVe  INLINED from hkcdconvexpenetrationutil.h
//   +0x7b..+0xa7 hkcdconvexpenetrationutil.h:147  9 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xa8..+0xae hkcdconvexpenetrationutil.h:152  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xaf..+0xb8 hkcdconvexpenetrationutil.h:147  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xb9..+0xe8 hkcdconvexpenetrationutil.h:152  12 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xe9..+0xeb hkcdconvexpenetrationutil.h:155  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xec..+0xfb hkcdconvexpenetrationutil.h:157  3 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xfc..+0xfe hkcdconvexpenetrationutil.h:160  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0xff..+0x142 hkcdconvexpenetrationutil.h:155  18 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x143..+0x14b hkcdconvexpenetrationutil.h:156  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x14c..+0x154 hkcdconvexpenetrationutil.h:155  3 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x155..+0x19b hkcdconvexpenetrationutil.h:157  18 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x19c..+0x1a3 hkcdconvexpenetrationutil.h:159  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1a4..+0x1af hkcdconvexpenetrationutil.h:157  4 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1b0..+0x1b3 hkcdconvexpenetrationutil.h:158  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1b4..+0x1b5 hkcdconvexpenetrationutil.h:160  1 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1b6..+0x1bb hkcdconvexpenetrationutil.h:164  2 ins  INLINED from hkcdconvexpenetrationutil.h
//   +0x1bc..+0x1cc hkcdconvexpenetrationutil.h:167  4 ins  INLINED from hkcdconvexpenetrationutil.h
//   statement order: 129 131 132 131 129 132 129 131 132 131 132 131 136 140 146 147 152 147 152 155 157 160 155 156 155 157 159 157 158 160 164 167
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdGskImpl.obj  (module hkcdGskImpl.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/Algorithms/Gsk/hkcdGskImpl.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/gsk/hkcdconvexpenetrationutil.h:32
// types:      9 defined here, 0 forward-declared, 1 enums
// enums:      hkcdWingedEdge::Triangle::TriangleState (no class record: taken as enums, 4 bytes; enumerators not in the facts)

// Every field below is at its PDB offset; the checks at the end generate no code.

#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkcdConvexPenetrationUtil;
namespace hkcdGsk {
    struct GetClosestPointOutput;
}
class hkcdGskBase;
class hkcdVertex;
class hkcdWingedEdge;
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// Havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h:35  (size 0xc0)
class hkcdGskBase
{
public:
    class ShapeInterface;
    // Havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h:82  (size 0x8)
    class ShapeInterface
    {
    public:
        virtual ~ShapeInterface();   // the vptr at 0 (declared only)
    };
    hkVector4f m_checkTriangleDots;   // 0x0
    hkPadSpu<int> m_lastDimB;   // 0x10
    hkcdVertex m_verticesA[4];   // 0x20
    hkcdVertex m_verticesBinA[4];   // 0x60
    hkVector4f m_support;   // 0xa0
    hkVector4f m_closestPointOnEdgeA;   // 0xb0
};
// Havok/geometry/internal/types/hkcdwingededge.h:29  (size 0x4300)
class hkcdWingedEdge
{
public:
    struct Edge;
    struct Triangle;
    struct Vertex;
    // Havok/geometry/internal/types/hkcdwingededge.h:67  (size 0x40)
    struct Vertex
    {
        hkVector4f m_position;   // 0x0
        hkcdVertex m_pointAinA;   // 0x10
        hkcdVertex m_pointBinX;   // 0x20
        hkPadSpu<hkcdWingedEdge::Edge *> m_referee;   // 0x30
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:77  (size 0x20)
    struct Edge
    {
        hkcdWingedEdge::Vertex* m_vertex;   // 0x0
        hkcdWingedEdge::Edge* m_next;   // 0x8
        hkcdWingedEdge::Edge* m_neighbour;   // 0x10
        hkcdWingedEdge::Triangle* m_triangle;   // 0x18
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:89  (size 0x80)
    struct Triangle
    {
        enum TriangleState {};   // enumerators are not in the PDB facts
        hkVector4f m_normal;   // 0x0
        hkcdWingedEdge::Edge m_edge[3];   // 0x10
        float m_distanceToOrigin;   // 0x70
        hkcdWingedEdge::Triangle::TriangleState m_state;   // 0x74
    };
    hkPadSpu<float> m_toleranceBorder;   // 0x0
    hkPadSpu<float> m_previousMinimumDistance;   // 0x4
    hkPadSpu<int> m_numVertices;   // 0x8
    hkPadSpu<int> m_numFreeTriangle;   // 0xc
    hkPadSpu<int> m_numTriangles;   // 0x10
    hkcdWingedEdge::Vertex m_vertex[55];   // 0x20
    hkcdWingedEdge::Triangle* m_freeTriangle[100];   // 0xde0
    hkcdWingedEdge::Triangle m_triangles[100];   // 0x1100
};
// Havok/geometry/internal/algorithms/gsk/hkcdconvexpenetrationutil.h:32  (size 0xb0)
class hkcdConvexPenetrationUtil
{
public:
protected:
    hkBool case0To1(hkcdGsk::GetClosestPointOutput & output);   // the target
public:
    void getPointForSimplex(hkVector4f const & direction, hkcdWingedEdge::Vertex * __restrict result);   // callee 0x141946f00
    hkTransformf m_aTb;   // 0x0
    hkVector4f m_epsTol;   // 0x40
    hkPadSpu<hkcdGskBase::ShapeInterface const *> m_shapeInterface;   // 0x50
    hkSimdFloat32 m_epsTolSqrd;   // 0x60
    hkPadSpu<void const *> m_shapeA;   // 0x70
    hkPadSpu<void const *> m_shapeB;   // 0x78
    hkPadSpu<int> m_backupTries;   // 0x80
    hkPadSpu<hkcdVertex *> m_pointsAinA;   // 0x88
    hkPadSpu<hkcdVertex *> m_pointsBinA;   // 0x90
    hkPadSpu<hkVector4f *> m_simplex;   // 0x98
    hkPadSpu<int> m_simplexSize;   // 0xa0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:74  (size 0x30)
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;   // 0x0
        hkVector4f m_normalInA;   // 0x10
        hkVector4f m_pointAinA;   // 0x20
    };
}

// src: rebuilt from the listing and PDB layouts
hkBool hkcdConvexPenetrationUtil::case0To1(hkcdGsk::GetClosestPointOutput& output)
{
    const hkSimdFloat32 tl2 = m_aTb.getTranslation().lengthSquared<3>();
    hkVector4f goodInitialDirection; goodInitialDirection.setNeg<4>(m_aTb.getTranslation());
    if (tl2 <= m_epsTolSqrd)
    {
        goodInitialDirection.setConstant<HK_QUADREAL_0100>();
    }
    hkcdWingedEdge::Vertex p;
    getPointForSimplex(goodInitialDirection, &p);
    m_simplex[0] = p.m_position;
    m_pointsAinA[0] = p.m_pointAinA;
    m_pointsBinA[0] = p.m_pointBinX;
    m_simplexSize = 1;
    if (m_simplex[0].lengthSquared<3>() <= m_epsTolSqrd)
    {
        hkSimdFloat32 dist = m_simplex[0].length<3>();
        output.m_pointAinA = p.m_pointAinA;
        goodInitialDirection.normalize<3>();
        output.m_normalInA = goodInitialDirection;
        output.m_distance = dist;
        return hkBool(true);
    }
    return hkBool(false);
}
// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
}   // namespace ns_hkcdConvexPenetrationUtil_case0To1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141800bc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdConvexPenetrationUtil_convertResultToFeature {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};

class hkcdWingedEdge {
public:
  struct Vertex;
  struct Triangle;
  struct Edge {
    Vertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct Vertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    int m_state;
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  Vertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
};
namespace hkcdGsk {
struct GetClosestPointOutput {
  hkSimdFloat32 m_distance;
  hkVector4f m_normalInA, m_pointAinA;
};
} // namespace hkcdGsk
namespace hkcdGskBase {
struct ShapeInterface;
}
class hkcdConvexPenetrationUtil {
  hkTransformf m_aTb;
  hkVector4f m_epsTol;
  hkPadSpu<const hkcdGskBase::ShapeInterface *> m_shapeInterface;
  hkSimdFloat32 m_epsTolSqrd;
  hkPadSpu<const void *> m_shapeA, m_shapeB;
  hkPadSpu<int> m_backupTries;
  hkPadSpu<hkcdVertex *> m_pointsAinA, m_pointsBinA;
  hkPadSpu<hkVector4f *> m_simplex;
  hkPadSpu<int> m_simplexSize;
  // The point result is independent of the interleaved simplex writes.
  void
  convertResultToFeature(hkcdWingedEdge &, hkcdWingedEdge::Triangle *,
                         hkcdGsk::GetClosestPointOutput *__restrict output);
};

static __forceinline void calcBarycentricCoordinatesNonDegenerate(
    const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
    const hkVector4f &point, hkVector4f &lambda) {
  hkVector4f ab, ac, n, pa, pb, pc, na, nb, nc;
  ac.setSub(c, a);
  ab.setSub(b, a);
  n.setCross(ab, ac);
  pa.setSub(a, point);
  pb.setSub(b, point);
  pc.setSub(c, point);
  hkVector4Util::cross_3vs1(pb, pc, pa, n, nb, nc, na);
  hkVector4f dots;
  hkVector4Util::dot3_3vs3(pb, nc, pc, na, pa, nb, dots);
  hkSimdFloat32 total =
      dots.getComponent<0>() + dots.getComponent<1>() + dots.getComponent<2>();
  hkSimdFloat32 inv;
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(total);
  lambda.setMul(dots, inv);
}

// src: PC_PDB_2019 0x141800bc0
void hkcdConvexPenetrationUtil::convertResultToFeature(
    hkcdWingedEdge &polytope, hkcdWingedEdge::Triangle *nearestTriangle,
    hkcdGsk::GetClosestPointOutput *__restrict output) {
  const hkVector4f pos2 = nearestTriangle->m_edge[2].m_vertex->m_position;
  const hkcdWingedEdge::Vertex *v1 = nearestTriangle->m_edge[1].m_vertex;
  const hkcdWingedEdge::Vertex *v2 = nearestTriangle->m_edge[2].m_vertex;
  const hkcdWingedEdge::Vertex *v0 = nearestTriangle->m_edge[0].m_vertex;

  hkVector4f lambda;
  calcBarycentricCoordinatesNonDegenerate(
      v0->m_position, v1->m_position, pos2,
      hkVector4f::getConstant<HK_QUADREAL_0>(), lambda);

  if (lambda.lessZero().anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    hkSimdFloat32 bestDistance =
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkcdWingedEdge::Triangle *face = polytope.m_triangles;
    for (int i = polytope.m_numTriangles; --i >= 0; ++face) {
      hkcdWingedEdge::Triangle &t = *face;
      const hkVector4f &v0 = t.m_edge[0].m_vertex->m_position;
      const hkVector4f &v1 = t.m_edge[1].m_vertex->m_position;
      const hkVector4f &v2 = t.m_edge[2].m_vertex->m_position;
      hkSimdFloat32 distance = hkSimdFloat32::fromFloat(t.m_distanceToOrigin);
      hkVector4f edge0, edge1, edge2, vN, nPAB, nPBC, nPCA;
      edge0.setSub(v1, v0);
      edge1.setSub(v2, v1);
      edge2.setSub(v0, v2);
      vN.setCross(edge0, edge1);
      hkVector4Util::cross_3vs1(edge0, edge1, edge2, vN, nPAB, nPBC, nPCA);
      nPAB.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
      nPBC.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
      nPCA.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();

      hkVector4f projAB;
      projAB.setMul(nPAB, v0);
      hkVector4f projBC;
      projBC.setMul(nPBC, v1);
      hkSimdFloat32 mind, md2;
      mind.setMin(projAB.horizontalAdd<3>(), projBC.horizontalAdd<3>());
      md2.setMin(nPCA.dot<3>(v2), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
      mind.setMin(mind, md2);
      hkSimdFloat32 newDistance = mind - distance;
      if (newDistance > bestDistance) {
        nearestTriangle = &t;
        bestDistance = newDistance;
      }
    }
    v1 = nearestTriangle->m_edge[1].m_vertex;
    v2 = nearestTriangle->m_edge[2].m_vertex;
    v0 = nearestTriangle->m_edge[0].m_vertex;
    calcBarycentricCoordinatesNonDegenerate(
        v0->m_position, v1->m_position, v2->m_position,
        hkVector4f::getConstant<HK_QUADREAL_0>(), lambda);
  }

  // The first vertex stays live across the simplex size update.
  hkcdConvexPenetrationUtil *__restrict solver = this;
  hkcdVertex *pointsA = solver->m_pointsAinA;
  hkcdVertex *pointsB = solver->m_pointsBinA;

  solver->m_simplexSize = 3;
  hkVector4f sum;
  sum.setMul(v0->m_pointAinA, lambda.getComponent<0>());
  sum.addMul(lambda.getComponent<1>(), v1->m_pointAinA);
  sum.addMul(lambda.getComponent<2>(), v2->m_pointAinA);
  output->m_pointAinA = sum;

  pointsA[0] = v0->m_pointAinA;
  pointsB[0] = v0->m_pointBinX;
  pointsA[1] = v1->m_pointAinA;
  pointsB[1] = v1->m_pointBinX;
  pointsA[2] = v2->m_pointAinA;
  pointsB[2] = v2->m_pointBinX;

  output->m_normalInA.setNeg<4>(nearestTriangle->m_normal);
  hkSimdFloat32 negDistance;
  negDistance.load<1>(&nearestTriangle->m_distanceToOrigin);
  output->m_distance = -negDistance;
}
}   // namespace ns_hkcdConvexPenetrationUtil_convertResultToFeature
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141801e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdConvexPenetrationUtil_tryToExpandPolytope {
#define HK_DISABLE_MATH_CONSTRUCTORS

#define g_vectorfConstants g_vectorfConstants_2

class hkcdVertex : public hkVector4f {};

extern const float real_33d6bf95;
extern const float real_7f7fffee;
class hkcdWingedEdge {
public:
  struct Vertex;
  struct Triangle;
  struct Edge {
    // Each edge begins on a 16-byte boundary when the triangle is restored.
    __declspec(align(16)) Vertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct Vertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    enum TriangleState { Unknown, Visible, Hidden, Uncertain = 4 };
    TriangleState m_state;
    void calculateTriangleData();
    __forceinline hkResult
    calculateTriangleDataWithCheck(const hkVector4f &v1, const hkVector4f &v2,
                                   const hkVector4f &v3) {
      hkVector4f ab, bc, normal;
      ab.setSub(v1, v2);
      bc.setSub(v2, v3);
      normal.setCross(ab, bc);
      if (normal.lengthSquared<3>().isLessEqualZero())
        return HK_FAILURE;
      normal.normalize<3>();
      normal.dot<3>(v1).store<1>(&m_distanceToOrigin);
      m_normal = normal;
      return HK_SUCCESS;
    }
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  Vertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
  enum WingedEdgeStatus { Valid, Invalid = 2 };
  friend class hkcdConvexPenetrationUtil;

protected:
  WingedEdgeStatus findVisibleTriangles(Triangle *, const hkVector4f &,
                                        hkPadSpu<int> &, hkPadSpu<Edge *> &);
  __forceinline WingedEdgeStatus findVisibilityBoundaryEdges(
      Triangle *nearestTriangle, const hkVector4f &pointOfView,
      hkPadSpu<int> &chainLength, hkPadSpu<Edge *> &edgeChain) {
    m_toleranceBorder = 1e-7f;
    m_previousMinimumDistance = 3.40282e38f;
    hkVector4f delta;
    delta.setSub(pointOfView, nearestTriangle->m_edge[0].m_vertex->m_position);
    float d = delta.dot<3>(nearestTriangle->m_normal).getReal();
    Triangle::TriangleState state = Triangle::Visible;
    if (d > real_33d6bf95) {
      if (!(d >= real_7f7fffee))
        m_previousMinimumDistance = d;
    } else {
      if (d + real_33d6bf95 > real_33d6bf95)
        m_toleranceBorder = d + real_33d6bf95;
      state = hkcdWingedEdge::Triangle::Hidden;
    }
    if (!(m_previousMinimumDistance > m_toleranceBorder))
      state = hkcdWingedEdge::Triangle::Uncertain;
    nearestTriangle->m_state = state;
    if (state != Triangle::Visible)
      return Invalid;
    return findVisibleTriangles(nearestTriangle, pointOfView, chainLength,
                                edgeChain);
  }
  __forceinline int numFreeTriangles() const {
    return m_numFreeTriangle + 100 - m_numTriangles;
  }
  __forceinline WingedEdgeStatus
  initializePolytopeExpansion(Triangle **newTriangles, int chainLength,
                              Edge *edgeChain, Vertex *&pointOfView) {
    Edge *edge = edgeChain;
    for (int i = 0; i < chainLength; ++i) {
      if (!edge)
        return Invalid;
      Triangle &tri = *newTriangles[i];
      Triangle &next =
          *(i + 1 < chainLength ? newTriangles[i + 1] : newTriangles[0]);
      tri.m_edge[0].m_triangle = &tri;
      tri.m_edge[1].m_triangle = &tri;
      tri.m_edge[2].m_triangle = &tri;
      tri.m_edge[0].m_next = &tri.m_edge[1];
      tri.m_edge[1].m_next = &tri.m_edge[2];
      tri.m_edge[2].m_next = &tri.m_edge[0];
      Vertex *first = edge->m_next->m_vertex;
      Vertex *second = edge->m_vertex;
      tri.m_edge[0].m_vertex = first;
      tri.m_edge[1].m_vertex = second;
      tri.m_edge[2].m_vertex = pointOfView;
      edge->m_neighbour = &tri.m_edge[0];
      tri.m_edge[0].m_neighbour = edge;
      next.m_edge[1].m_neighbour = &tri.m_edge[2];
      tri.m_edge[2].m_neighbour = &next.m_edge[1];
      if (tri.calculateTriangleDataWithCheck(
              first->m_position, second->m_position, pointOfView->m_position) ==
          HK_FAILURE)
        return Invalid;
      Vertex *vertex = edge->m_next->m_vertex;
      edge = vertex->m_referee;
      vertex->m_referee = 0;
    }
    for (int i = 0; i < m_numTriangles; ++i)
      m_triangles[i].m_state = Triangle::Unknown;
    for (int i = 0; i < m_numVertices; ++i)
      m_vertex[i].m_referee = 0;
    if (edgeChain != edge)
      return Invalid;
    return Valid;
  }
};

namespace hkcdGsk {
enum GetClosestPointStatus {
  InsufficientExpansion = 1,
  TriangleCapacity = 3,
  InvalidBoundary = 7
};
}

class hkcdConvexPenetrationUtil {
  hkTransformf m_aTb;
  hkVector4f m_epsTol;
  hkResult tryToExpandPolytope(hkcdWingedEdge &we,
                               hkcdWingedEdge::Triangle *nearestTriangle,
                               hkcdWingedEdge::Vertex *newVertex,
                               hkcdGsk::GetClosestPointStatus &failureReason);
};
// src: PC_PDB_2019 0x141801e50
hkResult hkcdConvexPenetrationUtil::tryToExpandPolytope(
    hkcdWingedEdge &we, hkcdWingedEdge::Triangle *nearestTriangle,
    hkcdWingedEdge::Vertex *newVertex,
    hkcdGsk::GetClosestPointStatus &failureReason) {
  hkMatrix3f rot;
  rot.getColumn<0>().setSub(newVertex->m_position,
                            nearestTriangle->m_edge[0].m_vertex->m_position);
  rot.getColumn<1>().setSub(newVertex->m_position,
                            nearestTriangle->m_edge[1].m_vertex->m_position);
  rot.getColumn<2>().setSub(newVertex->m_position,
                            nearestTriangle->m_edge[2].m_vertex->m_position);
  hkVector4f dot3;
  dot3._setRotatedInverseDir(rot, nearestTriangle->m_normal);
  if (dot3.less(m_epsTol).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    failureReason = hkcdGsk::InsufficientExpansion;
    return HK_FAILURE;
  }
  hkcdWingedEdge::Triangle origNearestTriangle = *nearestTriangle;
  int origNumFreeTris = we.numFreeTriangles();
  hkPadSpu<hkcdWingedEdge::Edge *> edgeChain(0);
  hkPadSpu<int> chainLength(0);
  if (we.findVisibilityBoundaryEdges(nearestTriangle, newVertex->m_position,
                                     chainLength,
                                     edgeChain) != hkcdWingedEdge::Valid) {
    failureReason = hkcdGsk::InvalidBoundary;
    return HK_FAILURE;
  }
  int numAllocated = we.m_numTriangles;
  if (100 + we.m_numFreeTriangle - numAllocated < chainLength) {
    while (we.m_numFreeTriangle > origNumFreeTris) {
      we.m_freeTriangle[we.m_numFreeTriangle - 1]->calculateTriangleData();
      --we.m_numFreeTriangle;
    }
    *nearestTriangle = origNearestTriangle;
    failureReason = hkcdGsk::TriangleCapacity;
    return HK_FAILURE;
  }
  hkcdWingedEdge::Triangle *newTriangles[100];
  int remaining = chainLength;
  int used = 0;
  for (int i = we.m_numFreeTriangle - 1; remaining && i >= 0; --i) {
    hkcdWingedEdge::Triangle *freeTriangle = we.m_freeTriangle[i];
    --we.m_numFreeTriangle;
    newTriangles[used++] = freeTriangle;
    --remaining;
  }
  for (int i = 0; i < remaining; ++i) {
    int index = numAllocated;
    we.m_numTriangles = ++numAllocated;
    newTriangles[used++] = &we.m_triangles[index];
  }
  if (we.initializePolytopeExpansion(newTriangles, chainLength, edgeChain,
                                     newVertex) != hkcdWingedEdge::Valid) {
    failureReason = hkcdGsk::InvalidBoundary;
    return HK_FAILURE;
  }
  return HK_SUCCESS;
}
}   // namespace ns_hkcdConvexPenetrationUtil_tryToExpandPolytope
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
