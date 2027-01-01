// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "layout/BSStorageDefs_StreamBuffer.h"
#include "layout/MemoryManager_AutoScrapBuffer.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x1404707f0  bscore/BSTArray.inl:1146
struct TESMagicWardHitEvent;
template void BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470850  bscore/BSTArray.inl:1146
struct TESObjectLoadedEvent;
template void BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404708b0  bscore/BSTArray.inl:1146
struct TESObjectREFRTranslationEvent;
template void BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470910  bscore/BSTArray.inl:1146
struct TESOnPCDialogueTargetEvent;
template void BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470970  bscore/BSTArray.inl:1146
struct TESOpenCloseEvent;
template void BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404709d0  bscore/BSTArray.inl:1146
struct TESPackageEvent;
template void BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470a30  bscore/BSTArray.inl:1146
struct TESPerkEntryRunEvent;
template void BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470a90  bscore/BSTArray.inl:1146
struct TESPickNewIdleEvent;
template void BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470af0  bscore/BSTArray.inl:1146
struct TESPickpocketFailedEvent;
template void BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470b50  bscore/BSTArray.inl:1146
struct TESQuestInitEvent;
template void BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470bb0  bscore/BSTArray.inl:1146
struct TESQuestStageEvent;
template void BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470c10  bscore/BSTArray.inl:1146
struct TESQuestStageItemDoneEvent;
template void BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470c70  bscore/BSTArray.inl:1146
struct TESQuestStartStopEvent;
template void BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470cd0  bscore/BSTArray.inl:1146
struct TESResetEvent;
template void BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470d30  bscore/BSTArray.inl:1146
struct TESResolveNPCTemplatesEvent;
template void BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470d90  bscore/BSTArray.inl:1146
struct TESSceneActionEvent;
template void BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470df0  bscore/BSTArray.inl:1146
struct TESSceneEvent;
template void BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470e50  bscore/BSTArray.inl:1146
struct TESScenePhaseEvent;
template void BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470eb0  bscore/BSTArray.inl:1146
struct TESSellEvent;
template void BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470f10  bscore/BSTArray.inl:1146
struct TESSleepStartEvent;
template void BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470f70  bscore/BSTArray.inl:1146
struct TESSleepStopEvent;
template void BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470fd0  bscore/BSTArray.inl:1146
struct TESSpellCastEvent;
template void BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471030  bscore/BSTArray.inl:1146
struct TESSwitchRaceCompleteEvent;
template void BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471090  bscore/BSTArray.inl:1146
struct TESTopicInfoEvent;
template void BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404710f0  bscore/BSTArray.inl:1146
struct TESTrackedStatsEvent;
template void BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471150  bscore/BSTArray.inl:1146
struct TESTrapHitEvent;
template void BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404711b0  bscore/BSTArray.inl:1146
struct TESTriggerEnterEvent;
template void BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471210  bscore/BSTArray.inl:1146
struct TESTriggerEvent;
template void BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471270  bscore/BSTArray.inl:1146
struct TESTriggerLeaveEvent;
template void BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404712d0  bscore/BSTArray.inl:1146
struct TESUniqueIDChangeEvent;
template void BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471330  bscore/BSTArray.inl:1146
struct TESWaitStartEvent;
template void BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471390  bscore/BSTArray.inl:1146
struct TESWaitStopEvent;
template void BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404713f0  bscore/BSTArray.inl:1146
struct TerminalMenuItemRunEvent;
template void BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471450  bscore/BSTArray.inl:1146
struct WorkshopNPCTransferEvent;
template void BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404714b0  bscore/BSTArray.inl:1146
class TESHitEvent;
template void BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140471520  bscore/bstevent.h:166
struct BGSEventProcessedEvent;
template void BSTEventSource<BGSEventProcessedEvent>::UnregisterSink(BSTEventSink<BGSEventProcessedEvent>*);

// @f4 0x1404716c0  bscore/bstevent.h:166
struct BGSLocationLoadedEvent;
template void BSTEventSource<BGSLocationLoadedEvent>::UnregisterSink(BSTEventSink<BGSLocationLoadedEvent>*);

// @f4 0x140471860  bscore/bstevent.h:166
struct BGSOnPlayerCompanionDismiss;
template void BSTEventSource<BGSOnPlayerCompanionDismiss>::UnregisterSink(BSTEventSink<BGSOnPlayerCompanionDismiss>*);

// @f4 0x140471a00  bscore/bstevent.h:166
struct BGSOnPlayerCreateRobotEvent;
template void BSTEventSource<BGSOnPlayerCreateRobotEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerCreateRobotEvent>*);

// @f4 0x140471ba0  bscore/bstevent.h:166
struct BGSOnPlayerEnterVertibirdEvent;
template void BSTEventSource<BGSOnPlayerEnterVertibirdEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*);

// @f4 0x140471d40  bscore/bstevent.h:166
struct BGSOnPlayerFallLongDistances;
template void BSTEventSource<BGSOnPlayerFallLongDistances>::UnregisterSink(BSTEventSink<BGSOnPlayerFallLongDistances>*);

// @f4 0x140471ee0  bscore/bstevent.h:166
struct BGSOnPlayerFireWeaponEvent;
template void BSTEventSource<BGSOnPlayerFireWeaponEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerFireWeaponEvent>*);

// @f4 0x140472080  bscore/bstevent.h:166
struct BGSOnPlayerHealTeammateEvent;
template void BSTEventSource<BGSOnPlayerHealTeammateEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerHealTeammateEvent>*);

// @f4 0x140472220  bscore/bstevent.h:166
struct BGSOnPlayerModArmorWeaponEvent;
template void BSTEventSource<BGSOnPlayerModArmorWeaponEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*);

// @f4 0x1404723c0  bscore/bstevent.h:166
struct BGSOnPlayerModRobotEvent;
template void BSTEventSource<BGSOnPlayerModRobotEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerModRobotEvent>*);

// @f4 0x140472560  bscore/bstevent.h:166
struct BGSOnPlayerSwimmingEvent;
template void BSTEventSource<BGSOnPlayerSwimmingEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerSwimmingEvent>*);

// @f4 0x140472700  bscore/bstevent.h:166
struct BGSOnPlayerUseWorkBenchEvent;
template void BSTEventSource<BGSOnPlayerUseWorkBenchEvent>::UnregisterSink(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*);

// @f4 0x1404728a0  bscore/bstevent.h:166
struct BGSOnSpeechChallengeAvailable;
template void BSTEventSource<BGSOnSpeechChallengeAvailable>::UnregisterSink(BSTEventSink<BGSOnSpeechChallengeAvailable>*);

// @f4 0x140472a40  bscore/bstevent.h:166
struct BGSRadiationDamageEvent;
template void BSTEventSource<BGSRadiationDamageEvent>::UnregisterSink(BSTEventSink<BGSRadiationDamageEvent>*);

// @f4 0x140472be0  bscore/bstevent.h:166
struct HolotapeChatterEvent;
template void BSTEventSource<HolotapeChatterEvent>::UnregisterSink(BSTEventSink<HolotapeChatterEvent>*);

// @f4 0x140472d80  bscore/bstevent.h:166
struct HolotapePlayEvent;
template void BSTEventSource<HolotapePlayEvent>::UnregisterSink(BSTEventSink<HolotapePlayEvent>*);

