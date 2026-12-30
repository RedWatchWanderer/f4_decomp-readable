// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419bec40
struct hkbGeneratorTransitionEffect
{
    char pad00[0xc0];
    float m_duration;
    float m_effectiveBlendInDuration;
    float m_effectiveBlendOutDuration;
};

void hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration(hkbGeneratorTransitionEffect* layout, float* outFirst, float* outSecond)
{
    float first = layout->m_effectiveBlendInDuration;
    float sum = first + layout->m_effectiveBlendOutDuration;

    if (sum > layout->m_duration)
    {
        float scaled = layout->m_duration / sum * first;
        *outFirst = scaled;
        *outSecond = layout->m_duration - scaled;
    }
    else
    {
        *outFirst = first;
        *outSecond = layout->m_effectiveBlendOutDuration;
    }
}

// @f4 0x1419bec90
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
