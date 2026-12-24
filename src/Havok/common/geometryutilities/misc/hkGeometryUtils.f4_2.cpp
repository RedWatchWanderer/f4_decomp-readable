// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418306b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_weldVertices_hkGeometryUtils_2 {
// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:495 + PC_PDB_2019 0x1418306b0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;

// src: Havok 2013.2 Common/Internal/Collide/Sweep/hk1AxisSweep.h + PC_PDB_2019
class hk1AxisSweep
{
public:
    struct AabbInt;
};

// src: Havok 2013.2 Common/Base/Algorithm/Sort/hkRadixSort.h + PC_PDB_2019
class hkRadixSort
{
public:
    struct SortData32;
};

// src: Havok 2013.2 Common/Base/Types/Geometry/hkGeometry.h:18 + PC_PDB_2019
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const; // HK_DECLARE_POD_TYPE()

        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };

    virtual ~hkGeometry();   // slot 0 (+0x0)
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> m_triangles;   // 0x20
};

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.h:18 + PC_PDB_2019
class hkGeometryUtils
{
public:
    static void _weldVertices(struct hkGeometry& meshGeometry, hkReal threshold, hkBool keepVertexOrder, hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut, hkArray<hkVector4>& uniqueVerts, hkArrayBase<hk1AxisSweep::AabbInt>& sweepAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& sortedAabbs);
};

// src: Havok 2013.2 hkGeometryUtils.cpp:257 (anonymous-namespace hkWeldVertices)
void hkWeldVertices_hkGeometryUtils(const hkArray<hkVector4>& vertsIn, hkArray<hkVector4>& uniqueVerts, hkArray<int>& remap, hkArrayBase<hk1AxisSweep::AabbInt>& vertAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& tempAabbs, hkReal tol);
// src: Havok 2013.2 hkGeometryUtils.cpp:326 (anonymous-namespace hkTriangle_isDegenerate)
bool hkTriangle_isDegenerate_hkGeometry_Triangle(const hkGeometry::Triangle& a);

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:495-571
void hkGeometryUtils::_weldVertices(struct hkGeometry& meshGeometry, hkReal threshold, hkBool keepVertexOrder, hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut, hkArray<hkVector4>& uniqueVerts, hkArrayBase<hk1AxisSweep::AabbInt>& sweepAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& sortedAabbs)
{
    const int originalNumVertices = meshGeometry.m_vertices.getSize();
    const int originalNumTriangles = meshGeometry.m_triangles.getSize();

    // Delete any duplicate vertices, building the map from old to new indices
    {
        vertexRemapOut.setSize(originalNumVertices);
        hkWeldVertices_hkGeometryUtils(meshGeometry.m_vertices, uniqueVerts, vertexRemapOut, sweepAabbs, sortData, sortedAabbs, threshold);

        if (keepVertexOrder)
        {
            hkArray<hkVector4> orderedVerts; orderedVerts.reserve(uniqueVerts.getSize());
            hkArray<int> extraMap;
            extraMap.setSize(uniqueVerts.getSize(), -1);

            for (int i = 0; i < vertexRemapOut.getSize(); ++i)
            {
                const int originalIndex = i;
                const int remapedIndex = vertexRemapOut[i];
                int newIndex = extraMap[remapedIndex];
                if (newIndex == -1) // new vert
                {
                    newIndex = orderedVerts.getSize();
                    extraMap[remapedIndex] = newIndex;
                    orderedVerts.pushBack(uniqueVerts[remapedIndex]);
                }
                vertexRemapOut[originalIndex] = newIndex;
            }

            meshGeometry.m_vertices = orderedVerts;
        }
        else
        {
            meshGeometry.m_vertices = uniqueVerts;
        }
    }

    // Remap each triangle's vertex indices
    {
        for (int i = 0; i < originalNumTriangles; ++i)
        {
            hkGeometry::Triangle& triangle = meshGeometry.m_triangles[i];
            triangle.m_a = vertexRemapOut[triangle.m_a];
            triangle.m_b = vertexRemapOut[triangle.m_b];
            triangle.m_c = vertexRemapOut[triangle.m_c];
        }
    }

    triangleRemapOut.setSize(originalNumTriangles);

    // Copy down nondegenerate triangles in place
    {
        hkArray<hkGeometry::Triangle>& triangles = meshGeometry.m_triangles;
        hkGeometry::Triangle* nonDegenerate = triangles.begin();
        for (int i = 0; i < originalNumTriangles; ++i)
        {
            hkGeometry::Triangle* begin = triangles.begin();
            const hkGeometry::Triangle& triangle = begin[i];

            int remappedIndex = -1; // -1 implies the triangle is degenerate

            if (!hkTriangle_isDegenerate_hkGeometry_Triangle(triangle))
            {
                // Copy if not degenerate
                remappedIndex = (int)(nonDegenerate - begin);
                *nonDegenerate++ = triangle;
            }

            triangleRemapOut[i] = remappedIndex;
        }
        triangles.setSize((int)(nonDegenerate - triangles.begin()));
    }
}
}   // namespace ns_hkGeometryUtils_weldVertices_hkGeometryUtils_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418319c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_createCapsuleGeometry {
// src: PC_PDB_2019 0x1418319c0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Common/Base/Types/Geometry/hkGeometry.h (Triangle is declared POD there)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;	// HK_DECLARE_POD_TYPE()

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl createCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal radius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut);
};

// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkVector4f_hkContainerHeapAllocator_swap(hkArray<hkVector4>* self, hkArray<hkVector4>& other);
// src: PC_PDB_2019 (hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(hkArray<hkGeometry::Triangle>* self, hkArray<hkGeometry::Triangle>& other);

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:688
void __cdecl hkGeometryUtils::createCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal radius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut)
{
	const int phiSamples = thetaSamples >> 1;

	hkArray<hkVector4> verts;

	// Create "transform" from start, end.
	hkTransform capsuleToLocal;

	const hkVector4& zAxis = hkVector4::getConstant<HK_QUADREAL_0010>();
	hkVector4 axis;
	axis.setSub(end, start);
	hkSimdReal height = axis.length<3>();
	if (height.isGreaterZero())
	{
		axis.normalize<3>();

		hkSimdReal axisDot; axisDot.setAbs(axis.dot<3>(zAxis));
		if (axisDot < hkSimdReal::fromFloat(1.0f - 1e-5f))
		{
			hkRotation rotation;
			hkVector4& col0 = rotation.getColumn(0);
			hkVector4& col1 = rotation.getColumn(1);
			hkVector4& col2 = rotation.getColumn(2);

			col2 = axis;
			col1.setCross(col2, zAxis);
			col1.normalize<3>();
			col0.setCross(col1, col2);
			capsuleToLocal.setRotation(rotation);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		capsuleToLocal.setIdentity();
	}

	// Now recenter
	{
		hkVector4 toCentre;
		toCentre.setAdd(start, end);
		toCentre.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
		capsuleToLocal.setTranslation(toCentre);
	}

	int i, j;

	hkVector4 vert;

	hkVector4 bottomInGeom; bottomInGeom.setMul(zAxis, -height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
	hkVector4 topInGeom; topInGeom.setNeg<4>(bottomInGeom);
	hkVector4 axisInGeom;
	axisInGeom.setSub(topInGeom, bottomInGeom);
	hkVector4 axisNInGeom = zAxis;
	// Q14: the game reads the 1000 constant from memory at each use (no stack copy); 2013.2 has a by-value hkVector4 normalInGeom
	const hkVector4& normalInGeom = hkVector4::getConstant<HK_QUADREAL_1000>();
	hkVector4 binormalInGeom; binormalInGeom.setMul(hkVector4::getConstant<HK_QUADREAL_0100>(), hkSimdReal::getConstant<HK_QUADREAL_MINUS1>());

	verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

	//
	// GET TOP VERTICES
	//
	const hkSimdReal radiusSr = hkSimdReal::fromFloat(radius);

	vert.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + radiusSr);
	vert._setTransformedPos(capsuleToLocal, vert);
	verts.pushBack(vert);

	const hkSimdReal invPhiSamples = hkSimdReal::fromInt32(phiSamples).reciprocal() * hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>();
	const hkSimdReal invThetaSamples = hkSimdReal::fromInt32(thetaSamples).reciprocal() * hkSimdReal::getConstant<HK_QUADREAL_TWO_PI>();
	for (i = phiSamples - 1; i >= 0; i--)
	{
		hkQuaternion qTop; qTop.setAxisAngle(binormalInGeom, hkSimdReal::fromInt32(i) * invPhiSamples);
		hkVector4 topElevation;
		topElevation._setRotatedDir(qTop, normalInGeom);

		for (j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationTop; rotationTop.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 topDirection;
			topDirection._setRotatedDir(rotationTop, topElevation);

			vert.setAddMul(topInGeom, topDirection, radiusSr);

			vert._setTransformedPos(capsuleToLocal, vert);

			// push back the rest of the vertices
			verts.pushBack(vert);
		}
	}

	//
	// GET MIDDLE VERTICES
	//
	const hkSimdReal invHeightSamples = hkSimdReal::fromInt32(heightSamples).reciprocal();
	for (j = heightSamples - 1; j > 0; j--)
	{
		for (i = 0; i < thetaSamples; i++)
		{
			//
			// Calculate direction vector for this angle
			//
			hkQuaternion q; q.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(i) * invThetaSamples);
			hkVector4 direction;
			direction._setRotatedDir(q, normalInGeom);

			hkVector4 s;
			s.setAddMul(bottomInGeom, axisInGeom, hkSimdReal::fromInt32(j) * invHeightSamples);

			vert.setAddMul(s, direction, radiusSr);

			vert._setTransformedPos(capsuleToLocal, vert);

			verts.pushBack(vert);
		}
	}

	//
	// GET BOTTOM VERTICES
	//
	for (i = 0; i < phiSamples; i++)
	{
		hkQuaternion qBottom; qBottom.setAxisAngle(binormalInGeom, -hkSimdReal::fromInt32(i) * invPhiSamples);
		hkVector4 bottomElevation;
		bottomElevation._setRotatedDir(qBottom, normalInGeom);

		for (j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationBottom; rotationBottom.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 bottomDirection;
			bottomDirection._setRotatedDir(rotationBottom, bottomElevation);

			vert.setAddMul(bottomInGeom, bottomDirection, radiusSr);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	vert.setMul(zAxis, -(height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + radiusSr));
	vert._setTransformedPos(capsuleToLocal, vert);

	// Push back bottom vertex
	verts.pushBack(vert);

	// Transform all the points by m_transform.
	{
		for (int vi = 0; vi < verts.getSize(); ++vi)
		{
			verts[vi]._setTransformedPos(transform, verts[vi]);
		}
	}

	//
	// CONSTRUCT FACE DATA
	//

	// First off, we have thetaSamples worth of faces connected to the top
	hkGeometry::Triangle tr;
	hkArray<hkGeometry::Triangle> tris;
	tr.m_material = -1;

	int currentBaseIndex = 1;
	for (i = 0; i < thetaSamples; i++)
	{
		tr.m_a = 0;
		tr.m_b = currentBaseIndex + i;
		tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);

		tris.pushBack(tr);
	}

	// Next we have phi-1 + height + phi-1 lots of thetaSamples*2 worth of faces connected to the previous row
	for (j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
	{
		for (i = 0; i < thetaSamples; i++)
		{
			tr.m_a = currentBaseIndex + i;
			tr.m_b = currentBaseIndex + thetaSamples + i;
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);

			tris.pushBack(tr);

			tr.m_b = currentBaseIndex + i;
			tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);

			tris.pushBack(tr);
		}
		currentBaseIndex += thetaSamples;
	}

	// Finally, we have thetaSamples worth of faces connected to the bottom
	for (i = 0; i < thetaSamples; i++)
	{
		tr.m_b = currentBaseIndex + i;
		tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
		tr.m_c = currentBaseIndex + thetaSamples;

		tris.pushBack(tr);
	}

	hkArray_hkVector4f_hkContainerHeapAllocator_swap(&geometryOut.m_vertices, verts);
	hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(&geometryOut.m_triangles, tris);
}
}   // namespace ns_hkGeometryUtils_createCapsuleGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141832690
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_createTaperedCapsuleGeometry {
// src: PC_PDB_2019 0x141832690
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Common/Base/Types/Geometry/hkGeometry.h (Triangle is declared POD there)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;	// HK_DECLARE_POD_TYPE()

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl createTaperedCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal startRadius, hkReal endRadius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut);
};

