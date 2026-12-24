// Functions of Havok/common/base/math/matrix/hkMatrix3f in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x14169e060
namespace ns_hkMatrix3f_getElement_1_1 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_1_1() const;
};

// src: reasoned; broadcasts lane 1 of row 1. Name unknown.
Vector Matrix::hkMatrix3f_getElement_1_1() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row1, row1, 0x55);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_1_1

// @f4 0x14169e070
namespace ns_hkMatrix3f_getElement_1_2 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_1_2() const;
};

// src: reasoned; broadcasts lane 1 of row 2. Name unknown.
Vector Matrix::hkMatrix3f_getElement_1_2() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row2, row2, 0x55);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_1_2

// @f4 0x14169e080
namespace ns_hkMatrix3f_getElement_2_2 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_2_2() const;
};

// src: reasoned; broadcasts lane 2 of row 2. Name unknown.
Vector Matrix::hkMatrix3f_getElement_2_2() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row2, row2, 0xaa);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_2_2

// @f4 0x14169e090
namespace ns_hkMatrix3f_getElement_0_1 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_0_1() const;
};

// src: reasoned; broadcasts lane 0 of row 1. Name unknown.
Vector Matrix::hkMatrix3f_getElement_0_1() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row1, row1, 0);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_0_1

// @f4 0x14169e0a0
namespace ns_hkMatrix3f_getElement_0_2 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_0_2() const;
};

// src: reasoned; broadcasts lane 0 of row 2. Name unknown.
Vector Matrix::hkMatrix3f_getElement_0_2() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row2, row2, 0);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_0_2

// @f4 0x14169e0b0
namespace ns_hkMatrix3f_getElement_0_0 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class Matrix {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_0_0() const;
};

// src: reasoned; broadcasts lane 0 of row 0. Name unknown.
Vector Matrix::hkMatrix3f_getElement_0_0() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row0, row0, 0);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_0_0

// @f4 0x14169e0c0
namespace ns_hkSimdFloat32_operator_le {
// src: reasoned - compares the low vector component using the unordered less-or-equal scalar intrinsic.
bool IsLowComponentLessOrEqual(const __m128* left, const __m128* right)
{
    return _mm_ucomile_ss(*left, *right) != 0;
}
}   // namespace ns_hkSimdFloat32_operator_le

// @f4 0x14169e0d0
namespace ns_hkMatrix3f_addMul_hkMatrix3f_2 {
struct PackedVector3 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3(PackedVector3* sum, const __m128* scale, const PackedVector3* increment)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, increment->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, increment->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, increment->z), sum->z);
}
}   // namespace ns_hkMatrix3f_addMul_hkMatrix3f_2

// @f4 0x14169e100
namespace ns_hkMatrix3UtilImpl_float_computeTransposeMul {
// hkMatrix3UtilImpl<float>::_computeTransposeMul(const hkMatrix3f&, const hkMatrix3f&, hkMatrix3f&)
// src: PC_PDB_2019 0x14169e100 (function name)
// src: Havok 2013.2.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (hkMatrix3UtilImpl, _computeTransposeMul)
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (every line used here reads the same)

template <typename FT>
class hkMatrix3UtilImpl
{
public:
    /// Sets aTb = Transpose(a) * b.
    static void __cdecl _computeTransposeMul(const typename hkRealTypes<FT>::Matrix3& a, const typename hkRealTypes<FT>::Matrix3& b, typename hkRealTypes<FT>::Matrix3& aTb);
};

template <>
void hkMatrix3UtilImpl<hkFloat32>::_computeTransposeMul(const hkRealTypes<hkFloat32>::Matrix3& a, const hkRealTypes<hkFloat32>::Matrix3& b, hkRealTypes<hkFloat32>::Matrix3& aTb)
{
    hkRealTypes<hkFloat32>::Vector c0, c1, c2;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<0>(), a.getColumn<1>(), b.getColumn<0>(), a.getColumn<2>(), b.getColumn<0>(), c0);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<1>(), a.getColumn<1>(), b.getColumn<1>(), a.getColumn<2>(), b.getColumn<1>(), c1);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<2>(), a.getColumn<1>(), b.getColumn<2>(), a.getColumn<2>(), b.getColumn<2>(), c2);

    aTb.setCols(c0, c1, c2);
}
}   // namespace ns_hkMatrix3UtilImpl_float_computeTransposeMul

// @f4 0x14169e280
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkMatrix3f_setInverseSymmetric {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x14169e280
void hkMatrix3f_setInverseSymmetric(hkMatrix3f* matrix, const hkMatrix3f& src)
{
    const hkMatrix3f input(src);
    const hkVector4f& col0 = input.getColumn<0>();
    const hkVector4f& col1 = input.getColumn<1>();
    const hkVector4f& col2 = input.getColumn<2>();

    hkVector4f cofactor0;
    hkVector4f cofactor1;
    hkVector4f cofactor2;
    cofactor0.setCross(col1, col2);
    cofactor1.setCross(col2, col0);
    cofactor2.setCross(col0, col1);

    const hkSimdFloat32 determinant = col0.dot<3>(cofactor0);
    hkSimdFloat32 absDeterminant;
    absDeterminant.setAbs(determinant);

    hkVector4f absCol0;
    hkVector4f absCol1;
    hkVector4f absCol2;
    absCol0.setAbs(col0);
    absCol1.setAbs(col1);
    absCol2.setAbs(col2);

    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
                                    absCol0.horizontalAdd<3>() * absCol1.horizontalAdd<3>() *
                                    absCol2.horizontalAdd<3>();
    const hkVector4fComparison isInvertible = absDeterminant.greater(tolerance);

    hkSimdFloat32 inverseDeterminant;
    inverseDeterminant.setReciprocal(determinant);
    inverseDeterminant.zeroIfFalse(isInvertible);

    matrix->getColumn<0>().setMul(cofactor0, inverseDeterminant);
    matrix->getColumn<1>().setMul(cofactor1, inverseDeterminant);
    matrix->getColumn<2>().setMul(cofactor2, inverseDeterminant);
}
}   // namespace ns_hkMatrix3f_setInverseSymmetric
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
