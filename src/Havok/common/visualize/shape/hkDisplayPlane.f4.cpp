// Functions of Havok/common/visualize/shape/hkDisplayPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aaa830
namespace ns_hkDisplayPlane_getWireframeGeometry {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    hkGeometry() {}
};

class hkGeometryUtils {
public:
    static void createPlaneGeometry(const hkVector4f& normal, const hkVector4f& center, const hkVector4f& perpToNormal, const hkVector4f& extent, hkGeometry& geomOut);
};

class hkDisplayPlane : public hkReferencedObject {
public:
    char pad[0x60];
    hkVector4f m_normal;
    hkVector4f m_perpToNormal;
    hkVector4f m_center;
    hkVector4f m_extent;

    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

void hkDisplayPlane::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) {
    lines._setSize(a, 12);
    hkGeometry geom;
    hkGeometryUtils::createPlaneGeometry(m_normal, m_center, m_perpToNormal, m_extent, geom);
    lines[0] = geom.m_vertices[0];
    lines[1] = geom.m_vertices[1];
    lines[2] = geom.m_vertices[1];
    lines[3] = geom.m_vertices[2];
    lines[4] = geom.m_vertices[2];
    lines[5] = geom.m_vertices[3];
    lines[6] = geom.m_vertices[3];
    lines[7] = geom.m_vertices[0];
    lines[8] = geom.m_vertices[0];
    lines[9] = geom.m_vertices[2];
    lines[10] = geom.m_vertices[1];
    lines[11] = geom.m_vertices[3];
}
}   // namespace ns_hkDisplayPlane_getWireframeGeometry
