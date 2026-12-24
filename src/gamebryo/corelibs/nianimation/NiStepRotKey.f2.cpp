// Functions of gamebryo/corelibs/nianimation/NiStepRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c520a0
namespace ns_NiStepRotKey_Interpolate {
class NiQuaternion
{
public:
    NiQuaternion& operator=(const NiQuaternion& quat) { w = quat.w; x = quat.x; y = quat.y; z = quat.z; return *this; }

    float w, x, y, z;
};

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiRotKey : public NiAnimationKey
{
protected:
    NiQuaternion rotation;      // 0x04
};
class NiStepRotKey : public NiRotKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepRotKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    if (fraction < 1.0f)
        *static_cast<NiQuaternion*>(result) = static_cast<const NiStepRotKey*>(startKey)->rotation;
    else
        *static_cast<NiQuaternion*>(result) = static_cast<const NiStepRotKey*>(endKey)->rotation;
}
}   // namespace ns_NiStepRotKey_Interpolate

// @f4 0x142af21b0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiStepRotKey {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiStepRotKey;

void init_ISQRT_ADDITIVE_CONSTANT_NiStepRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiStepRotKey = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiStepRotKey

// @f4 0x142af21d0
namespace ns_init_ISQRT_FACTOR_NiStepRotKey {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiStepRotKey;

void init_ISQRT_FACTOR_NiStepRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiStepRotKey = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiStepRotKey
