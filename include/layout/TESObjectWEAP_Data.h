// TESObjectWEAP::Data: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSImpactDataSet;
class BGSZoomData;

namespace layout {
struct TESObjectWEAP_RangedData;

struct TESObjectWEAP_Data
{
    char pad00[0x58];
    ::BGSImpactDataSet* pImpactDataSet;   // 0x58
    char pad60[0x30];
    ::BGSZoomData* pZoomData;   // 0x90
    TESObjectWEAP_RangedData* pRangedData;   // 0x98
    char pada0[0x2c];
    float fReach;   // 0xcc
    char padd0[0x67];
    char eType;   // 0x137
};   // 0x138
}