// src: PC_PDB_2019 (hkRotationf::setAxisAngle, bound by address)
extern "C" void hkRotationf_setAxisAngle_hkVector4f_hkSimdFloat32(hkRotation* self, hkVector4Parameter axis, hkSimdRealParameter angle);
// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkVector4f_hkContainerHeapAllocator_swap(hkArray<hkVector4>* self, hkArray<hkVector4>& other);
// src: PC_PDB_2019 (hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(hkArray<hkGeometry::Triangle>* self, hkArray<hkGeometry::Triangle>& other);

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:921
void __cdecl hkGeometryUtils::createTaperedCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal startRadius, hkReal endRadius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut)
{
	hkSimdReal bigRadius, smallRadius;
	hkVector4 big, small;

	if (startRadius > endRadius)
	{
		big = start;
		small = end;
		bigRadius.setFromFloat(startRadius);
		smallRadius.setFromFloat(endRadius);
	}
	else
	{
		big = end;
		small = start;
		bigRadius.setFromFloat(endRadius);
		smallRadius.setFromFloat(startRadius);
	}
	const int phiSamples = thetaSamples >> 1;
	hkArray<hkVector4> verts;

	hkVector4 axis;
	axis.setSub(big, small);
	hkSimdReal height = axis.normalizeWithLength<3>() + hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	const hkVector4& xAxis = hkVector4::getConstant<HK_QUADREAL_1000>();
	const hkVector4& yAxis = hkVector4::getConstant<HK_QUADREAL_0100>();
	const hkVector4& zAxis = hkVector4::getConstant<HK_QUADREAL_0010>();

	// Create "transform" from start, end.
	hkTransform capsuleToLocal;
	{
		if (height > (hkSimdReal::getConstant<HK_QUADREAL_EPS>() + hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
		{
			axis.normalize<3>();

			hkSimdReal axisDot; axisDot.setAbs(axis.dot<3>(zAxis));
			if (axisDot < hkSimdReal::fromFloat(1.0f - 1e-5f))
			{
				hkRotation rotation;
				hkVector4& col0 = rotation.getColumn(0);
				hkVector4& col1 = rotation.getColumn(1);
				hkVector4& col2 = rotation.getColumn(2);

				col2 = axis;
				col1.setCross(col2, zAxis);
				col1.normalize<3>();
				col0.setCross(col1, col2);
				capsuleToLocal.setRotation(rotation);
			}
			else
			{
				if (axis.dot<3>(zAxis).isLessZero())
				{
					// Capsule oriented along -z
					hkRotation rotation;
					hkRotationf_setAxisAngle_hkVector4f_hkSimdFloat32(&rotation, xAxis, hkSimdReal::getConstant<HK_QUADREAL_PI>());
					capsuleToLocal.setRotation(rotation);
				}
				else
				{
					capsuleToLocal.setIdentity();
				}
			}
		}
		else
		{
			capsuleToLocal.setIdentity();
		}

		hkVector4 center;
		center.setAdd(start, end);
		center.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
		capsuleToLocal.setTranslation(center);
	}

	hkVector4 localBig;   localBig.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
	hkVector4 localSmall; localSmall.setNeg<4>(localBig);

	verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

	hkVector4 vert;

	//
	// GET BIG SPHERE VERTICES
	//
	vert.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + bigRadius);
	vert._setTransformedPos(capsuleToLocal, vert);
	verts.pushBack(vert);

	hkSimdReal sinTheta; sinTheta.setClamped((bigRadius - smallRadius) / height, hkSimdReal::getConstant<HK_QUADREAL_MINUS1>(), hkSimdReal::getConstant<HK_QUADREAL_1>());
	hkSimdReal cosTheta = (hkSimdReal::getConstant<HK_QUADREAL_1>() - sinTheta * sinTheta).sqrt();
	// Q14: the game computes asin on the SIMD value (no float round trip through memory); 2013.2 has theta.setFromFloat(hkMath::asin(sinTheta.getReal()))
	hkSimdReal theta = hkVector4Util::aSin(sinTheta);

	hkSimdReal invPhiSamples; invPhiSamples.setReciprocal(hkSimdReal::fromInt32(phiSamples));
	hkSimdReal invThetaSamples; invThetaSamples.setReciprocal(hkSimdReal::fromInt32(thetaSamples)); invThetaSamples.mul(hkSimdReal::getConstant<HK_QUADREAL_TWO_PI>());
	for (int i = phiSamples - 1; i >= 0; i--)
	{
		hkSimdReal frac = hkSimdReal::fromInt32(i) * invPhiSamples;
		hkSimdReal angle = -theta * (hkSimdReal::getConstant<HK_QUADREAL_1>() - frac) + hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>() * frac;

		hkQuaternion qTop; qTop.setAxisAngle(yAxis, -angle);
		hkVector4 topElevation;
		topElevation._setRotatedDir(qTop, xAxis);

		for (int j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationTop; rotationTop.setAxisAngle(zAxis, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 topDirection;
			topDirection._setRotatedDir(rotationTop, topElevation);

			vert.setAddMul(localBig, topDirection, bigRadius);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	//
	// GET CONE VERTICES
	//
	hkSimdReal sMin = -smallRadius * sinTheta;
	hkSimdReal sMax = height - bigRadius * sinTheta;

	hkSimdReal rMin = smallRadius * cosTheta;
	hkSimdReal rMax = bigRadius * cosTheta;

	hkSimdReal invHeightSamples; invHeightSamples.setReciprocal(hkSimdReal::fromInt32(heightSamples));
	for (int j = heightSamples - 1; j > 0; j--)
	{
		for (int i = 0; i < thetaSamples; i++)
		{
			//
			// Calculate direction vector for this angle
			//
			hkQuaternion q; q.setAxisAngle(zAxis, hkSimdReal::fromInt32(i) * invThetaSamples);
			hkVector4 direction;
			direction._setRotatedDir(q, xAxis);

			hkSimdReal axisFrac = hkSimdReal::fromInt32(j) * invHeightSamples;

			hkSimdReal s = (hkSimdReal::getConstant<HK_QUADREAL_1>() - axisFrac) * sMin + axisFrac * sMax;

			hkVector4 coneZ;
			coneZ.setAddMul(localSmall, zAxis, s);

			hkSimdReal rad = (hkSimdReal::getConstant<HK_QUADREAL_1>() - axisFrac) * rMin + axisFrac * rMax;

			vert.setAddMul(coneZ, direction, rad);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	//
	// GET SMALL SPHERE VERTICES
	//
	for (int i = 0; i < phiSamples; i++)
	{
		hkSimdReal frac = hkSimdReal::fromInt32(i) * invPhiSamples;
		hkSimdReal angle = theta * (hkSimdReal::getConstant<HK_QUADREAL_1>() - frac) + hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>() * frac;

		hkQuaternion qBottom; qBottom.setAxisAngle(yAxis, angle);
		hkVector4 bottomElevation;
		bottomElevation._setRotatedDir(qBottom, xAxis);

		for (int j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationBottom; rotationBottom.setAxisAngle(zAxis, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 bottomDirection;
			bottomDirection._setRotatedDir(rotationBottom, bottomElevation);

			vert.setAddMul(localSmall, bottomDirection, smallRadius);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	vert.setMul(zAxis, -(height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + smallRadius));
	vert._setTransformedPos(capsuleToLocal, vert);

	// Push back bottom vertex
	verts.pushBack(vert);

	{
		for (int vi = 0; vi < verts.getSize(); ++vi)
		{
			verts[vi]._setTransformedPos(transform, verts[vi]);
		}
	}
	//
	// CONSTRUCT FACE DATA
	//

	// Num. samples AROUND axis is thetaSamples.
	// First off, we have thetaSamples worth of faces connected to the top
	hkGeometry::Triangle tr;
	hkArray<hkGeometry::Triangle> tris;
	tr.m_material = -1;

	int currentBaseIndex = 1;
	for (int i = 0; i < thetaSamples; i++)
	{
		tr.m_a = 0;
		tr.m_b = currentBaseIndex + i;
		tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);
		tris.pushBack(tr);
	}

	// Next we have phi-1 + height + phi-1 lots of thetaSamples*2 worth of faces connected to the previous row
	for (int j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
	{
		for (int i = 0; i < thetaSamples; i++)
		{
			tr.m_a = currentBaseIndex + i;
			tr.m_b = currentBaseIndex + thetaSamples + i;
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);
			tris.pushBack(tr);

			tr.m_b = currentBaseIndex + i;
			tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);
			tris.pushBack(tr);
		}
		currentBaseIndex += thetaSamples;
	}

	// Finally, we have thetaSamples worth of faces connected to the bottom
	for (int i = 0; i < thetaSamples; i++)
	{
		tr.m_b = currentBaseIndex + i;
		tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
		tr.m_c = currentBaseIndex + thetaSamples;
		tris.pushBack(tr);
	}

	hkArray_hkVector4f_hkContainerHeapAllocator_swap(&geometryOut.m_vertices, verts);
	hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(&geometryOut.m_triangles, tris);
}
}   // namespace ns_hkGeometryUtils_createTaperedCapsuleGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
