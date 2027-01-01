// HighProcessData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ActorMovementData.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSResource_RHandleType_Entry_LipSynchAnim.h"
#include "layout/NonMorphFaceManagement_InstanceData.h"

namespace layout {
struct HighProcessData
{
    NonMorphFaceManagement_InstanceData NonMorphChannelsInstance;   // 0x00
    char pad08[0x118];
    ActorMovementData MovementOutput;   // 0x120
    char pad170[0x8];
    BSPointerHandle_TESObjectREFR hLastExtDoorActivated;   // 0x178
    char pad17c[0xb8];
    BSPointerHandle_TESObjectREFR HeadTrackingTargets[6];   // 0x234
    bool HeadTrackingTargetFlags[6];   // 0x24c
    char pad252[0x2];
    float fHeadTrackTargetTimer;   // 0x254
    char pad258[0x1c];
    BSPointerHandle_TESObjectREFR hPathLookAtTarget;   // 0x274
    char pad278[0x228];
    BSResource_RHandleType_Entry_LipSynchAnim hLipSynchAnim;   // 0x4a0
    char pad4a8[0x4];
    float fActivateDoorFailedTimer;   // 0x4ac
    char pad4b0[0xe0];
    bool bActivateDoor;   // 0x590
    char pad591[0xf];
};   // 0x5a0
}
