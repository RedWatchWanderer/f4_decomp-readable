// TESNPC: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ACTOR_BASE_DATA.h"

class TESRace;

namespace layout {
struct BSTHashMap_unsigned_int_Transform;
struct BSTHashMap_unsigned_int_float;

struct TESNPC
{
    char pad00[0x70];
    ACTOR_BASE_DATA actorData;   // 0x70
    char pad84[0x134];
    ::TESRace* pFormRace;   // 0x1b8
    char pad1c0[0x120];
    BSTHashMap_unsigned_int_Transform* pFacialBoneRegionSliderValues;   // 0x2e0
    char pad2e8[0x10];
    BSTHashMap_unsigned_int_float* pMorphSliderValues;   // 0x2f8
    char pad300[0x8];
};   // 0x308
}
