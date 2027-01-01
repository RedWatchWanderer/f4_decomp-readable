// Functions of gamebryo/corelibs/nimain/NiQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x141ba8c10  gamebryo/corelibs/nimain/NiQuaternion.cpp:263
namespace ns_NiQuaternion_Slerp {
// src: PC_PDB_2019 (NiQuaternion)
class NiQuaternion
{
public:
    static __forceinline float Dot(const NiQuaternion& p, const NiQuaternion& q)
    {
        return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
    }

    __forceinline void Normalize()
    {
        float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }

    void Slerp(float t, const NiQuaternion& p, const NiQuaternion& q);

    float m_fW;   // 00
    float m_fX;   // 04
    float m_fY;   // 08
    float m_fZ;   // 0c
};

// src: reasoned (the parameter warp of the fast slerp below; fCos is the attenuated cosine)
static __forceinline float CounterWarp(float t, float fCos)
{
    const float WORST_CASE_SLOPE = 0.58549219f;
    float fFactor = 1.0f - fCos;
    fFactor *= fFactor;
    float fK = WORST_CASE_SLOPE * fFactor;
    return t * (fK * t * (2.0f * t - 3.0f) + 1.0f + fK);
}

// src: PC_PDB_2019 0x141ba8c10 (Gamebryo/CoreLibs/NiMain/NiQuaternion.cpp)
// Fast slerp: a normalized lerp whose parameter is warped by a cubic so the result follows the arc closely
// (the published "hacking quaternions" correction; p and q are unit length with a non-negative dot product).
void NiQuaternion::Slerp(float t, const NiQuaternion& p, const NiQuaternion& q)
{
    const float ATTENUATION = 0.82279687f;

    float fCos = Dot(p, q);
    fCos *= ATTENUATION;
    float fTPrime;
    if (t <= 0.5f)
        fTPrime = CounterWarp(t, fCos);
    else
        fTPrime = 1.0f - CounterWarp(1.0f - t, fCos);

    m_fW = p.m_fW + (q.m_fW - p.m_fW) * fTPrime;
    m_fX = p.m_fX + (q.m_fX - p.m_fX) * fTPrime;
    m_fY = p.m_fY + (q.m_fY - p.m_fY) * fTPrime;
    m_fZ = p.m_fZ + (q.m_fZ - p.m_fZ) * fTPrime;
    Normalize();
}
}   // namespace ns_NiQuaternion_Slerp

// @f4 0x141ba8e90  gamebryo/corelibs/nimain/NiQuaternion.cpp:61
namespace ns_NiQuaternion_Log {
struct NiQuaternion{float m_fW,m_fX,m_fY,m_fZ;NiQuaternion(){} };
inline float ClampedACos(float x){if(x>-1.0f){if(x<1.0f)return acosf(x);return 0.0f;}return 3.1415927410125732f;}
NiQuaternion NiQuaternion_Log(const NiQuaternion& q){
 float angle=ClampedACos(q.m_fW);float sine=sinf(angle);float coeff;
 if(fabsf(sine)<0.001f)coeff=1.0f;else coeff=angle/sine;
 NiQuaternion result;result.m_fW=0.0f;result.m_fX=coeff*q.m_fX;result.m_fY=coeff*q.m_fY;result.m_fZ=coeff*q.m_fZ;return result;
}
}   // namespace ns_NiQuaternion_Log

// @f4 0x141ba8f50  gamebryo/corelibs/nimain/NiQuaternion.cpp:77
#pragma push_macro("NI_PI")
namespace ns_NiQuaternion_Intermediate {

// src: Gamebryo 2.6, CoreLibs/NiMain/NiMath.h, Win32/NiMath.inl
#define NI_PI 3.1415926535897932f
inline float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return float(acos(fValue));
        else
            return 0.0f;
    }
    else
    {
        return NI_PI;
    }
}

inline float NiSin(float fRadians)
{
    return float(sin(fRadians));
}

// src: PC_PDB_2019 0x141ba8f50 (NiQuaternion, Size=0x10); Gamebryo 2.6 NiQuaternion.h
class NiQuaternion
{
public:
    // src: Gamebryo 2.6 NiQuaternion.cpp:25-28,35-39
    NiQuaternion(float w, float x, float y, float z) :
        m_fW(w), m_fX(x), m_fY(y), m_fZ(z)
    {
    }

    NiQuaternion operator+(const NiQuaternion& q) const
    {
        return NiQuaternion(m_fW + q.m_fW, m_fX + q.m_fX,
            m_fY + q.m_fY, m_fZ + q.m_fZ);
    }

    NiQuaternion operator*(const NiQuaternion& q) const
    {
        return NiQuaternion(*this) *= q;
    }

    // src: PC_PDB_2019 0x140805f60 NiQuaternion.inl; Gamebryo 2.6 NiQuaternion.cpp:80-86
    NiQuaternion& operator*=(const NiQuaternion& q)
    {
        float w = m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ;
        float x = m_fW * q.m_fX + m_fX * q.m_fW + m_fY * q.m_fZ - m_fZ * q.m_fY;
        float y = m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - m_fX * q.m_fZ;
        float z = m_fW * q.m_fZ + m_fZ * q.m_fW + m_fX * q.m_fY - m_fY * q.m_fX;

        m_fW = w;
        m_fX = x;
        m_fY = y;
        m_fZ = z;
        return *this;
    }

