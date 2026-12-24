// Functions of Havok/physics/constraint/data/hkpConstraintDataUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c2110
namespace ns_hkpRagdollMotorConstraintAtom_operator_assign {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintAtom
{
    uint16_t unknown000;
};

struct hkMatrix3f
{
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

struct hkpConstraintMotor;

struct hkpRagdollMotorConstraintAtom : hkpConstraintAtom
{
    uint8_t m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    uint8_t unknown008[8];
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];
};

hkpRagdollMotorConstraintAtom& hkpRagdollMotorConstraintAtom_operator_assign(hkpRagdollMotorConstraintAtom* object, const hkpRagdollMotorConstraintAtom& source)
{
    object->unknown000 = source.unknown000;
    object->m_isEnabled = source.m_isEnabled;
    object->m_initializedOffset = source.m_initializedOffset;
    object->m_previousTargetAnglesOffset = source.m_previousTargetAnglesOffset;
    object->m_target_bRca = source.m_target_bRca;
    object->m_motors[0] = source.m_motors[0];
    object->m_motors[1] = source.m_motors[1];
    object->m_motors[2] = source.m_motors[2];
    return *object;
}
}   // namespace ns_hkpRagdollMotorConstraintAtom_operator_assign

// @f4 0x1417c2170
namespace ns_hkpSetLocalTransformsConstraintAtom_operator_assign {
class hkVector4f {
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkRotationf {
public:
    hkVector4f m_col0, m_col1, m_col2;
};
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
struct hkpConstraintAtom {
    uint16_t m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkpSetLocalTransformsConstraintAtom& operator=(const hkpSetLocalTransformsConstraintAtom& __that);
    hkTransformf m_transformA;   // 10
    hkTransformf m_transformB;   // 50
};

// src: PC_PDB_2019 0x1417c2170 (implicit copy assignment written out)
hkpSetLocalTransformsConstraintAtom& hkpSetLocalTransformsConstraintAtom::operator=(const hkpSetLocalTransformsConstraintAtom& __that) {
    hkpConstraintAtom::operator=(__that);
    m_transformA = __that.m_transformA;
    m_transformB = __that.m_transformB;
    return *this;
}
}   // namespace ns_hkpSetLocalTransformsConstraintAtom_operator_assign

// @f4 0x1417c21c0
#pragma push_macro("TARGET_UTIL")
#pragma push_macro("hkVector4UtilImpl")
namespace ns_hkVector4UtilImpl_float_aCos_hkVector4f_hkVector4f {
#define hkVector4UtilImpl hkVector4UtilImpl_hdr
#undef hkVector4UtilImpl

extern const __m128 hkMath_hkSse_floatOne;  // one
extern const __m128 hkMath_hkSse_floatHalf;  // half
extern const __m128 hkMath_hkSse_signMask;  // sign mask
extern const __m128 linearLimit_hkpConstraintDataUtils;  // linear limit
extern const __m128 coeff4_hkpConstraintDataUtils;  // coeff4
extern const __m128 coeff3_hkpConstraintDataUtils;  // coeff3
extern const __m128 coeff2_hkpConstraintDataUtils;  // coeff2
extern const __m128 coeff1_hkpConstraintDataUtils;  // coeff1
extern const __m128 coeff0_hkpConstraintDataUtils;  // coeff0
extern const __m128 hkMath_hkSse_piOver2;  // pi over two

__forceinline static __m128 quadAsin(const __m128& xx)
{
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);
    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_hkpConstraintDataUtils);
    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(coeff4_hkpConstraintDataUtils, z);
    zz = _mm_add_ps(coeff3_hkpConstraintDataUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_hkpConstraintDataUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_hkpConstraintDataUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_hkpConstraintDataUtils, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_xor_ps(zz, sign);
}

__forceinline static __m128 quadAcos(const __m128& x)
{
    return _mm_sub_ps(hkMath_hkSse_piOver2, quadAsin(x));
}

#define TARGET_UTIL hkVector4UtilImpl
template <typename FT> struct TARGET_UTIL
{
    static void __cdecl aCos(const hkVector4f& r, hkVector4f& sc);
};

// src: PC_PDB_2019 0x1417c21c0
template <>
void __cdecl TARGET_UTIL<hkFloat32>::aCos(const hkVector4f& r, hkVector4f& sc)
{
    sc.m_quad = quadAcos(r.m_quad);
}
}   // namespace ns_hkVector4UtilImpl_float_aCos_hkVector4f_hkVector4f
#pragma pop_macro("TARGET_UTIL")
#pragma pop_macro("hkVector4UtilImpl")
