// Functions of Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <algorithm>
#include <utility>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141fbf4d0
namespace ns_hkaSignedQuaternion_packSignedQuaternion128 {
// Copies a 16-byte value from an aligned source to a possibly unaligned destination.
void hkaSignedQuaternion_packSignedQuaternion128(const float* src, float* dst)
{
    _mm_storeu_ps(dst, _mm_load_ps(src));
}
}   // namespace ns_hkaSignedQuaternion_packSignedQuaternion128

// @f4 0x141fbf4e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaSignedQuaternion_unpackSignedQuaternion16 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const hkVector4f g_vectorfConstants_9_m128_f32_0;
extern const hkVector4f g_vectorfConstants_23_m128_f32_0;

// src: PC_PDB_2019 0x141fbf4e0
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out);
};

void hkaSignedQuaternion::unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out)
{
    hkIntVector iv;
    iv.set(in[0] & 0x0f, in[0] >> 4, in[1] & 0x0f, in[1] >> 4);
    hkVector4f v;
    iv.convertS32ToF32(v);
    v.sub(g_vectorfConstants_9_m128_f32_0);
    v.mul(g_vectorfConstants_23_m128_f32_0);
    out->m_vec = v;
    out->normalize();
}
}   // namespace ns_hkaSignedQuaternion_unpackSignedQuaternion16
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141fbfda0
namespace ns_hkaSignedQuaternion_unpackSignedQuaternion128 {
// Four packed floats with no alignment guarantee.
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

// Loads the unaligned values into an aligned vector.
void hkaSignedQuaternion_unpackSignedQuaternion128(const Float4* source, __m128* destination)
{
    *destination = _mm_loadu_ps(&source->x);
}
}   // namespace ns_hkaSignedQuaternion_unpackSignedQuaternion128

// @f4 0x141fbfdb0
namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion24 {
// Does nothing (an empty override or callback).
void hkaSignedQuaternion_handleEndianSignedQuaternion24()
{
}
}   // namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion24

// @f4 0x141fbfdc0
namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion16 {
// Does nothing (an empty override or callback).
void hkaSignedQuaternion_handleEndianSignedQuaternion16()
{
}
}   // namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion16

// @f4 0x141fbfdd0
namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion32 {
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void hkaSignedQuaternion_handleEndianSignedQuaternion32(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}
}   // namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion32

// @f4 0x141fbfe00
namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion40 {
// Does nothing (an empty override or callback).
void hkaSignedQuaternion_handleEndianSignedQuaternion40()
{
}
}   // namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion40

// @f4 0x141fbfe10
namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion48 {
// src: PC_PDB_2019 0x141fbfe10

struct Data { uint8_t bytes[6]; };

void hkaSignedQuaternion_handleEndianSignedQuaternion48(Data* p) {
    uint8_t* q = (uint8_t*)p;
    std::swap(q[0], q[1]);
    std::swap(q[2], q[3]);
    std::swap(q[4], q[5]);
}
}   // namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion48

// @f4 0x141fbfe50
namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion128 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace ns_hkaSignedQuaternion_handleEndianSignedQuaternion128

// @f4 0x141fbfee0
namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16 {
extern float real_3e800000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16()
{
    return real_3e800000;
}
}   // namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16

// @f4 0x141fbfef0
namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion24 {
extern float real_3d000000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion24()
{
    return real_3d000000;
}
}   // namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion24

// @f4 0x141fbff00
namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32 {
extern float real_3c000000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32()
{
    return real_3c000000;
}
}   // namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32

// @f4 0x141fbff10
namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion40 {
extern float real_3a800000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion40()
{
    return real_3a800000;
}
}   // namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion40

// @f4 0x141fbff20
namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48 {
extern float real_39000000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48()
{
    return real_39000000;
}
}   // namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48

// @f4 0x141fbff30
namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128 {
extern float real_34800000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128()
{
    return real_34800000;
}
}   // namespace ns_hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128

// @f4 0x141fbff40
namespace ns_hkVector4fComparison_allAreSet_3 {
// Answers whether the sign bits of both the first and the second lane of the vector are set.
int hkVector4fComparison_allAreSet_3(const __m128* value)
{
    return (_mm_movemask_ps(*value) & 3) == 3;
}
}   // namespace ns_hkVector4fComparison_allAreSet_3

// @f4 0x141fbff60
namespace ns_hkSimdFloat32_getConstant_9 {
extern const __m128 g_vectorfConstants_9_m128_f32_0;  // a constant vector

// Stores the constant vector g_vectorfConstants_9_m128_f32_0 into the output and returns it.
__m128* hkSimdFloat32_getConstant_9(__m128* out)
{
    *out = g_vectorfConstants_9_m128_f32_0;
    return out;
}
}   // namespace ns_hkSimdFloat32_getConstant_9

// @f4 0x141fbff70
namespace ns_hkVector4f_getConstant_9 {
extern char g_vectorfConstants_9_m128_f32_0;

class BGSProcedureRangeExecState
{
public:
    const void* hkVector4f_getConstant_9() const;
};

const void* BGSProcedureRangeExecState::hkVector4f_getConstant_9() const
{
    return &g_vectorfConstants_9_m128_f32_0;
}
}   // namespace ns_hkVector4f_getConstant_9

// @f4 0x141fbff80
namespace ns_hkVector4f_getIndexOfMaxAbsComponent_4 {
extern "C" uint8_t hkVector4Comparison_maskToLastIndex_2[];

extern "C" uint32_t hkVector4f_getIndexOfMaxAbsComponent_4(const float* values)
{
    __m128i iv = _mm_load_si128(reinterpret_cast<const __m128i*>(values));
    __m128 v = _mm_castsi128_ps(iv);
    __m128 masked = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    __m128 a = _mm_shuffle_ps(masked, masked, 0x4E);
    __m128 m1 = _mm_max_ps(a, masked);
    __m128 b = _mm_shuffle_ps(m1, m1, 0xB1);
    __m128 m2 = _mm_max_ps(m1, b);
    __m128 splat = _mm_shuffle_ps(m2, m2, 0);
    __m128 cmp = _mm_cmple_ps(splat, masked);
    int32_t mask = _mm_movemask_ps(cmp);
    return hkVector4Comparison_maskToLastIndex_2[static_cast<int64_t>(mask)];
}
}   // namespace ns_hkVector4f_getIndexOfMaxAbsComponent_4

// @f4 0x141fbffc0
namespace ns_hkVector4f_setPermutation_306 {
// Stores the vector with its components permuted (shuffle 0xB4: x, y, w, z) into the output.
void hkVector4f_setPermutation_306(__m128* out, const __m128* value)
{
    *out = _mm_shuffle_ps(*value, *value, 0xB4);
}
}   // namespace ns_hkVector4f_setPermutation_306

// @f4 0x141fbffd0
namespace ns_hkVector4f_setPermutation_786 {
// Stores the vector with its components permuted (shuffle 0x9C: x, w, y, z) into the output.
void hkVector4f_setPermutation_786(__m128* out, const __m128* value)
{
    *out = _mm_shuffle_ps(*value, *value, 0x9C);
}
}   // namespace ns_hkVector4f_setPermutation_786