    // src: Gamebryo 2.6 NiQuaternion.cpp:22,89-109
    static NiQuaternion UnitInverse(const NiQuaternion& p)
    {
        return NiQuaternion(p.m_fW, -p.m_fX, -p.m_fY, -p.m_fZ);
    }

    static NiQuaternion Log(const NiQuaternion& q)
    {
        float angle = NiACos(q.m_fW);
        float sn = NiSin(angle);
        float coeff = NiAbs(sn) < 1e-03f ? 1.0f : angle / sn;

        return NiQuaternion(0.0f, coeff * q.m_fX, coeff * q.m_fY, coeff * q.m_fZ);
    }

    static NiQuaternion Exp(const NiQuaternion& q);
    static NiQuaternion Intermediate(const NiQuaternion& q0,
        const NiQuaternion& q1, const NiQuaternion& q2);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

inline NiQuaternion operator*(float c, const NiQuaternion& q)
{
    return NiQuaternion(c * q.m_fW, c * q.m_fX, c * q.m_fY, c * q.m_fZ);
}

// src: PC_PDB_2019 0x141ba8f50; Gamebryo 2.6, CoreLibs/NiMain/NiQuaternion.cpp:111
NiQuaternion NiQuaternion::Intermediate(const NiQuaternion& q0,
    const NiQuaternion& q1, const NiQuaternion& q2)
{
    NiQuaternion inv = UnitInverse(q1);
    NiQuaternion exp = Exp(-0.25f * (Log(inv * q0) + Log(inv * q2)));

    return q1 * exp;
}
}   // namespace ns_NiQuaternion_Intermediate
#pragma pop_macro("NI_PI")

// @f4 0x141ba9290  gamebryo/corelibs/nimain/NiQuaternion.cpp:109
namespace ns_NiQuaternion_ToAngleAxis {
// Reference: FNV niquaternion.cpp GetAngleAndAxis; target has native float math and no volatile intermediates.
extern float acosf_2(float);
struct NiQuaternion {float m_fW,m_fX,m_fY,m_fZ;void NiQuaternion_ToAngleAxis(float* angle,NiPoint3* axis);};
void NiQuaternion::NiQuaternion_ToAngleAxis(float* angle,NiPoint3* axis){float square=m_fX*m_fX+m_fY*m_fY+m_fZ*m_fZ;float length=(float)sqrt(square);if(length<0.001f){*angle=0;axis->x = 0;axis->y = 0;axis->z = 0;return;}float scalar=m_fW;float half;if(scalar>-1.0f){if(scalar<1.0f)half=acosf_2(scalar);else half=0;}else half=3.1415927f;*angle=half*2.0f;float invLength=1.0f/length;axis->x = invLength*m_fX;axis->y = invLength*m_fY;axis->z = invLength*m_fZ;}
}   // namespace ns_NiQuaternion_ToAngleAxis

// @f4 0x141ba94c0  gamebryo/corelibs/nimain/NiQuaternion.cpp:131
class NiMatrix3
{
public:
    float m_pEntry[3][4];
    const float& operator()(unsigned int row, unsigned int col) const { return m_pEntry[row][col]; }
};
class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3& rot);
};
extern const int next_NiQuaternion[3];
inline float rotationSqrt(float value)
{
    return sqrtf(value);
}
// src: PC_PDB_2019 0x141ba94c0
void NiQuaternion::FromRotation(const NiMatrix3& rot)
{
    float fTrace = rot(0, 0) + rot(1, 1) + rot(2, 2);
    if (fTrace > 0.0f)
    {
        float root = rotationSqrt(fTrace + 1.0f);
        m_fW = 0.5f * root;
        root = 0.5f / root;
        m_fX = (rot(1, 2) - rot(2, 1)) * root;
        m_fY = (rot(2, 0) - rot(0, 2)) * root;
        m_fZ = (rot(0, 1) - rot(1, 0)) * root;
    }
    else
    {
        int i = 0;
        if (rot(1, 1) > rot(0, 0))
            i = 1;
        if (rot(2, 2) > rot(i, i))
            i = 2;
        int j = next_NiQuaternion[i];
        int k = next_NiQuaternion[j];
        float root = rotationSqrt(rot(i, i) - rot(j, j) - rot(k, k) + 1.0f);
        float* component[3] = { &m_fX, &m_fY, &m_fZ };
        *component[i] = 0.5f * root;
        root = 0.5f / root;
        m_fW = (rot(j, k) - rot(k, j)) * root;
        *component[j] = (rot(i, j) + rot(j, i)) * root;
        *component[k] = (rot(i, k) + rot(k, i)) * root;
    }
}


// @f4 0x142aeee90  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiQuaternion {
extern float ISQRT_ADDITIVE_CONSTANT_NiQuaternion;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiQuaternion()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_NiQuaternion = factor / sqrtf(divisor);
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiQuaternion

// @f4 0x142aeeeb0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
// Static initializer: ISQRT_FACTOR_NiQuaternion = -0.5 / (a * sqrt(a)) * b for the constants a (real_3f758559) and b
// (real_3f800a31).

extern float ISQRT_FACTOR_NiQuaternion;

void init_ISQRT_FACTOR_NiQuaternion()
{
	ISQRT_FACTOR_NiQuaternion = -0.5f / (sqrtf(0.959066f) * 0.959066f) * 1.000311f;
}
