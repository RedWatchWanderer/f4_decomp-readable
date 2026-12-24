// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141d959d0
namespace ns_hkMath_quadSin_bhkCharacterController {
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

// Four-lane math routine driven by constant tables.
__m128 hkMath_quadSin_bhkCharacterController(const __m128* input)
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
}   // namespace ns_hkMath_quadSin_bhkCharacterController

// @f4 0x141d95b20
namespace ns_hkMath_quadCos_bhkCharacterController {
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
__m128 hkMath_quadCos_bhkCharacterController(__m128 value)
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
}   // namespace ns_hkMath_quadCos_bhkCharacterController

// @f4 0x141d95c50
namespace ns_hkMath_sin_bhkCharacterController {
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

// src: PC_PDB_2019 0x141d95c50
float sin(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_sin_bhkCharacterController

// @f4 0x141d95da0
namespace ns_hkMath_cos_bhkCharacterController {
// hkMath::cos  // src: PDB 1.10.155 (bhkCharacterController.obj)
// Scalar cosine from the Havok SSE math library: reduce the angle to a
// quarter-wave, evaluate the sine and cosine polynomials, pick one and
// clamp the result to 1.0.
extern "C"
{
extern const __m128 hkMath_hkSse_sinCoeff0;   // -1.9515295891e-4
extern const __m128 hkMath_hkSse_sinCoeff1;   //  8.3321608736e-3
extern const __m128 hkMath_hkSse_sinCoeff2;   // -1.6666654611e-1
extern const __m128 hkMath_hkSse_cosCoeff0;   //  2.443315711809948e-5
extern const __m128 hkMath_hkSse_cosCoeff1;   // -1.388731625493765e-3
extern const __m128 hkMath_hkSse_cosCoeff2;   //  4.166664568298827e-2
extern const __m128 hkMath_hkSse_signMask;   // sign mask
extern const __m128 hkMath_hkSse_fourOverPi;   // 4 / pi
extern const __m128 hkMath_hkSse_DP1;   // DP1
extern const __m128 hkMath_hkSse_DP2;   // DP2
extern const __m128 hkMath_hkSse_DP3;   // DP3
extern const __m128 hkMath_hkSse_floatOne;   // 1.0
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5
extern const __m128i hkMath_hkSse_intOne;  // integer one
}

float hkMath_cos_bhkCharacterController(const float r)
{
    __m128 x = _mm_load_ss(&r);

    // absolute value; the cosine is even
    __m128 v1 = _mm_andnot_ps(hkMath_hkSse_signMask, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);

    // scale by 4/pi and keep the nearest even integer quadrant
    __m128i v3 = _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, v1)), one);
    v3 = _mm_andnot_si128(one, v3);

    __m128 v4 = _mm_cvtepi32_ps(v3);
    __m128i v5 = _mm_sub_epi32(v3, two);

    // extended precision reduction: x -= y * (DP1 + DP2 + DP3)
    __m128 v6 = _mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, v4), v1);
    v6 = _mm_add_ps(v6, _mm_mul_ps(hkMath_hkSse_DP2, v4));
    v6 = _mm_add_ps(v6, _mm_mul_ps(hkMath_hkSse_DP3, v4));

    // sign toggles for every other quadrant
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(v5, _mm_add_epi32(two, two)), 29);

    // polynomial selection mask
    __m128 polyMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(v5, two), _mm_setzero_si128()));

    __m128 v8 = _mm_mul_ps(v6, v6);

    // cosine polynomial, 0 <= |x| <= pi/4
    __m128 cosPart = _mm_mul_ps(v8, hkMath_hkSse_cosCoeff0);
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_cosCoeff1);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_cosCoeff2);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_sub_ps(cosPart, _mm_mul_ps(v8, hkMath_hkSse_floatHalf));
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_floatOne);

    // sine polynomial, pi/4 <= |x| <= pi/2
    __m128 sinPart = _mm_mul_ps(v8, hkMath_hkSse_sinCoeff0);
    sinPart = _mm_add_ps(sinPart, hkMath_hkSse_sinCoeff1);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(sinPart, hkMath_hkSse_sinCoeff2);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(_mm_mul_ps(sinPart, v6), v6);

    __m128 result = _mm_or_ps(_mm_and_ps(polyMask, sinPart), _mm_andnot_ps(polyMask, cosPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    result = _mm_xor_ps(result, _mm_castsi128_ps(sign));
    return _mm_cvtss_f32(result);
}
}   // namespace ns_hkMath_cos_bhkCharacterController

// @f4 0x141d95f00
namespace ns_bhkCharacterState_update {
class bhkCharacterState;

// src: RTTI (slot 5 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterState_update(bhkCharacterState* object)
{
}
}   // namespace ns_bhkCharacterState_update

// @f4 0x141d95f10
namespace ns_bhkCharacterState_change {
class bhkCharacterState;

// src: RTTI (slot 6 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterState_change(bhkCharacterState* object)
{
}
}   // namespace ns_bhkCharacterState_change

// @f4 0x141d95f20
namespace ns_DamageImpactData_ctor_void {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
	float f20;
	float f24;
	float f28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

Object* DamageImpactData_ctor(Object* apThis)
{
	apThis->f0 = NiPoint3_ZERO_2;
	apThis->f4 = NiPoint3_ZERO_y;
	apThis->f8 = NiPoint3_ZERO_z;
	apThis->f10 = NiPoint3_ZERO_2;
	apThis->f14 = NiPoint3_ZERO_y;
	apThis->f18 = NiPoint3_ZERO_z;
	apThis->f20 = NiPoint3_ZERO_2;
	apThis->f24 = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	apThis->u30 = 0;
	apThis->f28 = v0;
	return apThis;
}
}   // namespace ns_DamageImpactData_ctor_void

// @f4 0x141d95fb0
namespace ns_DamageImpactData_ctor_DamageImpactData {
class bhkNPCollisionObject
{
public:
    void* vftable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : ptr(arOther.ptr)
    {
        T* obj = arOther.ptr;
        if (obj)
            _InterlockedIncrement(&obj->refCount);
        ptr = obj;
    }

    T* ptr;
};

struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A(const NiPoint3A& arOther)
    {
        _mm_store_ps(f, _mm_load_ps(arOther.f));
    }
    union
    {
        __m128 value;
        float f[4];
    };
};

struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;

    DamageImpactData(const DamageImpactData& arSource);
};

// src: PC_PDB_2019 0x141d95fb0
DamageImpactData::DamageImpactData(const DamageImpactData& arSource)
    : kLocation(arSource.kLocation)
    , kNormal(arSource.kNormal)
    , kVelocity(arSource.kVelocity)
    , spColObj(arSource.spColObj)
{
}
}   // namespace ns_DamageImpactData_ctor_DamageImpactData

// @f4 0x141d95ff0
namespace ns_DamageImpactData_operator_assign {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t DamageImpactData_operator_assign(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == arg2)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
        if (!(value211 == value251)) {
            if (!(value251 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value251;
            if (!(value211 == 0)) {
                const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                    reinterpret_cast<DispatchInterface_3d*>(value211)->Invoke();
                }
            }
        }
        const __m128 value641 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
        _mm_store_ps(reinterpret_cast<float*>(arg1), value641);
        const __m128 value701 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value701);
        const __m128 value781 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value781);
    }
    return arg1;
}
}   // namespace ns_DamageImpactData_operator_assign
