// Functions of Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1419b0c20
namespace ns_hkMath_quadSin_hkbParametricMotionGenerator {
// src: PC_PDB_2019 0x14192d7a0
// Source: the shared hkPlanarPrelude.h in the f4check kit defines hkMath::quadSin; this is
// that body with its hkSse_* tables replaced by the game's own data symbols.

extern "C" {
extern const __m128 hkMath_hkSse_sinCoeff0;   // hkSse_sinCoeff0
extern const __m128 hkMath_hkSse_sinCoeff1;   // hkSse_sinCoeff1
extern const __m128 hkMath_hkSse_sinCoeff2;   // hkSse_sinCoeff2
extern const __m128 hkMath_hkSse_cosCoeff0;   // hkSse_cosCoeff0
extern const __m128 hkMath_hkSse_cosCoeff1;   // hkSse_cosCoeff1
extern const __m128 hkMath_hkSse_cosCoeff2;   // hkSse_cosCoeff2
extern const __m128 hkMath_hkSse_signMask;   // hkSse_signMask
extern const __m128 hkMath_hkSse_fourOverPi;   // hkSse_fourOverPi
extern const __m128 hkMath_hkSse_DP1;   // hkSse_DP1
extern const __m128 hkMath_hkSse_DP2;   // hkSse_DP2
extern const __m128 hkMath_hkSse_DP3;   // hkSse_DP3
extern const __m128 hkMath_hkSse_floatOne;   // hkSse_floatOne
extern const __m128 hkMath_hkSse_floatHalf;   // hkSse_floatHalf
extern const __m128i hkMath_hkSse_intOne;  // hkSse_intOne
}

namespace hkMath {

__m128 quadSin(const __m128& inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);

    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

    __m128 xmm1 = hkMath_hkSse_DP1;
    __m128 xmm2 = hkMath_hkSse_DP2;
    __m128 xmm3 = hkMath_hkSse_DP3;
    xmm1 = _mm_mul_ps(y, xmm1);
    xmm2 = _mm_mul_ps(y, xmm2);
    xmm3 = _mm_mul_ps(y, xmm3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);

    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, tmp);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    y2 = _mm_and_ps(poly_mask, y2);
    y = _mm_andnot_ps(poly_mask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);

    y = _mm_xor_ps(y, sign_bit);

