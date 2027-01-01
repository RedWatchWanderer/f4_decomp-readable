// CombatTarget: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AITimeStamp.h"
#include "layout/BGSWorldLocation.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/CombatFlagsT_int.h"
#include "layout/DetectionLevels.h"

namespace layout {
struct CombatTarget
{
    BSPointerHandle_Actor hActor;   // 0x00
    float fWeightedDPS;   // 0x04
    float fCombatStrength;   // 0x08
    CombatFlagsT_int Flags;   // 0x0c
    DetectionLevels DetectionLevel;   // 0x10
    float fStealthPoints;   // 0x14
    BGSWorldLocation LastKnownLocation;   // 0x18
    BGSWorldLocation LastDetectedLocation;   // 0x30
    BGSWorldLocation LastSeenLocation;   // 0x48
    BGSWorldLocation LastVisibleLocation;   // 0x60
    BGSWorldLocation LastAttackLocation;   // 0x78
    BGSWorldLocation LastDetectedEventLocation;   // 0x90
    AITimeStamp fLastSeenTimeStamp;   // 0xa8
    AITimeStamp fLastDetectedTimeStamp;   // 0xac
    AITimeStamp fLastKnownTimeStamp;   // 0xb0
    AITimeStamp fLastAttackTimeStamp;   // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;   // 0xb8
    AITimeStamp fSuspectedTimeStamp;   // 0xbc
    AITimeStamp fLostTimeStamp;   // 0xc0
    BSPointerHandle_Actor hDetectingMember;   // 0xc4
    unsigned short usAttackerCount;   // 0xc8
    char padca[0x6];
};   // 0xd0
}
