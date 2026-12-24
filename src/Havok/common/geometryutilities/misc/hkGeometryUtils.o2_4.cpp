// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14182f9b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_createGrid {
// src: rebuilt from the listing and PDB layouts (hkGeometryUtils.cpp is not in the SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;
class hkGeometryUtils
{
public:
    struct GridInput;
    struct GridInput
    {
        int m_numVertsX;   // 0x0
        int m_numVertsY;   // 0x4
        hkVector4f m_origin;   // 0x10
        hkVector4f m_stepX;   // 0x20
        hkVector4f m_stepY;   // 0x30
    };
    static void createGrid(hkGeometryUtils::GridInput const & input, hkGeometry * out, int defaultMaterial);   // the target
};
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};


void hkGeometryUtils::createGrid(const hkGeometryUtils::GridInput& input, hkGeometry* out, int defaultMaterial)
{
    hkVector4f posX = input.m_origin;
    const int baseVertex = out->m_vertices.getSize();
    out->m_vertices.reserve(baseVertex + input.m_numVertsX * input.m_numVertsY);
    out->m_triangles.reserve(out->m_triangles.getSize() + 2 * (input.m_numVertsY - 1) * (input.m_numVertsX - 1));

    for (int x = 0; x < input.m_numVertsX; x++)
    {
        hkVector4f pos = posX;
        for (int y = 0; y < input.m_numVertsY; y++)
        {
            *out->m_vertices.expandByUnchecked(1) = pos;
            if (x > 0 && y > 0)
            {
                const int numY = input.m_numVertsY;
                const int idx = baseVertex + x * numY + y;
                hkGeometry::Triangle* t0 = out->m_triangles.expandByUnchecked(1);
                t0->m_material = defaultMaterial; t0->m_a = idx; t0->m_b = idx - 1;
                const int prev = idx - numY;
                t0->m_c = prev - 1;
                hkGeometry::Triangle* t1 = out->m_triangles.expandByUnchecked(1);
                t1->m_a = prev - 1; t1->m_b = prev; t1->m_c = idx; t1->m_material = defaultMaterial;
            }
            pos.add(input.m_stepY);
        }
        posX.add(input.m_stepX);
    }
}
}   // namespace ns_hkGeometryUtils_createGrid
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418352c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkWeldVertices {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkRadixSort
{
public:
    struct SortData32;
};
class hk1AxisSweep
{
public:
    // src: reasoned (Havok hk1AxisSweep: sweep key at +0xC after the min bounds; copy is two inline quads)
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[3];
        hkUint32 m_key;
        hkUint32 m_max[3];
        hkUint32 m_padding;
        void set(const hkAabb& aabb, int key);
        void operator=(const AabbInt& other) { hkString::memCpy16NonEmpty(this, &other, 2); }
    };
    static void sortAabbs(AabbInt* aabbs, int count, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<AabbInt>& tempAabbs);
};
namespace
{
// src: PC_PDB_2019 0x1418352c0
void hkWeldVertices(const hkArray<hkVector4f>& vertsIn, hkArray<hkVector4f>& uniqueVerts,
    hkArray<int>& remap, hkArrayBase<hk1AxisSweep::AabbInt>& vertAabbs,
    hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& tempAabbs, float tol)
{
    const int count = vertsIn.getSize();
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(tol);
    remap.setSize(count);
    hkVector4f halfTolerance;
    halfTolerance.setAll(tolerance);
    halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    vertAabbs.setSizeUnchecked(count + 4);
    for (int i = 0; i < count; ++i)
    {
        hkAabb aabb;
        aabb.m_min.setSub(vertsIn[i], halfTolerance);
        aabb.m_max.setAdd(vertsIn[i], halfTolerance);
        vertAabbs[i].set(aabb, i);
    }
    hk1AxisSweep::AabbInt terminator;
    // Only the leading bound is inspected on an end marker.
    terminator.m_min[0] = ~0u;
    hk1AxisSweep::AabbInt* end = vertAabbs.begin() + count;
    end[0] = terminator;
    end[1] = terminator;
    end[2] = terminator;
    end[3] = terminator;
    hk1AxisSweep::sortAabbs(vertAabbs.begin(), count, sortData, tempAabbs);
    const hkSimdFloat32 toleranceSquared = tolerance * tolerance;
    for (int i = 0; i < count; ++i)
    {
        const hkUint32 root = vertAabbs[i].m_key;
        if (root != hkUint32(-1))
        {
            const hkVector4f& vertex = vertsIn[root];
            remap[root] = uniqueVerts.getSize();
            uniqueVerts.pushBack(vertex);
            for (int j = i + 1; j < count; ++j)
            {
                if (vertAabbs[j].m_min[0] > vertAabbs[i].m_max[0])
                    break;
                const hkUint32 other = vertAabbs[j].m_key;
                if (other != hkUint32(-1))
                {
                    hkVector4f delta;
                    delta.setSub(vertex, vertsIn[other]);
                    if (delta.lengthSquared<3>().isLessEqual(toleranceSquared))
                    {
                        remap[other] = remap[root];
                        vertAabbs[j].m_key = hkUint32(-1);
                    }
                }
            }
        }
    }
}
}
}   // namespace ns_hkWeldVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
