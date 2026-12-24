// Functions of game/script/eventhandlers/BGSGameScriptBasicEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfb430
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptBasicEventHandler {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptBasicEventHandler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptBasicEventHandler

// @f4 0x142bfb4e0
namespace ns_atexit_PickPocketFailedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PickPocketFailedEventC;
void BSFixedString_dtor(void *object);

void atexit_PickPocketFailedEventC() { BSFixedString_dtor(&PickPocketFailedEventC); }
}   // namespace ns_atexit_PickPocketFailedEventC

// @f4 0x142bfb4f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb500
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb510
namespace ns_atexit_sOnActivateEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnActivateEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnActivateEventC() { BSFixedString_dtor(&sOnActivateEventC); }
}   // namespace ns_atexit_sOnActivateEventC

// @f4 0x142bfb520
namespace ns_atexit_sOnAliasInitEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAliasInitEventC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnAliasInitEventC() { BSFixedString_dtor(&sOnAliasInitEventC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_sOnAliasInitEventC

// @f4 0x142bfb530
namespace ns_atexit_sOnAliasResetEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAliasResetEventC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnAliasResetEventC() { BSFixedString_dtor(&sOnAliasResetEventC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_sOnAliasResetEventC

// @f4 0x142bfb540
namespace ns_atexit_sOnCellAttachEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCellAttachEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCellAttachEventC() { BSFixedString_dtor(&sOnCellAttachEventC); }
}   // namespace ns_atexit_sOnCellAttachEventC

// @f4 0x142bfb550
namespace ns_atexit_sOnCellDetachEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCellDetachEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCellDetachEventC() { BSFixedString_dtor(&sOnCellDetachEventC); }
}   // namespace ns_atexit_sOnCellDetachEventC

// @f4 0x142bfb560
namespace ns_atexit_sOnCellLoadEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCellLoadEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCellLoadEventC() { BSFixedString_dtor(&sOnCellLoadEventC); }
}   // namespace ns_atexit_sOnCellLoadEventC

// @f4 0x142bfb570
namespace ns_atexit_sOnCloseEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCloseEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCloseEventC() { BSFixedString_dtor(&sOnCloseEventC); }
}   // namespace ns_atexit_sOnCloseEventC

// @f4 0x142bfb580
namespace ns_atexit_sOnCombatStateChangedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCombatStateChangedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCombatStateChangedEventC() { BSFixedString_dtor(&sOnCombatStateChangedEventC); }
}   // namespace ns_atexit_sOnCombatStateChangedEventC

// @f4 0x142bfb590
namespace ns_atexit_sOnCommandModeCompleteCommandEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeCompleteCommandEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCommandModeCompleteCommandEventC() { BSFixedString_dtor(&sOnCommandModeCompleteCommandEventC); }
}   // namespace ns_atexit_sOnCommandModeCompleteCommandEventC

// @f4 0x142bfb5a0
namespace ns_atexit_sOnCommandModeEnterEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeEnterEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCommandModeEnterEventC() { BSFixedString_dtor(&sOnCommandModeEnterEventC); }
}   // namespace ns_atexit_sOnCommandModeEnterEventC

// @f4 0x142bfb5b0
namespace ns_atexit_sOnCommandModeExitEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeExitEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCommandModeExitEventC() { BSFixedString_dtor(&sOnCommandModeExitEventC); }
}   // namespace ns_atexit_sOnCommandModeExitEventC

// @f4 0x142bfb5c0
namespace ns_atexit_sOnCommandModeGiveCommandEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeGiveCommandEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCommandModeGiveCommandEventC() { BSFixedString_dtor(&sOnCommandModeGiveCommandEventC); }
}   // namespace ns_atexit_sOnCommandModeGiveCommandEventC

// @f4 0x142bfb5d0
namespace ns_atexit_sOnCompanionDismissEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCompanionDismissEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCompanionDismissEventC() { BSFixedString_dtor(&sOnCompanionDismissEventC); }
}   // namespace ns_atexit_sOnCompanionDismissEventC

// @f4 0x142bfb5e0
namespace ns_atexit_sOnConsciousnessStateChangedC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnConsciousnessStateChangedC;
void BSFixedString_dtor(void *object);

void atexit_sOnConsciousnessStateChangedC() { BSFixedString_dtor(&sOnConsciousnessStateChangedC); }
}   // namespace ns_atexit_sOnConsciousnessStateChangedC

