// EffectShaderData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct EffectShaderData
{
    char pad00[0x20];
    float fFillAlphaPulseAmplitude;   // 0x20
    float fFillAlphaPulseFrequency;   // 0x24
    char pad28[0x20];
    float fEdgeAlphaPulseAmplitude;   // 0x48
    float fEdgeAlphaPulseFrequency;   // 0x4c
    char pad50[0x58];
};   // 0xa8
}
