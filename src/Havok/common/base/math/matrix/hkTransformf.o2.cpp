// Functions of Havok/common/base/math/matrix/hkTransformf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141508060
namespace ns_hkMatrix3UtilImpl_float_computeMulInverse {
template <typename T>
class hkMatrix3UtilImpl;

template <>
class hkMatrix3UtilImpl<float>
{
public:
    static void _computeMulInverse(const hkMatrix3f& mtxA, const hkRotationf& mtxB, hkMatrix3f& mtxOut);
};

// src: PC_PDB_2019 0x141508060
void hkMatrix3UtilImpl<float>::_computeMulInverse(const hkMatrix3f& mtxA, const hkRotationf& mtxB, hkMatrix3f& mtxOut)
{
    hkMatrix3f invB;
    invB._setTranspose(mtxB);
    const __m128 a0 = mtxA.getColumn<0>().m_quad;
    const __m128 a2 = mtxA.getColumn<2>().m_quad;
    const __m128 a1 = mtxA.getColumn<1>().m_quad;
    hkMatrix3f ret;
    for (int i = 2; i >= 0; --i)
    {
        __m128 col = invB.getColumn(i).m_quad;
        __m128 y = _mm_shuffle_ps(col, col, 0x55);
        __m128 x = _mm_shuffle_ps(col, col, 0x00);
        __m128 z = _mm_shuffle_ps(col, col, 0xaa);
        ret.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, a1), _mm_mul_ps(x, a0)), _mm_mul_ps(z, a2));
    }
    mtxOut = ret;
}
}   // namespace ns_hkMatrix3UtilImpl_float_computeMulInverse

// @f4 0x141508110
namespace ns_hkTransformUtilImpl_float_computeMulInverse {
template <typename FT>
class hkTransformUtilImpl
{
public:
    static void _computeMulInverse(const hkTransformf& t1, const hkTransformf& t2,
                                   hkTransformf& resultOut);
};

// src: PC_PDB_2019 0x141508110
template <>
void hkTransformUtilImpl<float>::_computeMulInverse(const hkTransformf& t1, const hkTransformf& t2,
                                                    hkTransformf& resultOut)
{
    hkRotationf inverse;
    inverse._setTranspose(t2.getRotation());

    hkMatrix3f basis;
    basis.setColumn<0>(t1.getColumn<0>());
    basis.setColumn<2>(t1.getColumn<2>());
    basis.setColumn<1>(t1.getColumn<1>());

    hkRotationf rotation;
    for (int i = 2; i >= 0; --i)
        rotation.getColumn(i)._setRotatedDir(basis, inverse.getColumn(i));

    hkVector4f offset;
    offset._setRotatedDir(rotation, t2.getTranslation());
    hkVector4f translation;
    translation.setSub(t1.getTranslation(), offset);
    resultOut.getRotation() = rotation;
    resultOut.getTranslation() = translation;
}
}   // namespace ns_hkTransformUtilImpl_float_computeMulInverse
