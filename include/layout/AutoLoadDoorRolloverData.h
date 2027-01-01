// AutoLoadDoorRolloverData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSLocalizedString.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"

namespace layout {
struct AutoLoadDoorRolloverData
{
    BSPointerHandle_TESObjectREFR hAutoLoadDoor;   // 0x00
    char pad04[0x4];
    BGSLocalizedString DoorRolloverText;   // 0x08
};   // 0x10
}
