// CombatStyleCloseRangeData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatStyleCloseRangeData
{
    float fCircleMult;   // 0x00
    float fFallbackMult;   // 0x04
    char pad08[0x4];
    float fStalkTimeMult;   // 0x0c
    float fChargeDistanceMult;   // 0x10
    float fFlipThrowProbability;   // 0x14
    float fSprintChargeProbability;   // 0x18
    float fSideswipeProbability;   // 0x1c
    float fDisengageProbability;   // 0x20
    unsigned int iThrowMaxTargets;   // 0x24
    char pad28[0x4];
};   // 0x2c
}
