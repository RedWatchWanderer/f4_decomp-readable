// TESCombatStyle: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatStyleCloseRangeData.h"
#include "layout/CombatStyleFlightData.h"
#include "layout/CombatStyleGeneralData.h"
#include "layout/CombatStyleMeleeData.h"

namespace layout {
struct TESCombatStyle
{
    char pad00[0x20];
    CombatStyleGeneralData GeneralData;   // 0x20
    CombatStyleMeleeData MeleeData;   // 0x50
    char pad78[0x4];
    CombatStyleCloseRangeData CloseRangeData;   // 0x7c
    char pada8[0x18];
    CombatStyleFlightData FlightData;   // 0xc0
    unsigned int uiFlags;   // 0xe0
    char pade4[0x4];
};   // 0xe8
}
