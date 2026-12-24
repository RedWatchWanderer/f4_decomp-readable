// Functions of Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419152c0
namespace ns_hknpConvexShapeUtil_getSupportingFace {
extern __declspec(align(16)) const hkUint32 g_intVectorConstants_5_0[4];

class hknpConvexShapeUtil {
public:
    static void getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut);
};

// src: PC_PDB_2019 0x1419152c0
void hknpConvexShapeUtil::getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut)
{

    int numFacesAminus4 = facesA - 4;
    hkVector4f pA;
    pA.setXYZ_W(surfacePointA, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f bestDotA;
    hkVector4fUtil::dot4_4vs4(
        planeA[numFacesAminus4], pA,
        planeA[numFacesAminus4 + 1], pA,
        planeA[numFacesAminus4 + 2], pA,
        planeA[numFacesAminus4 + 3], pA,
        bestDotA);

    hkIntVector stepIndices;
    stepIndices.splatImmediate32<4>();
    hkIntVector curIndices = *reinterpret_cast<const hkIntVector*>(g_intVectorConstants_5_0);
    hkIntVector bestIndicesA;
    bestIndicesA.setAll(numFacesAminus4);
    bestIndicesA.setAddU32(bestIndicesA, curIndices);

    for (int i = numFacesAminus4; i > 0; i -= 4)
    {
        hkVector4f curDot;
        hkVector4fUtil::dot4_4vs4(planeA[0], pA, planeA[1], pA, planeA[2], pA, planeA[3], pA, curDot);
        hkVector4fComparison comp = bestDotA.less(curDot);
        bestDotA.setSelect(comp, curDot, bestDotA);
        bestIndicesA.setSelect(comp, curIndices, bestIndicesA);
        curIndices.setAddU32(curIndices, stepIndices);
        planeA += 4;
    }

    faceAOut = bestIndicesA.getComponentAtVectorMax(bestDotA);

}
}   // namespace ns_hknpConvexShapeUtil_getSupportingFace

