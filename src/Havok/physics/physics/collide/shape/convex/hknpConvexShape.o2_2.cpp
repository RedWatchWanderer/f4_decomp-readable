// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x14164caf0
namespace ns_hkMath_quadSin_hknpConvexShape {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadSin)
__m128 hkMath_quadSin_hknpConvexShape(const __m128* input)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = hkMath_hkSse_DP1;
    __m128 reduce2 = hkMath_hkSse_DP2;
    __m128 reduce3 = hkMath_hkSse_DP3;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace ns_hkMath_quadSin_hknpConvexShape

// @f4 0x14164cc40
namespace ns_hkMath_quadCos_hknpConvexShape {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos_hknpConvexShape(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_quadCos_hknpConvexShape

// @f4 0x14164cd70
namespace ns_hkMath_sin_hknpConvexShape {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128 hkMath_hkSse_floatOne;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;

// Four-lane polynomial approximation of a periodic function of a scalar input.
__m128 hkMath_sin_hknpConvexShape(float input)
{
    __m128 value = _mm_load_ss(&input);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, value);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    quadrant = _mm_andnot_si128(one, _mm_add_epi32(quadrant, one));
    __m128 steps = _mm_cvtepi32_ps(quadrant);
    __m128i flip = _mm_slli_epi32(_mm_and_si128(quadrant, four), 29);
    __m128i useSine = _mm_cmpeq_epi32(_mm_and_si128(quadrant, two), _mm_setzero_si128());
    __m128 reduced = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, steps), magnitude),
        _mm_mul_ps(hkMath_hkSse_DP2, steps)), _mm_mul_ps(hkMath_hkSse_DP3, steps));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 cosPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_cosCoeff0), hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_add_ps(_mm_mul_ps(cosPoly, square), hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(_mm_mul_ps(cosPoly, square), square);
    cosPoly = _mm_add_ps(_mm_sub_ps(cosPoly, _mm_mul_ps(square, hkMath_hkSse_floatHalf)), hkMath_hkSse_floatOne);
    __m128 sinPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_sinCoeff0), hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_add_ps(_mm_mul_ps(sinPoly, square), hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(sinPoly, square), reduced), reduced);
    __m128 mask = _mm_castsi128_ps(useSine);
    __m128 result = _mm_or_ps(_mm_and_ps(mask, sinPoly), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_xor_ps(_mm_castsi128_ps(flip), sign));
}
}   // namespace ns_hkMath_sin_hknpConvexShape

// @f4 0x14164cec0
namespace ns_hkMath_cos_hknpConvexShape {
struct VectorConstant
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos_hknpConvexShape(float angle)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_cos_hknpConvexShape

// @f4 0x14164f960
namespace ns_hknpConvexShape_getShapeKeys {
uint64_t hknpConvexShape_getShapeKeys(uint64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4, uint32_t *argument5)
{
  if (argument4 == -1) {
    *argument2 = *argument5;
    return 1;
  }
  return 0;
}
}   // namespace ns_hknpConvexShape_getShapeKeys

// @f4 0x14164f980
namespace ns_hknpConvexShape_getLeafShapes {
class hknpShape {
public:
    virtual ~hknpShape();
};

struct hknpShapeCollector {
    uint8_t pad00[0x50];
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const;
};

// src: PC_PDB_2019 0x14164f980
int hknpConvexShape::getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const {
    (void)keys;
    (void)numKeys;
    collector->m_flags &= ~8u;
    collector->m_shapeOut = this;
    return 1;
}
}   // namespace ns_hknpConvexShape_getLeafShapes
