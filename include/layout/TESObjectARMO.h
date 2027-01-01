// TESObjectARMO: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_ArmorAddon.h"
#include "layout/TESObjectARMO_InstanceData.h"

namespace layout {
struct TESObjectARMO
{
    char pad00[0x14];
    unsigned int iFormID;   // 0x14
    char pad18[0x238];
    TESObjectARMO_InstanceData data;   // 0x250
    BSTArray_ArmorAddon ModelArray;   // 0x2a8
    TESObjectARMO* pTemplate;   // 0x2c0
    char pad2c8[0x18];
};   // 0x2e0
}
