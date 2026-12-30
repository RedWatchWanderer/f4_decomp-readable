// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x1406c7d90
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

// @f4 0x1406c7e70
// A three-component vector.  src: reasoned name
struct NiPoint3
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

// A cubic polynomial curve plus a plane constraint.  src: reasoned name
struct BSPathingSpline
{
    NiPoint3 c3;    // 0x00
    NiPoint3 c2;    // 0x0c
    NiPoint3 c1;    // 0x18
    NiPoint3 c0;    // 0x24
    float SplineDelta_x;  // 0x30
    float SplineDelta_y;  // 0x34
    float SplineDelta_z;  // 0x38
    float fOneOverDeltaSqrXYLength;   // 0x3c
    void Interpolate(float t, float* out) const;
};

// src: reasoned name — evaluates the curve at t and writes the point plus offset.
void BSPathingSpline::Interpolate(float t, float* out) const
{
    float x = ((c3.x * t + c2.x) * t + c1.x) * t;
    float y = ((c3.y * t + c2.y) * t + c1.y) * t;
    float z = ((c3.z * t + c2.z) * t + c1.z) * t;

    out[0] = x;
    out[1] = y;
    out[2] = z;

    if (fOneOverDeltaSqrXYLength != FLT_MAX)
        out[2] = (y * SplineDelta_y + x * SplineDelta_x) * SplineDelta_z * fOneOverDeltaSqrXYLength;

    out[0] = x + c0.x;
    out[1] = y + c0.y;
    out[2] = c0.z + out[2];
}

// @f4 0x1406c8120
extern const float real_00800000;  // FLT_MIN, "no value" sentinel

struct BSPathingRequest
{
    char    pad00[0x48];
    float   Goal_TargetPoint_x;      // 48
    char    pad4C[0x8];
    float   Goal_fTargetAngleTolerance;  // 54
    char    pad58[0x2b];
    uint8_t Goal_Location_uiClientData;     // 83
    void SetGoalAngleToFace(float value, float secondary);
};

void BSPathingRequest::SetGoalAngleToFace(float value, float secondary)
{
    Goal_Location_uiClientData &= ~8;
    Goal_Location_uiClientData |= 4;
    if (secondary != real_00800000)
    {
        Goal_TargetPoint_x = value;
        Goal_fTargetAngleTolerance = secondary;
    }
    else
    {
        Goal_TargetPoint_x = value;
    }
}
