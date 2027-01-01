// BGSCameraShot::CAMERA_SHOT_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BGSCameraShot_CAMERA_SHOT_DATA
{
    int eCameraAction;   // 0x00
    char pad04[0x8];
    unsigned int iFlags;   // 0x0c
    float fPlayerTimeMult;   // 0x10
    float fTargetTimeMult;   // 0x14
    float fGlobalTimeMult;   // 0x18
    float fMaxTime;   // 0x1c
    float fMinTime;   // 0x20
    float fTargetPercentBetweenActors;   // 0x24
    float fNearTargetDistance;   // 0x28
    float fLocationSpring;   // 0x2c
    float fTargetSpring;   // 0x30
    float fRotationOffsetX;   // 0x34
    float fRotationOffsetY;   // 0x38
    float fRotationOffsetZ;   // 0x3c
};   // 0x40
}