// @f4 0x142bfb5f0
namespace ns_atexit_sOnCrippleEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCrippleEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnCrippleEventC() { BSFixedString_dtor(&sOnCrippleEventC); }
}   // namespace ns_atexit_sOnCrippleEventC

// @f4 0x142bfb600
namespace ns_atexit_sOnDeathEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDeathEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnDeathEventC() { BSFixedString_dtor(&sOnDeathEventC); }
}   // namespace ns_atexit_sOnDeathEventC

// @f4 0x142bfb610
namespace ns_atexit_sOnDeferredKill {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDeferredKill;
void BSFixedString_dtor(void *object);

void atexit_sOnDeferredKill() { BSFixedString_dtor(&sOnDeferredKill); }
}   // namespace ns_atexit_sOnDeferredKill

// @f4 0x142bfb620
namespace ns_atexit_sOnDestructionStageChangedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDestructionStageChangedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnDestructionStageChangedEventC() { BSFixedString_dtor(&sOnDestructionStageChangedEventC); }
}   // namespace ns_atexit_sOnDestructionStageChangedEventC

// @f4 0x142bfb630
namespace ns_atexit_sOnDifficultyChangedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDifficultyChangedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnDifficultyChangedEventC() { BSFixedString_dtor(&sOnDifficultyChangedEventC); }
}   // namespace ns_atexit_sOnDifficultyChangedEventC

// @f4 0x142bfb640
namespace ns_atexit_sOnDyingEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDyingEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnDyingEventC() { BSFixedString_dtor(&sOnDyingEventC); }
}   // namespace ns_atexit_sOnDyingEventC

// @f4 0x142bfb650
namespace ns_atexit_sOnEffectFinishEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEffectFinishEventNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnEffectFinishEventNameC() { BSFixedString_dtor(&sOnEffectFinishEventNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_sOnEffectFinishEventNameC

// @f4 0x142bfb660
namespace ns_atexit_sOnEffectStartEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEffectStartEventNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnEffectStartEventNameC() { BSFixedString_dtor(&sOnEffectStartEventNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_sOnEffectStartEventNameC

// @f4 0x142bfb670
namespace ns_atexit_sOnEnterBleedoutEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEnterBleedoutEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnEnterBleedoutEventC() { BSFixedString_dtor(&sOnEnterBleedoutEventC); }
}   // namespace ns_atexit_sOnEnterBleedoutEventC

// @f4 0x142bfb680
namespace ns_atexit_sOnEnterSneakingEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEnterSneakingEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnEnterSneakingEventC() { BSFixedString_dtor(&sOnEnterSneakingEventC); }
}   // namespace ns_atexit_sOnEnterSneakingEventC

// @f4 0x142bfb690
namespace ns_atexit_sOnEscortWaitStartEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEscortWaitStartEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnEscortWaitStartEventC() { BSFixedString_dtor(&sOnEscortWaitStartEventC); }
}   // namespace ns_atexit_sOnEscortWaitStartEventC

// @f4 0x142bfb6a0
namespace ns_atexit_sOnEscortWaitStopEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEscortWaitStopEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnEscortWaitStopEventC() { BSFixedString_dtor(&sOnEscortWaitStopEventC); }
}   // namespace ns_atexit_sOnEscortWaitStopEventC

// @f4 0x142bfb6b0
namespace ns_atexit_sOnExitFurnitureEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnExitFurnitureEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnExitFurnitureEventC() { BSFixedString_dtor(&sOnExitFurnitureEventC); }
}   // namespace ns_atexit_sOnExitFurnitureEventC

// @f4 0x142bfb6c0
namespace ns_atexit_sOnGetUpEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnGetUpEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnGetUpEventC() { BSFixedString_dtor(&sOnGetUpEventC); }
}   // namespace ns_atexit_sOnGetUpEventC

// @f4 0x142bfb6d0
namespace ns_atexit_sOnGrabEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnGrabEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnGrabEventC() { BSFixedString_dtor(&sOnGrabEventC); }
}   // namespace ns_atexit_sOnGrabEventC

// @f4 0x142bfb6e0
namespace ns_atexit_sOnKillEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnKillEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnKillEventC() { BSFixedString_dtor(&sOnKillEventC); }
}   // namespace ns_atexit_sOnKillEventC

