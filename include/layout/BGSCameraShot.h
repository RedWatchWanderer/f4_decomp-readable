// BGSCameraShot: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSCameraShot_CAMERA_SHOT_DATA.h"
#include "layout/BSFixedString.h"
#include "layout/TESCondition.h"

namespace layout {
struct BGSCameraShot
{
    char pad00[0x1a];
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    BSFixedString cModel;   // 0x28
    char pad30[0x30];
    BGSCameraShot_CAMERA_SHOT_DATA Data;   // 0x60
    TESCondition Conditions;   // 0xa0
};   // 0xa8
}
