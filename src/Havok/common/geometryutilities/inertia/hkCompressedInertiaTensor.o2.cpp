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
