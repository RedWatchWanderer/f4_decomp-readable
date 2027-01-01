// BGSLightingTemplate: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSDirectionalAmbientLightingColors.h"
#include "layout/INTERIOR_DATA.h"

class BGSGodRays;

namespace layout {
struct BGSLightingTemplate
{
    char pad00[0x20];
    INTERIOR_DATA Data;   // 0x20
    char padac[0x4];
    ::BGSGodRays* pGodRays;   // 0xb0
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;   // 0xb8
};   // 0xd8
}
