// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141834030  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1559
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
        MODE_PRESIZE_ARRAYS,
        MODE_COPY_DATA
    };

    static hkResult getGeometryInsideAabb(const hkGeometry& geometryIn, hkGeometry& geometryOut, const hkAabb& aabb,
                                         hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode);
};

// src: PC_PDB_2019 0x141834030
hkResult hkGeometryUtils::getGeometryInsideAabb(const hkGeometry& geometryIn, hkGeometry& geometryOut, const hkAabb& aabb,
                                              hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode)
{
    const int unmappedVertex = -1;
    vertexRemap.clear();
    const hkResult vertexRemapRes = vertexRemap.reserve(geometryIn.m_vertices.getSize());
    if (vertexRemapRes != HK_SUCCESS) {
        return HK_FAILURE;
    }
    vertexRemap.setSize(geometryIn.m_vertices.getSize(), unmappedVertex);

    int numVertices = 0;
    int numTriangles = 0;
    for (int i = 0; i < geometryIn.m_triangles.getSize(); ++i) {
        const hkGeometry::Triangle& triangle = geometryIn.m_triangles[i];
        const hkVector4 verts[3] = {
            geometryIn.m_vertices[triangle.m_indices[0]],
            geometryIn.m_vertices[triangle.m_indices[1]],
            geometryIn.m_vertices[triangle.m_indices[2]],
        };
        hkAabb triangleBounds;
        triangleBounds.setFromTriangle(verts[0], verts[1], verts[2]);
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
            if (mode == MODE_COPY_DATA) {
                geometryOut.m_vertices.pushBack(verts[corner]);
            }
        }
        if (mode == MODE_COPY_DATA) {
            hkGeometry::Triangle& remapped = geometryOut.m_triangles.expandOne();
            remapped.m_indices[0] = vertexRemap[triangle.m_indices[0]];
            remapped.m_indices[1] = vertexRemap[triangle.m_indices[1]];
            remapped.m_indices[2] = vertexRemap[triangle.m_indices[2]];
            remapped.m_material = triangle.m_material;
        }
    }

    if (mode == MODE_PRESIZE_ARRAYS) {
        const hkResult reserveTriangles = geometryOut.m_triangles.reserve(numTriangles);
        if (reserveTriangles != HK_SUCCESS) {
            return HK_FAILURE;
        }
        if (geometryOut.m_vertices.reserve(numVertices) != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