// @f4 0x140472f20  bscore/bstevent.h:166
struct TESActivateEvent;
template void BSTEventSource<TESActivateEvent>::UnregisterSink(BSTEventSink<TESActivateEvent>*);

// @f4 0x1404730c0  bscore/bstevent.h:166
struct TESActiveEffectApplyRemoveEvent;
template void BSTEventSource<TESActiveEffectApplyRemoveEvent>::UnregisterSink(BSTEventSink<TESActiveEffectApplyRemoveEvent>*);

// @f4 0x140473260  bscore/bstevent.h:166
struct TESActorLocationChangeEvent;
template void BSTEventSource<TESActorLocationChangeEvent>::UnregisterSink(BSTEventSink<TESActorLocationChangeEvent>*);

// @f4 0x140473400  bscore/bstevent.h:166
struct TESBookReadEvent;
template void BSTEventSource<TESBookReadEvent>::UnregisterSink(BSTEventSink<TESBookReadEvent>*);

// @f4 0x1404735a0  bscore/bstevent.h:166
struct TESCellAttachDetachEvent;
template void BSTEventSource<TESCellAttachDetachEvent>::UnregisterSink(BSTEventSink<TESCellAttachDetachEvent>*);

// @f4 0x140473740  bscore/bstevent.h:166
struct TESCellFullyLoadedEvent;
template void BSTEventSource<TESCellFullyLoadedEvent>::UnregisterSink(BSTEventSink<TESCellFullyLoadedEvent>*);

// @f4 0x1404738e0  bscore/bstevent.h:166
struct TESCellReadyToApplyDecalsEvent;
template void BSTEventSource<TESCellReadyToApplyDecalsEvent>::UnregisterSink(BSTEventSink<TESCellReadyToApplyDecalsEvent>*);

// @f4 0x140473a80  bscore/bstevent.h:166
struct TESCombatEvent;
template void BSTEventSource<TESCombatEvent>::UnregisterSink(BSTEventSink<TESCombatEvent>*);

// @f4 0x140473c20  bscore/bstevent.h:166
struct TESCommandModeCompleteCommandEvent;
template void BSTEventSource<TESCommandModeCompleteCommandEvent>::UnregisterSink(BSTEventSink<TESCommandModeCompleteCommandEvent>*);

// @f4 0x140473dc0  bscore/bstevent.h:166
struct TESCommandModeEnterEvent;
template void BSTEventSource<TESCommandModeEnterEvent>::UnregisterSink(BSTEventSink<TESCommandModeEnterEvent>*);

// @f4 0x140473f60  bscore/bstevent.h:166
struct TESCommandModeExitEvent;
template void BSTEventSource<TESCommandModeExitEvent>::UnregisterSink(BSTEventSink<TESCommandModeExitEvent>*);

// @f4 0x140474100  bscore/bstevent.h:166
struct TESCommandModeGiveCommandEvent;
template void BSTEventSource<TESCommandModeGiveCommandEvent>::UnregisterSink(BSTEventSink<TESCommandModeGiveCommandEvent>*);

// @f4 0x1404742a0  bscore/bstevent.h:166
struct TESConsciousnessEvent;
template void BSTEventSource<TESConsciousnessEvent>::UnregisterSink(BSTEventSink<TESConsciousnessEvent>*);

// @f4 0x140474440  bscore/bstevent.h:166
struct TESContainerChangedEvent;
template void BSTEventSource<TESContainerChangedEvent>::UnregisterSink(BSTEventSink<TESContainerChangedEvent>*);

// @f4 0x1404745e0  bscore/bstevent.h:166
struct TESDeathEvent;
template void BSTEventSource<TESDeathEvent>::UnregisterSink(BSTEventSink<TESDeathEvent>*);

// @f4 0x140474780  bscore/bstevent.h:166
struct TESDeferredKillEvent;
template void BSTEventSource<TESDeferredKillEvent>::UnregisterSink(BSTEventSink<TESDeferredKillEvent>*);

// @f4 0x140474920  bscore/bstevent.h:166
struct TESDestructionStageChangedEvent;
template void BSTEventSource<TESDestructionStageChangedEvent>::UnregisterSink(BSTEventSink<TESDestructionStageChangedEvent>*);

// @f4 0x140474ac0  bscore/bstevent.h:166
struct TESEnterBleedoutEvent;
template void BSTEventSource<TESEnterBleedoutEvent>::UnregisterSink(BSTEventSink<TESEnterBleedoutEvent>*);

// @f4 0x140474c60  bscore/bstevent.h:166
struct TESEnterSneakingEvent;
template void BSTEventSource<TESEnterSneakingEvent>::UnregisterSink(BSTEventSink<TESEnterSneakingEvent>*);

// @f4 0x140474e00  bscore/bstevent.h:166
struct TESEquipEvent;
template void BSTEventSource<TESEquipEvent>::UnregisterSink(BSTEventSink<TESEquipEvent>*);

// @f4 0x140474fa0  bscore/bstevent.h:166
struct TESEscortWaitStartEvent;
template void BSTEventSource<TESEscortWaitStartEvent>::UnregisterSink(BSTEventSink<TESEscortWaitStartEvent>*);

// @f4 0x140475140  bscore/bstevent.h:166
struct TESEscortWaitStopEvent;
template void BSTEventSource<TESEscortWaitStopEvent>::UnregisterSink(BSTEventSink<TESEscortWaitStopEvent>*);

// @f4 0x1404752e0  bscore/bstevent.h:166
struct TESExitFurnitureEvent;
template void BSTEventSource<TESExitFurnitureEvent>::UnregisterSink(BSTEventSink<TESExitFurnitureEvent>*);

// @f4 0x140475480  bscore/bstevent.h:166
struct TESFormDeleteEvent;
template void BSTEventSource<TESFormDeleteEvent>::UnregisterSink(BSTEventSink<TESFormDeleteEvent>*);

// @f4 0x140475620  bscore/bstevent.h:166
struct TESFormIDRemapEvent;
template void BSTEventSource<TESFormIDRemapEvent>::UnregisterSink(BSTEventSink<TESFormIDRemapEvent>*);

// @f4 0x1404757c0  bscore/bstevent.h:166
struct TESFurnitureEvent;
template void BSTEventSource<TESFurnitureEvent>::UnregisterSink(BSTEventSink<TESFurnitureEvent>*);

// @f4 0x140475960  bscore/bstevent.h:166
struct TESGrabReleaseEvent;
template void BSTEventSource<TESGrabReleaseEvent>::UnregisterSink(BSTEventSink<TESGrabReleaseEvent>*);

// @f4 0x140475b00  bscore/bstevent.h:166
struct TESInitScriptEvent;
template void BSTEventSource<TESInitScriptEvent>::UnregisterSink(BSTEventSink<TESInitScriptEvent>*);

// @f4 0x140475ca0  bscore/bstevent.h:166
struct TESLimbCrippleEvent;
template void BSTEventSource<TESLimbCrippleEvent>::UnregisterSink(BSTEventSink<TESLimbCrippleEvent>*);

// @f4 0x140475e40  bscore/bstevent.h:166
struct TESLoadGameEvent;
template void BSTEventSource<TESLoadGameEvent>::UnregisterSink(BSTEventSink<TESLoadGameEvent>*);

