// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141812af0
namespace ns_hkgpConvexHull_buildFromPlanes_hkVector4f_int_hkVector4f_hkgpConvexHull_BuildConfig {
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull
{
public:
    struct BuildConfig;

    int buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config);
    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane, const BuildConfig& config);
};

extern const hkQuadFloat32 g_vectorfConstants_35_m128_f32_0; // Replicated float epsilon for plane tests.

// src: PC_PDB_2019 0x141812af0
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane,
                                   const BuildConfig& config)
{
    hkSimdFloat32 zero;
    zero.setZero();
    hkVector4f offsets;
    offsets.setZero();
    hkArray<hkVector4f> vertices;
    vertices.reserve(3 * numPlanes);

    for (int first = 0; first < numPlanes; ++first) {
        offsets.setComponent<0>(zero - planes[first].getComponent<3>());
        for (int second = first + 1; second < numPlanes; ++second) {
            offsets.setComponent<1>(zero - planes[second].getComponent<3>());
            hkMatrix3f normals;
            normals.setRows(planes[first], planes[second], plane);
            offsets.setComponent<2>(zero - plane.getComponent<3>());
            if (normals.invert(FLT_EPSILON) != HK_SUCCESS)
                continue;

            const hkSimdFloat32 tolerance = hkSimdFloat32::convert(g_vectorfConstants_35_m128_f32_0);
            hkVector4f intersection;
            intersection.setMul3(normals, offsets);
            bool inside = true;
            for (int test = 0; test < numPlanes; ++test) {
                if (test == first || test == second)
                    continue;
                if (planes[test].dot4xyz1(intersection).isGreater(tolerance)) {
                    inside = false;
                    break;
                }
            }
            if (inside)
                vertices.pushBack(intersection);
        }
    }

    int dimension;
    if (vertices.getSize() >= 3) {
        hkStridedVertices strided;
        strided.m_vertices = reinterpret_cast<const hkReal*>(vertices.begin());
        strided.m_numVertices = vertices.getSize();
        strided.m_striding = sizeof(hkVector4f);
        dimension = buildPlanar(strided, plane, config);
    } else {
        dimension = -1;
    }
    return dimension;
}
}   // namespace ns_hkgpConvexHull_buildFromPlanes_hkVector4f_int_hkVector4f_hkgpConvexHull_BuildConfig

// @f4 0x141819bb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_getSupportingVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct VertexNode {
    VertexNode* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct Inner {
    char pad[0x30];
    VertexNode* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;
};

struct Obj {
    char pad[0x10];
    Inner* m_inner;

    void hkgpConvexHull_getSupportingVertex(const hkVector4f& dir, hkVector4f& out);
};

void Obj::hkgpConvexHull_getSupportingVertex(const hkVector4f& dir, hkVector4f& out) {
    Inner* inner = m_inner;
    if (inner->m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(inner->m_numVerts);
        for (VertexNode* n = inner->m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, inner->m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(inner->m_transposed, dir, out);
}
}   // namespace ns_hkgpConvexHull_getSupportingVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14181b350
namespace ns_hkgpConvexHull_generateGeometry {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE,
        INTERNAL
    };

    struct HullVertex
    {
        HullVertex* m_next;
        HullVertex* m_previous;
        hkVector4 m_source;
        int m_position[3];
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        HullVertex* m_vertices[3];
    };

    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const;

private:
    __forceinline hkVector4 getPosition(const HullVertex* vertex) const;

    hkgpConvexHullImpl* m_impl;
};

struct hkgpConvexHullImpl
{
    char m_beforeVertices[0x30];
    hkgpConvexHull::HullVertex* m_firstVertex;
    int m_numVertices;
    char m_beforeTriangles[0x0c];
    hkgpConvexHull::Triangle* m_firstTriangle;
    int m_numTriangles;
    char m_beforeDomain[0xbc];
    hkVector4 m_domainOrigin;
    hkVector4 m_domainScale;
    hkVector4 m_inverseDomainScale;
    char m_beforeDimension[0xa0];
    int m_dimension;
};

__forceinline hkVector4 hkgpConvexHull::getPosition(const HullVertex* vertex) const
{
    hkIntVector quantized;
    quantized.set(vertex->m_position[0], vertex->m_position[1], vertex->m_position[2], 0);
    hkVector4 position;
    quantized.convertS32ToF32(position);
    position.zeroComponent<3>();
    position.setAddMul(m_impl->m_domainOrigin, position, m_impl->m_inverseDomainScale);
    return position;
}

// src: PC_PDB_2019 0x14181b350
void hkgpConvexHull::generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const
{
    const bool useSource = inputs == SOURCE;
    switch (m_impl->m_dimension) {
    case 3: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkPointerMap<const HullVertex*, int> vertexIndices;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy(m_impl->m_numTriangles);
        vertexIndices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            vertexIndices.insert(vertex, firstVertex + vertexIndices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        for (const Triangle* face = m_impl->m_firstTriangle; face; face = face->m_next) {
            triangles->m_a = vertexIndices.getWithDefault(face->m_vertices[0], -1);
            triangles->m_b = vertexIndices.getWithDefault(face->m_vertices[1], -1);
            triangles->m_c = vertexIndices.getWithDefault(face->m_vertices[2], -1);
            triangles->m_material = material;
            ++triangles;
        }
        break;
    }
    case 2: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkArray<int> vertexIndices;
        const int sides = planarTwoSided ? 2 : 1;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy((m_impl->m_numVertices - 2) * sides);
        vertexIndices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            vertexIndices.pushBackUnchecked(firstVertex + vertexIndices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        const int triangleCount = vertexIndices.getSize() - 1;
        for (int i = 1; i < triangleCount; ++i) {
            triangles->m_a = vertexIndices[0];
            triangles->m_b = vertexIndices[i];
            triangles->m_c = vertexIndices[i + 1];
            triangles->m_material = material;
            ++triangles;

            if (planarTwoSided) {
                triangles->m_a = vertexIndices[0];
                triangles->m_b = vertexIndices[i + 1];
                triangles->m_c = vertexIndices[i];
                triangles->m_material = material;
                ++triangles;
            }
        }
        break;
    }
    }
}
}   // namespace ns_hkgpConvexHull_generateGeometry
