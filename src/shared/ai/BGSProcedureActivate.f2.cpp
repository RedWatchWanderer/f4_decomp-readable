// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x1406c7d90
namespace ns_GetAngleDelta_BGSProcedureActivate {
extern float TWOPI_BGSProcedureActivate; // 2 pi

// The turn from angle a to angle b as a distance and a direction: returns distance * direction,
// where the distance is taken the short way round.
float GetAngleDelta(float a, float b)
{
    float direction = 0.0f;
    float diff = b - a;
    if (diff != 0.0f)
    {
        direction = 1.0f;
        if (!(diff >= 0.0f))
        {
            if (diff > -3.1415927f)
            {
                diff = -diff;
                direction = -1.0f;
            }
            else
            {
                diff = diff + TWOPI_BGSProcedureActivate;
            }
        }
        else if (diff > 3.1415927f)
        {
            diff = TWOPI_BGSProcedureActivate - diff;
            direction = -1.0f;
        }
    }
    return direction * diff;
}
}   // namespace ns_GetAngleDelta_BGSProcedureActivate

// @f4 0x1406c7e70
namespace ns_BSPathingSpline_Interpolate {
// A three-component vector.  src: reasoned name
struct Vec3
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

// A cubic polynomial curve plus a plane constraint.  src: reasoned name
struct Curve
{
    Vec3 m_kC0;    // 0x00
    Vec3 m_kC1;    // 0x0c
    Vec3 m_kC2;    // 0x18
    Vec3 m_kC3;    // 0x24
    float m_fPlaneX;  // 0x30
    float m_fPlaneY;  // 0x34
    float m_fPlaneZ;  // 0x38
    float m_fLimit;   // 0x3c
};

// src: reasoned name — evaluates the curve at t and writes the point plus offset.
void BSPathingSpline_Interpolate(const Curve* self, float t, float* out)
{
    float x = ((self->m_kC0.x * t + self->m_kC1.x) * t + self->m_kC2.x) * t;
    float y = ((self->m_kC0.y * t + self->m_kC1.y) * t + self->m_kC2.y) * t;
    float z = ((self->m_kC0.z * t + self->m_kC1.z) * t + self->m_kC2.z) * t;

    out[0] = x;
    out[1] = y;
    out[2] = z;

    if (self->m_fLimit != FLT_MAX)
        out[2] = (y * self->m_fPlaneY + x * self->m_fPlaneX) * self->m_fPlaneZ * self->m_fLimit;

    out[0] = x + self->m_kC3.x;
    out[1] = y + self->m_kC3.y;
    out[2] = self->m_kC3.z + out[2];
}
}   // namespace ns_BSPathingSpline_Interpolate

// @f4 0x1406c8120
namespace ns_BSPathingRequest_SetGoalAngleToFace {
extern const float real_00800000;  // FLT_MIN, "no value" sentinel

struct TimedValueOwner
{
    char    pad00[0x48];
    float   fValue;      // 48
    char    pad4C[0x8];
    float   fSecondary;  // 54
    char    pad58[0x2b];
    uint8_t ucFlags;     // 83
};

void BSPathingRequest_SetGoalAngleToFace(TimedValueOwner* owner, float value, float secondary)
{
    owner->ucFlags &= ~8;
    owner->ucFlags |= 4;
    if (secondary != real_00800000)
    {
        owner->fValue = value;
        owner->fSecondary = secondary;
    }
    else
    {
        owner->fValue = value;
    }
}
}   // namespace ns_BSPathingRequest_SetGoalAngleToFace
