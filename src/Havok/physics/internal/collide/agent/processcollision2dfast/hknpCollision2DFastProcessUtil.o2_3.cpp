// Functions of Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141913110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_computeMinMax4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// @f4-second-body 0x1419134d0
inline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeA, const hk4xVector2f& edgeB,
	const hk4xVector2f& edgeBNormalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distA)
{
	hk4xVector2f delta; delta.setSub(vertsB, vertsA);
	hkVector4f num; hk4xVector2f::dotPerpendicular(delta, edgeA, num);
	hk4xVector2f::dotPerpendicular(delta, edgeBNormalized, distA);
	hkVector4f den; hk4xVector2f::dotPerpendicular(edgeA, edgeB, den);
	hkVector4fComparison denIsZero = den.equalZero();
	hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
	invDen.setSelect(denIsZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
	hkVector4f fraction; fraction.setMul(invDen, num);
	hkVector4fComparison negative = den.lessZero();
	mins = fraction;
	mins.zeroIfTrue(negative);
	maxs.setSelect(negative, fraction, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// src: PC_PDB_2019 0x141913110
void computeMinMax4(const hk4xVector2f& verticesA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeDirectionsA4,
	const hk4xVector2f& edgeDirectionsB4, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
	hkVector4f edgeBLen2; hk4xVector2f::dot(edgeDirectionsB4, edgeDirectionsB4, edgeBLen2);
	hkVector4f invEdgeBLen; invEdgeBLen.setSqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgeBLen2);
	hk4xVector2f edgeDirectionsB4Normalized; edgeDirectionsB4Normalized.setMul(edgeDirectionsB4, invEdgeBLen);

	hk4xVector2f vertsAPerm = verticesA;
	hk4xVector2f edgesAPerm = edgeDirectionsA4;
	computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, minFractions, maxFractions, minDistA);
	minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);

	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
}
}   // namespace ns_computeMinMax4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141914f40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_findBestQuad {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141914f40
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 0x141914f40
struct hknpManifoldCollisionCache
{
    std::aligned_storage<80, 16>::type m_manifoldData; // src: opaque base layout
};

// src: PC_PDB_2019 0x141914f40
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache
{
    hkPackedUnitVector<3> m_normal;
    unsigned short m_faceIndices;
    unsigned char m_bestQuad[4];
    unsigned char m_angularTim;
    unsigned char m_angularTimPadding;
    unsigned char m_startPointIndex;
    unsigned short m_contactCacheLinearTim;
};

// src: PC_PDB_2019 0x141914f40
int findBestQuad(unsigned char* __restrict selectedVertices, int numSelectedVertices,
    int* __restrict selectedMaskInOut, int closestPoint, const hkSimdFloat32& collisionAccuracy,
    const hkcdVertex* __restrict vertices, int numVertices, const hkSimdFloat32* __restrict distances,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hkVector4f& planeA,
    const hkTransformf& transformA)
{
    const int startPointIndex = selectedVertices[closestPoint];
    const int prevStartPointIndex = manifoldCache->m_startPointIndex;
    int prevSelectedMask;
    memcpy(&prevSelectedMask, manifoldCache->m_bestQuad, sizeof(prevSelectedMask));
    if (prevStartPointIndex != 0xff && (*selectedMaskInOut & prevSelectedMask) == prevSelectedMask)
    {
        hkSimdFloat32 distance;
        distance.setAdd(distances[startPointIndex], collisionAccuracy);
        if (distances[prevStartPointIndex].isLess(distance))
        {
            *selectedMaskInOut = prevSelectedMask;
            int indexMask = 1;
            int index = 0;
            for (int i = 0; i < 4; ++index, indexMask <<= 1)
            {
                if (prevSelectedMask & indexMask)
                {
                    selectedVertices[i++] = static_cast<unsigned char>(index);
                }
            }
            return prevStartPointIndex;
        }
    }

    hkMath::swap(selectedVertices[0], selectedVertices[closestPoint]);
    const hkVector4f p0 = vertices[startPointIndex];
    int furthestPoint = -1;
    hkSimdFloat32 maxDist = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 1; i < numSelectedVertices; ++i)
    {
        hkVector4f diff;
        diff.setSub(vertices[selectedVertices[i]], p0);
        const hkSimdFloat32 distance = diff.lengthSquared<3>();
        if (distance.isGreater(maxDist))
        {
            maxDist = distance;
            furthestPoint = i;
        }
    }

    // Q14: Initialize the extrema before swapping in the farthest vertex.
    int minIndex = -1;
    int maxIndex = -1;
    hkMath::swap(selectedVertices[1], selectedVertices[furthestPoint]);
    const hkSimdFloat32 minDistance = distances[startPointIndex];
    // Q14: Read the tangent vertex index into a separate byte temporary.
    unsigned char tangentPoint;
    memcpy(&tangentPoint, selectedVertices + 1, sizeof(tangentPoint));
    hkVector4f diff;
    diff.setSub(vertices[tangentPoint], p0);
    hkVector4f tangent;
    tangent.setCross(diff, planeA);

    hkSimdFloat32 minValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 2; i < numSelectedVertices; ++i)
    {
        const int index = selectedVertices[i];
        hkVector4f p0pi;
        p0pi.setSub(vertices[index], p0);
        const hkSimdFloat32 tangentDot = p0pi.dot<3>(tangent);
        const hkSimdFloat32 value = tangentDot / (distances[index] - minDistance + collisionAccuracy);
        if (value.isLess(minValue))
        {
            minValue = value;
            minIndex = index;
        }
        if (value.isGreater(maxValue))
        {
            maxValue = value;
            maxIndex = index;
        }
    }

    selectedVertices[2] = static_cast<unsigned char>(minIndex);
    selectedVertices[3] = static_cast<unsigned char>(maxIndex);
    *selectedMaskInOut = (1 << selectedVertices[0]) | (1 << selectedVertices[3]) |
        (1 << selectedVertices[2]) | (1 << selectedVertices[1]);
    return startPointIndex;
}
}   // namespace ns_findBestQuad
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