// @f4 0x140475fe0  bscore/bstevent.h:166
struct TESLocationClearedEvent;
template void BSTEventSource<TESLocationClearedEvent>::UnregisterSink(BSTEventSink<TESLocationClearedEvent>*);

// @f4 0x140476180  bscore/bstevent.h:166
struct TESLockChangedEvent;
template void BSTEventSource<TESLockChangedEvent>::UnregisterSink(BSTEventSink<TESLockChangedEvent>*);

// @f4 0x140476320  bscore/bstevent.h:166
struct TESMagicEffectApplyEvent;
template void BSTEventSource<TESMagicEffectApplyEvent>::UnregisterSink(BSTEventSink<TESMagicEffectApplyEvent>*);

// @f4 0x1404764c0  bscore/bstevent.h:166
struct TESMagicWardHitEvent;
template void BSTEventSource<TESMagicWardHitEvent>::UnregisterSink(BSTEventSink<TESMagicWardHitEvent>*);

// @f4 0x140476660  bscore/bstevent.h:166
struct TESObjectLoadedEvent;
template void BSTEventSource<TESObjectLoadedEvent>::UnregisterSink(BSTEventSink<TESObjectLoadedEvent>*);

// @f4 0x140476800  bscore/bstevent.h:166
struct TESObjectREFRTranslationEvent;
template void BSTEventSource<TESObjectREFRTranslationEvent>::UnregisterSink(BSTEventSink<TESObjectREFRTranslationEvent>*);

// @f4 0x1404769a0  bscore/bstevent.h:166
struct TESOnPCDialogueTargetEvent;
template void BSTEventSource<TESOnPCDialogueTargetEvent>::UnregisterSink(BSTEventSink<TESOnPCDialogueTargetEvent>*);

// @f4 0x140476b40  bscore/bstevent.h:166
struct TESOpenCloseEvent;
template void BSTEventSource<TESOpenCloseEvent>::UnregisterSink(BSTEventSink<TESOpenCloseEvent>*);

// @f4 0x140476ce0  bscore/bstevent.h:166
struct TESPackageEvent;
template void BSTEventSource<TESPackageEvent>::UnregisterSink(BSTEventSink<TESPackageEvent>*);

// @f4 0x140476e80  bscore/bstevent.h:166
struct TESPerkEntryRunEvent;
template void BSTEventSource<TESPerkEntryRunEvent>::UnregisterSink(BSTEventSink<TESPerkEntryRunEvent>*);

// @f4 0x140477020  bscore/bstevent.h:166
struct TESPickNewIdleEvent;
template void BSTEventSource<TESPickNewIdleEvent>::UnregisterSink(BSTEventSink<TESPickNewIdleEvent>*);

// @f4 0x1404771c0  bscore/bstevent.h:166
struct TESPickpocketFailedEvent;
template void BSTEventSource<TESPickpocketFailedEvent>::UnregisterSink(BSTEventSink<TESPickpocketFailedEvent>*);

// @f4 0x140477360  bscore/bstevent.h:166
struct TESQuestInitEvent;
template void BSTEventSource<TESQuestInitEvent>::UnregisterSink(BSTEventSink<TESQuestInitEvent>*);

// @f4 0x140477500  bscore/bstevent.h:166
struct TESQuestStageEvent;
template void BSTEventSource<TESQuestStageEvent>::UnregisterSink(BSTEventSink<TESQuestStageEvent>*);

// @f4 0x1404776a0  bscore/bstevent.h:166
struct TESQuestStageItemDoneEvent;
template void BSTEventSource<TESQuestStageItemDoneEvent>::UnregisterSink(BSTEventSink<TESQuestStageItemDoneEvent>*);

// @f4 0x140477840  bscore/bstevent.h:166
struct TESQuestStartStopEvent;
template void BSTEventSource<TESQuestStartStopEvent>::UnregisterSink(BSTEventSink<TESQuestStartStopEvent>*);

// @f4 0x1404779e0  bscore/bstevent.h:166
struct TESResetEvent;
template void BSTEventSource<TESResetEvent>::UnregisterSink(BSTEventSink<TESResetEvent>*);

// @f4 0x140477b80  bscore/bstevent.h:166
struct TESResolveNPCTemplatesEvent;
template void BSTEventSource<TESResolveNPCTemplatesEvent>::UnregisterSink(BSTEventSink<TESResolveNPCTemplatesEvent>*);

// @f4 0x140477d20  bscore/bstevent.h:166
struct TESSceneActionEvent;
template void BSTEventSource<TESSceneActionEvent>::UnregisterSink(BSTEventSink<TESSceneActionEvent>*);

// @f4 0x140477ec0  bscore/bstevent.h:166
struct TESSceneEvent;
template void BSTEventSource<TESSceneEvent>::UnregisterSink(BSTEventSink<TESSceneEvent>*);

// @f4 0x140478060  bscore/bstevent.h:166
struct TESScenePhaseEvent;
template void BSTEventSource<TESScenePhaseEvent>::UnregisterSink(BSTEventSink<TESScenePhaseEvent>*);

// @f4 0x140478200  bscore/bstevent.h:166
struct TESSellEvent;
template void BSTEventSource<TESSellEvent>::UnregisterSink(BSTEventSink<TESSellEvent>*);

// @f4 0x1404783a0  bscore/bstevent.h:166
struct TESSleepStartEvent;
template void BSTEventSource<TESSleepStartEvent>::UnregisterSink(BSTEventSink<TESSleepStartEvent>*);

// @f4 0x140478540  bscore/bstevent.h:166
struct TESSleepStopEvent;
template void BSTEventSource<TESSleepStopEvent>::UnregisterSink(BSTEventSink<TESSleepStopEvent>*);

// @f4 0x1404786e0  bscore/bstevent.h:166
struct TESSpellCastEvent;
template void BSTEventSource<TESSpellCastEvent>::UnregisterSink(BSTEventSink<TESSpellCastEvent>*);

// @f4 0x140478880  bscore/bstevent.h:166
struct TESSwitchRaceCompleteEvent;
template void BSTEventSource<TESSwitchRaceCompleteEvent>::UnregisterSink(BSTEventSink<TESSwitchRaceCompleteEvent>*);

// @f4 0x140478a20  bscore/bstevent.h:166
struct TESTopicInfoEvent;
template void BSTEventSource<TESTopicInfoEvent>::UnregisterSink(BSTEventSink<TESTopicInfoEvent>*);

// @f4 0x140478bc0  bscore/bstevent.h:166
struct TESTrackedStatsEvent;
template void BSTEventSource<TESTrackedStatsEvent>::UnregisterSink(BSTEventSink<TESTrackedStatsEvent>*);

// @f4 0x140478d60  bscore/bstevent.h:166
struct TESTrapHitEvent;
template void BSTEventSource<TESTrapHitEvent>::UnregisterSink(BSTEventSink<TESTrapHitEvent>*);

// @f4 0x140478f00  bscore/bstevent.h:166
struct TESTriggerEnterEvent;
template void BSTEventSource<TESTriggerEnterEvent>::UnregisterSink(BSTEventSink<TESTriggerEnterEvent>*);

