// TESWorldSpace: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSEncounterZone;

namespace layout {
struct TESWorldSpace
{
    char pad00[0x14];
    unsigned int iFormID;   // 0x14
    char pad18[0x70];
    unsigned char cFlags;   // 0x88
    char pad89[0x18f];
    float fDefaultLandHeight;   // 0x218
    float fDefaultWaterHeight;   // 0x21c
    char pad220[0x8];
    ::BGSEncounterZone* pEncounterZone;   // 0x228
    char pad230[0x88];
    float fNorthRotation;   // 0x2b8
    char pad2bc[0x14];
};   // 0x2d0
}
