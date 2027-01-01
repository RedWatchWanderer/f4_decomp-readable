// PlayerCamera: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSTSmallArray_TESCameraState.h"
#include "layout/BSTSmartPointer_TESCameraState.h"

namespace layout {
struct PlayerCamera
{
    char pad00[0x28];
    BSTSmartPointer_TESCameraState spCurrentState;   // 0x28
    char pad30[0x34];
    BSPointerHandle_Actor hCameraTarget;   // 0x64
    BSTSmallArray_TESCameraState TempReturnStatesA;   // 0x68
    BSTSmartPointer_TESCameraState CameraStatesA[13];   // 0xe0
    char pad148[0x20];
    float fWorldFOV;   // 0x168
    char pad16c[0x4];
    float fFOVAdjustCurrent;   // 0x170
    char pad174[0x8];
    float fFOVAnimatorAdjust;   // 0x17c
    char pad180[0x29];
    bool bAdjustFOV;   // 0x1a9
    char pad1aa[0x6];
};   // 0x1b0
}
