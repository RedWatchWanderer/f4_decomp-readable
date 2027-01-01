// BGSProcessParams: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class Actor;
class BGSPackageDataList;
class TESQuest;

namespace layout {
struct BGSProcessParams
{
    ::Actor* rProcessingActor;   // 0x00
    ::TESQuest* pQuest;   // 0x08
    ::BGSPackageDataList* PackageData;   // 0x10
    char pad18[0x14];
    int eProcessLevel;   // 0x2c
    char pad30[0x8];
};   // 0x38
}