    return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_quadSin_hkbParametricMotionGenerator

// @f4 0x1419b0d70
namespace ns_hkMath_quadCos_hkbParametricMotionGenerator {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x1419b0d70
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hkbParametricMotionGenerator

// @f4 0x1419b0ea0
namespace ns_hkMath_sin_hkbParametricMotionGenerator {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadSinInl(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x1419b0ea0
float sin(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_sin_hkbParametricMotionGenerator

// @f4 0x1419b0ff0
namespace ns_hkMath_cos_hkbParametricMotionGenerator {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x1419b0ff0
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbParametricMotionGenerator

// @f4 0x1419b1130
namespace ns_hkbParametricMotionGenerator_ctor {
// src: PC_PDB_2019 0x1419b1130 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkGeometry;
enum hkbNodeType {};

class hkbProceduralBlenderGenerator
{
public:
    hkbProceduralBlenderGenerator(hkbNodeType);
    virtual ~hkbProceduralBlenderGenerator();
    uint8_t pad08[0x88];
};

struct hkEnum_enum_hkbParametricMotionGenerator_MotionS_827f
{
    hkEnum_enum_hkbParametricMotionGenerator_MotionS_827f() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_101d
{
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_101d() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSimdFloat32_hkContainerHeapAllocator
{
    hkArray_hkSimdFloat32_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint8_t pad10[0x8];
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator
{
public:
    hkbParametricMotionGenerator();

    hkEnum_enum_hkbParametricMotionGenerator_MotionS_827f m_motionSpace;   // 90 hkEnum<enum hkbParametricMotionGenerator::MotionSpaceType,signed char>
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_101d m_generators;   // 98 hkArray<hkRefPtr<hkbGenerator>,hkContainerHeapAllocator>
    float m_xAxisParameterValue;   // A8
    float m_yAxisParameterValue;   // AC
    uint8_t m_paramsDomain[0x20];   // B0 hkAabb
    hkGeometry* m_animationSpace;   // D0
    hkArray_hkSimdFloat32_hkContainerHeapAllocator m_clipDurations;   // D8 hkArray<hkSimdFloat32,hkContainerHeapAllocator>
};

hkbParametricMotionGenerator::hkbParametricMotionGenerator()
    : hkbProceduralBlenderGenerator((hkbNodeType)0xc), m_motionSpace(), m_generators(), m_xAxisParameterValue(0.0f), m_yAxisParameterValue(0.0f), m_animationSpace(0), m_clipDurations()
{
}
}   // namespace ns_hkbParametricMotionGenerator_ctor

// @f4 0x1419b12f0
namespace ns_hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1419b12f0

extern char hkbParametricMotionGenerator_vftable[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbProceduralBlenderGenerator
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x94];
};

struct hkArrayData
{
    void* data;
    int size;
    int capacityAndFlags;
};

extern void hkbProceduralBlenderGenerator_ctor_hkFinishLoadedObjectFlag(void* generator, hkFinishLoadedObjectFlag flag);

struct hkbParametricMotionGenerator
{
    hkbProceduralBlenderGenerator base;
    hkArrayData clipDurations;
    unsigned char tail[0x48];

    hkbParametricMotionGenerator(hkFinishLoadedObjectFlag flag);
};

hkbParametricMotionGenerator::hkbParametricMotionGenerator(hkFinishLoadedObjectFlag flag)
{
    hkbProceduralBlenderGenerator_ctor_hkFinishLoadedObjectFlag(this, flag);
    base.vtable = hkbParametricMotionGenerator_vftable;
    clipDurations.data = nullptr;
    clipDurations.size = 0;
    clipDurations.capacityAndFlags = 0x80000000;
    if (flag.m_finishing != 0)
        base.flags = 0xc;
}
}   // namespace ns_hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419b1340
namespace ns_hkbParametricMotionGenerator_ctor_2 {
struct Base;
struct Generator;

void hkbProceduralBlenderGenerator_ctor(Base* base, void* flag) throw();
void hkbParametricMotionGenerator_copyNode(Generator* generator, void* flag, void* a) throw();

// src: RTTI hkbParametricMotionGenerator
extern void* hkbParametricMotionGenerator_vftable[];

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Base {
    void** vtable;
    char unknown008[0x90];
    Base(void* flag) { hkbProceduralBlenderGenerator_ctor(this, flag); }
};

// src: RTTI hkbParametricMotionGenerator
struct GeneratorHead : Base {
    GeneratorHead(void* flag) : Base(flag) { vtable = hkbParametricMotionGenerator_vftable; }
};

// src: RTTI hkbParametricMotionGenerator
struct Generator : GeneratorHead {
    HkArray motions;
    char unknown0a8[0xd8 - 0xa8];
    HkArray blendTree;

    Generator(void* flag);
};

Generator::Generator(void* flag)
    : GeneratorHead(flag)
{
    hkbParametricMotionGenerator_copyNode(this, flag, 0);
}
}   // namespace ns_hkbParametricMotionGenerator_ctor_2

// @f4 0x1419b13c0
namespace ns_hkbParametricMotionGenerator_isValid_hkbCharacter {
// src: PC_PDB_2019 0x1419b13c0

class hkStringPtr {
public:
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

class hkbCharacter;

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }
};

class hkaAnimatedReferenceFrame {
public:
    uint8_t m_unk00[0x10];
    uint8_t m_frameType;
};

class hkaAnimation {
public:
    uint8_t m_unk00[0x20];
    hkaAnimatedReferenceFrame* m_extractedMotion;
};

class hkaAnimationBinding {
public:
    uint8_t m_unk00[0x18];
    hkaAnimation* m_animation;
};

class hkaDefaultAnimationControl {
public:
    uint8_t m_unk00[0x38];
    hkaAnimationBinding* m_binding;
};

class hkbClipGenerator {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorOut) const = 0;

    uint8_t m_unk08[0x3b];
    uint8_t m_type;
    uint8_t m_unk44[0x8c];
    hkaDefaultAnimationControl* m_animationControl;
};

class hkbProceduralBlenderGenerator {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorOut) const;
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
public:
    uint8_t m_unk08[0x88];
    uint8_t m_motionSpace;
    uint8_t m_unk91[7];
    hkArray<hkbClipGenerator*> m_generators;

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorOut) const;
};

bool hkbParametricMotionGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorOut) const {
    if (m_motionSpace == 0) {
        errorOut = "Motion space type must be selected";
        return false;
    }
    if (m_generators.getSize() < 3) {
        errorOut = "You must have at least three clip generators.";
        return false;
    }
    for (int i = 0; i < m_generators.getSize(); ++i) {
        hkbClipGenerator* clip = m_generators[i];
        if (!clip) {
            errorOut = "At least one of the child clips is null.";
            return false;
        }
        if (clip->m_type != 4) {
            errorOut = "hkbParametricMotionGenerator must only contain clip generators.";
            return false;
        }
        if (!clip->isValid(character, errorOut)) {
            return false;
        }
        if (clip->m_animationControl && clip->m_animationControl->m_binding && clip->m_animationControl->m_binding->m_animation) {
            hkaAnimatedReferenceFrame* frame = clip->m_animationControl->m_binding->m_animation->m_extractedMotion;
            if (!frame || frame->m_frameType != 2) {
                errorOut = "All clips must contain parameterized extracted motion.";
                return false;
            }
        }
    }
    return hkbProceduralBlenderGenerator::isValid(character, errorOut);
}
}   // namespace ns_hkbParametricMotionGenerator_isValid_hkbCharacter

// @f4 0x1419b1850
namespace ns_hkbParametricMotionGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbParametricMotionGenerator_ctor(uint64_t, uint64_t);

void hkbParametricMotionGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbParametricMotionGenerator_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbParametricMotionGenerator_cloneNode

// @f4 0x1419b1c30
namespace ns_hkbParametricMotionGenerator_getNumGenerators {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    int value;
};
int hkbParametricMotionGenerator_getNumGenerators(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkbParametricMotionGenerator_getNumGenerators

// @f4 0x1419b1c40
namespace ns_hkbParametricMotionGenerator_getGenerator {
struct TableHolder
{
    uint8_t unk00[0x98];
    void** entries;
};

void* hkbParametricMotionGenerator_getGenerator(TableHolder* holder, int index)
{
    return holder->entries[index];
}
}   // namespace ns_hkbParametricMotionGenerator_getGenerator

// @f4 0x1419b1c60
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("s_alloc")
namespace ns_hkbParametricMotionGenerator_computeBlendWeights {
#define g_vectorfConstants g_vectorfConstants_2
#define s_alloc hkContainerHeapAllocator_s_alloc

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) throw()
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() throw()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkGeometry : public hkReferencedObject {
    hkArray<hkVector4f> m_vertices;
};

extern int hkString_memSet(void* buf, int value, int n) throw();

class hkbParametricMotionGenerator {
public:
    virtual void pad00() {}
    virtual void pad01() {}
    virtual void pad02() {}
    virtual void pad03() {}
    virtual void pad04() {}
    virtual void pad05() {}
    virtual void pad06() {}
    virtual void pad07() {}
    virtual void pad08() {}
    virtual void pad09() {}
    virtual void pad10() {}
    virtual void pad11() {}
    virtual void pad12() {}
    virtual void pad13() {}
    virtual void pad14() {}
    virtual void pad15() {}
    virtual void pad16() {}
    virtual void pad17() {}
    virtual void pad18() {}
    virtual void pad19() {}
    virtual void pad20() {}
    virtual void pad21() {}
    virtual void pad22() {}
    virtual void pad23() {}
    virtual void pad24() {}
    virtual void pad25() {}
    virtual void pad26() {}
    virtual void pad27() {}
    virtual void pad28() {}
    virtual void pad29() {}
    virtual int getNumGenerators() const;
    virtual void computeBlendWeights(hkReal* blendWeightsOut) const;
protected:
    __forceinline int numGenerators() const throw() { return getNumGenerators(); }
    void paramToAnimationSpace(const hkVector4f& inMotionSpaceParam, hkVector4f& outAnimSpacePt) const throw();
    void clampAnimationSpaceParam(const hkVector4f& inAnimSpaceParam, hkVector4f& outAnimSpacePt) const throw();
    void sampleWeights(const hkVector4f& inParam, hkLocalArray<int>& activeGeneratorIndices,
                       hkVector4f& activeGeneratorWeights) const throw();
    char m_pad[0xa8 - 8];
    float m_xAxisParameterValue;
    float m_yAxisParameterValue;
    char m_pad2[0xd0 - 0xb0];
    hkGeometry* m_animationSpace;
};

// src: PC_PDB_2019 0x1419b1c60
void hkbParametricMotionGenerator::computeBlendWeights(hkReal* blendWeightsOut) const
{
    hkString_memSet(blendWeightsOut, 0, numGenerators() * 4);
    if (m_animationSpace) {
        hkVector4f vec;
        vec.set(m_xAxisParameterValue, m_yAxisParameterValue, 0.0f, 0.0f);
        hkVector4f animSpaceParam;
        paramToAnimationSpace(vec, animSpaceParam);
        hkVector4f clampedParam;
        clampAnimationSpaceParam(animSpaceParam, clampedParam);

        hkLocalArray<int> activeGeneratorIndices(3);
        vec.setZero();
        sampleWeights(clampedParam, activeGeneratorIndices, vec);

        const int n = activeGeneratorIndices.getSize();
        if (n > 0) {
            const float* w = &vec(0);
            const int* idx = activeGeneratorIndices.begin();
            unsigned long long count = (unsigned int)n;
            do {
                const int index = *idx;
                if (index >= 0) {
                    blendWeightsOut[index] = hkMath::clamp(*w, 0.0f, 1.0f);
                }
                idx++;
                w++;
            } while (--count);
        }
    }
}
}   // namespace ns_hkbParametricMotionGenerator_computeBlendWeights
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("s_alloc")

// @f4 0x1419b1e60
namespace ns_hkbParametricMotionGenerator_cleanup {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0(int);
};

void hkbProceduralBlenderGenerator_cleanup(void*);

void hkbParametricMotionGenerator_cleanup(Object* apArg1)
{
    hkbProceduralBlenderGenerator_cleanup(apArg1);
    if (apArg1->md0 != 0)
    {
        apArg1->md0->vf0(1);
    }
    apArg1->md0 = 0;
}
}   // namespace ns_hkbParametricMotionGenerator_cleanup

// @f4 0x1419b1ea0
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace ns_hkbParametricMotionGenerator_paramToAnimationSpace {
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2


struct CoordinateMapping {
    hkVector4f parameters[9];
    signed char mode;
};

void hkbParametricMotionGenerator_paramToAnimationSpace(const CoordinateMapping* mapping, const hkVector4f& input, hkVector4f& output)
{
    switch (mapping->mode) {
    case 1:
        output = input;
        output(3) = 0.0f;
        break;
    case 2: {
        float angle = input(0);
        float radius = input(1);
        output(1) = radius * hkMath::cos(angle);
        output(0) = radius * hkMath::sin(angle);
        break;
    }
    default:
        output = input;
    }
}
}   // namespace ns_hkbParametricMotionGenerator_paramToAnimationSpace
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x1419b2180
namespace ns_hkbParametricMotionGenerator_clampAnimationSpaceParam {
class hkVector4f { public: __m128 m_quad; };
class hkbParametricMotionGenerator {
public:
    void hkbParametricMotionGenerator_clampAnimationSpaceParam(const hkVector4f& in, hkVector4f& out) const;
    uint8_t pad[0xb0];
    hkVector4f m_min;
    hkVector4f m_max;
};

// addr: 0x1419b2180
// src: reasoned from instruction sequence matching
void hkbParametricMotionGenerator::hkbParametricMotionGenerator_clampAnimationSpaceParam(const hkVector4f& in, hkVector4f& out) const {
    out.m_quad = in.m_quad;
    __m128 m1 = _mm_cmplt_ps(m_max.m_quad, out.m_quad);
    __m128 r = _mm_or_ps(_mm_andnot_ps(m1, out.m_quad), _mm_and_ps(m_max.m_quad, m1));
    out.m_quad = r;
    r = _mm_cmplt_ps(r, m_min.m_quad);
    out.m_quad = _mm_or_ps(_mm_andnot_ps(r, out.m_quad), _mm_and_ps(m_min.m_quad, r));
}
}   // namespace ns_hkbParametricMotionGenerator_clampAnimationSpaceParam

// @f4 0x1419b21d0
namespace ns_hkbParametricMotionGenerator_isValid_int {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbGenerator;

struct hkbParametricMotionGenerator_Array
{
    hkbGenerator** data;
    int32_t count;
    int32_t capacity;
};

struct hkbProceduralBlenderGenerator
{
    uint8_t unknown000[0x90];
};

struct hkbParametricMotionGenerator : hkbProceduralBlenderGenerator
{
    uint8_t unknown090[0x8];
    hkbParametricMotionGenerator_Array m_generators;

