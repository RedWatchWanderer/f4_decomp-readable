// Functions of Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ff74a0
namespace ns_hkcdPlanarGeometryPredicatesImpl_compareFinalFractions_exactWinding {
typedef hkcdPlanarGeometryPrimitives::Plane Plane;
typedef hkSimdInt<256> Determinant;
typedef hkSimdInt<512> Product;

// Compare the absolute X to Y ratios of AB and BC without dividing by W.
int hkcdPlanarGeometryPredicatesImpl_compareFinalFractions_exactWinding(const Plane (&planesA)[3], const Plane (&planesB)[3],
                  const Plane (&planesC)[3], int axisX, int axisY) {
    Determinant ax, ay, bx, by, bw, cx, cy;
    Product abX, abY, bcX, bcY;
    {
        Determinant cw;
        Product awBy;
        {
            Determinant aw;
            Determinant *coords[3] = { 0 };
            coords[axisX] = &ax;
            coords[axisY] = &ay;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesA, coords[0], coords[1], coords[2], &aw);

            coords[axisX] = &bx;
            coords[axisY] = &by;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesB, coords[0], coords[1], coords[2], &bw);

            coords[axisX] = &cx;
            coords[axisY] = &cy;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesC, coords[0], coords[1], coords[2], &cw);

            abX.setMul(bw, ax);
            abX.subMul(aw, bx);
            abX.setAbs(abX);
            abY.setMul(bw, ay);
            awBy.setMul(aw, by);
        }
        abY.setSub(abY, awBy);
        abY.setAbs(abY);

        bcX.setMul(cw, bx);
        bcX.subMul(bw, cx);
        bcX.setAbs(bcX);
        bcY.setMul(cw, by);
    }
    bcY.subMul(bw, cy);
    bcY.setAbs(bcY);
    return Product::compareFractions(abX, abY, bcX, bcY);
}
}   // namespace ns_hkcdPlanarGeometryPredicatesImpl_compareFinalFractions_exactWinding

// @f4 0x141ff7f00
namespace ns_hkInt128Vector4_less_3 {
struct hkSimdInt128 {
    __m128i m_value;
};

struct hkInt128Vector4 {
    hkSimdInt128 m_x;
    hkSimdInt128 m_y;
    hkSimdInt128 m_z;
    hkSimdInt128 m_w;
};

struct hkVector4fComparison {
    __m128 m_mask;
};

extern "C" void hkSimdInt_128_setSub(void* result, const void* a, const void* b);

struct hkInt128Vector4Target : hkInt128Vector4 {
    // src: PC_PDB_2019 0x141ff7f00
    hkVector4fComparison const less(hkInt128Vector4 const& v) const;
};

hkVector4fComparison const hkInt128Vector4Target::less(hkInt128Vector4 const& v) const
{
    __m128i amb[4];
    hkSimdInt_128_setSub(&amb[0], &m_x, &v.m_x);
    hkSimdInt_128_setSub(&amb[1], &m_y, &v.m_y);
    hkSimdInt_128_setSub(&amb[2], &m_z, &v.m_z);

    __m128i t0 = _mm_unpackhi_epi32(amb[1], amb[0]);
    __m128i t1 = _mm_unpackhi_epi32(amb[3], amb[2]);
    __m128 t2 = _mm_shuffle_ps(_mm_castsi128_ps(t0), _mm_castsi128_ps(t1), 0xbb);

    hkVector4fComparison result;
    result.m_mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(t2), 31));
    return result;
}
}   // namespace ns_hkInt128Vector4_less_3

// @f4 0x141ffc3a0
namespace ns_hkSimdInt_512_subMul {
struct Matrix
{
    __m128i row0;
    __m128i row1;
    __m128i row2;
    __m128i row3;
};

extern const __m128i xmm_ffffffffffffffffffffffffffffffff;

void hkSimdInt_512_setMul(Matrix* out);
void hkSimdInt_512_increment(Matrix* matrix);
void hkSimdInt_512_setAdd(void* dst, void* src, Matrix* matrix);

void hkSimdInt_512_subMul(void* dst)
{
    Matrix source;
    hkSimdInt_512_setMul(&source);

    const __m128i mask = xmm_ffffffffffffffffffffffffffffffff;
    Matrix inverted;
    inverted.row0 = _mm_andnot_si128(source.row0, mask);
    inverted.row1 = _mm_andnot_si128(source.row1, mask);
    inverted.row2 = _mm_andnot_si128(source.row2, mask);
    inverted.row3 = _mm_andnot_si128(source.row3, mask);

    hkSimdInt_512_increment(&inverted);
    hkSimdInt_512_setAdd(dst, dst, &inverted);
}
}   // namespace ns_hkSimdInt_512_subMul
