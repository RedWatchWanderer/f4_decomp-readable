// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141ee16b0
namespace ns_hkMath_quadCos_hkbHandIkModifier {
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

// src: PC_PDB_2019 0x141ee16b0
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
}   // namespace ns_hkMath_quadCos_hkbHandIkModifier

// @f4 0x141ee17e0
namespace ns_hkMath_quadAsin_hkbHandIkModifier {
extern const __m128 hkMath_hkSse_floatOne;  // 1.0 splat
extern const __m128 hkMath_hkSse_floatHalf;  // 0.5 splat
extern const __m128 hkMath_hkSse_signMask;  // sign mask
extern const __m128 hkMath_hkSse_piOver2;  // pi / 2 splat
extern const __m128 linearLimit_hkbHandIkModifier;  // linear limit
extern const __m128 coeff4_hkbHandIkModifier;  // polynomial coefficients, highest first
extern const __m128 coeff3_hkbHandIkModifier;
extern const __m128 coeff2_hkbHandIkModifier;
extern const __m128 coeff1_hkbHandIkModifier;
extern const __m128 coeff0_hkbHandIkModifier;

static inline __m128 Select(__m128 aMask, __m128 aTrue, __m128 aFalse)
{
	return _mm_or_ps(_mm_and_ps(aMask, aTrue), _mm_andnot_ps(aMask, aFalse));
}

// Four-wide arcsine: polynomial on [0, 0.5], half-angle identity above, identity near zero.
__m128 hkMath_quadAsin_hkbHandIkModifier(const __m128& xx)
{
	const __m128 one = hkMath_hkSse_floatOne;
	const __m128 x = _mm_min_ps(one, _mm_andnot_ps(hkMath_hkSse_signMask, xx));
	const __m128 half = hkMath_hkSse_floatHalf;
	const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
	const __m128 isLinear = _mm_cmplt_ps(x, linearLimit_hkbHandIkModifier);
	const __m128 z = _mm_mul_ps(_mm_sub_ps(one, x), half);
	const __m128 isLarge = _mm_cmplt_ps(half, x);
	const __m128 s = Select(isLarge, _mm_sqrt_ps(z), x);
	const __m128 z2 = Select(isLarge, z, _mm_mul_ps(x, x));
	__m128 poly = _mm_mul_ps(coeff4_hkbHandIkModifier, z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkbHandIkModifier), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkbHandIkModifier), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkbHandIkModifier), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkbHandIkModifier), z2);
	const __m128 r = _mm_add_ps(_mm_mul_ps(poly, s), s);
	const __m128 result = Select(isLarge, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(r, r)), r);
	return _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(isLinear, result), _mm_and_ps(isLinear, x)), sign);
}
}   // namespace ns_hkMath_quadAsin_hkbHandIkModifier

// @f4 0x141ee18e0
namespace ns_hkMath_quadAcos_hkbHandIkModifier {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkbHandIkModifier;
extern "C" const __m128 coeff4_hkbHandIkModifier;
extern "C" const __m128 coeff3_hkbHandIkModifier;
extern "C" const __m128 coeff2_hkbHandIkModifier;
extern "C" const __m128 coeff1_hkbHandIkModifier;
extern "C" const __m128 coeff0_hkbHandIkModifier;

namespace hkMath {

// src: PC_PDB_2019 0x141ee18e0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkbHandIkModifier);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkbHandIkModifier);
    p = _mm_add_ps(p, coeff3_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkbHandIkModifier

// @f4 0x141ee1a00
namespace ns_hkMath_cos_hkbHandIkModifier {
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

// src: PC_PDB_2019 0x141ee1a00
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbHandIkModifier

// @f4 0x141ee1b40
namespace ns_hkMath_acos_hkbHandIkModifier {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkbHandIkModifier;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkbHandIkModifier;   // coeff4
extern const __m128 coeff3_hkbHandIkModifier;   // coeff3
extern const __m128 coeff2_hkbHandIkModifier;   // coeff2
extern const __m128 coeff1_hkbHandIkModifier;   // coeff1
extern const __m128 coeff0_hkbHandIkModifier;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkbHandIkModifier);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_hkbHandIkModifier);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkbHandIkModifier

// @f4 0x141ee1c60
namespace ns_hkbHandIkModifier_ctor_void {
// src: PC_PDB_2019 0x141ee1c60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8
{
    hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21
{
    hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72
{
    hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbHandIkModifier : public hkbModifier
{
public:
    hkbHandIkModifier();

    hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8 m_hands;   // 58 hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator>
    hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21 m_fadeInOutCurve;   // 68 hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>
    hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72 m_internalHandData;   // 70 hkArray<hkbHandIkModifier::InternalHandData,hkContainerHeapAllocator>
};

hkbHandIkModifier::hkbHandIkModifier()
    : hkbModifier((hkbNodeType)0x67), m_hands(), m_fadeInOutCurve(), m_internalHandData()
{
}
}   // namespace ns_hkbHandIkModifier_ctor_void

// @f4 0x141ee1f40
namespace ns_hkbHandIkModifier_activate {
class hkLocalFrame;
class hkbCharacter;
class hkbContext;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline ~hkbHandle() throw() {}
  __forceinline void clear() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
};

extern bool hkbHandleUtils_getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw();

class hkbHandIkModifier {
public:
  struct Hand {
    char m_pad[0x58];
    hkStringPtr m_localFrameName;
  };
  struct InternalHandData {
    char m_pad[0x30];
    hkbHandle m_localFrameHandle;
    char m_rest[0x20];
    __forceinline InternalHandData() {}
    __forceinline ~InternalHandData() throw() {
      if (m_localFrameHandle.m_rigidBody) m_localFrameHandle.m_rigidBody->removeReference();
      m_localFrameHandle.m_rigidBody = 0;
    }
  };
  char m_base[0x50];
  hkArray<Hand> m_hands;
  char m_pad2[0x70 - 0x68];
  hkArray<InternalHandData> m_internalHandData;

  virtual void activate(const hkbContext &context);
};

// src: PC_PDB_2019 0x141ee1f40
void hkbHandIkModifier::activate(const hkbContext &context) {
  m_internalHandData.setSize(m_hands.getSize());
  hkString::memSet4(m_internalHandData.begin(), 0, (int)(sizeof(InternalHandData) * m_hands.getSize() / 4));
  const int n = m_hands.getSize();
  for (int i = 0; i < n; i++) {
    m_internalHandData[i].m_localFrameHandle.clear();
    hkbHandleUtils_getHandleOnSkeleton(context, m_hands[i].m_localFrameName.cString(), m_internalHandData[i].m_localFrameHandle);
  }
}
}   // namespace ns_hkbHandIkModifier_activate

// @f4 0x141ee5020
namespace ns_hkArray_clearAndDeallocate_hkbHandIkModifier {
// src: PC_PDB_2019 0x141ee5020
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_head[88];
	hkStringPtr m_member;

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ee5020
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkModifier

// @f4 0x141ee51a0
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_copy {
// src: PC_PDB_2019 0x141ee51a0
// hkArrayBase<hkbHandIkModifier::Hand>::copy

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& rhs)
    {
        m_quad = rhs.m_quad;
        return *this;
    }
};

struct hkQuaternionf
{
    __m128 m_vec;

    hkQuaternionf& operator=(const hkQuaternionf& rhs)
    {
        m_vec = rhs.m_vec;
        return *this;
    }
};

class hkStringPtr
{
public:
    hkStringPtr& operator=(const hkStringPtr& rhs);

private:
    const char* m_stringAndFlag;
};

typedef unsigned char hkBool;

namespace hkbHandIkModifier
{
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrientationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        short m_shoulderIndex;
        short m_shoulderSiblingIndex;
        short m_elbowIndex;
        short m_elbowSiblingIndex;
        short m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };
}

template <typename T>
class hkArrayBase
{
public:
    static void copy(T* dst, const T* src, int numElems);
};

template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int numElems)
{
    for (int i = 0; i < numElems; ++i)
    {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbHandIkModifier::Hand>;
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_copy
