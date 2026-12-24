// Functions of Havok/common/base/math/matrix/hkMatrix3d in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141ab4370
namespace ns_hkMatrix3d_getRows {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
    void getRows(hkVector4d& r0, hkVector4d& r1, hkVector4d& r2) const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

// The rows are the transposed columns; their w components are zero.
// src: PC_PDB_2019 0x141ab4370
void hkMatrix3d::getRows(hkVector4d& r0, hkVector4d& r1, hkVector4d& r2) const
{
    hkVector4d c0 = m_col0;
    hkVector4d c1 = m_col1;
    hkVector4d c2 = m_col2;
    const __m128d zero = _mm_setzero_pd();
    hkVector4d t0;
    hkVector4d t1;
    hkVector4d t2;
    t1.m_quad.xy = _mm_unpackhi_pd(c0.m_quad.xy, c1.m_quad.xy);
    t0.m_quad.xy = _mm_unpacklo_pd(c0.m_quad.xy, c1.m_quad.xy);
    t2.m_quad.xy = _mm_unpacklo_pd(c0.m_quad.zw, c1.m_quad.zw);
    t0.m_quad.zw = _mm_unpacklo_pd(c2.m_quad.xy, zero);
    t1.m_quad.zw = _mm_unpackhi_pd(c2.m_quad.xy, zero);
    t2.m_quad.zw = _mm_unpacklo_pd(c2.m_quad.zw, zero);
    r0 = t0;
    r1 = t1;
    r2 = t2;
}
}   // namespace ns_hkMatrix3d_getRows

// @f4 0x141ab4520
namespace ns_hkVector4UtilImpl_double_rotatePoints {
struct __declspec(align(32)) hkVector4d {
    __m128d xy;
    __m128d zw;
};

struct hkMatrix3d {
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

template <typename T>
struct hkVector4UtilImpl {
    static void rotatePoints(const hkMatrix3d& matrix, const hkVector4d* vectorsIn, int numVectors, hkVector4d* vectorsOut);
};

// src: PC_PDB_2019 0x141ab4520
template <>
void hkVector4UtilImpl<double>::rotatePoints(const hkMatrix3d& matrix, const hkVector4d* vectorsIn, int numVectors, hkVector4d* vectorsOut) {
    hkVector4d c0 = matrix.m_col0;
    hkVector4d c1 = matrix.m_col1;
    hkVector4d c2 = matrix.m_col2;
    int i = numVectors - 1;
    do {
        const hkVector4d& v = vectorsIn[i];
        __m128d vx = _mm_unpacklo_pd(v.xy, v.xy);
        __m128d vy = _mm_unpackhi_pd(v.xy, v.xy);
        __m128d vz = _mm_unpacklo_pd(v.zw, v.zw);
        vectorsOut[i].xy = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c1.xy, vy), _mm_mul_pd(c0.xy, vx)), _mm_mul_pd(c2.xy, vz));
        vectorsOut[i].zw = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c1.zw, vy), _mm_mul_pd(c0.zw, vx)), _mm_mul_pd(c2.zw, vz));
    } while (--i >= 0);
}
}   // namespace ns_hkVector4UtilImpl_double_rotatePoints
