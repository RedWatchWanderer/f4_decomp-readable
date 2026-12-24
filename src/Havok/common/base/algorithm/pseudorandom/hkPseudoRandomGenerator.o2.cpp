// Functions of Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141892040
namespace ns_hkPseudoRandomGenerator_getRandomVector01 {
float hkPseudoRandomGenerator_getRandReal01(void* generator);

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void hkPseudoRandomGenerator_getRandomVector01(void* generator, Vector4* out)
{
    out->x = hkPseudoRandomGenerator_getRandReal01(generator);
    out->y = hkPseudoRandomGenerator_getRandReal01(generator);
    out->z = hkPseudoRandomGenerator_getRandReal01(generator);
    out->w = hkPseudoRandomGenerator_getRandReal01(generator);
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVector01

// @f4 0x1418920a0
namespace ns_hkPseudoRandomGenerator_getRandomVectorRange_hkVector4f_hkVector4f_hkVector4f {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 unknown000;
};

class hkPseudoRandomGenerator
{
public:
    void getRandomVector01(hkVector4f &result);
    void getRandomVectorRange(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result);
};

void hkPseudoRandomGenerator::getRandomVectorRange(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result)
{
    hkVector4f random;
    getRandomVector01(random);
    result.unknown000 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(maximum.unknown000, minimum.unknown000), random.unknown000), minimum.unknown000);
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVectorRange_hkVector4f_hkVector4f_hkVector4f

// @f4 0x1418920f0
namespace ns_hkPseudoRandomGenerator_getRandomPointInTriangle {
extern const __m128 g_vectorfConstants_3_m128_f32_0;

struct hkVector4f
{
    __m128 m_quad;
};

class hkPseudoRandomGenerator
{
public:
    float getRandReal01();
    void getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut);
};

// src: PC_PDB_2019 0x1418920f0
void hkPseudoRandomGenerator::getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut)
{
    float first = getRandReal01();
    __m128 u = _mm_shuffle_ps(_mm_load_ss(&first), _mm_load_ss(&first), 0);
    float second = getRandReal01();
    __m128 v = _mm_shuffle_ps(_mm_load_ss(&second), _mm_load_ss(&second), 0);
    __m128 one = g_vectorfConstants_3_m128_f32_0;
    __m128 mask = _mm_cmplt_ps(one, _mm_add_ps(v, u));
    u = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, u), mask), _mm_andnot_ps(mask, u));
    v = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, v), mask), _mm_andnot_ps(mask, v));
    __m128 w = _mm_sub_ps(_mm_sub_ps(one, u), v);
    __m128 result = _mm_mul_ps(A.m_quad, w);
    result = _mm_add_ps(result, _mm_mul_ps(B.m_quad, u));
    result = _mm_add_ps(result, _mm_mul_ps(C.m_quad, v));
    vecOut.m_quad = result;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomPointInTriangle

// @f4 0x141892240
namespace ns_hkPseudoRandomGenerator_getRandReal11 {
extern const float real_40000000;   // 2.0f
extern const float real_3f800000;   // 1.0f
class hkPseudoRandomGenerator {
public:
    float getRandReal01();
    float getRandReal11();
    unsigned m_seed;
    unsigned m_current;
};

// src: PC_PDB_2019 0x141892240
float hkPseudoRandomGenerator::getRandReal11() {
    return getRandReal01() * real_40000000 - real_3f800000;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandReal11
