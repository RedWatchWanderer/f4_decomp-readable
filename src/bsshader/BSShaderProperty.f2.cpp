// Functions of bsshader/BSShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1427bc430
namespace ns_BSShaderProperty_SetAlpha {
extern float real_3f800000;

float BSShaderProperty_SetAlpha(uint64_t arg1, float arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x28);
    const float value51 = real_3f800000;
    if (value1 < value51) {
        if (!(arg2 < value51)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0x7fffffff;
        }
    } else {
        if (arg2 < value51) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0x7fffffff;
        } else {
            if (!(value1 >= value51)) {
                if (!(arg2 < value51)) {
                    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0x7fffffff;
                }
            }
        }
    }
    *reinterpret_cast<float*>(arg1 + 0x28) = arg2;
    return value51;
}
}   // namespace ns_BSShaderProperty_SetAlpha

// @f4 0x1427bc8e0
namespace ns_BSShaderProperty_ProcessFadingLODFeature_float_float_float_float {
template<class T> inline T Smaller(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Larger(const T& a, const T& b) { return a > b ? a : b; }

class BSShaderProperty
{
protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float& afFadeAmount);
};

// src: PC_PDB_2019 0x1427bc8e0
bool BSShaderProperty::ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float& afFadeAmount)
{
    if (afCurrentLod > afFadeEnd)
    {
        afFadeAmount = 0.0f;
        return false;
    }
    if (afCurrentLod >= afFadeStart && afCurrentLod <= afFadeEnd)
    {
        const float ratio = (afCurrentLod - afFadeEnd) / (afFadeStart - afFadeEnd);
        afFadeAmount = Smaller(Larger(ratio, 0.0f), 1.0f);
    }
    else
    {
        afFadeAmount = 1.0f;
    }
    return true;
}
}   // namespace ns_BSShaderProperty_ProcessFadingLODFeature_float_float_float_float
