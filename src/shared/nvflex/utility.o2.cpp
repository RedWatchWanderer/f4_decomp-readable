// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x14027a380  shared/nvflex/utility.cpp:1487
#pragma push_macro("g_vectorfConstants")
namespace ns_NVFlex_printHknpShapeInfo {
#define g_vectorfConstants g_vectorfConstants_2


class hkRefCountedProperties;
class hknpShapeSignals;




// src: reasoned name for the relative array of convex support vertices.
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;
    unsigned short m_offset;
};

// src: PC_PDB_2019, convex shape class named in the shape utilities.
class hknpConvexShape : public hknpShape
{
public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
};


namespace NVFlex
{
// src: PC_PDB_2019 0x14027a380
void printHknpShapeInfo(const hknpShape& s)
{
    printf("\nnfaces = %d\n", s.getNumberOfFaces());
    printf("rad = %f\n", s.m_convexRadius);

    hkAabb aabb;
    s.calcAabb(hkTransformf::getIdentity(), aabb);

    const float minX = aabb.m_min.getComponent<0>().getReal();
    const float minY = aabb.m_min.getComponent<1>().getReal();
    const float maxX = aabb.m_max.getComponent<0>().getReal();
    const float maxY = aabb.m_max.getComponent<1>().getReal();
    const float maxZ = aabb.m_max.getComponent<2>().getReal();
    const float minZ = aabb.m_min.getComponent<2>().getReal();
    const float x = maxX - minX;
    const float y = maxY - minY;
    const float minXY = !(x >= y) ? x : y;
    const float z = maxZ - minZ;
    float allMin = !(z >= minXY) ? z : (!(x >= y) ? x : y);
    float allMax = z > (x > y ? x : y) ? z : (x > y ? x : y);
    const float diameter = 2.0f * s.m_convexRadius;
    allMin -= diameter;
    allMax -= diameter;
    printf("min %f\n", allMin);
    printf("max %f\n", allMax);
    printf("max/min %f\n", allMax / allMin);

    if (s.getType() == hknpShapeType::CONVEX)
    {
        const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(s);
        const hkTransformf& transform = hkTransformf::getIdentity();
        hkAabb coreAabb;
        coreAabb.setEmpty();
        const int count = convex.m_vertices.getSize();
        const hkVector4f* vertices = convex.m_vertices.begin();

        for (int i = 0; i < count; i += 4, vertices += 4)
        {
            const hkMatrix3f rotation = transform.getRotation();
            const hkVector4f vertex0 = vertices[0];
            const hkVector4f vertex1 = vertices[1];
            const hkVector4f vertex2 = vertices[2];
            const hkVector4f vertex3 = vertices[3];
            hkVector4f point0, point1, point2, point3;
            point0._setRotatedDir(rotation, vertex0);
            point1._setRotatedDir(rotation, vertex1);
            point2._setRotatedDir(rotation, vertex2);
            point3._setRotatedDir(rotation, vertex3);
            coreAabb.includePoint(point0);
            coreAabb.includePoint(point1);
            coreAabb.includePoint(point2);
            coreAabb.includePoint(point3);
        }

        coreAabb.m_min.add(transform.getTranslation());
        coreAabb.m_max.add(transform.getTranslation());

        printf("\nnVerts = %d\n", count);

        hkVector4f aabbLen;
        coreAabb.getExtents(aabbLen);
        const hkSimdFloat32 minVertexExtent =
            aabbLen.getComponent<0>().isLess(aabbLen.getComponent<1>().isLess(aabbLen.getComponent<2>())
                                                ? aabbLen.getComponent<1>()
                                                : aabbLen.getComponent<2>())
                ? aabbLen.getComponent<0>()
                : (aabbLen.getComponent<1>().isLess(aabbLen.getComponent<2>()) ? aabbLen.getComponent<1>()
                                                                          : aabbLen.getComponent<2>());
        const hkSimdFloat32 maxVertexExtent =
            aabbLen.getComponent<0>().isGreater(aabbLen.getComponent<1>().isGreater(aabbLen.getComponent<2>())
                                                   ? aabbLen.getComponent<1>()
                                                   : aabbLen.getComponent<2>())
                ? aabbLen.getComponent<0>()
                : (aabbLen.getComponent<1>().isGreater(aabbLen.getComponent<2>()) ? aabbLen.getComponent<1>()
                                                                             : aabbLen.getComponent<2>());
        printf("o min %f\n", minVertexExtent.getReal());
        printf("o max %f\n", maxVertexExtent.getReal());
        printf("other min max %f\n", maxVertexExtent.getReal() / minVertexExtent.getReal());
    }
}
}
}   // namespace ns_NVFlex_printHknpShapeInfo
#pragma pop_macro("g_vectorfConstants")
