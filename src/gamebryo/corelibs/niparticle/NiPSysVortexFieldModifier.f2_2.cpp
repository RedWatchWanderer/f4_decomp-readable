// Functions of gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c7cf80
namespace ns_NiPSysVortexFieldModifier_VortexDirection {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    NiPoint3 UnitCross(const NiPoint3& pt) const;

    float x, y, z;
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x141c7cf80 (Gamebryo/CoreLibs/NiParticle/NiPSysVortexFieldModifier.cpp)
class NiPSysVortexFieldModifier
{
public:
    NiPoint3 VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle);
};

// The direction a particle is pushed around the vortex axis: perpendicular to both the axis and the
// particle's offset from it (no push for a particle on the axis).
NiPoint3 NiPSysVortexFieldModifier::VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle)
{
    NiPoint3 kOffset = kParticle - kVortexPos;
    NiPoint3 kRadial = kOffset - kDirection * (kDirection * kOffset);
    if (kRadial == NiPoint3_ZERO_2)
        return kRadial;
    return kDirection.UnitCross(kRadial);
}
}   // namespace ns_NiPSysVortexFieldModifier_VortexDirection

// @f4 0x142af3ea0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysVortexFieldModifier

// @f4 0x142af3ec0
namespace ns_init_ISQRT_FACTOR_NiPSysVortexFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysVortexFieldModifier;

void init_ISQRT_FACTOR_NiPSysVortexFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysVortexFieldModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysVortexFieldModifier
