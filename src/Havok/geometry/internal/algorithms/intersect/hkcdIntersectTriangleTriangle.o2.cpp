// Functions of Havok/geometry/internal/algorithms/intersect/hkcdIntersectTriangleTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1419ed280
namespace ns_hkcdInterval4_ctor {
// 295 bytes. Real name (PC_PDB_2019): hkcdInterval4::hkcdInterval4
// src: PC_PDB_2019 0x1419ed280
class hkcdInterval4
{
public:
	hkcdInterval4(const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3, const hkVector4f* verts);

	hkVector4f m_min;
	hkVector4f m_max;
};

hkcdInterval4::hkcdInterval4(const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3, const hkVector4f* verts)
{
	hkVector4f tmp0;
	hkVector4f tmp1;
	hkVector4f tmp2;
	hkVector4fUtil::dot3_1vs4(verts[0], d0, d1, d2, d3, tmp0);
	hkVector4fUtil::dot3_1vs4(verts[1], d0, d1, d2, d3, tmp1);
	hkVector4fUtil::dot3_1vs4(verts[2], d0, d1, d2, d3, tmp2);
	m_min.setMin(tmp0, tmp1);
	m_min.setMin(m_min, tmp2);
	m_max.setMax(tmp0, tmp1);
	m_max.setMax(m_max, tmp2);
}
}   // namespace ns_hkcdInterval4_ctor
