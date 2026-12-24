// Functions of Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141fc0010
namespace ns_hkIntVector_setSelect_2 {
extern __m128i hkVector4fComparison_maskToComparison_8_hkaSignedQuaternion;

void hkIntVector_setSelect_2(__m128i* result, const __m128i* source1, const __m128i* source2)
{
    __m128i mask = hkVector4fComparison_maskToComparison_8_hkaSignedQuaternion;
    __m128i first = _mm_load_si128(source1);
    __m128i selected = _mm_or_si128(_mm_andnot_si128(mask, _mm_load_si128(source2)), _mm_and_si128(first, hkVector4fComparison_maskToComparison_8_hkaSignedQuaternion));
    _mm_store_si128(result, selected);
}
}   // namespace ns_hkIntVector_setSelect_2

// @f4 0x141fc0040
namespace ns_hkIntVector_setSelect_5 {
extern __m128i hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion;

void hkIntVector_setSelect_5(__m128i* result, const __m128i* source1, const __m128i* source2)
{
    __m128i mask = hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion;
    __m128i first = _mm_load_si128(source1);
    __m128i selected = _mm_or_si128(_mm_andnot_si128(mask, _mm_load_si128(source2)), _mm_and_si128(first, hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion));
    _mm_store_si128(result, selected);
}
}   // namespace ns_hkIntVector_setSelect_5

// @f4 0x141fc0070
namespace ns_hkIntVector_setShiftLeft32_4 {
// Stores the integer vector shifted left by 4 bits in each 32-bit lane into the output.
void hkIntVector_setShiftLeft32_4(__m128i* out, const __m128i* value)
{
    *out = _mm_slli_epi32(*value, 4);
}
}   // namespace ns_hkIntVector_setShiftLeft32_4

// @f4 0x141fc0080
namespace ns_hkIntVector_splatImmediate32_7 {
extern const __m128i xmm_00000007000000070000000700000007;  // a constant integer vector

// Stores the constant integer vector xmm_00000007000000070000000700000007 into the output.
void hkIntVector_splatImmediate32_7(__m128i* out)
{
    *out = xmm_00000007000000070000000700000007;
}
}   // namespace ns_hkIntVector_splatImmediate32_7

// @f4 0x141fc00c0
namespace ns_hkIntVector_setPermuteU8 {
void hkIntVector_setPermuteU8(__m128i* out, const uint8_t* table, const uint8_t* in)
{
    union { uint8_t b[16]; __m128i v; } tmp;
    for (int i = 0; i < 16; ++i)
        tmp.b[i] = table[in[i]];
    *out = tmp.v;
}
}   // namespace ns_hkIntVector_setPermuteU8
