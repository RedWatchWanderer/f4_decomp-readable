// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420078c0
namespace ns_GetClampedSourceWSCounterActAngle {
float GetClampedSourceWSCounterActAngle(float value, float limit)
{
    if (limit > 0.0f)
    {
        if (value < 0.0f)
            return 0.0f;
        if (value > limit)
            return limit;
        return value;
    }
    if (value < limit)
        return limit;
    if (value > 0.0f)
        return 0.0f;
    return value;
}
}   // namespace ns_GetClampedSourceWSCounterActAngle

// @f4 0x1420078f0
namespace ns_hkMath_clamp_float_int_float {
float hkMath_clamp_float_int_float(float value, int minValue, float maxValue)
{
    float minFloat = (float)minValue;
    if (value < minFloat)
        return minFloat;
    if (value > maxValue)
        return maxValue;
    return value;
}
}   // namespace ns_hkMath_clamp_float_int_float

// @f4 0x142007910
namespace ns_hkMath_clamp_float_float_int {
float hkMath_clamp_float_float_int(float x, float mi, int ma)
{
    if (x < mi)
        return mi;
    float limit = static_cast<float>(ma);
    if (x > limit)
        return limit;
    return x;
}
}   // namespace ns_hkMath_clamp_float_float_int

// @f4 0x142007e20
namespace ns_WrapForNoYawLimit {
class BSDirectAtModifier {
public:
    char modifierState[0xc4];
    float m_headingOffset;
};

extern hkBool HasHeadingLimits_BSDirectAtModifier(const BSDirectAtModifier& arMod);
namespace BSCustomUtils { void Wrap(float& arVal, float aMinC, float aMaxC); }

// External linkage retains the standalone definition of the unit-local function.
// src: PC_PDB_2019 0x142007e20
hkBool WrapForNoYawLimit(BSDirectAtModifier& arMod, float& aYawTargetOffset)
{
    const float pi = 3.14159265358979323846f;
    hkBool adjusted = false;
    if (!HasHeadingLimits_BSDirectAtModifier(arMod) &&
        (hkMath::fabs(aYawTargetOffset) > pi / 2 || hkMath::fabs(arMod.m_headingOffset) > pi / 2)) {
        float wrappedHeading = aYawTargetOffset;
        float wrappedOffset = arMod.m_headingOffset;
        BSCustomUtils::Wrap(wrappedHeading, 0.0f, 2 * pi);
        BSCustomUtils::Wrap(wrappedOffset, 0.0f, 2 * pi);
        if (hkMath::fabs(wrappedHeading - wrappedOffset) < pi) {
            aYawTargetOffset = wrappedHeading;
            adjusted = true;
            arMod.m_headingOffset = wrappedOffset;
        }
    }
    return adjusted;
}
}   // namespace ns_WrapForNoYawLimit
