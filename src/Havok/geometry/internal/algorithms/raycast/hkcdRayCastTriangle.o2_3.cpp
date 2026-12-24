// Functions of Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417b9c00
namespace ns_hkFourTransposedPointsf_setCross {
class hkFourTransposedPointsf
{
public:
    void setCross(const hkVector4f& n, const hkFourTransposedPointsf& v);

private:
    hkVector4f m_vertices[3];
};

// src: PC_PDB_2019 0x1417b9c00
void hkFourTransposedPointsf::setCross(const hkVector4f& n, const hkFourTransposedPointsf& v)
{
    const hkSimdFloat32 nx = n.getComponent<0>();
    const hkSimdFloat32 ny = n.getComponent<1>();
    const hkSimdFloat32 nz = n.getComponent<2>();

    // Each lane represents a separate cross product with n.
    hkVector4f x;
    hkVector4f y;
    hkVector4f z;
    x.setMul(v.m_vertices[2], ny);
    x.subMul(v.m_vertices[1], nz);
    y.setMul(v.m_vertices[0], nz);
    y.subMul(v.m_vertices[2], nx);
    z.setMul(v.m_vertices[1], nx);
    z.subMul(v.m_vertices[0], ny);

    m_vertices[0] = x;
    m_vertices[1] = y;
    m_vertices[2] = z;
}
}   // namespace ns_hkFourTransposedPointsf_setCross