// @f4 0x1404790a0  bscore/bstevent.h:166
struct TESTriggerEvent;
template void BSTEventSource<TESTriggerEvent>::UnregisterSink(BSTEventSink<TESTriggerEvent>*);

// @f4 0x140479240  bscore/bstevent.h:166
struct TESTriggerLeaveEvent;
template void BSTEventSource<TESTriggerLeaveEvent>::UnregisterSink(BSTEventSink<TESTriggerLeaveEvent>*);

// @f4 0x1404793e0  bscore/bstevent.h:166
struct TESUniqueIDChangeEvent;
template void BSTEventSource<TESUniqueIDChangeEvent>::UnregisterSink(BSTEventSink<TESUniqueIDChangeEvent>*);

// @f4 0x140479580  bscore/bstevent.h:166
struct TESWaitStartEvent;
template void BSTEventSource<TESWaitStartEvent>::UnregisterSink(BSTEventSink<TESWaitStartEvent>*);

// @f4 0x140479720  bscore/bstevent.h:166
struct TESWaitStopEvent;
template void BSTEventSource<TESWaitStopEvent>::UnregisterSink(BSTEventSink<TESWaitStopEvent>*);

// @f4 0x1404798c0  bscore/bstevent.h:166
struct TerminalMenuItemRunEvent;
template void BSTEventSource<TerminalMenuItemRunEvent>::UnregisterSink(BSTEventSink<TerminalMenuItemRunEvent>*);

// @f4 0x140479a60  bscore/bstevent.h:166
struct WorkshopNPCTransferEvent;
template void BSTEventSource<WorkshopNPCTransferEvent>::UnregisterSink(BSTEventSink<WorkshopNPCTransferEvent>*);

// @f4 0x140479c00  bscore/bstevent.h:166
class TESHitEvent;
template void BSTEventSource<TESHitEvent>::UnregisterSink(BSTEventSink<TESHitEvent>*);

// @f4 0x140479da0  bssystem/BSStorage.h:120
void BSStorageDefs_StreamBuffer_Write(layout::BSStorageDefs_StreamBuffer* self, uint64_t aSize, uint64_t apData)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pHead);
    const uint64_t value2 = reinterpret_cast<uint64_t>(self->Buffer.pPtr);
    const uint64_t value3 = self->Capacity;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(value1), static_cast<size_t>(((value2 - value1) + value3)), reinterpret_cast<const void*>(apData), static_cast<size_t>(aSize)));
    self->pHead = reinterpret_cast<unsigned char*>(reinterpret_cast<uint64_t>(self->pHead) + aSize);
    return;
}

// @f4 0x140479de0  bssystem/BSStorage.h:274
// addr: 0x140479de0
// src: PC_PDB_2019 0x140479de0
// src: public symbol name, PC_PDB_2019 0x140479de0

// BSStorageDefs::ErrorCode
enum LocalErrorCode
{
    kSuccess = 0,
    kError   = 1
};

// BSStorageDefs::StreamBuffer
struct LocalStreamBuffer
{
    uint64_t Capacity;   // +0x00
    uint8_t* Buffer;   // +0x08
    uint8_t* pHead;       // +0x10

    // WriteString
    void BSStorageDefs_StreamBuffer_WriteString(const char* apValue, bool abUseShortStrLen);
};

// BSStorage
class LocalBSStorage
{
public:
    virtual LocalErrorCode GetSize(uint64_t& uiSize) const = 0;
    virtual LocalErrorCode Open(const char* pcPath, bool bWrite) = 0;
    virtual LocalErrorCode Close() = 0;
    virtual LocalErrorCode Seek(int64_t iOffset, int eMode) const = 0;
    virtual LocalErrorCode Read(void* pData, uint64_t uiSize) const = 0;
    virtual LocalErrorCode Write(uint64_t uiSize, const uint8_t* pData) = 0;

    // Write<unsigned short>, inlined
    LocalErrorCode WriteShort(uint16_t data)
    {
        LocalErrorCode eResult = kSuccess;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = BSStorage_PrepareStreamBuffer(sizeof(uint16_t));
            if (eResult == kSuccess)
            {
                LocalStreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<uint16_t*>(pBuffer->pHead) = data;
                pBuffer->pHead += sizeof(uint16_t);
            }
        }
        else
        {
            eResult = Write(sizeof(uint16_t), reinterpret_cast<const uint8_t*>(&data));
        }
        return eResult;
    }

    // WriteString
    LocalErrorCode BSStorage_WriteString(const char* akValue, bool abUseShortStrLen);

    // Write<unsigned int>
    LocalErrorCode BSStorage_Write_unsigned_int(unsigned int data);

    uint64_t unk08;                             // +0x08
    LocalStreamBuffer* upStreamBuffer;     // +0x10
    bool UseStreamBuffer;                       // +0x18

protected:
    // PrepareStreamBuffer
    LocalErrorCode BSStorage_PrepareStreamBuffer(uint64_t uiSize);
};

LocalErrorCode LocalBSStorage::BSStorage_WriteString(const char* akValue, bool abUseShortStrLen)
{
    uint32_t uiLength = akValue ? static_cast<uint32_t>(strlen(akValue)) : 0;
    LocalErrorCode eResult = kSuccess;

    if (UseStreamBuffer && upStreamBuffer)
    {
        eResult = BSStorage_PrepareStreamBuffer(static_cast<uint64_t>(uiLength) + (abUseShortStrLen ? 2 : 4));
        if (eResult == kSuccess)
            upStreamBuffer->BSStorageDefs_StreamBuffer_WriteString(akValue, abUseShortStrLen);
    }
    else
    {
        if (abUseShortStrLen)
            eResult = WriteShort(static_cast<uint16_t>(uiLength));
        else
            eResult = BSStorage_Write_unsigned_int(uiLength);

        if (eResult == kSuccess && uiLength != 0)
            eResult = Write(uiLength, reinterpret_cast<const uint8_t*>(akValue));
    }
    return eResult;
}

// @f4 0x140479ef0  bssystem/BSStorage.h:98
// The storage block a save buffer writes into: total capacity in bytes, the
// base of the allocated block, and the current write position.
namespace BSStorageDefs {
struct StreamBuffer
{
    size_t Capacity;   // +0x00
    char* Buffer;         // +0x08
    char* pHead;        // +0x10
};
}

// Writes a string as a length prefix (2 bytes for wide text, 4 otherwise)
// followed by its bytes. The caller has already reserved the space.
// src: reasoned name (the byte-buffer half of the save storage string writer)
void SaveStorageWriteString(BSStorageDefs::StreamBuffer* storage, const char* apValue, bool aUseShortLength)
{
    uint32_t length = apValue ? (uint32_t)strlen(apValue) : 0;

    if (aUseShortLength)
    {
        *(uint16_t*)storage->pHead = (uint16_t)length;
        storage->pHead += 2;
    }
    else
    {
        *(uint32_t*)storage->pHead = length;
        storage->pHead += 4;
    }

    if (length != 0)
    {
        memcpy_s(storage->pHead,
                 storage->Capacity - (size_t)(storage->pHead - storage->Buffer),
                 apValue, length);
        storage->pHead += length;
    }
}

// @f4 0x1429ce1f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Events {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Events();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Events() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Events);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Events