    bool hkbParametricMotionGenerator_isValid(int generatorIndex) const;
};

bool hkbParametricMotionGenerator::hkbParametricMotionGenerator_isValid(int generatorIndex) const
{
    if (generatorIndex >= 0 && generatorIndex < m_generators.count)
    {
        int64_t index = generatorIndex;
        if (m_generators.data[index] != nullptr)
            return true;
    }
    return false;
}
}   // namespace ns_hkbParametricMotionGenerator_isValid_int

// @f4 0x1419b2200
namespace ns_hkbParametricMotionGenerator_sampleWeights {
extern __m128 xmm_4b7fffff4b7fffff4b7fffff4b7fffff;
extern __m128 xmm_bf800000bf800000bf800000bf800000;

// Layouts of the Havok classes this generator works with.  // src: PDB 1.10.155

class hkGeometry
{
public:
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	char m_reserved[0x10];
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_localMemory;
	int m_initialCapacity;
};

class hkbParametricMotionGenerator
{
public:
	char m_reserved[0xd0];
	hkGeometry* m_animationSpace;
	hkArray<hkSimdFloat32, hkContainerHeapAllocator> m_clipDurations;

	void sampleWeights(const hkVector4f& inParam, hkLocalArray<int>& activeGeneratorIndices, hkVector4f& activeGeneratorWeights) const;
};

// hkbParametricMotionTriangulator::findTriangleIndex  // src: PC_PDB_2019
int hkbParametricMotionTriangulator_findTriangleIndex(const hkVector4f* inParam, const hkSimdFloat32* clipDurations, const hkGeometry* animationSpace, hkVector4f* weights);

// hkbParametricMotionGenerator::isValid  // src: PC_PDB_2019
bool hkbParametricMotionGenerator_isValid(const hkbParametricMotionGenerator* self, int generatorIndex);

// src: PC_PDB_2019 0x1419b2200
void hkbParametricMotionGenerator::sampleWeights(const hkVector4f& inParam, hkLocalArray<int>& activeGeneratorIndices, hkVector4f& activeGeneratorWeights) const
{
	hkVector4f weights;
	const int triangleIndex = hkbParametricMotionTriangulator_findTriangleIndex(&inParam, m_clipDurations.begin(), m_animationSpace, &weights);
	if (triangleIndex < 0)
		return;

	const hkGeometry* animationSpace = m_animationSpace;
	const hkGeometry::Triangle* triangle = animationSpace->m_triangles.begin() + triangleIndex;
	const hkVector4f* vertices = animationSpace->m_vertices.begin();

	// The vertex number of each corner is packed in the 24 low bits of its w lane.
	hkVector4f indices;
	indices.set((hkReal)vertices[triangle->m_a].getInt24W(),
		(hkReal)vertices[triangle->m_b].getInt24W(),
		(hkReal)vertices[triangle->m_c].getInt24W(),
		hkReal(0));

	// A corner whose packed number does not fit a float is unused: drop its weight and
	// mark its index with -1.
	const __m128 mask = _mm_cmplt_ps(indices.m_quad, xmm_4b7fffff4b7fffff4b7fffff4b7fffff);
	hkVector4f zero;
	zero.setZero();
	indices.m_quad = _mm_or_ps(_mm_and_ps(mask, indices.m_quad), _mm_andnot_ps(mask, xmm_bf800000bf800000bf800000bf800000));
	weights.m_quad = _mm_or_ps(_mm_and_ps(mask, weights.m_quad), _mm_andnot_ps(mask, zero.m_quad));

	hkReal* outWeights = &activeGeneratorWeights(0);
	for (int i = 0; i < 3; ++i)
	{
		const hkUint32 index = (hkUint32)(hkInt32)indices(i);
		if (index <= 0xFFFFFEu)
		{
			*outWeights = weights(i);
			activeGeneratorIndices.pushBack((int)index);
			++outWeights;
		}
	}

	// Drop everything if one of the sampled generators is not in the blend any more.
	const int numActive = activeGeneratorIndices.getSize();
	int count = 0;
	if (numActive > 0)
	{
		const int* index = activeGeneratorIndices.begin();
		do
		{
			if (!hkbParametricMotionGenerator_isValid(this, *index))
			{
				activeGeneratorIndices.setSize(0);
				break;
			}
			++count;
			++index;
		} while (count < numActive);
	}
}
}   // namespace ns_hkbParametricMotionGenerator_sampleWeights

// @f4 0x1419b23d0
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbGenerator {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbGenerator : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1419b23d0
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<hkbGenerator>>(
    hkRefPtr<hkbGenerator>* t, int n,
    const hkRefPtr<hkbGenerator>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<hkbGenerator>(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbGenerator

// @f4 0x1419b2460
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbGenerator {
// hkArrayUtil_destruct_hkRefPtr_hkbGenerator: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbGenerator(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbGenerator<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbGenerator

// @f4 0x1419b2560
namespace ns_hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAllocator_dtor {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
    void bufFree(void* p, int numBytes) { get().bufFree(p, numBytes); }
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbGenerator : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray()
    {
        T* items = this->m_data;
        for (int i = this->m_size - 1; i >= 0; i--)
            items[i].~T();
        this->clear();
        if ((this->m_capacityAndFlags & this->DONT_DEALLOCATE_FLAG) == 0)
            Allocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = this->DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1419b2560
template hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAllocator_dtor

// @f4 0x1419b2640
namespace ns_hkbParametricMotionGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbParametricMotionGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbParametricMotionGenerator_operator_new

// @f4 0x1419b2680
namespace ns_hkbParametricMotionGenerator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbParametricMotionGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbParametricMotionGenerator_operator_delete

// @f4 0x1419b26d0
namespace ns_hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult {
    enum Result {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Result m_enum;
    hkResult() {}
    hkResult(Result r) : m_enum(r) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElems, int sizeElem);

    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy) {
        for (int i = 0; i < n; ++i) {
            ::new (static_cast<void*>(t + i)) T(tcopy[i]);
        }
    }

    template <typename T>
    static __forceinline void destruct(T* t, int n) {
        for (int i = n - 1; i >= 0; --i) {
            static_cast<T*>(t)[i].~T();
        }
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const { return 0; }
    virtual void calcContentStatistics() const {}
    virtual void deleteThisReferencedObject() const {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }

    void removeReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
        if ((newVal & 0xffff) == 0) {
            deleteThisReferencedObject();
        }
    }
};

class hkbGenerator : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* ptr) : m_pntr(ptr) {
        if (m_pntr) m_pntr->addReference();
    }
    __forceinline hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
        return *this;
    }

    T* get() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T& operator*() const { return *m_pntr; }
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int newCapacity = 2 * capacity;
            int newSize = n < newCapacity ? newCapacity : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    static __forceinline void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& src) {
        const int oldSize = m_size;
        const int newSize = src.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, src.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, src.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419b26d0
template <>
hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>& a)
{
    this->copyFromArray(hkContainerHeapAllocator_s_alloc, a);
    return *this;
}
}   // namespace ns_hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAllocator_operator_assign

// @f4 0x1419b28e0
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

struct hkSimdFloat32
{
    __m128 m_quad;

    hkSimdFloat32& operator=(const hkSimdFloat32& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419b28e0
template <>
hkArray<hkSimdFloat32, hkContainerHeapAllocator>&
hkArray<hkSimdFloat32, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkSimdFloat32)));
    }

    const hkSimdFloat32* source = a.m_data;
    hkSimdFloat32* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkSimdFloat32* source2 = a.m_data + minSize;
    hkSimdFloat32* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkSimdFloat32* p = dest2 + i;
        if (p)
            new (p) hkSimdFloat32(source2[i]);
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_operator_assign

// @f4 0x1419b29c0
namespace ns_hkRefPtr_hkbGenerator_operator_assign_hkbParametricMotionGenerator {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1419b29c0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbGenerator_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbGenerator_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbGenerator_operator_assign_hkbParametricMotionGenerator

// @f4 0x1419b2ac0
namespace ns_hkRefPtr_hkbGenerator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1419b2ac0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbGenerator_scalar_deleting_dtor

// @f4 0x1419b2b30
namespace ns_hkbParametricMotionGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbParametricMotionGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbParametricMotionGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbParametricMotionGenerator_scalar_deleting_dtor

// @f4 0x1419b2b90
namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419b2b90
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_clearAndDeallocate

// @f4 0x1419b2c60
namespace ns_hkArrayBase_hkSimdFloat32_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x1419b2c60
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkSimdFloat32
{
public:
    uint64_t unk00;
    uint64_t unk08;
};

template hkSimdFloat32* hkArrayBase<hkSimdFloat32>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkSimdFloat32_expandBy

// @f4 0x1419b2cd0
namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkRefPtr_hkbGenerator_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_reserve

// @f4 0x1419b2d30
namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1419b2d30
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_clear

// @f4 0x1419b2de0
namespace ns_hkArray_clearAndDeallocate_hkbGenerator {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbGenerator : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1419b2de0
template <>
void hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbGenerator>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbGenerator

// @f4 0x1419b2ed0
namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_copy {
// src: PC_PDB_2019 0x1419b2ed0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;
    void operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target(hkRefPtr* dst, const hkRefPtr* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_copy

// @f4 0x1419b2fc0
namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_copyFromArray {
struct hkResult {
    int32_t m_enum;
};

struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult* outRes, hkMemoryAllocator& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase {
    hkRefPtr* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other);
};

// src: PC_PDB_2019 0x1419b2fc0
hkArrayBase& hkArrayBase::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr));
    }
    hkRefPtr* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr();
    }
    const hkRefPtr* srcAssign = other.m_data;
    hkRefPtr* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr* src = other.m_data + minSize;
    hkRefPtr* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbGenerator_copyFromArray

// @f4 0x1419b32a0
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkSimdFloat32
{
public:
    uint64_t unk00;
    uint64_t unk08;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1419b32a0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkSimdFloat32* hkArray<hkSimdFloat32, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_expandBy
