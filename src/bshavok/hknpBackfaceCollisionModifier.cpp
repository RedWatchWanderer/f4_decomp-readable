// Functions of bshavok/hknpBackfaceCollisionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141dd7130
namespace ns_hkMath_quadReciprocalSquareRoot_hknpBackfaceCollisionModifier {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpBackfaceCollisionModifier(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpBackfaceCollisionModifier

// @f4 0x141dd7160
namespace ns_hkMath_quadFabs_hknpBackfaceCollisionModifier {
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i hkMath_quadFabs_hknpBackfaceCollisionModifier(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}
}   // namespace ns_hkMath_quadFabs_hknpBackfaceCollisionModifier

// @f4 0x141dd7180
namespace ns_hknpBackfaceCollisionModifier_GetDotProductAgainstShape {
extern "C" void hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(void* out, void* a, void* b);

extern "C" void* hknpBackfaceCollisionModifier_GetDotProductAgainstShape(void* out, void* a, void* b, void* c)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(a) + 0x40;
    uint16_t off = *reinterpret_cast<uint16_t*>(p + 2);
    void* src = p + off;
    __m128 tmp;
    hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(&tmp, b, src);
    __m128 v = _mm_mul_ps(*reinterpret_cast<__m128*>(c), tmp);
    __m128 x = _mm_shuffle_ps(v, v, 0x00);
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    __m128 z = _mm_shuffle_ps(v, v, 0xAA);
    __m128 r = _mm_add_ps(_mm_add_ps(y, x), z);
    *reinterpret_cast<__m128*>(out) = r;
    return out;
}
}   // namespace ns_hknpBackfaceCollisionModifier_GetDotProductAgainstShape

// @f4 0x141dd75f0
namespace ns_hknpBackfaceCollisionModifier_getEnabledFunctions {
// src: PC_PDB_2019 0x141dd75f0

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

class hknpBackfaceCollisionModifier : public hknpModifier
{
public:
    virtual int getEnabledFunctions();
};

int hknpBackfaceCollisionModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace ns_hknpBackfaceCollisionModifier_getEnabledFunctions

// @f4 0x141dd7600
namespace ns_hknpBackfaceCollisionModifier_manifoldProcessCallback {
extern __m128 xmm_477fff00477fff00477fff00477fff00;
uint32_t hknpBackfaceCollisionModifier_CheckBackface(uint8_t *, uint8_t *, bool);

void hknpBackfaceCollisionModifier_manifoldProcessCallback(uint8_t *self,uint8_t *a1, uint8_t *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    uint32_t *v1;
    int64_t v2;
    uint32_t v3;
    int v4;
    __m128 v5;
    __m128 v6;

    if (((*(int64_t *)(a3 + 0x20) == 0) || (*(char *)(*(int64_t *)(a3 + 0x20) + 0x10) == '\0')) && ((*(int64_t *)(a4 + 0x20) == 0 || (*(char *)(*(int64_t *)(a4 + 0x20) + 0x10) == '\0')))) {
        v3 = hknpBackfaceCollisionModifier_CheckBackface(a3,(uint8_t *)(a5 + 0x10),true);
        if ((v3 == 0) && (v3 = hknpBackfaceCollisionModifier_CheckBackface(a4,(uint8_t *)(a5 + 0x10),false), v3 == 0)) {
            *(uint32_t *)(*(int64_t *)(a5 + 0xa8) + 0x24) = *(uint32_t *)(*(int64_t *)(a5 + 0xa8) + 0x24) & 0xfffffdff;
        }
        else {
            v2 = *(int64_t *)(a5 + 0xa8);
            v6 = _mm_shuffle_ps(_mm_load_ss((float *)(a5 + 4)), _mm_load_ss((float *)(a5 + 4)), 0);
            v1 = (uint32_t *)(v2 + 0x24);
            *v1 = *v1 | 0x200;
            v5 = _mm_cmplt_ps(_mm_setzero_ps(), v6);
            v4 = _mm_movemask_ps(v5);
            if (v4 != 0) {
                v5 = _mm_mul_ps(*(__m128 *)(*(int64_t *)(a2 + 0x18) + 0x60), v6);
                v5 = _mm_max_ps(v5, _mm_setzero_ps());
                v5 = _mm_min_ps(v5, xmm_477fff00477fff00477fff00477fff00);
                v5 = _mm_castsi128_ps(_mm_cvttps_epi32(v5));
                *(short *)(v2 + 0xc) = v5.m128_u16[0];
            }
        }
    }
    return;
}
}   // namespace ns_hknpBackfaceCollisionModifier_manifoldProcessCallback