// @f4 0x1429ce220  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Events()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ce230  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Events();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Events()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Events);
}

// @f4 0x1429ce240  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events

// @f4 0x1429ce250  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events

// @f4 0x1429ce260  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectREFR_Events {
extern float DEG_1_TESObjectREFR_Events;
extern float DEG_15_TESObjectREFR_Events;

void init_DEG_15_TESObjectREFR_Events()
{
	DEG_15_TESObjectREFR_Events = 15.0f * DEG_1_TESObjectREFR_Events;
}
}   // namespace ns_init_DEG_15_TESObjectREFR_Events

// @f4 0x1429ce280  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESObjectREFR_Events;
extern float DEG_1_TESObjectREFR_Events;

void init_DEG_1_TESObjectREFR_Events()
{
    DEG_1_TESObjectREFR_Events = DEG_TO_RAD_TESObjectREFR_Events;
}

// @f4 0x1429ce2a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectREFR_Events[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Events()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectREFR_Events, 0);
}

// @f4 0x1429ce2b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Events {
extern float fHk2BSScaleSC_TESObjectREFR_Events;
extern float fBS2HkScaleSC_TESObjectREFR_Events;

void init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Events()
{
    fBS2HkScaleSC_TESObjectREFR_Events = 1.0f / fHk2BSScaleSC_TESObjectREFR_Events;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Events

// @f4 0x1429ce2d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_Events {
extern float DEG_15_TESObjectREFR_Events;
extern float fMaxAngleToConsiderForwardC_TESObjectREFR_Events;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_Events()
{
    fMaxAngleToConsiderForwardC_TESObjectREFR_Events = DEG_15_TESObjectREFR_Events;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_Events

// @f4 0x1429ce2f0  bspathfinding/MovementDefines.h:205
extern float DEG_1_TESObjectREFR_Events;
extern float fSmallAngleS_TESObjectREFR_Events;

void init_Movement_Constants_fSmallAngleS_TESObjectREFR_Events()
{
    fSmallAngleS_TESObjectREFR_Events = DEG_1_TESObjectREFR_Events;
}

// @f4 0x1429ce310  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_Events {
extern float DEG_1_TESObjectREFR_Events;
extern float fSmallAngleSpeedS_TESObjectREFR_Events;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_Events()
{
    fSmallAngleSpeedS_TESObjectREFR_Events = DEG_1_TESObjectREFR_Events;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_Events

// @f4 0x1429ce330  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Events {
extern "C" float fBS2HkScaleSC_TESObjectREFR_Events;
extern "C" float vBS2HkScaleSC_TESObjectREFR_Events;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Events;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Events;

// Original: dynamic initializer for 'bhkConvert::vBS2HkScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Events()
{
    float v = fBS2HkScaleSC_TESObjectREFR_Events;
    vBS2HkScaleSC_TESObjectREFR_Events = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Events = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Events = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Events

// @f4 0x1429ce360  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Events {
extern float fHk2BSScaleSC_TESObjectREFR_Events;
extern float vHk2BSScaleSC_TESObjectREFR_Events;
extern float vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Events;
extern float vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Events;

// Stores one shared float constant into three consecutive float globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Events()
{
    vHk2BSScaleSC_TESObjectREFR_Events = fHk2BSScaleSC_TESObjectREFR_Events;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Events = fHk2BSScaleSC_TESObjectREFR_Events;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Events = fHk2BSScaleSC_TESObjectREFR_Events;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Events

// @f4 0x142b6a440
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Events()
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

// @f4 0x142b6a4a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Events {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Events()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Events

// @f4 0x142b6a4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Events

// @f4 0x142b6a4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Events

// @f4 0x142b6a4d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSEventProcessedEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource;
void BSTEventSource_BGSEventProcessedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSEventProcessedEvent() { BSTEventSource_BGSEventProcessedEvent_dtor(&anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource); }

// @f4 0x142b6a4e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSLocationLoadedEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource;
void BSTEventSource_BGSLocationLoadedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSLocationLoadedEvent() { BSTEventSource_BGSLocationLoadedEvent_dtor(&anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource); }

// @f4 0x142b6a4f0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerCompanionDismiss>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource;
void BSTEventSource_BGSOnPlayerCompanionDismiss_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerCompanionDismiss() { BSTEventSource_BGSOnPlayerCompanionDismiss_dtor(&anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource); }

// @f4 0x142b6a500
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerCreateRobotEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource;
void BSTEventSource_BGSOnPlayerCreateRobotEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerCreateRobotEvent() { BSTEventSource_BGSOnPlayerCreateRobotEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource); }

// @f4 0x142b6a510
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerEnterVertibirdEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource;
void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerEnterVertibirdEvent() { BSTEventSource_BGSOnPlayerEnterVertibirdEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource); }

// @f4 0x142b6a520
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerFallLongDistances>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource;
void BSTEventSource_BGSOnPlayerFallLongDistances_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerFallLongDistances() { BSTEventSource_BGSOnPlayerFallLongDistances_dtor(&anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource); }

// @f4 0x142b6a530
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerFireWeaponEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource;
void BSTEventSource_BGSOnPlayerFireWeaponEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerFireWeaponEvent() { BSTEventSource_BGSOnPlayerFireWeaponEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource); }

// @f4 0x142b6a540
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerHealTeammateEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource;
void BSTEventSource_BGSOnPlayerHealTeammateEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerHealTeammateEvent() { BSTEventSource_BGSOnPlayerHealTeammateEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource); }

// @f4 0x142b6a550
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerModArmorWeaponEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource;
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerModArmorWeaponEvent() { BSTEventSource_BGSOnPlayerModArmorWeaponEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource); }

// @f4 0x142b6a560
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerModRobotEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource;
void BSTEventSource_BGSOnPlayerModRobotEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerModRobotEvent() { BSTEventSource_BGSOnPlayerModRobotEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource); }

// @f4 0x142b6a570
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerSwimmingEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource;
void BSTEventSource_BGSOnPlayerSwimmingEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerSwimmingEvent() { BSTEventSource_BGSOnPlayerSwimmingEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource); }

// @f4 0x142b6a580
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnPlayerUseWorkBenchEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource;
void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerUseWorkBenchEvent() { BSTEventSource_BGSOnPlayerUseWorkBenchEvent_dtor(&anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource); }

// @f4 0x142b6a590
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSOnSpeechChallengeAvailable>::eventSource'

extern char anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource;
void BSTEventSource_BGSOnSpeechChallengeAvailable_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSOnSpeechChallengeAvailable() { BSTEventSource_BGSOnSpeechChallengeAvailable_dtor(&anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource); }

// @f4 0x142b6a5a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<BGSRadiationDamageEvent>::eventSource'

extern char anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource;
void BSTEventSource_BGSRadiationDamageEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_BGSRadiationDamageEvent() { BSTEventSource_BGSRadiationDamageEvent_dtor(&anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource); }

// @f4 0x142b6a5b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<HolotapeChatterEvent>::eventSource'

extern char anonymous_namespace_QSource_HolotapeChatterEvent_eventSource;
void BSTEventSource_HolotapeChatterEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_HolotapeChatterEvent() { BSTEventSource_HolotapeChatterEvent_dtor(&anonymous_namespace_QSource_HolotapeChatterEvent_eventSource); }

