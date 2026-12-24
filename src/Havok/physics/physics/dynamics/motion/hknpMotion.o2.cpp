// Functions of Havok/physics/physics/dynamics/motion/hknpMotion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e8b0
namespace ns_hkMath_quadReciprocal_hknpMotion {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpMotion(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hknpMotion

// @f4 0x14174e8d0
namespace ns_hkMath_quadReciprocalSquareRoot_hknpMotion {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpMotion(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpMotion

// @f4 0x14174eb20
namespace ns_hknpMotion_getInverseInertiaWorld {
struct Matrix
{
    __m128 rows[3];
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t scale0;
    uint16_t scale1;
    uint16_t scale2;
    uint16_t scale3;
};

void hkRotationf_set(void* matrix, const void* source);
void hkMatrix3f_setMulInverse(void* destination, const Matrix* scaled, const Matrix* matrix);

void hknpMotion_getInverseInertiaWorld(Source* source, void* destination)
{
    Matrix matrix;
    Matrix scaled;

    hkRotationf_set(&matrix, &source->unk10);

    __m128d raw = _mm_load_sd((const double*)&source->scale0);
    __m128 zero = _mm_setzero_ps();
    __m128 lanes = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_castps_si128(zero), _mm_castpd_si128(raw)));

    __m128 s0 = _mm_shuffle_ps(lanes, lanes, 0);
    __m128 s1 = _mm_shuffle_ps(lanes, lanes, 0x55);
    __m128 s2 = _mm_shuffle_ps(lanes, lanes, 0xaa);

    __m128 r0 = _mm_mul_ps(s0, matrix.rows[0]);
    __m128 r1 = _mm_mul_ps(s1, matrix.rows[1]);
    __m128 r2 = _mm_mul_ps(s2, matrix.rows[2]);

    scaled.rows[0] = r0;
    scaled.rows[1] = r1;
    scaled.rows[2] = r2;

    hkMatrix3f_setMulInverse(destination, &scaled, &matrix);
}
}   // namespace ns_hknpMotion_getInverseInertiaWorld

// @f4 0x14174ec70
namespace ns_hknpMotion_getAngularVelocity_hknpMotion {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
};

extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

void hknpMotion_getAngularVelocity_hknpMotion(const hknpMotion* object, hkVector4f& result)
{
    __m128 angular = object->angular.value;
    __m128 inertia = object->angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, g_vectorfConstants_18_m128_f32_0);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    result.value = sum;
}
}   // namespace ns_hknpMotion_getAngularVelocity_hknpMotion
