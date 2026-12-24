// Functions of Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141f76f70
namespace ns_hkpRackAndPinionConstraintData_getType {
// The constraint-data hierarchy only needs the virtual slot that this function occupies;
// the rest of the class is irrelevant to the value it returns.
class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    // src: PC_PDB_2019 0x141f76f70
    virtual int getType() const;
};

int hkpRackAndPinionConstraintData::getType() const
{
    return 0x15;
}
}   // namespace ns_hkpRackAndPinionConstraintData_getType

// @f4 0x141f76f80
namespace ns_hkpRackAndPinionConstraintData_isValid {
// src: PC_PDB_2019 0x141f76f80
class hkBool
{
public:
    hkBool(bool b) { m_bool = (char)b; }
    char m_bool;
};

class hkRotationf
{
public:
    bool isOrthonormal(float epsilon = 1e-5f) const;
    __m128 m_col[3];
};

namespace hkMath
{
    __forceinline float fabs(const float& r)
    {
        __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1)));
    }
    __forceinline __m128 quadFabs(__m128 v)
    {
        return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    }
    __forceinline bool equal(float x, float y, float tolerance2 = 1.192092896e-07f)
    {
        __m128 vx = _mm_load_ss(&x);
        __m128 vy = _mm_load_ss(&y);
        __m128 vt = _mm_load_ss(&tolerance2);
        __m128 d = quadFabs(_mm_sub_ss(vx, vy));
        return !_mm_ucomigt_ss(d, vt);
    }
}

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    char pad08[0x18];
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    char pad20[0x10];
    hkRotationf m_rotationA;   // +0x30
    __m128 m_translationA;     // +0x60
    hkRotationf m_rotationB;   // +0x70
    __m128 m_translationB;     // +0xa0
    char padb0[4];
    float m_pinionRadiusOrScrewPitch; // +0xb4
    char padb8[8];
    virtual hkBool isValid() const;
};

hkBool hkpRackAndPinionConstraintData::isValid() const
{
    return m_rotationA.isOrthonormal() && m_rotationB.isOrthonormal() && !hkMath::equal(0.0f, m_pinionRadiusOrScrewPitch);
}
}   // namespace ns_hkpRackAndPinionConstraintData_isValid
