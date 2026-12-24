// Functions of shared/formulas/MagicFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"

// @f4 0x140665f20
namespace ns_MagicFormulas_CalcWortcraftMagnitude {
extern SettingT<GameSettingCollection> fWortcraftStrCostDenom;

class MagicFormulas {
public:
    static int CalcWortcraftMagnitude(float magnitude, int skill);
};

// src: PC_PDB_2019 0x140665f20
int MagicFormulas::CalcWortcraftMagnitude(float magnitude, int skill)
{
    const float strengthCost = fWortcraftStrCostDenom.uValue.f;
    const float scale = strengthCost > 0.0f ? strengthCost : 1.0f;
    const float divisor = static_cast<float>(skill) / scale;
    return static_cast<int>(magnitude / (divisor != 0.0f ? divisor : 1.0f));
}
}   // namespace ns_MagicFormulas_CalcWortcraftMagnitude

// @f4 0x140665f80
namespace ns_MagicFormulas_CalcConstantEffectMagnitude {
extern float fMagicCEEnchantMagOffset_uValue_str;
extern float real_3f000000;
extern float real_3f800000;

float MagicFormulas_CalcConstantEffectMagnitude(float a, float b)
{
    float v = a * b;
    v = v + fMagicCEEnchantMagOffset_uValue_str;
    v = v + real_3f000000;
    int truncated = (int)v;
    float result = (float)truncated;
    float frac = v - result;
    if (frac < 0.0f)
        result = result - real_3f800000;
    return result;
}
}   // namespace ns_MagicFormulas_CalcConstantEffectMagnitude
