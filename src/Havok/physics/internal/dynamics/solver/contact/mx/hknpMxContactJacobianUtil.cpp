// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactJacobianUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141997c10
namespace ns_hkMath_quadReciprocalSquareRoot_hknpMxContactJacobianUtil {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hknpMxContactJacobianUtil(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpMxContactJacobianUtil

// @f4 0x141997c40
namespace ns_hkHalf8Util_unpackInterleaved_hknpMxContactJacobianUtil {
class hkVector4f { public: __m128 m_quad; };
class hkIntVector { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved_hknpMxContactJacobianUtil(const hkIntVector& v, hkVector4f& hi, hkVector4f& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace ns_hkHalf8Util_unpackInterleaved_hknpMxContactJacobianUtil

// @f4 0x141997c70
namespace ns_hkHalf8Util_unpackFirstInterleaved_hknpMxContactJacobianUtil {
void hkHalf8Util_unpackFirstInterleaved_hknpMxContactJacobianUtil(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}
}   // namespace ns_hkHalf8Util_unpackFirstInterleaved_hknpMxContactJacobianUtil

// @f4 0x141997c90
namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactJacobianUtil {
// src: PC_PDB_2019 0x141997c90

struct hkHalf8Util
{
    // Moves the second half of every packed half pair to the low half of its slot.
    static void unpackSecondInterleaved(const __m128& packedHalf8, __m128& v1);
};

void hkHalf8Util::unpackSecondInterleaved(const __m128& packedHalf8, __m128& v1)
{
    v1 = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(packedHalf8), 16));
}
}   // namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactJacobianUtil

// @f4 0x141997cb0
namespace ns_hknpMxContactJacobianUtil_disableContacts {
void hknpMxContactJacobianUtil_disableContacts(int64_t argument1,int argument2)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  *(uint32_t *)(argument1 + 0x70 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0x90 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0xb0 + value1 * 4) = 0;
  *(uint32_t *)(argument1 + 0xd0 + value1 * 4) = 0;
  *(uint32_t *)(value1 * 0x70 + 0xfc + argument1) = 0;
  return;
}
}   // namespace ns_hknpMxContactJacobianUtil_disableContacts

// @f4 0x141997ce0
namespace ns_hknpMxContactJacobianUtil_setMaxImpulse {
struct FloatArray
{
    uint8_t unk00[0x34];
    float values[1];
};

void hknpMxContactJacobianUtil_setMaxImpulse(FloatArray* self, int index, float value)
{
    self->values[index] = value;
}
}   // namespace ns_hknpMxContactJacobianUtil_setMaxImpulse

// @f4 0x141997cf0
namespace ns_hknpMxContactJacobianUtil_setMaxFrictionImpulse {
struct Object
{
    uint8_t unk00[0xfc];
    float value;
};

void hknpMxContactJacobianUtil_setMaxFrictionImpulse(uint8_t* base, int index, float value)
{
    Object* entry = (Object*)(base + (int64_t)index * 0x70);
    entry->value = value;
}
}   // namespace ns_hknpMxContactJacobianUtil_setMaxFrictionImpulse

// @f4 0x141997d10
namespace ns_hknpMxContactJacobianUtil_scaleEffectiveMass {
struct FogData {
    char pad[0x70];
    float row0[8];
    float row1[8];
    float row2[8];
    float row3[8];
};

void hknpMxContactJacobianUtil_scaleEffectiveMass(FogData* __restrict obj, int index, const float* __restrict scale)
{
    obj->row0[index] *= scale[0];
    obj->row1[index] *= scale[1];
    obj->row2[index] *= scale[2];
    obj->row3[index] *= scale[3];
}
}   // namespace ns_hknpMxContactJacobianUtil_scaleEffectiveMass

// @f4 0x141997d80
namespace ns_hknpMxContactJacobianUtil_scalePenetrations {
// src: PC_PDB_2019 0x141997d80

struct hkVector4fComparison { __m128 m_quad; };

struct hkSimdFloat32 {
    __m128 m_quad;
    __forceinline void store(float* p) const { _mm_store_ss(p, m_quad); }
};

class hkVector4f {
public:
    __m128 m_quad;
    __forceinline void set(float x, float y, float z, float w) {
        m_quad = _mm_set_ps(w, z, y, x);
    }
    __forceinline hkVector4fComparison lessZero() const {
        hkVector4fComparison c;
        c.m_quad = _mm_cmplt_ps(m_quad, _mm_setzero_ps());
        return c;
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setSelect(hkVector4fComparison c, const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(c.m_quad, a.m_quad), _mm_andnot_ps(c.m_quad, b.m_quad));
    }
    template <int I>
    __forceinline hkSimdFloat32 getComponent() const {
        hkSimdFloat32 r; r.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I,I,I,I)); return r;
    }
};

template <int N>
struct hknpMxContactJacobianBase {
    char m_pad0[0x74];
    float m_x[8];
    float m_y[8];
    float m_z[8];
    float m_w[8];
};

namespace hknpMxContactJacobianUtil {
void scalePenetrations(hknpMxContactJacobianBase<1>* mxJac, int mxJacIdx, const hkVector4f& scale)
{
    hkVector4f rhs;
    rhs.set(mxJac->m_x[mxJacIdx], mxJac->m_y[mxJacIdx], mxJac->m_z[mxJacIdx], mxJac->m_w[mxJacIdx]);
    hkVector4fComparison isNeg = rhs.lessZero();
    hkVector4f scaledRhs;
    scaledRhs.setMul(scale, rhs);
    rhs.setSelect(isNeg, rhs, scaledRhs);
    rhs.getComponent<0>().store(&mxJac->m_x[mxJacIdx]);
    rhs.getComponent<1>().store(&mxJac->m_y[mxJacIdx]);
    rhs.getComponent<2>().store(&mxJac->m_z[mxJacIdx]);
    rhs.getComponent<3>().store(&mxJac->m_w[mxJacIdx]);
}
}
}   // namespace ns_hknpMxContactJacobianUtil_scalePenetrations
