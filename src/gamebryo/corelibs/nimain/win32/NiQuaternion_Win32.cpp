// Functions of gamebryo/corelibs/nimain/win32/NiQuaternion_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bc68c0
namespace ns_NiQuaternion_Exp {
// src: reasoned name unknown; kept as the placeholder.

// A rotation quaternion: w, then the vector part.
class Type {
public:
    Type(float afW, float afX, float afY, float afZ);

    static Type NiQuaternion_Exp(const Type& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// Sine and cosine of an angle.
inline void SinCos(float fAngle, float& fSin, float& fCos)
{
    fSin = sinf(fAngle);
    fCos = cosf(fAngle);
}

// The exponential of a pure quaternion: (cos |v|, sin |v| * v / |v|).
Type Type::NiQuaternion_Exp(const Type& q)
{
    float fAngle = sqrtf(q.m_fX * q.m_fX + q.m_fY * q.m_fY + q.m_fZ * q.m_fZ);
    float fSin, fCos;
    SinCos(fAngle, fSin, fCos);
    float fCoeff;
    if (fabsf(fSin) < 0.001f)
        fCoeff = 1.0f;
    else
        fCoeff = fSin / fAngle;
    return Type(fCos, fCoeff * q.m_fX, fCoeff * q.m_fY, fCoeff * q.m_fZ);
}
}   // namespace ns_NiQuaternion_Exp

// @f4 0x142aef9c0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiQuaternion_Win32 {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiQuaternion_Win32;

void init_ISQRT_ADDITIVE_CONSTANT_NiQuaternion_Win32()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiQuaternion_Win32 = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiQuaternion_Win32

// @f4 0x142aef9e0
namespace ns_init_ISQRT_FACTOR_NiQuaternion_Win32 {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiQuaternion_Win32;

void init_ISQRT_FACTOR_NiQuaternion_Win32()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiQuaternion_Win32 = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiQuaternion_Win32
