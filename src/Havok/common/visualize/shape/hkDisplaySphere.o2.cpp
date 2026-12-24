// Functions of Havok/common/visualize/shape/hkDisplaySphere in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419284e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplaySphere_buildIcosahedron {
// src: rebuilt from the listing and PDB layouts; hkDisplaySphere::buildIcosahedron; Triangle::set per Havok 2014 SDK hkGeometry.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayGeometry;
class hkDisplaySphere;
struct hkGeometry;
class hkSphere;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// havok/source/common/base/types/geometry/sphere/hksphere.h:16  (size 0x10)
class hkSphere
{
public:
    hkVector4f m_pos;   // 0x0
};
// havok/source/common/visualize/shape/hkdisplaysphere.h:14  (size 0x90)
class hkDisplaySphere : public hkDisplayGeometry
{
public:
    static void buildIcosahedron(hkGeometry & geomOut, hkSimdFloat32 const & r);   // the target
    hkSphere m_sphere;   // 0x70
    int m_subdivisions;   // 0x80
};
// Havok/common/base/types/geometry/hkgeometry.h:19  (size 0x30)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    // Havok/common/base/types/geometry/hkgeometry.h:35  (size 0x10)
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
        void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};

void hkDisplaySphere::buildIcosahedron(hkGeometry & geomOut, hkSimdFloat32 const & r)
{
    {
        const hkSimdFloat32 cx = hkSimdFloat32::fromFloat(0.525731112119133606f);
        const hkSimdFloat32 x = r * cx;
        const hkSimdFloat32 cz = hkSimdFloat32::fromFloat(0.850650808352039932f);
        const hkSimdFloat32 z = r * cz;
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        int i;

        hkArray<hkVector4f>& v = geomOut.m_vertices;
        v.setSize(12);
        i = 0;
        v[i++].set(-x, zero, z, zero);
        v[i++].set(x, zero, z, zero);
        v[i++].set(-x, zero, -z, zero);
        v[i++].set(x, zero, -z, zero);
        v[i++].set(zero, z, x, zero);
        v[i++].set(zero, z, -x, zero);
        v[i++].set(zero, -z, x, zero);
        v[i++].set(zero, -z, -x, zero);
        v[i++].set(z, x, zero, zero);
        v[i++].set(-z, x, zero, zero);
        v[i++].set(z, -x, zero, zero);
        v[i++].set(-z, -x, zero, zero);

        hkArray<hkGeometry::Triangle>& t = geomOut.m_triangles;
        t.setSize(20);
        i = 0;
        t[i++].set(1, 4, 0);
        t[i++].set(4, 9, 0);
        t[i++].set(4, 5, 9);
        t[i++].set(8, 5, 4);
        t[i++].set(1, 8, 4);
        t[i++].set(1, 10, 8);
        t[i++].set(10, 3, 8);
        t[i++].set(8, 3, 5);
        t[i++].set(3, 2, 5);
        t[i++].set(3, 7, 2);
        t[i++].set(3, 10, 7);
        t[i++].set(10, 6, 7);
        t[i++].set(6, 11, 7);
        t[i++].set(6, 0, 11);
        t[i++].set(6, 1, 0);
        t[i++].set(10, 1, 6);
        t[i++].set(11, 0, 9);
        t[i++].set(2, 11, 9);
        t[i++].set(5, 2, 9);
        t[i++].set(11, 2, 7);
    }
}
}   // namespace ns_hkDisplaySphere_buildIcosahedron
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
