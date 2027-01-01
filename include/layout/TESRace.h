// TESRace: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BSFixedString_BSTArrayHeapAllocator.h"
#include "layout/RACE_DATA.h"

namespace layout {
struct TESRace_BodyMorphData;

struct TESRace
{
    char pad00[0x180];
    RACE_DATA Data;   // 0x180
    char pad280[0x3b0];
    BSTArray_BSFixedString_BSTArrayHeapAllocator pPhonemeTargetsA;   // 0x630
    char pad648[0x60];
    TESRace_BodyMorphData* pBodyMorphData[2];   // 0x6a8
    char pad6b8[0x20];
};   // 0x6d8
}