// @f4 0x1419154f0
namespace ns_hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid {
class hknpModifierSharedData
{
public:
    hkPadSpu<void*> m_lastFrameContactData;   // 0x00
    hkPadSpu<void*> m_spaceSplitter;   // 0x08
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20
};

struct hknpConvexConvexManifoldCollisionCache
{
    hkUint8 m_manifoldCollisionCache[0x50];   // 0x00 hknpManifoldCollisionCache base
    hkUint16 m_normal[3];   // 0x50
    hkUint16 m_faceIndices;   // 0x56
    hkUint8 m_bestQuad[4];   // 0x58
};

struct hknpManifoldUtilVertices
{
    hkVector4f m_normalWs;   // 0x00
    hkVector4f m_uAxisWs;   // 0x10
    hkVector4f m_vAxisWs;   // 0x20
    hkVector4f m_pos0Ws;   // 0x30
    hkSimdFloat32 m_minDistance;   // 0x40
    hkVector4f m_distancesB[5];   // 0x50
    hkVector4fComparison m_isValid[12];   // 0xa0
    float m_distancesABB[48];   // 0x160
};

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline int vertexIsValid(const hknpManifoldUtilVertices& vertices, int index)
{
    return ((const int*)vertices.m_isValid)[index];
}

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline hkSimdFloat32 closestDistanceOf4Points(const hknpManifoldUtilVertices& vertices, int a, int b, int c, int d)
{
    const float* distances = vertices.m_distancesABB;   // name is a placeholder (not in PDB locals)
    hkSimdFloat32 da; da.load<1>(&distances[a]);
    hkSimdFloat32 db; db.load<1>(&distances[b]);
    hkSimdFloat32 dc; dc.load<1>(&distances[c]);
    hkSimdFloat32 dd; dd.load<1>(&distances[d]);
    hkSimdFloat32 dab; dab.setMin(da, db);
    hkSimdFloat32 dcd; dcd.setMin(dc, dd);
    hkSimdFloat32 result; result.setMin(dab, dcd);
    return result;
}

// src: PC_PDB_2019 0x1419154f0 inlinee, name truncated to "hknpCollision2DFastProcessUtil_c"; suffix reasoned from behaviour
static __forceinline int hknpCollision2DFastProcessUtil_calcNeighbourIndex(int b, int numVerticesB4, int numVerticesB)
{
    if (b >= numVerticesB4)
    {
        b -= numVerticesB4;
        return (b + 1 < numVerticesB) ? b + 1 : 0;
    }
    if (b > 0) return numVerticesB4 - 1 + b;
    return numVerticesB4 - 1 + numVerticesB;
}

// src: PC_PDB_2019 0x1419154f0
unsigned int hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid(const hknpModifierSharedData& sharedData, hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hknpManifoldUtilVertices& manifoldVerticesInMemory, int numVerticesA4, int numVerticesB4, int numVerticesB, const hkSimdFloat32& closestActiveDistance)
{
    unsigned int closestPointisStillClosest = 0;
    int cachedBestQuad0 = manifoldCache->m_bestQuad[0];
    int cachedBestQuad1 = manifoldCache->m_bestQuad[1];
    int cachedBestQuad2 = manifoldCache->m_bestQuad[2];
    int cachedBestQuad3 = manifoldCache->m_bestQuad[3];
    int vI0 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad0);
    int vI1 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad1);
    int vI2 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad2);
    int vI3 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad3);
    int allValid = vI0 & vI1 & vI2 & vI3;
    if (!allValid)
    {
        if (!vI0)
        {
            if (cachedBestQuad0 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad0 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[0] = hkUint8(b);
        }
        if (!vI1)
        {
            if (cachedBestQuad1 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad1 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[1] = hkUint8(b);
        }
        if (!vI2)
        {
            if (cachedBestQuad2 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad2 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[2] = hkUint8(b);
        }
        if (!vI3)
        {
            if (cachedBestQuad3 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad3 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[3] = hkUint8(b);
        }
    }

    hkSimdFloat32 collisionAccuracy = sharedData.m_solverInfo->m_collisionAccuracy;
    hkSimdFloat32 closestManifoldDistance = closestDistanceOf4Points(manifoldVerticesInMemory, cachedBestQuad0, cachedBestQuad1, cachedBestQuad2, cachedBestQuad3);
    closestPointisStillClosest = closestManifoldDistance.isLess(collisionAccuracy + closestActiveDistance);
    return closestPointisStillClosest;
}
}   // namespace ns_hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid

// @f4 0x141915dd0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkVector4UtilImpl_float_setXAtVectorMax {
// hkVector4UtilImpl<float>::setXAtVectorMax
// src: PC_PDB_2019 0x141915dd0 (Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp);
// setSelect, setBroadcast, greater, setPermutation and setMax are inlined.

#define HK_FORCE_INLINE __forceinline

class hkVector4fComparison
{
public:
    __m128 m_mask;
};

class hkVector4f
{
public:
    HK_FORCE_INLINE void setPermutationZWZW(const hkVector4f& v) { m_quad = _mm_movehl_ps(v.m_quad, v.m_quad); }
    template <int I>
    HK_FORCE_INLINE void setBroadcast(const hkVector4f& v) { m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    HK_FORCE_INLINE void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
    HK_FORCE_INLINE hkVector4fComparison greater(const hkVector4f& a) const
    {
        hkVector4fComparison cmp;
        cmp.m_mask = _mm_cmpgt_ps(m_quad, a.m_quad);
        return cmp;
    }
    HK_FORCE_INLINE void setSelect(const hkVector4fComparison& comp, const hkVector4f& trueValue, const hkVector4f& falseValue)
    {
        m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
    }

    __m128 m_quad;
};

class hkIntVector
{
public:
    HK_FORCE_INLINE void setPermutationZWZW(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(3, 2, 3, 2)); }
    template <int I>
    HK_FORCE_INLINE void setBroadcast(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    HK_FORCE_INLINE void setSelect(const hkVector4fComparison& comp, const hkIntVector& trueValue, const hkIntVector& falseValue)
    {
        const __m128i mask = _mm_castps_si128(comp.m_mask);
        m_quad = _mm_or_si128(_mm_and_si128(mask, trueValue.m_quad), _mm_andnot_si128(mask, falseValue.m_quad));
    }

    __m128i m_quad;
};

template <typename FT>
struct hkVector4UtilImpl
{
    static void setXAtVectorMax(const hkVector4f& check, hkIntVector& iVinOut, hkVector4f& v0InOut, hkVector4f& v1InOut);
};

template <>
void hkVector4UtilImpl<float>::setXAtVectorMax(const hkVector4f& check, hkIntVector& iVinOut, hkVector4f& v0InOut, hkVector4f& v1InOut)
{
    // X/Y against Z/W
    hkVector4f checkZW; checkZW.setPermutationZWZW(check);
    const hkVector4fComparison cmpZW = checkZW.greater(check);
    hkVector4f maxXY; maxXY.setMax(checkZW, check);

    hkIntVector iZW; iZW.setPermutationZWZW(iVinOut);
    hkIntVector iXY; iXY.setSelect(cmpZW, iZW, iVinOut);
    hkVector4f v0ZW; v0ZW.setPermutationZWZW(v0InOut);
    hkVector4f v0XY; v0XY.setSelect(cmpZW, v0ZW, v0InOut);
    hkVector4f v1ZW; v1ZW.setPermutationZWZW(v1InOut);
    hkVector4f v1XY; v1XY.setSelect(cmpZW, v1ZW, v1InOut);

    // X against Y
    hkVector4f maxY; maxY.setBroadcast<1>(maxXY);
    const hkVector4fComparison cmpY = maxY.greater(maxXY);

    hkIntVector iY; iY.setBroadcast<1>(iXY);
    iVinOut.setSelect(cmpY, iY, iXY);
    hkVector4f v0Y; v0Y.setBroadcast<1>(v0XY);
    v0InOut.setSelect(cmpY, v0Y, v0XY);
    hkVector4f v1Y; v1Y.setBroadcast<1>(v1XY);
    v1InOut.setSelect(cmpY, v1Y, v1XY);
}
}   // namespace ns_hkVector4UtilImpl_float_setXAtVectorMax
#pragma pop_macro("HK_FORCE_INLINE")
