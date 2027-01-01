// Functions of bspathfinding/BSPathingGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSPathingLocation.h"
#include "types/BSPathingGoal.h"

// @f4 0x142503660  bspathfinding/BSPathingGoal.cpp:63

struct Target
{
    float BSPathingGoal_GetZAngle(const NiPoint3& point, float fallback) const;

    NiPoint3 TargetPoint; // 0x00, holds the fixed angle in x for mode 4
    uint8_t  unk0C[0x2F];
    uint8_t  Location_uiClientData;    // 0x3B, bits 2-3 select the mode
};

// The angle from the point towards the target, or the fallback when it has none.
float Target::BSPathingGoal_GetZAngle(const NiPoint3& point, float fallback) const
{
    float result = fallback;
    uint32_t mode = Location_uiClientData & 0xC;
    if (mode != 4)
    {
        if (mode == 8 || mode == 0xC)
        {
            NiPoint3 vec;
            vec.x = TargetPoint.x - point.x;
            vec.y = TargetPoint.y - point.y;
            vec.z = TargetPoint.z - point.z;
            if (vec.x != 0.0f || vec.y != 0.0f)
            {
                result = vec.GetZAngleFromVector();
                if (result > 3.14159265f)
                {
                    result = fmodf(result - -3.14159265f, 6.28318531f) - 3.14159265f;
                }
                else if (result < -3.14159265f)
                {
                    result = fmodf(result - -3.14159265f, 6.28318531f) + 3.14159265f;
                }
            }
        }
    }
    else
    {
        result = TargetPoint.x;
    }
    return result;
}

// @f4 0x142503730  bspathfinding/BSPathingGoal.cpp:98
namespace ns_BSPathingGoal_ComputeTargetAngle {
extern float const NI_HALF_PI_BSPathingGoal;
extern float const real_40490fdb;

void BSWrap(float&, float, float);

inline void StoreAndWrap(float& target, float value, float lo, float hi) {
    target = value;
    BSWrap(target, lo, hi);
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    float GetZAngleFromVector() const;
    float Length() const { return sqrtf(x*x + y*y + z*z); }
};

class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    struct { char locationData[43]; unsigned char flags; } Location;
    void ComputeTargetAngle(const NiPoint3&, const NiPoint3&, float, NiPoint3&) const;
};

// src: PC_PDB_2019 0x142503730
void BSPathingGoal::ComputeTargetAngle(const NiPoint3& arLocation, const NiPoint3& arEuler, float afLookingHeight, NiPoint3& arRetAngle) const {
    arRetAngle.Set(0, 0, arEuler.z);
    switch (Location.flags & 12) {
    case 4: arRetAngle.z = TargetPoint.x; break;
    case 8:
    case 12: {
        NiPoint3 vec(TargetPoint.x - arLocation.x, TargetPoint.y - arLocation.y,
                     TargetPoint.z - (arLocation.z + afLookingHeight));
        float upper;
        if (vec.x != 0.0f || vec.y != 0.0f) {
            float angle = vec.GetZAngleFromVector();
            float lo = -3.1415927f;
            upper = real_40490fdb;
            StoreAndWrap(arRetAngle.z, angle, lo, upper);
        } else {
            upper = 3.1415927f;
        }
        if ((Location.flags & 12) == 8) {
            float sine = vec.z / vec.Length();
            float pitch = sine > -1.0f ? (sine < 1.0f ? asinf(sine) : NI_HALF_PI_BSPathingGoal) : -NI_HALF_PI_BSPathingGoal;
            StoreAndWrap(arRetAngle.x, -pitch, -3.1415927f, upper);
        }
        break;
    }
    }
}
}   // namespace ns_BSPathingGoal_ComputeTargetAngle

// @f4 0x142503940  bspathfinding/BSPathingGoal.cpp:49
void BSPathingGoal_SetPointToFace(BSPathingGoal* self, uint64_t arPoint, float afTolerance)
{
    NiPoint3* pNiPoint3 = reinterpret_cast<NiPoint3*>(arPoint);
    self->Location.uiClientData = (self->Location.uiClientData & 0xfb);
    self->Location.uiClientData = (self->Location.uiClientData | 8);
    const float value81 = 1.17549435e-38f;
    const uint32_t value151 = reinterpret_cast<const uint32_t&>(pNiPoint3->x);
    *reinterpret_cast<uint32_t*>(&self->TargetPoint.x) = value151;
    const uint32_t value191 = reinterpret_cast<const uint32_t&>(pNiPoint3->y);
    *reinterpret_cast<uint32_t*>(&self->TargetPoint.y) = value191;
    const uint32_t value251 = reinterpret_cast<const uint32_t&>(pNiPoint3->z);
    *reinterpret_cast<uint32_t*>(&self->TargetPoint.z) = value251;
    if (afTolerance != value81) {
        self->fTargetAngleTolerance = afTolerance;
    }
}