// @f4 0x142bfb6f0
namespace ns_atexit_sOnLoadEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLoadEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnLoadEventC() { BSFixedString_dtor(&sOnLoadEventC); }
}   // namespace ns_atexit_sOnLoadEventC

// @f4 0x142bfb700
namespace ns_atexit_sOnLocationChangeEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLocationChangeEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnLocationChangeEventC() { BSFixedString_dtor(&sOnLocationChangeEventC); }
}   // namespace ns_atexit_sOnLocationChangeEventC

// @f4 0x142bfb710
namespace ns_atexit_sOnLocationClearedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLocationClearedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnLocationClearedEventC() { BSFixedString_dtor(&sOnLocationClearedEventC); }
}   // namespace ns_atexit_sOnLocationClearedEventC

// @f4 0x142bfb720
namespace ns_atexit_sOnLocationLoadedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLocationLoadedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnLocationLoadedEventC() { BSFixedString_dtor(&sOnLocationLoadedEventC); }
}   // namespace ns_atexit_sOnLocationLoadedEventC

// @f4 0x142bfb730
namespace ns_atexit_sOnLockStateChangedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLockStateChangedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnLockStateChangedEventC() { BSFixedString_dtor(&sOnLockStateChangedEventC); }
}   // namespace ns_atexit_sOnLockStateChangedEventC

// @f4 0x142bfb740
namespace ns_atexit_sOnOpenEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnOpenEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnOpenEventC() { BSFixedString_dtor(&sOnOpenEventC); }
}   // namespace ns_atexit_sOnOpenEventC

// @f4 0x142bfb750
namespace ns_atexit_sOnPartialCrippleEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPartialCrippleEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPartialCrippleEventC() { BSFixedString_dtor(&sOnPartialCrippleEventC); }
}   // namespace ns_atexit_sOnPartialCrippleEventC

// @f4 0x142bfb760
namespace ns_atexit_sOnPipboyRadioDetectionEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPipboyRadioDetectionEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPipboyRadioDetectionEventC() { BSFixedString_dtor(&sOnPipboyRadioDetectionEventC); }
}   // namespace ns_atexit_sOnPipboyRadioDetectionEventC

// @f4 0x142bfb770
namespace ns_atexit_sOnPlayerCreateRobotEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerCreateRobotEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerCreateRobotEventC() { BSFixedString_dtor(&sOnPlayerCreateRobotEventC); }
}   // namespace ns_atexit_sOnPlayerCreateRobotEventC

// @f4 0x142bfb780
namespace ns_atexit_sOnPlayerDialogueTargetEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerDialogueTargetEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerDialogueTargetEventC() { BSFixedString_dtor(&sOnPlayerDialogueTargetEventC); }
}   // namespace ns_atexit_sOnPlayerDialogueTargetEventC

// @f4 0x142bfb790
namespace ns_atexit_sOnPlayerEnterVertibirdEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerEnterVertibirdEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerEnterVertibirdEventC() { BSFixedString_dtor(&sOnPlayerEnterVertibirdEventC); }
}   // namespace ns_atexit_sOnPlayerEnterVertibirdEventC

// @f4 0x142bfb7a0
namespace ns_atexit_sOnPlayerFallLongDistanceEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerFallLongDistanceEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerFallLongDistanceEventC() { BSFixedString_dtor(&sOnPlayerFallLongDistanceEventC); }
}   // namespace ns_atexit_sOnPlayerFallLongDistanceEventC

// @f4 0x142bfb7b0
namespace ns_atexit_sOnPlayerFireWeaponEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerFireWeaponEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerFireWeaponEventC() { BSFixedString_dtor(&sOnPlayerFireWeaponEventC); }
}   // namespace ns_atexit_sOnPlayerFireWeaponEventC

// @f4 0x142bfb7c0
namespace ns_atexit_sOnPlayerHealTeammateEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerHealTeammateEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerHealTeammateEventC() { BSFixedString_dtor(&sOnPlayerHealTeammateEventC); }
}   // namespace ns_atexit_sOnPlayerHealTeammateEventC

// @f4 0x142bfb7d0
namespace ns_atexit_sOnPlayerLoadGameEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerLoadGameEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerLoadGameEventC() { BSFixedString_dtor(&sOnPlayerLoadGameEventC); }
}   // namespace ns_atexit_sOnPlayerLoadGameEventC