// @f4 0x142b6a5c0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<HolotapePlayEvent>::eventSource'

extern char anonymous_namespace_QSource_HolotapePlayEvent_eventSource;
void BSTEventSource_HolotapePlayEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_HolotapePlayEvent() { BSTEventSource_HolotapePlayEvent_dtor(&anonymous_namespace_QSource_HolotapePlayEvent_eventSource); }

// @f4 0x142b6a5d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESActivateEvent>::eventSource'

extern char anonymous_namespace_QSource_TESActivateEvent_eventSource;
void BSTEventSource_TESActivateEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESActivateEvent() { BSTEventSource_TESActivateEvent_dtor(&anonymous_namespace_QSource_TESActivateEvent_eventSource); }

// @f4 0x142b6a5e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESActiveEffectApplyRemoveEvent>::eventSource'

extern char anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource;
void BSTEventSource_TESActiveEffectApplyRemoveEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESActiveEffectApplyRemoveEvent() { BSTEventSource_TESActiveEffectApplyRemoveEvent_dtor(&anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource); }

// @f4 0x142b6a5f0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESActorLocationChangeEvent>::eventSource'

extern char anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource;
void BSTEventSource_TESActorLocationChangeEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESActorLocationChangeEvent() { BSTEventSource_TESActorLocationChangeEvent_dtor(&anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource); }

// @f4 0x142b6a600
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESBookReadEvent>::eventSource'

extern char anonymous_namespace_QSource_TESBookReadEvent_eventSource;
void BSTEventSource_TESBookReadEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESBookReadEvent() { BSTEventSource_TESBookReadEvent_dtor(&anonymous_namespace_QSource_TESBookReadEvent_eventSource); }

// @f4 0x142b6a610
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCellAttachDetachEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource;
void BSTEventSource_TESCellAttachDetachEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCellAttachDetachEvent() { BSTEventSource_TESCellAttachDetachEvent_dtor(&anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource); }

// @f4 0x142b6a620
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCellFullyLoadedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource;
void BSTEventSource_TESCellFullyLoadedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCellFullyLoadedEvent() { BSTEventSource_TESCellFullyLoadedEvent_dtor(&anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource); }

// @f4 0x142b6a630
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCellReadyToApplyDecalsEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource;
void BSTEventSource_TESCellReadyToApplyDecalsEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCellReadyToApplyDecalsEvent() { BSTEventSource_TESCellReadyToApplyDecalsEvent_dtor(&anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource); }

// @f4 0x142b6a640
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCombatEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCombatEvent_eventSource;
void BSTEventSource_TESCombatEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCombatEvent() { BSTEventSource_TESCombatEvent_dtor(&anonymous_namespace_QSource_TESCombatEvent_eventSource); }

// @f4 0x142b6a650
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCommandModeCompleteCommandEvent>::eventSource'

extern char anonymous_namespace_QSource_eventSource;
void BSTEventSource_TESCommandModeCompleteCommandEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeCompleteCommandEvent() { BSTEventSource_TESCommandModeCompleteCommandEvent_dtor(&anonymous_namespace_QSource_eventSource); }

// @f4 0x142b6a660
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCommandModeEnterEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource;
void BSTEventSource_TESCommandModeEnterEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeEnterEvent() { BSTEventSource_TESCommandModeEnterEvent_dtor(&anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource); }

// @f4 0x142b6a670
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCommandModeExitEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource;
void BSTEventSource_TESCommandModeExitEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeExitEvent() { BSTEventSource_TESCommandModeExitEvent_dtor(&anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource); }

// @f4 0x142b6a680
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESCommandModeGiveCommandEvent>::eventSource'

extern char anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource;
void BSTEventSource_TESCommandModeGiveCommandEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeGiveCommandEvent() { BSTEventSource_TESCommandModeGiveCommandEvent_dtor(&anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource); }

// @f4 0x142b6a690
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESConsciousnessEvent>::eventSource'

extern char anonymous_namespace_QSource_TESConsciousnessEvent_eventSource;
void BSTEventSource_TESConsciousnessEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESConsciousnessEvent() { BSTEventSource_TESConsciousnessEvent_dtor(&anonymous_namespace_QSource_TESConsciousnessEvent_eventSource); }

// @f4 0x142b6a6a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESContainerChangedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESContainerChangedEvent_eventSource;
void BSTEventSource_TESContainerChangedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESContainerChangedEvent() { BSTEventSource_TESContainerChangedEvent_dtor(&anonymous_namespace_QSource_TESContainerChangedEvent_eventSource); }

// @f4 0x142b6a6b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESDeathEvent>::eventSource'

extern char anonymous_namespace_QSource_TESDeathEvent_eventSource;
void BSTEventSource_TESDeathEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESDeathEvent() { BSTEventSource_TESDeathEvent_dtor(&anonymous_namespace_QSource_TESDeathEvent_eventSource); }

// @f4 0x142b6a6c0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESDeferredKillEvent>::eventSource'

extern char anonymous_namespace_QSource_TESDeferredKillEvent_eventSource;
void BSTEventSource_TESDeferredKillEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESDeferredKillEvent() { BSTEventSource_TESDeferredKillEvent_dtor(&anonymous_namespace_QSource_TESDeferredKillEvent_eventSource); }

// @f4 0x142b6a6d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESDestructionStageChangedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource;
void BSTEventSource_TESDestructionStageChangedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESDestructionStageChangedEvent() { BSTEventSource_TESDestructionStageChangedEvent_dtor(&anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource); }

// @f4 0x142b6a6e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESEnterBleedoutEvent>::eventSource'

extern char anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource;
void BSTEventSource_TESEnterBleedoutEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESEnterBleedoutEvent() { BSTEventSource_TESEnterBleedoutEvent_dtor(&anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource); }

// @f4 0x142b6a6f0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESEnterSneakingEvent>::eventSource'

extern char anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource;
void BSTEventSource_TESEnterSneakingEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESEnterSneakingEvent() { BSTEventSource_TESEnterSneakingEvent_dtor(&anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource); }

// @f4 0x142b6a700
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESEquipEvent>::eventSource'

extern char anonymous_namespace_QSource_TESEquipEvent_eventSource;
void BSTEventSource_TESEquipEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESEquipEvent() { BSTEventSource_TESEquipEvent_dtor(&anonymous_namespace_QSource_TESEquipEvent_eventSource); }

// @f4 0x142b6a710
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESEscortWaitStartEvent>::eventSource'

extern char anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource;
void BSTEventSource_TESEscortWaitStartEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESEscortWaitStartEvent() { BSTEventSource_TESEscortWaitStartEvent_dtor(&anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource); }

// @f4 0x142b6a720
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESEscortWaitStopEvent>::eventSource'

extern char anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource;
void BSTEventSource_TESEscortWaitStopEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESEscortWaitStopEvent() { BSTEventSource_TESEscortWaitStopEvent_dtor(&anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource); }

// @f4 0x142b6a730
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESExitFurnitureEvent>::eventSource'

