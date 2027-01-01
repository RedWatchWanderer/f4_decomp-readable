// CombatCoveredPathParameters: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatCoveredPathParameters
{
    float fAdvanceDistance;   // 0x00
    float fStopDistance;   // 0x04
    float fActorHeading;   // 0x08
    unsigned int uiCoverKey;   // 0x0c
};   // 0x10
}
