// CombatStyleGeneralData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatStyleGeneralData
{
    float fOffensiveMult;   // 0x00
    float fDefensiveMult;   // 0x04
    float fGroupOffensiveMult;   // 0x08
    float fMeleeScoreMult;   // 0x0c
    char pad10[0x4];
    float fRangedScoreMult;   // 0x14
    char pad18[0x4];
    float fUnarmedScoreMult;   // 0x1c
    char pad20[0x4];
    float fAvoidThreatChance;   // 0x24
    float fDodgeThreatChance;   // 0x28
    float fEvadeThreatChance;   // 0x2c
};   // 0x30
}