extern char anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource;
void BSTEventSource_TESExitFurnitureEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESExitFurnitureEvent() { BSTEventSource_TESExitFurnitureEvent_dtor(&anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource); }

// @f4 0x142b6a740
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESFormDeleteEvent>::eventSource'

extern char anonymous_namespace_QSource_TESFormDeleteEvent_eventSource;
void BSTEventSource_TESFormDeleteEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESFormDeleteEvent() { BSTEventSource_TESFormDeleteEvent_dtor(&anonymous_namespace_QSource_TESFormDeleteEvent_eventSource); }

// @f4 0x142b6a750
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESFormIDRemapEvent>::eventSource'

extern char anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource;
void BSTEventSource_TESFormIDRemapEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESFormIDRemapEvent() { BSTEventSource_TESFormIDRemapEvent_dtor(&anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource); }

// @f4 0x142b6a760
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESFurnitureEvent>::eventSource'

extern char anonymous_namespace_QSource_TESFurnitureEvent_eventSource;
void BSTEventSource_TESFurnitureEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESFurnitureEvent() { BSTEventSource_TESFurnitureEvent_dtor(&anonymous_namespace_QSource_TESFurnitureEvent_eventSource); }

// @f4 0x142b6a770
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESGrabReleaseEvent>::eventSource'

extern char anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource;
void BSTEventSource_TESGrabReleaseEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESGrabReleaseEvent() { BSTEventSource_TESGrabReleaseEvent_dtor(&anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource); }

// @f4 0x142b6a780
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESInitScriptEvent>::eventSource'

extern char anonymous_namespace_QSource_TESInitScriptEvent_eventSource;
void BSTEventSource_TESInitScriptEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESInitScriptEvent() { BSTEventSource_TESInitScriptEvent_dtor(&anonymous_namespace_QSource_TESInitScriptEvent_eventSource); }

// @f4 0x142b6a790
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESLimbCrippleEvent>::eventSource'

extern char anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource;
void BSTEventSource_TESLimbCrippleEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESLimbCrippleEvent() { BSTEventSource_TESLimbCrippleEvent_dtor(&anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource); }

// @f4 0x142b6a7a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESLoadGameEvent>::eventSource'

extern char anonymous_namespace_QSource_TESLoadGameEvent_eventSource;
void BSTEventSource_TESLoadGameEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESLoadGameEvent() { BSTEventSource_TESLoadGameEvent_dtor(&anonymous_namespace_QSource_TESLoadGameEvent_eventSource); }

// @f4 0x142b6a7b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESLocationClearedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESLocationClearedEvent_eventSource;
void BSTEventSource_TESLocationClearedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESLocationClearedEvent() { BSTEventSource_TESLocationClearedEvent_dtor(&anonymous_namespace_QSource_TESLocationClearedEvent_eventSource); }

// @f4 0x142b6a7c0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESLockChangedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESLockChangedEvent_eventSource;
void BSTEventSource_TESLockChangedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESLockChangedEvent() { BSTEventSource_TESLockChangedEvent_dtor(&anonymous_namespace_QSource_TESLockChangedEvent_eventSource); }

// @f4 0x142b6a7d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESMagicEffectApplyEvent>::eventSource'

extern char anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource;
void BSTEventSource_TESMagicEffectApplyEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESMagicEffectApplyEvent() { BSTEventSource_TESMagicEffectApplyEvent_dtor(&anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource); }

// @f4 0x142b6a7e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESMagicWardHitEvent>::eventSource'

extern char anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource;
void BSTEventSource_TESMagicWardHitEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESMagicWardHitEvent() { BSTEventSource_TESMagicWardHitEvent_dtor(&anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource); }

// @f4 0x142b6a7f0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESObjectLoadedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource;
void BSTEventSource_TESObjectLoadedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESObjectLoadedEvent() { BSTEventSource_TESObjectLoadedEvent_dtor(&anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource); }

// @f4 0x142b6a800
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESObjectREFRTranslationEvent>::eventSource'

extern char anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource;
void BSTEventSource_TESObjectREFRTranslationEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFRTranslationEvent() { BSTEventSource_TESObjectREFRTranslationEvent_dtor(&anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource); }

// @f4 0x142b6a810
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESOnPCDialogueTargetEvent>::eventSource'

extern char anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource;
void BSTEventSource_TESOnPCDialogueTargetEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESOnPCDialogueTargetEvent() { BSTEventSource_TESOnPCDialogueTargetEvent_dtor(&anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource); }

// @f4 0x142b6a820
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESOpenCloseEvent>::eventSource'

extern char anonymous_namespace_QSource_TESOpenCloseEvent_eventSource;
void BSTEventSource_TESOpenCloseEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESOpenCloseEvent() { BSTEventSource_TESOpenCloseEvent_dtor(&anonymous_namespace_QSource_TESOpenCloseEvent_eventSource); }

// @f4 0x142b6a830
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESPackageEvent>::eventSource'

extern char anonymous_namespace_QSource_TESPackageEvent_eventSource;
void BSTEventSource_TESPackageEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESPackageEvent() { BSTEventSource_TESPackageEvent_dtor(&anonymous_namespace_QSource_TESPackageEvent_eventSource); }

// @f4 0x142b6a840
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESPerkEntryRunEvent>::eventSource'

extern char anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource;
void BSTEventSource_TESPerkEntryRunEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESPerkEntryRunEvent() { BSTEventSource_TESPerkEntryRunEvent_dtor(&anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource); }

// @f4 0x142b6a850
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESPickNewIdleEvent>::eventSource'

extern char anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource;
void BSTEventSource_TESPickNewIdleEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESPickNewIdleEvent() { BSTEventSource_TESPickNewIdleEvent_dtor(&anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource); }

// @f4 0x142b6a860
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESPickpocketFailedEvent>::eventSource'

extern char anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource;
void BSTEventSource_TESPickpocketFailedEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESPickpocketFailedEvent() { BSTEventSource_TESPickpocketFailedEvent_dtor(&anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource); }

// @f4 0x142b6a870
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESQuestInitEvent>::eventSource'

extern char anonymous_namespace_QSource_TESQuestInitEvent_eventSource;
void BSTEventSource_TESQuestInitEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESQuestInitEvent() { BSTEventSource_TESQuestInitEvent_dtor(&anonymous_namespace_QSource_TESQuestInitEvent_eventSource); }

// @f4 0x142b6a880
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESQuestStageEvent>::eventSource'

extern char anonymous_namespace_QSource_TESQuestStageEvent_eventSource;
void BSTEventSource_TESQuestStageEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESQuestStageEvent() { BSTEventSource_TESQuestStageEvent_dtor(&anonymous_namespace_QSource_TESQuestStageEvent_eventSource); }

// @f4 0x142b6a890
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESQuestStageItemDoneEvent>::eventSource'

extern char anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource;
void BSTEventSource_TESQuestStageItemDoneEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESQuestStageItemDoneEvent() { BSTEventSource_TESQuestStageItemDoneEvent_dtor(&anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource); }

// @f4 0x142b6a8a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESQuestStartStopEvent>::eventSource'

