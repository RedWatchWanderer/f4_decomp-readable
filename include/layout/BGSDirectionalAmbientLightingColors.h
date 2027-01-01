// BGSDirectionalAmbientLightingColors: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BGSDirectionalAmbientLightingColors
{
    char pad00[0x1c];
    float fFresnelPower;   // 0x1c
};   // 0x20
}
