// Functions of bshavok/bhkCharacterStateInAir in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14dd0
namespace ns_hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir

// @f4 0x141e14e00
namespace ns_bhkCharacterStateInAir_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* bhkCharacterStateInAir_vftable[];

Object* bhkCharacterStateInAir_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0x44fa0000;
	apThis->pVtable = bhkCharacterStateInAir_vftable;
	return apThis;
}
}   // namespace ns_bhkCharacterStateInAir_ctor

// @f4 0x141e14e30
namespace ns_bhkCharacterStateInAir_getType {
class bhkCharacterStateInAir;

unsigned int bhkCharacterStateInAir_getType(const bhkCharacterStateInAir*)
{
    return 0x2u;
}
}   // namespace ns_bhkCharacterStateInAir_getType
