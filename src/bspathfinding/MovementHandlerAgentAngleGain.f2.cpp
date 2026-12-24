// Functions of bspathfinding/MovementHandlerAgentAngleGain in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1425473c0
namespace ns_Interpolate {
class NiQuaternion
{
public:
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion operator+(const NiQuaternion& rhs) const;
    float w, x, y, z;
};

static __forceinline NiQuaternion operator*(float s, const NiQuaternion& q)
{
    return NiQuaternion(s * q.w, s * q.x, s * q.y, s * q.z);
}

static __forceinline float Dot(const NiQuaternion& a, const NiQuaternion& b)
{
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}

namespace {

// src: PC_PDB_2019 0x1425473c0
void Interpolate(const NiQuaternion& arQuat0, const NiQuaternion& arQuat1, float afTime, NiQuaternion& arResult)
{
    const float one = 1.0f;
    if (afTime > one)
        afTime = one;
    else if (afTime < 0.0f)
        afTime = 0.0f;

    float sign = one;
    const float dot = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&arQuat1.w), _mm_set_ss(arQuat0.w)))
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.x)) * arQuat0.x
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.y)) * arQuat0.y
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.z)) * arQuat0.z;
    if (dot < 0.0f)
        sign = -1.0f;
    const float right = sign * afTime;
    const float left = one - afTime;
    arResult = (left * arQuat0) + (right * arQuat1);
    const float inverseLength = one / sqrtf(Dot(arResult, arResult));
    arResult.w *= inverseLength;
    arResult.x *= inverseLength;
    arResult.y *= inverseLength;
    arResult.z *= inverseLength;
}
}
}   // namespace ns_Interpolate

// @f4 0x142547560
namespace ns_WrapAngles {
extern const float DEG_90_MovementHandlerAgentAngleGain;
extern const float DEG_360_MovementHandlerAgentAngleGain;
extern const float DEG_180_MovementHandlerAgentAngleGain;
extern "C" float fmodf(float, float);

namespace {

float WrapAngle(float angle, float range)
{
    if (range < 0.0f)
        return angle;
    if (angle > range)
        return fmodf(angle, range);
    if (angle < 0.0f)
        return fmodf(angle, range) + range;
    return angle;
}

// src: PC_PDB_2019 0x142547560
void WrapAngles(float& arfAngle1, float& arfAngle2)
{
    float a1 = arfAngle1;
    if (fabsf(a1) <= DEG_90_MovementHandlerAgentAngleGain && fabsf(arfAngle2) <= DEG_90_MovementHandlerAgentAngleGain)
        return;

    float a2 = arfAngle2;
    a1 = WrapAngle(a1, DEG_360_MovementHandlerAgentAngleGain);
    a2 = WrapAngle(a2, DEG_360_MovementHandlerAgentAngleGain);

    if (fabsf(a2 - a1) < DEG_180_MovementHandlerAgentAngleGain) {
        arfAngle1 = a1;
        arfAngle2 = a2;
    }
}

} // namespace
}   // namespace ns_WrapAngles