// @f4 0x142bfb7e0
namespace ns_atexit_sOnPlayerModArmorWeaponEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerModArmorWeaponEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerModArmorWeaponEventC() { BSFixedString_dtor(&sOnPlayerModArmorWeaponEventC); }
}   // namespace ns_atexit_sOnPlayerModArmorWeaponEventC

// @f4 0x142bfb7f0
namespace ns_atexit_sOnPlayerModRobotEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerModRobotEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerModRobotEventC() { BSFixedString_dtor(&sOnPlayerModRobotEventC); }
}   // namespace ns_atexit_sOnPlayerModRobotEventC

// @f4 0x142bfb800
namespace ns_atexit_sOnPlayerSwimmingEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerSwimmingEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerSwimmingEventC() { BSFixedString_dtor(&sOnPlayerSwimmingEventC); }
}   // namespace ns_atexit_sOnPlayerSwimmingEventC

// @f4 0x142bfb810
namespace ns_atexit_sOnPlayerUseWorkBenchEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerUseWorkBenchEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerUseWorkBenchEventC() { BSFixedString_dtor(&sOnPlayerUseWorkBenchEventC); }
}   // namespace ns_atexit_sOnPlayerUseWorkBenchEventC

// @f4 0x142bfb820
namespace ns_atexit_sOnPowerOffEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPowerOffEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPowerOffEventC() { BSFixedString_dtor(&sOnPowerOffEventC); }
}   // namespace ns_atexit_sOnPowerOffEventC

// @f4 0x142bfb830
namespace ns_atexit_sOnPowerOnEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPowerOnEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPowerOnEventC() { BSFixedString_dtor(&sOnPowerOnEventC); }
}   // namespace ns_atexit_sOnPowerOnEventC

// @f4 0x142bfb840
namespace ns_atexit_sOnQuestInitEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnQuestInitEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnQuestInitEventC() { BSFixedString_dtor(&sOnQuestInitEventC); }
}   // namespace ns_atexit_sOnQuestInitEventC

// @f4 0x142bfb850
namespace ns_atexit_sOnRaceSwitchCompleteEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnRaceSwitchCompleteEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnRaceSwitchCompleteEventC() { BSFixedString_dtor(&sOnRaceSwitchCompleteEventC); }
}   // namespace ns_atexit_sOnRaceSwitchCompleteEventC

// @f4 0x142bfb860
namespace ns_atexit_sOnReadEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnReadEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnReadEventC() { BSFixedString_dtor(&sOnReadEventC); }
}   // namespace ns_atexit_sOnReadEventC

// @f4 0x142bfb870
namespace ns_atexit_sOnReleaseEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnReleaseEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnReleaseEventC() { BSFixedString_dtor(&sOnReleaseEventC); }
}   // namespace ns_atexit_sOnReleaseEventC

// @f4 0x142bfb880
namespace ns_atexit_sOnResetEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnResetEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnResetEventC() { BSFixedString_dtor(&sOnResetEventC); }
}   // namespace ns_atexit_sOnResetEventC

// @f4 0x142bfb890
namespace ns_atexit_sOnSellEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSellEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnSellEventC() { BSFixedString_dtor(&sOnSellEventC); }
}   // namespace ns_atexit_sOnSellEventC

// @f4 0x142bfb8a0
namespace ns_atexit_sOnSitEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSitEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnSitEventC() { BSFixedString_dtor(&sOnSitEventC); }
}   // namespace ns_atexit_sOnSitEventC

// @f4 0x142bfb8b0
namespace ns_atexit_sOnSpeechChallengeAvailableC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSpeechChallengeAvailableC;
void BSFixedString_dtor(void *object);

void atexit_sOnSpeechChallengeAvailableC() { BSFixedString_dtor(&sOnSpeechChallengeAvailableC); }
}   // namespace ns_atexit_sOnSpeechChallengeAvailableC

// @f4 0x142bfb8c0
namespace ns_atexit_sOnSpellCastEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSpellCastEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnSpellCastEventC() { BSFixedString_dtor(&sOnSpellCastEventC); }
}   // namespace ns_atexit_sOnSpellCastEventC

