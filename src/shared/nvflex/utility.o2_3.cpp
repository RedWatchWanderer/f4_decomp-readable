// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"

// @f4 0x140280010  Havok/physics/physics/collide/shape/convex/hknpConvexShape.inl:106
namespace ns_hknpConvexShape_calcAabbNoRadius {
class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    hkUint16 getSize() const { return m_size; }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};


class hknpConvexShape : public hknpShape
{
public:
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const;

private:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x140280010
void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabb aabb;
    aabb.setEmpty();
    const hkVector4f* verts = m_vertices.begin();
    const int numVertices = m_vertices.getSize();
    for (int i = 0; i < numVertices; i += 4)
    {
        const hkVector4f col0 = transform.getRotation().getColumn<0>();
        const hkVector4f col1 = transform.getRotation().getColumn<1>();
        const hkVector4f col2 = transform.getRotation().getColumn<2>();
        const hkVector4f p0 = verts[0];
        const hkVector4f p1 = verts[1];
        const hkVector4f p2 = verts[2];
        const hkVector4f p3 = verts[3];
        verts += 4;

        hkVector4f v0;
        v0.setMul(p0.getComponent<0>(), col0);
        v0.addMul(p0.getComponent<1>(), col1);
        v0.addMul(p0.getComponent<2>(), col2);
        hkVector4f v1;
        v1.setMul(p1.getComponent<0>(), col0);
        v1.addMul(p1.getComponent<1>(), col1);
        v1.addMul(p1.getComponent<2>(), col2);
        hkVector4f v2;
        v2.setMul(p2.getComponent<0>(), col0);
        v2.addMul(p2.getComponent<1>(), col1);
        v2.addMul(p2.getComponent<2>(), col2);
        hkVector4f v3;
        v3.setMul(p3.getComponent<0>(), col0);
        v3.addMul(p3.getComponent<1>(), col1);
        v3.addMul(p3.getComponent<2>(), col2);
        aabb.includePoint(v0);
        aabb.includePoint(v1);
        aabb.includePoint(v2);
        aabb.includePoint(v3);
    }
    const hkVector4f offset = transform.getTranslation();
    aabbOut.m_min.setAdd(aabb.m_min, offset);
    aabbOut.m_max.setAdd(aabb.m_max, offset);
}
}   // namespace ns_hknpConvexShape_calcAabbNoRadius
