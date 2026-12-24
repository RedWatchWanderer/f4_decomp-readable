// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419bec40
namespace ns_hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration {
struct Layout
{
    char pad00[0xc0];
    float total;
    float first;
    float second;
};

void hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration(Layout* layout, float* outFirst, float* outSecond)
{
    float first = layout->first;
    float sum = first + layout->second;

    if (sum > layout->total)
    {
        float scaled = layout->total / sum * first;
        *outFirst = scaled;
        *outSecond = layout->total - scaled;
    }
    else
    {
        *outFirst = first;
        *outSecond = layout->second;
    }
}
}   // namespace ns_hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration

// @f4 0x1419bec90
namespace ns_hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState {
// src: PC_PDB_2019 0x1419bec90  hkEnum<hkbGeneratorTransitionEffect::ChildState,signed char>::operator hkbGeneratorTransitionEffect::ChildState() const
struct hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState
{
    int8_t value;             // 0x00
    int get() const;
};

int hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState::get() const
{
    return value;
}
}   // namespace ns_hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState
