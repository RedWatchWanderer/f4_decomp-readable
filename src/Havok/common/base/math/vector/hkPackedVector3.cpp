// Functions of Havok/common/base/math/vector/hkPackedVector3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14175ad50
namespace ns_hkIntVector_getU8_3 {
struct Obj
{
    char pad[3];
    unsigned char f;
};

unsigned char hkIntVector_getU8_3(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkIntVector_getU8_3

// @f4 0x14175ad60
namespace ns_hkIntVector_getU8_7 {
struct Obj
{
    char pad[7];
    unsigned char f;
    unsigned char hkIntVector_getU8_7();
};

unsigned char Obj::hkIntVector_getU8_7()
{
    return f;
}
}   // namespace ns_hkIntVector_getU8_7

// @f4 0x14175ad70
namespace ns_hkIntVector_getU8_11 {
struct Obj
{
    char pad[11];
    unsigned char f;
    unsigned char hkIntVector_getU8_11();
};

unsigned char Obj::hkIntVector_getU8_11()
{
    return f;
}
}   // namespace ns_hkIntVector_getU8_11

// @f4 0x14175afa0
namespace ns_hkVector4UtilImpl_double_convertVector {
struct DoubleQuad
{
    double x;
    double y;
    double z;
    double w;
};

void hkVector4UtilImpl_double_convertVector(const DoubleQuad* src, __m128* dst)
{
    __m128 hi = _mm_cvtpd_ps(*(const __m128d*)&src->z);
    __m128 lo = _mm_cvtpd_ps(*(const __m128d*)&src->x);
    *dst = _mm_movelh_ps(lo, hi);
}
}   // namespace ns_hkVector4UtilImpl_double_convertVector

// @f4 0x14175afb0
namespace ns_hkIntVector_loadAsFloat32BitRepresentation {
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void hkIntVector_loadAsFloat32BitRepresentation(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}
}   // namespace ns_hkIntVector_loadAsFloat32BitRepresentation

// @f4 0x14175afc0
namespace ns_hkIntVector_setSubU32 {
// src: PC_PDB_2019 0x14175afc0

// The Havok packed integer vector is not part of the shared headers, so it is declared here:
// four 32-bit lanes held in one SSE register.
class hkIntVector
{
public:
    void setSubU32(const hkIntVector& a, const hkIntVector& b);

    __m128i m_quad;      // 0x00
};

// Sets this vector to the lane-wise difference of the two arguments, unsigned 32-bit lanes.
void hkIntVector::setSubU32(const hkIntVector& a, const hkIntVector& b)
{
    m_quad = _mm_sub_epi32(a.m_quad, b.m_quad);
}
}   // namespace ns_hkIntVector_setSubU32
