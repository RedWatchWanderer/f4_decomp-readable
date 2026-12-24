// Functions of Havok/common/base/math/matrix/hkMatrix4d in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a7dd80
namespace ns_hkMatrix4d_get4x4RowMajor_float {
// src: PC_PDB_2019 0x141a7dd80
void get4x4RowMajor(const hkMatrix4d* self, hkFloat32* __restrict values)
{
    hkVector4d row0, row1, row2, row3;
    self->getRows(row0, row1, row2, row3);
    row0.store<4>(values + 0);
    row1.store<4>(values + 4);
    row2.store<4>(values + 8);
    row3.store<4>(values + 12);
}
}   // namespace ns_hkMatrix4d_get4x4RowMajor_float

// @f4 0x141a7de50
namespace ns_hkMatrix4d_get4x4RowMajor_double {
// src: PC_PDB_2019 0x141a7de50
void get4x4RowMajor(const hkMatrix4d* self, hkDouble64* __restrict values)
{
    hkVector4d row0, row1, row2, row3;
    self->getRows(row0, row1, row2, row3);
    row0.store<4>(values + 0);
    row1.store<4>(values + 4);
    row2.store<4>(values + 8);
    row3.store<4>(values + 12);
}
}   // namespace ns_hkMatrix4d_get4x4RowMajor_double

// @f4 0x141a7df10
namespace ns_hkMatrix4d_set4x4RowMajor_float {
// src: PC_PDB_2019 0x141a7df10
void set4x4RowMajor(hkMatrix4d* self, const hkFloat32* values)
{
    hkVector4d r0, r1, r2, r3;
    r0.load<4>(values);
    r1.load<4>(values + 4);
    r2.load<4>(values + 8);
    r3.load<4>(values + 12);
    __m128d xy = r1.m_quad.xy;
    r1.m_quad.xy = _mm_unpackhi_pd(r0.m_quad.xy, r1.m_quad.xy);
    r0.m_quad.xy = _mm_unpacklo_pd(r0.m_quad.xy, xy);
    __m128d zw = r3.m_quad.zw;
    r3.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.zw, r3.m_quad.zw);
    r2.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.zw, zw);
    xy = r0.m_quad.zw;
    zw = r1.m_quad.zw;
    r0.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.xy, r3.m_quad.xy);
    r1.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.xy, r3.m_quad.xy);
    r2.m_quad.xy = _mm_unpacklo_pd(xy, zw);
    r3.m_quad.xy = _mm_unpackhi_pd(xy, zw);
    self->setCols(r0, r1, r2, r3);
}
}   // namespace ns_hkMatrix4d_set4x4RowMajor_float

// @f4 0x141a7dfe0
namespace ns_hkMatrix4d_set4x4RowMajor_double {
// src: PC_PDB_2019 0x141a7dfe0
void set4x4RowMajor(hkMatrix4d* self, const hkDouble64* values)
{
    hkVector4d r0, r1, r2, r3;
    r0.load<4>(values);
    r1.load<4>(values + 4);
    r2.load<4>(values + 8);
    r3.load<4>(values + 12);
    __m128d xy = r1.m_quad.xy;
    r1.m_quad.xy = _mm_unpackhi_pd(r0.m_quad.xy, r1.m_quad.xy);
    r0.m_quad.xy = _mm_unpacklo_pd(r0.m_quad.xy, xy);
    __m128d zw = r3.m_quad.zw;
    r3.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.zw, r3.m_quad.zw);
    r2.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.zw, zw);
    xy = r0.m_quad.zw;
    zw = r1.m_quad.zw;
    r0.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.xy, r3.m_quad.xy);
    r1.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.xy, r3.m_quad.xy);
    r2.m_quad.xy = _mm_unpacklo_pd(xy, zw);
    r3.m_quad.xy = _mm_unpackhi_pd(xy, zw);
    self->setCols(r0, r1, r2, r3);
}
}   // namespace ns_hkMatrix4d_set4x4RowMajor_double
