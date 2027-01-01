// AIProcess: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AITimer.h"
#include "layout/ActorPackage.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSSimpleList_ObjectstoAcquire.h"
#include "layout/BSSimpleList_TESObjectREFR.h"

class BGSListForm;
class CachedValues;
struct HighProcessData;
struct ObjectstoAcquire;
class TESBoundObject;

namespace layout {
struct AIProcess
{
    char pad00[0x10];
    ::HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    char pad54[0x4];
    ::CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    char pad64[0x4];
    BSSimpleList_ObjectstoAcquire ObjectList;   // 0x68
    BSSimpleList_TESObjectREFR GenericLocationsList;   // 0x78
    ::ObjectstoAcquire* pAcquireObject;   // 0x88
    ::ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    char pada4[0x4];
    ::TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle_TESObjectREFR hFollowTarget;   // 0xb8
    BSPointerHandle_TESObjectREFR hTarget;   // 0xbc
    BSPointerHandle_TESObjectREFR hGenericLocation;   // 0xc0
    BSPointerHandle_TESObjectREFR hGenericSecondLocation;   // 0xc4
    ::BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle_TESObjectREFR hPatrolLocation;   // 0xd4
    BSPointerHandle_TESObjectREFR hIdleTarget;   // 0xd8
    char paddc[0x2];
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6
    char pade7[0x1];
};   // 0xe8
}
