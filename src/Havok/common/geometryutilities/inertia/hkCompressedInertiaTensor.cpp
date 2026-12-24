// Functions of Havok/common/geometryutilities/inertia/hkCompressedInertiaTensor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e400
namespace ns_hkDiagonalizedMassProperties_unpack {
class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkMatrix3f
{
public:
    void setMulInverse(const hkMatrix3f& a, const class hkRotationf& b);

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
public:
    void set(const hkQuaternionf& q);
};

struct hkMassProperties
{
    float m_volume;                 // 0x00
    float m_mass;                   // 0x04
    hkVector4f m_centerOfMass;      // 0x10
    hkMatrix3f m_inertiaTensor;     // 0x20
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* props) const;

    float m_volume;                 // 0x00
    float m_mass;                   // 0x04
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;      // 0x10
    hkVector4f m_inertiaTensor;     // 0x20
    hkQuaternionf m_majorAxisSpace; // 0x30
};

// src: PC_PDB_2019 0x14174e400
void hkDiagonalizedMassProperties::unpack(hkMassProperties* props) const
{
    hkRotationf r;
    r.set(m_majorAxisSpace);

    hkMatrix3f r2;
    const __m128 it = m_inertiaTensor.m_quad;
    r2.m_col0.m_quad = _mm_mul_ps(_mm_shuffle_ps(it, it, 0x00), r.m_col0.m_quad);
    r2.m_col1.m_quad = _mm_mul_ps(_mm_shuffle_ps(it, it, 0x55), r.m_col1.m_quad);
    r2.m_col2.m_quad = _mm_mul_ps(_mm_shuffle_ps(it, it, 0xaa), r.m_col2.m_quad);

    props->m_inertiaTensor.setMulInverse(r2, r);
    props->m_volume = m_volume;
    const float mass = m_mass;
    const __m128 com = m_centerOfMass.m_quad;
    props->m_mass = mass;
    props->m_centerOfMass.m_quad = com;
}
}   // namespace ns_hkDiagonalizedMassProperties_unpack

// @f4 0x14174e830
namespace ns_hkIntVector_setBroadcast_3 {
// src: PC_PDB_2019 0x14174e830
// The helper has no name in the development build's symbols; it stores the
// fourth component of a four-float vector into every lane of another.

extern "C" void hkIntVector_setBroadcast_3(__m128i* out, const __m128i* a)
{
    *out = _mm_shuffle_epi32(*a, 0xFF);
}
}   // namespace ns_hkIntVector_setBroadcast_3

// @f4 0x14174e840
namespace ns_hkMatrix3UtilImpl_float_getDiagonal {
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_8_hkCompressedInertiaTensor[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_hkCompressedInertiaTensor[4];

void hkMatrix3UtilImpl_float_getDiagonal(const __m128* src, __m128* dst)
{
    __m128 v0 = src[0];
    dst[0] = v0;

    __m128 mask0 = _mm_load_ps(hkVector4fComparison_maskToComparison_8_hkCompressedInertiaTensor);
    __m128 v1 = _mm_and_ps(src[1], mask0);
    mask0 = _mm_andnot_ps(mask0, v0);
    v1 = _mm_or_ps(v1, mask0);
    dst[0] = v1;

    __m128 mask1 = _mm_load_ps(hkVector4fComparison_maskToComparison_16_hkCompressedInertiaTensor);
    __m128 v2 = _mm_and_ps(src[2], mask1);
    mask1 = _mm_andnot_ps(mask1, v1);
    v2 = _mm_or_ps(v2, mask1);
    dst[0] = v2;
}
}   // namespace ns_hkMatrix3UtilImpl_float_getDiagonal

// @f4 0x14174e880
namespace ns_hkIntVector_storeAsFloat32BitRepresentation {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkIntVector
{
    __m128i m_quad;

    void storeAsFloat32BitRepresentation(hkVector4f& out) const;
};

// src: PC_PDB_2019 0x14174e880
void hkIntVector::storeAsFloat32BitRepresentation(hkVector4f& out) const
{
    out.m_quad = *reinterpret_cast<__m128 const*>(&m_quad);
}
}   // namespace ns_hkIntVector_storeAsFloat32BitRepresentation

// @f4 0x14174e890
namespace ns_hkPackedVector3_unpack {
void hkPackedVector3_unpack(const void* src, __m128* out)
{
    __m128i packed = _mm_castpd_si128(_mm_load_sd((const double*)src));
    __m128i widened = _mm_unpacklo_epi16(_mm_setzero_si128(), packed);
    __m128 floats = _mm_cvtepi32_ps(widened);
    __m128i last = _mm_shuffle_epi32(widened, 0xff);
    *out = _mm_mul_ps(_mm_castsi128_ps(last), floats);
}
}   // namespace ns_hkPackedVector3_unpack
