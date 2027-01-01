// TESObjectCELL: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_AutoWater.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"

namespace layout {
struct TESObjectCELL
{
    char pad00[0x14];
    unsigned int iFormID;   // 0x14
    char pad18[0x28];
    unsigned short sCellFlags;   // 0x40
    char pad42[0x6];
    BSTSmartPointer_ExtraDataList spExtraList;   // 0x48
    char pad50[0x38];
    BSTSmartPointer_AutoWater spAutoWater;   // 0x88
    char pad90[0x60];
};   // 0xf0
}