extern char anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource;
void BSTEventSource_TESQuestStartStopEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESQuestStartStopEvent() { BSTEventSource_TESQuestStartStopEvent_dtor(&anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource); }

// @f4 0x142b6a8b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESResetEvent>::eventSource'

extern char anonymous_namespace_QSource_TESResetEvent_eventSource;
void BSTEventSource_TESResetEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESResetEvent() { BSTEventSource_TESResetEvent_dtor(&anonymous_namespace_QSource_TESResetEvent_eventSource); }

// @f4 0x142b6a8c0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESResolveNPCTemplatesEvent>::eventSource'

extern char anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource;
void BSTEventSource_TESResolveNPCTemplatesEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESResolveNPCTemplatesEvent() { BSTEventSource_TESResolveNPCTemplatesEvent_dtor(&anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource); }

// @f4 0x142b6a8d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSceneActionEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSceneActionEvent_eventSource;
void BSTEventSource_TESSceneActionEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSceneActionEvent() { BSTEventSource_TESSceneActionEvent_dtor(&anonymous_namespace_QSource_TESSceneActionEvent_eventSource); }

// @f4 0x142b6a8e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSceneEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSceneEvent_eventSource;
void BSTEventSource_TESSceneEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSceneEvent() { BSTEventSource_TESSceneEvent_dtor(&anonymous_namespace_QSource_TESSceneEvent_eventSource); }

// @f4 0x142b6a8f0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESScenePhaseEvent>::eventSource'

extern char anonymous_namespace_QSource_TESScenePhaseEvent_eventSource;
void BSTEventSource_TESScenePhaseEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESScenePhaseEvent() { BSTEventSource_TESScenePhaseEvent_dtor(&anonymous_namespace_QSource_TESScenePhaseEvent_eventSource); }

// @f4 0x142b6a900
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSellEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSellEvent_eventSource;
void BSTEventSource_TESSellEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSellEvent() { BSTEventSource_TESSellEvent_dtor(&anonymous_namespace_QSource_TESSellEvent_eventSource); }

// @f4 0x142b6a910
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSleepStartEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSleepStartEvent_eventSource;
void BSTEventSource_TESSleepStartEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSleepStartEvent() { BSTEventSource_TESSleepStartEvent_dtor(&anonymous_namespace_QSource_TESSleepStartEvent_eventSource); }

// @f4 0x142b6a920
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSleepStopEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSleepStopEvent_eventSource;
void BSTEventSource_TESSleepStopEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSleepStopEvent() { BSTEventSource_TESSleepStopEvent_dtor(&anonymous_namespace_QSource_TESSleepStopEvent_eventSource); }

// @f4 0x142b6a930
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSpellCastEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSpellCastEvent_eventSource;
void BSTEventSource_TESSpellCastEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSpellCastEvent() { BSTEventSource_TESSpellCastEvent_dtor(&anonymous_namespace_QSource_TESSpellCastEvent_eventSource); }

// @f4 0x142b6a940
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESSwitchRaceCompleteEvent>::eventSource'

extern char anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource;
void BSTEventSource_TESSwitchRaceCompleteEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESSwitchRaceCompleteEvent() { BSTEventSource_TESSwitchRaceCompleteEvent_dtor(&anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource); }

// @f4 0x142b6a950
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESTopicInfoEvent>::eventSource'

extern char anonymous_namespace_QSource_TESTopicInfoEvent_eventSource;
void BSTEventSource_TESTopicInfoEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESTopicInfoEvent() { BSTEventSource_TESTopicInfoEvent_dtor(&anonymous_namespace_QSource_TESTopicInfoEvent_eventSource); }

// @f4 0x142b6a960
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESTrackedStatsEvent>::eventSource'

extern char anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource;
void BSTEventSource_TESTrackedStatsEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESTrackedStatsEvent() { BSTEventSource_TESTrackedStatsEvent_dtor(&anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource); }

// @f4 0x142b6a970
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESTrapHitEvent>::eventSource'

extern char anonymous_namespace_QSource_TESTrapHitEvent_eventSource;
void BSTEventSource_TESTrapHitEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESTrapHitEvent() { BSTEventSource_TESTrapHitEvent_dtor(&anonymous_namespace_QSource_TESTrapHitEvent_eventSource); }

// @f4 0x142b6a980
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESTriggerEnterEvent>::eventSource'

extern char anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource;
void BSTEventSource_TESTriggerEnterEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESTriggerEnterEvent() { BSTEventSource_TESTriggerEnterEvent_dtor(&anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource); }

// @f4 0x142b6a990
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESTriggerEvent>::eventSource'

extern char anonymous_namespace_QSource_TESTriggerEvent_eventSource;
void BSTEventSource_TESTriggerEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESTriggerEvent() { BSTEventSource_TESTriggerEvent_dtor(&anonymous_namespace_QSource_TESTriggerEvent_eventSource); }

// @f4 0x142b6a9a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESTriggerLeaveEvent>::eventSource'

extern char anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource;
void BSTEventSource_TESTriggerLeaveEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESTriggerLeaveEvent() { BSTEventSource_TESTriggerLeaveEvent_dtor(&anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource); }

// @f4 0x142b6a9b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESUniqueIDChangeEvent>::eventSource'

extern char anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource;
void BSTEventSource_TESUniqueIDChangeEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESUniqueIDChangeEvent() { BSTEventSource_TESUniqueIDChangeEvent_dtor(&anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource); }

// @f4 0x142b6a9c0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESWaitStartEvent>::eventSource'

extern char anonymous_namespace_QSource_TESWaitStartEvent_eventSource;
void BSTEventSource_TESWaitStartEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESWaitStartEvent() { BSTEventSource_TESWaitStartEvent_dtor(&anonymous_namespace_QSource_TESWaitStartEvent_eventSource); }

// @f4 0x142b6a9d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESWaitStopEvent>::eventSource'

extern char anonymous_namespace_QSource_TESWaitStopEvent_eventSource;
void BSTEventSource_TESWaitStopEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESWaitStopEvent() { BSTEventSource_TESWaitStopEvent_dtor(&anonymous_namespace_QSource_TESWaitStopEvent_eventSource); }

// @f4 0x142b6a9e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TerminalMenuItemRunEvent>::eventSource'

extern char anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource;
void BSTEventSource_TerminalMenuItemRunEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TerminalMenuItemRunEvent() { BSTEventSource_TerminalMenuItemRunEvent_dtor(&anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource); }

// @f4 0x142b6a9f0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<WorkshopNPCTransferEvent>::eventSource'

extern char anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource;
void BSTEventSource_WorkshopNPCTransferEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_WorkshopNPCTransferEvent() { BSTEventSource_WorkshopNPCTransferEvent_dtor(&anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource); }

// @f4 0x142b6aa00
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::QSource<TESHitEvent>::eventSource'

extern char anonymous_namespace_QSource_TESHitEvent_eventSource;
void BSTEventSource_TESHitEvent_dtor(void *object);

void atexit_anonymous_namespace_QSource_eventSource_TESHitEvent() { BSTEventSource_TESHitEvent_dtor(&anonymous_namespace_QSource_TESHitEvent_eventSource); }