// @f4 0x142bfb8d0
namespace ns_atexit_sOnTranslationAlmostCompleteEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTranslationAlmostCompleteEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTranslationAlmostCompleteEventC() { BSFixedString_dtor(&sOnTranslationAlmostCompleteEventC); }
}   // namespace ns_atexit_sOnTranslationAlmostCompleteEventC

// @f4 0x142bfb8e0
namespace ns_atexit_sOnTranslationCompleteEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTranslationCompleteEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTranslationCompleteEventC() { BSFixedString_dtor(&sOnTranslationCompleteEventC); }
}   // namespace ns_atexit_sOnTranslationCompleteEventC

// @f4 0x142bfb8f0
namespace ns_atexit_sOnTranslationFailedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTranslationFailedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTranslationFailedEventC() { BSFixedString_dtor(&sOnTranslationFailedEventC); }
}   // namespace ns_atexit_sOnTranslationFailedEventC

// @f4 0x142bfb900
namespace ns_atexit_sOnTrapHitStartEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTrapHitStartEventC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnTrapHitStartEventC() { BSFixedString_dtor(&sOnTrapHitStartEventC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_sOnTrapHitStartEventC

// @f4 0x142bfb910
namespace ns_atexit_sOnTrapHitStopEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTrapHitStopEventC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnTrapHitStopEventC() { BSFixedString_dtor(&sOnTrapHitStopEventC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_sOnTrapHitStopEventC

// @f4 0x142bfb920
namespace ns_atexit_sOnTriggerEnterEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTriggerEnterEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTriggerEnterEventC() { BSFixedString_dtor(&sOnTriggerEnterEventC); }
}   // namespace ns_atexit_sOnTriggerEnterEventC

// @f4 0x142bfb930
namespace ns_atexit_sOnTriggerLeaveEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTriggerLeaveEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnTriggerLeaveEventC() { BSFixedString_dtor(&sOnTriggerLeaveEventC); }
}   // namespace ns_atexit_sOnTriggerLeaveEventC

// @f4 0x142bfb940
namespace ns_atexit_sOnUnloadEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnUnloadEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnUnloadEventC() { BSFixedString_dtor(&sOnUnloadEventC); }
}   // namespace ns_atexit_sOnUnloadEventC

// @f4 0x142bfb950
namespace ns_atexit_sOnWorkshopModeEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopModeEvent;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopModeEvent() { BSFixedString_dtor(&sOnWorkshopModeEvent); }
}   // namespace ns_atexit_sOnWorkshopModeEvent

// @f4 0x142bfb960
namespace ns_atexit_sOnWorkshopNPCTransferC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopNPCTransferC;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopNPCTransferC() { BSFixedString_dtor(&sOnWorkshopNPCTransferC); }
}   // namespace ns_atexit_sOnWorkshopNPCTransferC

// @f4 0x142bfb970
namespace ns_atexit_sOnWorkshopObjectDestroyedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectDestroyedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopObjectDestroyedEventC() { BSFixedString_dtor(&sOnWorkshopObjectDestroyedEventC); }
}   // namespace ns_atexit_sOnWorkshopObjectDestroyedEventC

// @f4 0x142bfb980
namespace ns_atexit_sOnWorkshopObjectGrabbedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectGrabbedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopObjectGrabbedEventC() { BSFixedString_dtor(&sOnWorkshopObjectGrabbedEventC); }
}   // namespace ns_atexit_sOnWorkshopObjectGrabbedEventC

// @f4 0x142bfb990
namespace ns_atexit_sOnWorkshopObjectMovedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectMovedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopObjectMovedEventC() { BSFixedString_dtor(&sOnWorkshopObjectMovedEventC); }
}   // namespace ns_atexit_sOnWorkshopObjectMovedEventC

// @f4 0x142bfb9a0
namespace ns_atexit_sOnWorkshopObjectPlacedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectPlacedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopObjectPlacedEventC() { BSFixedString_dtor(&sOnWorkshopObjectPlacedEventC); }
}   // namespace ns_atexit_sOnWorkshopObjectPlacedEventC

// @f4 0x142bfb9b0
namespace ns_atexit_sOnWorkshopObjectRepairedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectRepairedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnWorkshopObjectRepairedEventC() { BSFixedString_dtor(&sOnWorkshopObjectRepairedEventC); }
}   // namespace ns_atexit_sOnWorkshopObjectRepairedEventC

// @f4 0x142bfb9c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb9d0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb9e0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb9f0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler
