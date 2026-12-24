// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141834030
namespace ns_hkGeometryUtils_getGeometryInsideAabb_hkArray {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_indices[3];
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    enum GetGeometryInsideAabbMode
    {
        RESERVE_OUTPUT,
        WRITE_OUTPUT
    };

    static hkResult getGeometryInsideAabb(const hkGeometry& input, hkGeometry& output, const hkAabb& aabb,
                                         hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode);
};

// src: PC_PDB_2019 0x141834030
hkResult hkGeometryUtils::getGeometryInsideAabb(const hkGeometry& input, hkGeometry& output, const hkAabb& aabb,
                                              hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode)
{
    const int unmappedVertex = -1;
    vertexRemap.clear();
    const hkResult reserveRemap = vertexRemap.reserve(input.m_vertices.getSize());
    if (reserveRemap != HK_SUCCESS) {
        return HK_FAILURE;
    }
    vertexRemap.setSize(input.m_vertices.getSize(), unmappedVertex);

    int numVertices = 0;
    int numTriangles = 0;
    for (int i = 0; i < input.m_triangles.getSize(); ++i) {
        const hkGeometry::Triangle& triangle = input.m_triangles[i];
        const hkVector4 vertices[3] = {
            input.m_vertices[triangle.m_indices[0]],
            input.m_vertices[triangle.m_indices[1]],
            input.m_vertices[triangle.m_indices[2]],
        };
        hkAabb triangleBounds;
        triangleBounds.setFromTriangle(vertices[0], vertices[1], vertices[2]);
        if (!triangleBounds.overlaps(aabb)) {
            continue;
        }

        ++numTriangles;
        for (int corner = 0; corner < 3; ++corner) {
            const int index = triangle.m_indices[corner];
            if (vertexRemap[index] != unmappedVertex) {
                continue;
            }
            vertexRemap[index] = numVertices;
            ++numVertices;
            if (mode == WRITE_OUTPUT) {
                output.m_vertices.pushBack(vertices[corner]);
            }
        }
        if (mode == WRITE_OUTPUT) {
            hkGeometry::Triangle& remapped = output.m_triangles.expandOne();
            remapped.m_indices[0] = vertexRemap[triangle.m_indices[0]];
            remapped.m_indices[1] = vertexRemap[triangle.m_indices[1]];
            remapped.m_indices[2] = vertexRemap[triangle.m_indices[2]];
            remapped.m_material = triangle.m_material;
        }
    }

    if (mode == RESERVE_OUTPUT) {
        const hkResult reserveTriangles = output.m_triangles.reserve(numTriangles);
        if (reserveTriangles != HK_SUCCESS) {
            return HK_FAILURE;
        }
        if (output.m_vertices.reserve(numVertices) != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkGeometryUtils_getGeometryInsideAabb_hkArray
