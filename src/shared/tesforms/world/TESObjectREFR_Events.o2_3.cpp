// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/FixedString.h"
#include "enums/BSStorageDefs.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x140454110  bscore/BSTArray.inl:731
struct TESTopicInfoEvent;
template unsigned int BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454150  bscore/BSTArray.inl:731
struct TESTrackedStatsEvent;
template unsigned int BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454190  bscore/BSTArray.inl:731
struct TESTrapHitEvent;
template unsigned int BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404541d0  bscore/BSTArray.inl:731
struct TESTriggerEnterEvent;
template unsigned int BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454210  bscore/BSTArray.inl:731
struct TESTriggerEvent;
template unsigned int BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454250  bscore/BSTArray.inl:731
struct TESTriggerLeaveEvent;
template unsigned int BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454290  bscore/BSTArray.inl:731
struct TESUniqueIDChangeEvent;
template unsigned int BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404542d0  bscore/BSTArray.inl:731
struct TESWaitStartEvent;
template unsigned int BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454310  bscore/BSTArray.inl:731
struct TESWaitStopEvent;
template unsigned int BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454350  bscore/BSTArray.inl:731
struct TerminalMenuItemRunEvent;
template unsigned int BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454390  bscore/BSTArray.inl:731
struct WorkshopNPCTransferEvent;
template unsigned int BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404543d0  bscore/BSTArray.inl:731
class TESHitEvent;
template unsigned int BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454410  bscore/BSTArray.inl:1188
struct BGSEventProcessedEvent;
template void BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454440  bscore/BSTArray.inl:1188
struct BGSLocationLoadedEvent;
template void BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454470  bscore/BSTArray.inl:1188
struct BGSOnPlayerCompanionDismiss;
template void BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404544a0  bscore/BSTArray.inl:1188
struct BGSOnPlayerCreateRobotEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404544d0  bscore/BSTArray.inl:1188
struct BGSOnPlayerEnterVertibirdEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454500  bscore/BSTArray.inl:1188
struct BGSOnPlayerFallLongDistances;
template void BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454530  bscore/BSTArray.inl:1188
struct BGSOnPlayerFireWeaponEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454560  bscore/BSTArray.inl:1188
struct BGSOnPlayerHealTeammateEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454590  bscore/BSTArray.inl:1188
struct BGSOnPlayerModArmorWeaponEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404545c0  bscore/BSTArray.inl:1188
struct BGSOnPlayerModRobotEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404545f0  bscore/BSTArray.inl:1188
struct BGSOnPlayerSwimmingEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454620  bscore/BSTArray.inl:1188
struct BGSOnPlayerUseWorkBenchEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454650  bscore/BSTArray.inl:1188
struct BGSOnSpeechChallengeAvailable;
template void BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454680  bscore/BSTArray.inl:1188
struct BGSRadiationDamageEvent;
template void BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404546b0  bscore/BSTArray.inl:1188
struct HolotapeChatterEvent;
template void BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404546e0  bscore/BSTArray.inl:1188
struct HolotapePlayEvent;
template void BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454710  bscore/BSTArray.inl:1188
struct TESActivateEvent;
template void BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454740  bscore/BSTArray.inl:1188
struct TESActiveEffectApplyRemoveEvent;
template void BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454770  bscore/BSTArray.inl:1188
struct TESActorLocationChangeEvent;
template void BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404547a0  bscore/BSTArray.inl:1188
struct TESBookReadEvent;
template void BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404547d0  bscore/BSTArray.inl:1188
struct TESCellAttachDetachEvent;
template void BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454800  bscore/BSTArray.inl:1188
struct TESCellFullyLoadedEvent;
template void BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454830  bscore/BSTArray.inl:1188
struct TESCellReadyToApplyDecalsEvent;
template void BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454860  bscore/BSTArray.inl:1188
struct TESCombatEvent;
template void BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454890  bscore/BSTArray.inl:1188
struct TESCommandModeCompleteCommandEvent;
template void BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404548c0  bscore/BSTArray.inl:1188
struct TESCommandModeEnterEvent;
template void BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404548f0  bscore/BSTArray.inl:1188
struct TESCommandModeExitEvent;
template void BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454920  bscore/BSTArray.inl:1188
struct TESCommandModeGiveCommandEvent;
template void BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454950  bscore/BSTArray.inl:1188
struct TESConsciousnessEvent;
template void BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454980  bscore/BSTArray.inl:1188
struct TESContainerChangedEvent;
template void BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404549b0  bscore/BSTArray.inl:1188
struct TESDeathEvent;
template void BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404549e0  bscore/BSTArray.inl:1188
struct TESDeferredKillEvent;
template void BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454a10  bscore/BSTArray.inl:1188
struct TESDestructionStageChangedEvent;
template void BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454a40  bscore/BSTArray.inl:1188
struct TESEnterBleedoutEvent;
template void BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454a70  bscore/BSTArray.inl:1188
struct TESEnterSneakingEvent;
template void BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454aa0  bscore/BSTArray.inl:1188
struct TESEquipEvent;
template void BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454ad0  bscore/BSTArray.inl:1188
struct TESEscortWaitStartEvent;
template void BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454b00  bscore/BSTArray.inl:1188
struct TESEscortWaitStopEvent;
template void BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454b30  bscore/BSTArray.inl:1188
struct TESExitFurnitureEvent;
template void BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454b60  bscore/BSTArray.inl:1188
struct TESFormDeleteEvent;
template void BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454b90  bscore/BSTArray.inl:1188
struct TESFormIDRemapEvent;
template void BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454bc0  bscore/BSTArray.inl:1188
struct TESFurnitureEvent;
template void BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454bf0  bscore/BSTArray.inl:1188
struct TESGrabReleaseEvent;
template void BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454c20  bscore/BSTArray.inl:1188
struct TESInitScriptEvent;
template void BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454c50  bscore/BSTArray.inl:1188
struct TESLimbCrippleEvent;
template void BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454c80  bscore/BSTArray.inl:1188
struct TESLoadGameEvent;
template void BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454cb0  bscore/BSTArray.inl:1188
struct TESLocationClearedEvent;
template void BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454ce0  bscore/BSTArray.inl:1188
struct TESLockChangedEvent;
template void BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454d10  bscore/BSTArray.inl:1188
struct TESMagicEffectApplyEvent;
template void BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454d40  bscore/BSTArray.inl:1188
struct TESMagicWardHitEvent;
template void BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454d70  bscore/BSTArray.inl:1188
struct TESObjectLoadedEvent;
template void BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454da0  bscore/BSTArray.inl:1188
struct TESObjectREFRTranslationEvent;
template void BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454dd0  bscore/BSTArray.inl:1188
struct TESOnPCDialogueTargetEvent;
template void BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454e00  bscore/BSTArray.inl:1188
struct TESOpenCloseEvent;
template void BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454e30  bscore/BSTArray.inl:1188
struct TESPackageEvent;
template void BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454e60  bscore/BSTArray.inl:1188
struct TESPerkEntryRunEvent;
template void BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454e90  bscore/BSTArray.inl:1188
struct TESPickNewIdleEvent;
template void BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454ec0  bscore/BSTArray.inl:1188
struct TESPickpocketFailedEvent;
template void BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454ef0  bscore/BSTArray.inl:1188
struct TESQuestInitEvent;
template void BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454f20  bscore/BSTArray.inl:1188
struct TESQuestStageEvent;
template void BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454f50  bscore/BSTArray.inl:1188
struct TESQuestStageItemDoneEvent;
template void BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454f80  bscore/BSTArray.inl:1188
struct TESQuestStartStopEvent;
template void BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454fb0  bscore/BSTArray.inl:1188
struct TESResetEvent;
template void BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140454fe0  bscore/BSTArray.inl:1188
struct TESResolveNPCTemplatesEvent;
template void BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455010  bscore/BSTArray.inl:1188
struct TESSceneActionEvent;
template void BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455040  bscore/BSTArray.inl:1188
struct TESSceneEvent;
template void BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455070  bscore/BSTArray.inl:1188
struct TESScenePhaseEvent;
template void BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404550a0  bscore/BSTArray.inl:1188
struct TESSellEvent;
template void BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404550d0  bscore/BSTArray.inl:1188
struct TESSleepStartEvent;
template void BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455100  bscore/BSTArray.inl:1188
struct TESSleepStopEvent;
template void BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455130  bscore/BSTArray.inl:1188
struct TESSpellCastEvent;
template void BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455160  bscore/BSTArray.inl:1188
struct TESSwitchRaceCompleteEvent;
template void BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455190  bscore/BSTArray.inl:1188
struct TESTopicInfoEvent;
template void BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404551c0  bscore/BSTArray.inl:1188
struct TESTrackedStatsEvent;
template void BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404551f0  bscore/BSTArray.inl:1188
struct TESTrapHitEvent;
template void BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455220  bscore/BSTArray.inl:1188
struct TESTriggerEnterEvent;
template void BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455250  bscore/BSTArray.inl:1188
struct TESTriggerEvent;
template void BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455280  bscore/BSTArray.inl:1188
struct TESTriggerLeaveEvent;
template void BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404552b0  bscore/BSTArray.inl:1188
struct TESUniqueIDChangeEvent;
template void BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404552e0  bscore/BSTArray.inl:1188
struct TESWaitStartEvent;
template void BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455310  bscore/BSTArray.inl:1188
struct TESWaitStopEvent;
template void BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455340  bscore/BSTArray.inl:1188
struct TerminalMenuItemRunEvent;
template void BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455370  bscore/BSTArray.inl:1188
struct WorkshopNPCTransferEvent;
template void BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404553a0  bscore/BSTArray.inl:1188
class TESHitEvent;
template void BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140455910  bssystem/BSStorage.h:357
namespace ns_BSStorage_FlushStreamBuffer {
// addr: 0x140455910
// src: FUN

enum ErrorCode {
    kNone = 0
};

struct StreamBuffer {
    size_t Capacity;    // 0x00
    uint8_t *Buffer;      // 0x08
    uint8_t *pHead;         // 0x10

    size_t Used() const { return pHead - Buffer; }
    const uint8_t *Data() const { return Buffer; }
    void Clear() { pHead = Buffer; }
};

struct BSStorage {
    virtual void slot0() = 0;
    virtual void GetSize() = 0;
    virtual void GetPosition() = 0;
    virtual void Seek() = 0;
    virtual void Read() = 0;
    virtual ErrorCode Write(size_t a_size, const void *a_data) = 0;

    uint32_t uiRefCount;                    // 0x08
    StreamBuffer *upStreamBuffer; // 0x10
    bool UseStreamBuffer;               // 0x18

    ErrorCode BSStorage_FlushStreamBuffer();
};

ErrorCode BSStorage::BSStorage_FlushStreamBuffer()
{
    ErrorCode result = kNone;
    if (upStreamBuffer->Used() != 0) {
        UseStreamBuffer = false;
        result = Write(upStreamBuffer->Used(), upStreamBuffer->Data());
        UseStreamBuffer = true;
        upStreamBuffer->Clear();
    }
    return result;
}
}   // namespace ns_BSStorage_FlushStreamBuffer

// @f4 0x140455960  bscore/BSTArray.inl:1478
struct BGSEventProcessedEvent;
template void BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455990  bscore/BSTArray.inl:1478
struct BGSLocationLoadedEvent;
template void BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404559c0  bscore/BSTArray.inl:1478
struct BGSOnPlayerCompanionDismiss;
template void BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404559f0  bscore/BSTArray.inl:1478
struct BGSOnPlayerCreateRobotEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455a20  bscore/BSTArray.inl:1478
struct BGSOnPlayerEnterVertibirdEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455a50  bscore/BSTArray.inl:1478
struct BGSOnPlayerFallLongDistances;
template void BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455a80  bscore/BSTArray.inl:1478
struct BGSOnPlayerFireWeaponEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455ab0  bscore/BSTArray.inl:1478
struct BGSOnPlayerHealTeammateEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455ae0  bscore/BSTArray.inl:1478
struct BGSOnPlayerModArmorWeaponEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455b10  bscore/BSTArray.inl:1478
struct BGSOnPlayerModRobotEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455b40  bscore/BSTArray.inl:1478
struct BGSOnPlayerSwimmingEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455b70  bscore/BSTArray.inl:1478
struct BGSOnPlayerUseWorkBenchEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455ba0  bscore/BSTArray.inl:1478
struct BGSOnSpeechChallengeAvailable;
template void BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455bd0  bscore/BSTArray.inl:1478
struct BGSRadiationDamageEvent;
template void BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455c00  bscore/BSTArray.inl:1478
struct HolotapeChatterEvent;
template void BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455c30  bscore/BSTArray.inl:1478
struct HolotapePlayEvent;
template void BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455c60  bscore/BSTArray.inl:1478
struct TESActivateEvent;
template void BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455c90  bscore/BSTArray.inl:1478
struct TESActiveEffectApplyRemoveEvent;
template void BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455cc0  bscore/BSTArray.inl:1478
struct TESActorLocationChangeEvent;
template void BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455cf0  bscore/BSTArray.inl:1478
struct TESBookReadEvent;
template void BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455d20  bscore/BSTArray.inl:1478
struct TESCellAttachDetachEvent;
template void BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455d50  bscore/BSTArray.inl:1478
struct TESCellFullyLoadedEvent;
template void BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455d80  bscore/BSTArray.inl:1478
struct TESCellReadyToApplyDecalsEvent;
template void BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455db0  bscore/BSTArray.inl:1478
struct TESCombatEvent;
template void BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455de0  bscore/BSTArray.inl:1478
struct TESCommandModeCompleteCommandEvent;
template void BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455e10  bscore/BSTArray.inl:1478
struct TESCommandModeEnterEvent;
template void BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455e40  bscore/BSTArray.inl:1478
struct TESCommandModeExitEvent;
template void BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455e70  bscore/BSTArray.inl:1478
struct TESCommandModeGiveCommandEvent;
template void BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455ea0  bscore/BSTArray.inl:1478
struct TESConsciousnessEvent;
template void BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455ed0  bscore/BSTArray.inl:1478
struct TESContainerChangedEvent;
template void BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455f00  bscore/BSTArray.inl:1478
struct TESDeathEvent;
template void BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455f30  bscore/BSTArray.inl:1478
struct TESDeferredKillEvent;
template void BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455f60  bscore/BSTArray.inl:1478
struct TESDestructionStageChangedEvent;
template void BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455f90  bscore/BSTArray.inl:1478
struct TESEnterBleedoutEvent;
template void BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455fc0  bscore/BSTArray.inl:1478
struct TESEnterSneakingEvent;
template void BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140455ff0  bscore/BSTArray.inl:1478
struct TESEquipEvent;
template void BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456020  bscore/BSTArray.inl:1478
struct TESEscortWaitStartEvent;
template void BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456050  bscore/BSTArray.inl:1478
struct TESEscortWaitStopEvent;
template void BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456080  bscore/BSTArray.inl:1478
struct TESExitFurnitureEvent;
template void BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404560b0  bscore/BSTArray.inl:1478
struct TESFormDeleteEvent;
template void BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404560e0  bscore/BSTArray.inl:1478
struct TESFormIDRemapEvent;
template void BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456110  bscore/BSTArray.inl:1478
struct TESFurnitureEvent;
template void BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456140  bscore/BSTArray.inl:1478
struct TESGrabReleaseEvent;
template void BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456170  bscore/BSTArray.inl:1478
struct TESInitScriptEvent;
template void BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404561a0  bscore/BSTArray.inl:1478
struct TESLimbCrippleEvent;
template void BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404561d0  bscore/BSTArray.inl:1478
struct TESLoadGameEvent;
template void BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456200  bscore/BSTArray.inl:1478
struct TESLocationClearedEvent;
template void BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456230  bscore/BSTArray.inl:1478
struct TESLockChangedEvent;
template void BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456260  bscore/BSTArray.inl:1478
struct TESMagicEffectApplyEvent;
template void BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456290  bscore/BSTArray.inl:1478
struct TESMagicWardHitEvent;
template void BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404562c0  bscore/BSTArray.inl:1478
struct TESObjectLoadedEvent;
template void BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404562f0  bscore/BSTArray.inl:1478
struct TESObjectREFRTranslationEvent;
template void BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456320  bscore/BSTArray.inl:1478
struct TESOnPCDialogueTargetEvent;
template void BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456350  bscore/BSTArray.inl:1478
struct TESOpenCloseEvent;
template void BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456380  bscore/BSTArray.inl:1478
struct TESPackageEvent;
template void BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404563b0  bscore/BSTArray.inl:1478
struct TESPerkEntryRunEvent;
template void BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404563e0  bscore/BSTArray.inl:1478
struct TESPickNewIdleEvent;
template void BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456410  bscore/BSTArray.inl:1478
struct TESPickpocketFailedEvent;
template void BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456440  bscore/BSTArray.inl:1478
struct TESQuestInitEvent;
template void BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456470  bscore/BSTArray.inl:1478
struct TESQuestStageEvent;
template void BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404564a0  bscore/BSTArray.inl:1478
struct TESQuestStageItemDoneEvent;
template void BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404564d0  bscore/BSTArray.inl:1478
struct TESQuestStartStopEvent;
template void BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456500  bscore/BSTArray.inl:1478
struct TESResetEvent;
template void BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456530  bscore/BSTArray.inl:1478
struct TESResolveNPCTemplatesEvent;
template void BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456560  bscore/BSTArray.inl:1478
struct TESSceneActionEvent;
template void BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456590  bscore/BSTArray.inl:1478
struct TESSceneEvent;
template void BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404565c0  bscore/BSTArray.inl:1478
struct TESScenePhaseEvent;
template void BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404565f0  bscore/BSTArray.inl:1478
struct TESSellEvent;
template void BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456620  bscore/BSTArray.inl:1478
struct TESSleepStartEvent;
template void BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456650  bscore/BSTArray.inl:1478
struct TESSleepStopEvent;
template void BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456680  bscore/BSTArray.inl:1478
struct TESSpellCastEvent;
template void BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404566b0  bscore/BSTArray.inl:1478
struct TESSwitchRaceCompleteEvent;
template void BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404566e0  bscore/BSTArray.inl:1478
struct TESTopicInfoEvent;
template void BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456710  bscore/BSTArray.inl:1478
struct TESTrackedStatsEvent;
template void BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456740  bscore/BSTArray.inl:1478
struct TESTrapHitEvent;
template void BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456770  bscore/BSTArray.inl:1478
struct TESTriggerEnterEvent;
template void BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404567a0  bscore/BSTArray.inl:1478
struct TESTriggerEvent;
template void BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404567d0  bscore/BSTArray.inl:1478
struct TESTriggerLeaveEvent;
template void BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456800  bscore/BSTArray.inl:1478
struct TESUniqueIDChangeEvent;
template void BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456830  bscore/BSTArray.inl:1478
struct TESWaitStartEvent;
template void BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456860  bscore/BSTArray.inl:1478
struct TESWaitStopEvent;
template void BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456890  bscore/BSTArray.inl:1478
struct TerminalMenuItemRunEvent;
template void BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404568c0  bscore/BSTArray.inl:1478
struct WorkshopNPCTransferEvent;
template void BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404568f0  bscore/BSTArray.inl:1478
class TESHitEvent;
template void BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140456920  bscore/bstevent.h:207
struct BGSEventProcessedEvent;
template void BSTEventSource<BGSEventProcessedEvent>::Notify(const BGSEventProcessedEvent&);

// @f4 0x140456c20  bscore/bstevent.h:207
struct BGSLocationLoadedEvent;
template void BSTEventSource<BGSLocationLoadedEvent>::Notify(const BGSLocationLoadedEvent&);

// @f4 0x140456f20  bscore/bstevent.h:207
struct BGSOnPlayerCompanionDismiss;
template void BSTEventSource<BGSOnPlayerCompanionDismiss>::Notify(const BGSOnPlayerCompanionDismiss&);

// @f4 0x140457220  bscore/bstevent.h:207
struct BGSOnPlayerCreateRobotEvent;
template void BSTEventSource<BGSOnPlayerCreateRobotEvent>::Notify(const BGSOnPlayerCreateRobotEvent&);

// @f4 0x140457520  bscore/bstevent.h:207
struct BGSOnPlayerEnterVertibirdEvent;
template void BSTEventSource<BGSOnPlayerEnterVertibirdEvent>::Notify(const BGSOnPlayerEnterVertibirdEvent&);

// @f4 0x140457820  bscore/bstevent.h:207
struct BGSOnPlayerFallLongDistances;
template void BSTEventSource<BGSOnPlayerFallLongDistances>::Notify(const BGSOnPlayerFallLongDistances&);

// @f4 0x140457b20  bscore/bstevent.h:207
struct BGSOnPlayerFireWeaponEvent;
template void BSTEventSource<BGSOnPlayerFireWeaponEvent>::Notify(const BGSOnPlayerFireWeaponEvent&);

// @f4 0x140457e20  bscore/bstevent.h:207
struct BGSOnPlayerHealTeammateEvent;
template void BSTEventSource<BGSOnPlayerHealTeammateEvent>::Notify(const BGSOnPlayerHealTeammateEvent&);

// @f4 0x140458120  bscore/bstevent.h:207
struct BGSOnPlayerModArmorWeaponEvent;
template void BSTEventSource<BGSOnPlayerModArmorWeaponEvent>::Notify(const BGSOnPlayerModArmorWeaponEvent&);

// @f4 0x140458420  bscore/bstevent.h:207
struct BGSOnPlayerModRobotEvent;
template void BSTEventSource<BGSOnPlayerModRobotEvent>::Notify(const BGSOnPlayerModRobotEvent&);

// @f4 0x140458720  bscore/bstevent.h:207
struct BGSOnPlayerSwimmingEvent;
template void BSTEventSource<BGSOnPlayerSwimmingEvent>::Notify(const BGSOnPlayerSwimmingEvent&);

// @f4 0x140458a20  bscore/bstevent.h:207
struct BGSOnPlayerUseWorkBenchEvent;
template void BSTEventSource<BGSOnPlayerUseWorkBenchEvent>::Notify(const BGSOnPlayerUseWorkBenchEvent&);

// @f4 0x140458d20  bscore/bstevent.h:207
struct BGSOnSpeechChallengeAvailable;
template void BSTEventSource<BGSOnSpeechChallengeAvailable>::Notify(const BGSOnSpeechChallengeAvailable&);

// @f4 0x140459020  bscore/bstevent.h:207
struct BGSRadiationDamageEvent;
template void BSTEventSource<BGSRadiationDamageEvent>::Notify(const BGSRadiationDamageEvent&);

// @f4 0x140459320  bscore/bstevent.h:207
struct HolotapeChatterEvent;
template void BSTEventSource<HolotapeChatterEvent>::Notify(const HolotapeChatterEvent&);

// @f4 0x140459620  bscore/bstevent.h:207
struct HolotapePlayEvent;
template void BSTEventSource<HolotapePlayEvent>::Notify(const HolotapePlayEvent&);

// @f4 0x140459920  bscore/bstevent.h:207
struct TESActivateEvent;
template void BSTEventSource<TESActivateEvent>::Notify(const TESActivateEvent&);

// @f4 0x140459c20  bscore/bstevent.h:207
struct TESActiveEffectApplyRemoveEvent;
template void BSTEventSource<TESActiveEffectApplyRemoveEvent>::Notify(const TESActiveEffectApplyRemoveEvent&);

// @f4 0x140459f20  bscore/bstevent.h:207
struct TESActorLocationChangeEvent;
template void BSTEventSource<TESActorLocationChangeEvent>::Notify(const TESActorLocationChangeEvent&);

// @f4 0x14045a220  bscore/bstevent.h:207
struct TESBookReadEvent;
template void BSTEventSource<TESBookReadEvent>::Notify(const TESBookReadEvent&);

// @f4 0x14045a520  bscore/bstevent.h:207
struct TESCellAttachDetachEvent;
template void BSTEventSource<TESCellAttachDetachEvent>::Notify(const TESCellAttachDetachEvent&);

// @f4 0x14045a820  bscore/bstevent.h:207
struct TESCellFullyLoadedEvent;
template void BSTEventSource<TESCellFullyLoadedEvent>::Notify(const TESCellFullyLoadedEvent&);

// @f4 0x14045ab20  bscore/bstevent.h:207
struct TESCellReadyToApplyDecalsEvent;
template void BSTEventSource<TESCellReadyToApplyDecalsEvent>::Notify(const TESCellReadyToApplyDecalsEvent&);

// @f4 0x14045ae20  bscore/bstevent.h:207
struct TESCombatEvent;
template void BSTEventSource<TESCombatEvent>::Notify(const TESCombatEvent&);

// @f4 0x14045b120  bscore/bstevent.h:207
struct TESCommandModeCompleteCommandEvent;
template void BSTEventSource<TESCommandModeCompleteCommandEvent>::Notify(const TESCommandModeCompleteCommandEvent&);

// @f4 0x14045b420  bscore/bstevent.h:207
struct TESCommandModeEnterEvent;
template void BSTEventSource<TESCommandModeEnterEvent>::Notify(const TESCommandModeEnterEvent&);

// @f4 0x14045b720  bscore/bstevent.h:207
struct TESCommandModeExitEvent;
template void BSTEventSource<TESCommandModeExitEvent>::Notify(const TESCommandModeExitEvent&);

// @f4 0x14045ba20  bscore/bstevent.h:207
struct TESCommandModeGiveCommandEvent;
template void BSTEventSource<TESCommandModeGiveCommandEvent>::Notify(const TESCommandModeGiveCommandEvent&);

// @f4 0x14045bd20  bscore/bstevent.h:207
struct TESConsciousnessEvent;
template void BSTEventSource<TESConsciousnessEvent>::Notify(const TESConsciousnessEvent&);

// @f4 0x14045c020  bscore/bstevent.h:207
struct TESContainerChangedEvent;
template void BSTEventSource<TESContainerChangedEvent>::Notify(const TESContainerChangedEvent&);

// @f4 0x14045c320  bscore/bstevent.h:207
struct TESDeathEvent;
template void BSTEventSource<TESDeathEvent>::Notify(const TESDeathEvent&);

// @f4 0x14045c620  bscore/bstevent.h:207
struct TESDeferredKillEvent;
template void BSTEventSource<TESDeferredKillEvent>::Notify(const TESDeferredKillEvent&);

// @f4 0x14045c920  bscore/bstevent.h:207
struct TESDestructionStageChangedEvent;
template void BSTEventSource<TESDestructionStageChangedEvent>::Notify(const TESDestructionStageChangedEvent&);

// @f4 0x14045cc20  bscore/bstevent.h:207
struct TESEnterBleedoutEvent;
template void BSTEventSource<TESEnterBleedoutEvent>::Notify(const TESEnterBleedoutEvent&);

// @f4 0x14045cf20  bscore/bstevent.h:207
struct TESEnterSneakingEvent;
template void BSTEventSource<TESEnterSneakingEvent>::Notify(const TESEnterSneakingEvent&);

// @f4 0x14045d220  bscore/bstevent.h:207
struct TESEquipEvent;
template void BSTEventSource<TESEquipEvent>::Notify(const TESEquipEvent&);

// @f4 0x14045d520  bscore/bstevent.h:207
struct TESEscortWaitStartEvent;
template void BSTEventSource<TESEscortWaitStartEvent>::Notify(const TESEscortWaitStartEvent&);

// @f4 0x14045d820  bscore/bstevent.h:207
struct TESEscortWaitStopEvent;
template void BSTEventSource<TESEscortWaitStopEvent>::Notify(const TESEscortWaitStopEvent&);

// @f4 0x14045db20  bscore/bstevent.h:207
struct TESExitFurnitureEvent;
template void BSTEventSource<TESExitFurnitureEvent>::Notify(const TESExitFurnitureEvent&);

// @f4 0x14045de20  bscore/bstevent.h:207
struct TESFormDeleteEvent;
template void BSTEventSource<TESFormDeleteEvent>::Notify(const TESFormDeleteEvent&);

// @f4 0x14045e120  bscore/bstevent.h:207
struct TESFormIDRemapEvent;
template void BSTEventSource<TESFormIDRemapEvent>::Notify(const TESFormIDRemapEvent&);

// @f4 0x14045e420  bscore/bstevent.h:207
struct TESFurnitureEvent;
template void BSTEventSource<TESFurnitureEvent>::Notify(const TESFurnitureEvent&);

// @f4 0x14045e720  bscore/bstevent.h:207
struct TESGrabReleaseEvent;
template void BSTEventSource<TESGrabReleaseEvent>::Notify(const TESGrabReleaseEvent&);

// @f4 0x14045ea20  bscore/bstevent.h:207
struct TESInitScriptEvent;
template void BSTEventSource<TESInitScriptEvent>::Notify(const TESInitScriptEvent&);

// @f4 0x14045ed20  bscore/bstevent.h:207
struct TESLimbCrippleEvent;
template void BSTEventSource<TESLimbCrippleEvent>::Notify(const TESLimbCrippleEvent&);

// @f4 0x14045f020  bscore/bstevent.h:207
struct TESLoadGameEvent;
template void BSTEventSource<TESLoadGameEvent>::Notify(const TESLoadGameEvent&);

// @f4 0x14045f320  bscore/bstevent.h:207
struct TESLocationClearedEvent;
template void BSTEventSource<TESLocationClearedEvent>::Notify(const TESLocationClearedEvent&);

// @f4 0x14045f620  bscore/bstevent.h:207
struct TESLockChangedEvent;
template void BSTEventSource<TESLockChangedEvent>::Notify(const TESLockChangedEvent&);

// @f4 0x14045f920  bscore/bstevent.h:207
struct TESMagicEffectApplyEvent;
template void BSTEventSource<TESMagicEffectApplyEvent>::Notify(const TESMagicEffectApplyEvent&);

// @f4 0x14045fc20  bscore/bstevent.h:207
struct TESMagicWardHitEvent;
template void BSTEventSource<TESMagicWardHitEvent>::Notify(const TESMagicWardHitEvent&);

// @f4 0x14045ff20  bscore/bstevent.h:207
struct TESObjectLoadedEvent;
template void BSTEventSource<TESObjectLoadedEvent>::Notify(const TESObjectLoadedEvent&);

// @f4 0x140460220  bscore/bstevent.h:207
struct TESObjectREFRTranslationEvent;
template void BSTEventSource<TESObjectREFRTranslationEvent>::Notify(const TESObjectREFRTranslationEvent&);

// @f4 0x140460520  bscore/bstevent.h:207
struct TESOnPCDialogueTargetEvent;
template void BSTEventSource<TESOnPCDialogueTargetEvent>::Notify(const TESOnPCDialogueTargetEvent&);

// @f4 0x140460820  bscore/bstevent.h:207
struct TESOpenCloseEvent;
template void BSTEventSource<TESOpenCloseEvent>::Notify(const TESOpenCloseEvent&);

// @f4 0x140460b20  bscore/bstevent.h:207
struct TESPackageEvent;
template void BSTEventSource<TESPackageEvent>::Notify(const TESPackageEvent&);

// @f4 0x140460e20  bscore/bstevent.h:207
struct TESPerkEntryRunEvent;
template void BSTEventSource<TESPerkEntryRunEvent>::Notify(const TESPerkEntryRunEvent&);

// @f4 0x140461120  bscore/bstevent.h:207
struct TESPickNewIdleEvent;
template void BSTEventSource<TESPickNewIdleEvent>::Notify(const TESPickNewIdleEvent&);

// @f4 0x140461420  bscore/bstevent.h:207
struct TESPickpocketFailedEvent;
template void BSTEventSource<TESPickpocketFailedEvent>::Notify(const TESPickpocketFailedEvent&);

// @f4 0x140461720  bscore/bstevent.h:207
struct TESQuestInitEvent;
template void BSTEventSource<TESQuestInitEvent>::Notify(const TESQuestInitEvent&);

// @f4 0x140461a20  bscore/bstevent.h:207
struct TESQuestStageEvent;
template void BSTEventSource<TESQuestStageEvent>::Notify(const TESQuestStageEvent&);

// @f4 0x140461d20  bscore/bstevent.h:207
struct TESQuestStageItemDoneEvent;
template void BSTEventSource<TESQuestStageItemDoneEvent>::Notify(const TESQuestStageItemDoneEvent&);

// @f4 0x140462020  bscore/bstevent.h:207
struct TESQuestStartStopEvent;
template void BSTEventSource<TESQuestStartStopEvent>::Notify(const TESQuestStartStopEvent&);

// @f4 0x140462320  bscore/bstevent.h:207
struct TESResetEvent;
template void BSTEventSource<TESResetEvent>::Notify(const TESResetEvent&);

// @f4 0x140462620  bscore/bstevent.h:207
struct TESResolveNPCTemplatesEvent;
template void BSTEventSource<TESResolveNPCTemplatesEvent>::Notify(const TESResolveNPCTemplatesEvent&);

// @f4 0x140462920  bscore/bstevent.h:207
struct TESSceneActionEvent;
template void BSTEventSource<TESSceneActionEvent>::Notify(const TESSceneActionEvent&);

// @f4 0x140462c20  bscore/bstevent.h:207
struct TESSceneEvent;
template void BSTEventSource<TESSceneEvent>::Notify(const TESSceneEvent&);

// @f4 0x140462f20  bscore/bstevent.h:207
struct TESScenePhaseEvent;
template void BSTEventSource<TESScenePhaseEvent>::Notify(const TESScenePhaseEvent&);

// @f4 0x140463220  bscore/bstevent.h:207
struct TESSellEvent;
template void BSTEventSource<TESSellEvent>::Notify(const TESSellEvent&);

// @f4 0x140463520  bscore/bstevent.h:207
struct TESSleepStartEvent;
template void BSTEventSource<TESSleepStartEvent>::Notify(const TESSleepStartEvent&);

// @f4 0x140463820  bscore/bstevent.h:207
struct TESSleepStopEvent;
template void BSTEventSource<TESSleepStopEvent>::Notify(const TESSleepStopEvent&);

// @f4 0x140463b20  bscore/bstevent.h:207
struct TESSpellCastEvent;
template void BSTEventSource<TESSpellCastEvent>::Notify(const TESSpellCastEvent&);

// @f4 0x140463e20  bscore/bstevent.h:207
struct TESSwitchRaceCompleteEvent;
template void BSTEventSource<TESSwitchRaceCompleteEvent>::Notify(const TESSwitchRaceCompleteEvent&);

// @f4 0x140464120  bscore/bstevent.h:207
struct TESTopicInfoEvent;
template void BSTEventSource<TESTopicInfoEvent>::Notify(const TESTopicInfoEvent&);

// @f4 0x140464420  bscore/bstevent.h:207
struct TESTrackedStatsEvent;
template void BSTEventSource<TESTrackedStatsEvent>::Notify(const TESTrackedStatsEvent&);

// @f4 0x140464720  bscore/bstevent.h:207
struct TESTrapHitEvent;
template void BSTEventSource<TESTrapHitEvent>::Notify(const TESTrapHitEvent&);

// @f4 0x140464a20  bscore/bstevent.h:207
struct TESTriggerEnterEvent;
template void BSTEventSource<TESTriggerEnterEvent>::Notify(const TESTriggerEnterEvent&);

// @f4 0x140464d20  bscore/bstevent.h:207
struct TESTriggerEvent;
template void BSTEventSource<TESTriggerEvent>::Notify(const TESTriggerEvent&);

// @f4 0x140465020  bscore/bstevent.h:207
struct TESTriggerLeaveEvent;
template void BSTEventSource<TESTriggerLeaveEvent>::Notify(const TESTriggerLeaveEvent&);

// @f4 0x140465320  bscore/bstevent.h:207
struct TESUniqueIDChangeEvent;
template void BSTEventSource<TESUniqueIDChangeEvent>::Notify(const TESUniqueIDChangeEvent&);

// @f4 0x140465620  bscore/bstevent.h:207
struct TESWaitStartEvent;
template void BSTEventSource<TESWaitStartEvent>::Notify(const TESWaitStartEvent&);

// @f4 0x140465920  bscore/bstevent.h:207
struct TESWaitStopEvent;
template void BSTEventSource<TESWaitStopEvent>::Notify(const TESWaitStopEvent&);

// @f4 0x140465c20  bscore/bstevent.h:207
struct TerminalMenuItemRunEvent;
template void BSTEventSource<TerminalMenuItemRunEvent>::Notify(const TerminalMenuItemRunEvent&);

// @f4 0x140465f20  bscore/bstevent.h:207
struct WorkshopNPCTransferEvent;
template void BSTEventSource<WorkshopNPCTransferEvent>::Notify(const WorkshopNPCTransferEvent&);

// @f4 0x140466220  bscore/bstevent.h:207
class TESHitEvent;
template void BSTEventSource<TESHitEvent>::Notify(const TESHitEvent&);

// @f4 0x140466520  bssystem/BSStorage.h:335
namespace ns_BSStorage_PrepareStreamBuffer {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0,
		FAILED = 1,
	};

	struct StreamBuffer
	{
		unsigned __int64 Capacity;
		char* Buffer;
		char* pHead;

		unsigned __int64 Remaining() const { return Buffer - pHead + Capacity; }
		unsigned __int64 Size() const { return pHead - Buffer; }
	};
}


class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aSize, const char* apBytes);

	__forceinline BSStorageDefs::ErrorCode FlushStreamBuffer()
	{
		BSStorageDefs::ErrorCode error = BSStorageDefs::kSuccess;
		if (upStreamBuffer->pHead - upStreamBuffer->Buffer)
		{
			UseStreamBuffer = false;
			error = Write(upStreamBuffer->Size(), upStreamBuffer->Buffer);
			UseStreamBuffer = true;
			upStreamBuffer->pHead = upStreamBuffer->Buffer;
		}
		return error;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
	BSStorageDefs::StreamBuffer* upStreamBuffer;
	bool UseStreamBuffer;
};


// src: PC_PDB_2019 0x140466520
BSStorageDefs::ErrorCode BSStorage::PrepareStreamBuffer(unsigned __int64 aSize)
{
	BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
	if (upStreamBuffer->Remaining() < aSize)
	{
		result = FlushStreamBuffer();
		if (result == ::BSStorageDefs::NONE && upStreamBuffer->Remaining() < aSize)
			result = BSStorageDefs::FAILED;
	}
	return result;
}
}   // namespace ns_BSStorage_PrepareStreamBuffer

// @f4 0x140466660  bssystem/BSStorage.h:232
struct StringEntry;
struct BinaryReader;


struct WideFixedString
{
    StringEntry* pData;
};

void BSFixedStringCS_ctor(WideFixedString* string);
uint32_t BSStorage_ReadString_BSFixedStringCS(BinaryReader* reader, WideFixedString* string, bool wideLength);
FixedString* BSFixedString_ctor_BSFixedStringCS(FixedString* string, const WideFixedString* source);
void BSFixedString_operator_assign_2(FixedString* destination, FixedString* source);
void BSFixedString_dtor(FixedString* string);
void BSFixedStringCS_dtor(WideFixedString* string);

uint32_t BSStorage_ReadString_BSFixedString(BinaryReader* reader, FixedString* arkValue, bool abUseShortStrLen)
{
    WideFixedString wideString;
    BSFixedStringCS_ctor(&wideString);
    const uint32_t eretVal = BSStorage_ReadString_BSFixedStringCS(reader, &wideString, abUseShortStrLen);

    FixedString converted;
    BSFixedString_operator_assign_2(arkValue, BSFixedString_ctor_BSFixedStringCS(&converted, &wideString));
    BSFixedString_dtor(&converted);
    BSFixedStringCS_dtor(&wideString);
    return eretVal;
}

// @f4 0x1404667b0  bscore/bstevent.h:131
struct BGSEventProcessedEvent;
template void BSTEventSource<BGSEventProcessedEvent>::RegisterSink(BSTEventSink<BGSEventProcessedEvent>*);

// @f4 0x140466960  bscore/bstevent.h:131
struct BGSLocationLoadedEvent;
template void BSTEventSource<BGSLocationLoadedEvent>::RegisterSink(BSTEventSink<BGSLocationLoadedEvent>*);

// @f4 0x140466b10  bscore/bstevent.h:131
struct BGSOnPlayerCompanionDismiss;
template void BSTEventSource<BGSOnPlayerCompanionDismiss>::RegisterSink(BSTEventSink<BGSOnPlayerCompanionDismiss>*);

// @f4 0x140466cc0  bscore/bstevent.h:131
struct BGSOnPlayerCreateRobotEvent;
template void BSTEventSource<BGSOnPlayerCreateRobotEvent>::RegisterSink(BSTEventSink<BGSOnPlayerCreateRobotEvent>*);

// @f4 0x140466e70  bscore/bstevent.h:131
struct BGSOnPlayerEnterVertibirdEvent;
template void BSTEventSource<BGSOnPlayerEnterVertibirdEvent>::RegisterSink(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*);

// @f4 0x140467020  bscore/bstevent.h:131
struct BGSOnPlayerFallLongDistances;
template void BSTEventSource<BGSOnPlayerFallLongDistances>::RegisterSink(BSTEventSink<BGSOnPlayerFallLongDistances>*);

// @f4 0x1404671d0  bscore/bstevent.h:131
struct BGSOnPlayerFireWeaponEvent;
template void BSTEventSource<BGSOnPlayerFireWeaponEvent>::RegisterSink(BSTEventSink<BGSOnPlayerFireWeaponEvent>*);

// @f4 0x140467380  bscore/bstevent.h:131
struct BGSOnPlayerHealTeammateEvent;
template void BSTEventSource<BGSOnPlayerHealTeammateEvent>::RegisterSink(BSTEventSink<BGSOnPlayerHealTeammateEvent>*);

// @f4 0x140467530  bscore/bstevent.h:131
struct BGSOnPlayerModArmorWeaponEvent;
template void BSTEventSource<BGSOnPlayerModArmorWeaponEvent>::RegisterSink(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*);

// @f4 0x1404676e0  bscore/bstevent.h:131
struct BGSOnPlayerModRobotEvent;
template void BSTEventSource<BGSOnPlayerModRobotEvent>::RegisterSink(BSTEventSink<BGSOnPlayerModRobotEvent>*);

// @f4 0x140467890  bscore/bstevent.h:131
struct BGSOnPlayerSwimmingEvent;
template void BSTEventSource<BGSOnPlayerSwimmingEvent>::RegisterSink(BSTEventSink<BGSOnPlayerSwimmingEvent>*);

// @f4 0x140467a40  bscore/bstevent.h:131
struct BGSOnPlayerUseWorkBenchEvent;
template void BSTEventSource<BGSOnPlayerUseWorkBenchEvent>::RegisterSink(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*);

// @f4 0x140467bf0  bscore/bstevent.h:131
struct BGSOnSpeechChallengeAvailable;
template void BSTEventSource<BGSOnSpeechChallengeAvailable>::RegisterSink(BSTEventSink<BGSOnSpeechChallengeAvailable>*);

// @f4 0x140467da0  bscore/bstevent.h:131
struct BGSRadiationDamageEvent;
template void BSTEventSource<BGSRadiationDamageEvent>::RegisterSink(BSTEventSink<BGSRadiationDamageEvent>*);

// @f4 0x140467f50  bscore/bstevent.h:131
struct HolotapeChatterEvent;
template void BSTEventSource<HolotapeChatterEvent>::RegisterSink(BSTEventSink<HolotapeChatterEvent>*);

// @f4 0x140468100  bscore/bstevent.h:131
struct HolotapePlayEvent;
template void BSTEventSource<HolotapePlayEvent>::RegisterSink(BSTEventSink<HolotapePlayEvent>*);

// @f4 0x1404682b0  bscore/bstevent.h:131
struct TESActivateEvent;
template void BSTEventSource<TESActivateEvent>::RegisterSink(BSTEventSink<TESActivateEvent>*);

// @f4 0x140468460  bscore/bstevent.h:131
struct TESActiveEffectApplyRemoveEvent;
template void BSTEventSource<TESActiveEffectApplyRemoveEvent>::RegisterSink(BSTEventSink<TESActiveEffectApplyRemoveEvent>*);

// @f4 0x140468610  bscore/bstevent.h:131
struct TESActorLocationChangeEvent;
template void BSTEventSource<TESActorLocationChangeEvent>::RegisterSink(BSTEventSink<TESActorLocationChangeEvent>*);

// @f4 0x1404687c0  bscore/bstevent.h:131
struct TESBookReadEvent;
template void BSTEventSource<TESBookReadEvent>::RegisterSink(BSTEventSink<TESBookReadEvent>*);

// @f4 0x140468970  bscore/bstevent.h:131
struct TESCellAttachDetachEvent;
template void BSTEventSource<TESCellAttachDetachEvent>::RegisterSink(BSTEventSink<TESCellAttachDetachEvent>*);

// @f4 0x140468b20  bscore/bstevent.h:131
struct TESCellFullyLoadedEvent;
template void BSTEventSource<TESCellFullyLoadedEvent>::RegisterSink(BSTEventSink<TESCellFullyLoadedEvent>*);

// @f4 0x140468cd0  bscore/bstevent.h:131
struct TESCellReadyToApplyDecalsEvent;
template void BSTEventSource<TESCellReadyToApplyDecalsEvent>::RegisterSink(BSTEventSink<TESCellReadyToApplyDecalsEvent>*);

// @f4 0x140468e80  bscore/bstevent.h:131
struct TESCombatEvent;
template void BSTEventSource<TESCombatEvent>::RegisterSink(BSTEventSink<TESCombatEvent>*);

// @f4 0x140469030  bscore/bstevent.h:131
struct TESCommandModeCompleteCommandEvent;
template void BSTEventSource<TESCommandModeCompleteCommandEvent>::RegisterSink(BSTEventSink<TESCommandModeCompleteCommandEvent>*);

// @f4 0x1404691e0  bscore/bstevent.h:131
struct TESCommandModeEnterEvent;
template void BSTEventSource<TESCommandModeEnterEvent>::RegisterSink(BSTEventSink<TESCommandModeEnterEvent>*);

// @f4 0x140469390  bscore/bstevent.h:131
struct TESCommandModeExitEvent;
template void BSTEventSource<TESCommandModeExitEvent>::RegisterSink(BSTEventSink<TESCommandModeExitEvent>*);

// @f4 0x140469540  bscore/bstevent.h:131
struct TESCommandModeGiveCommandEvent;
template void BSTEventSource<TESCommandModeGiveCommandEvent>::RegisterSink(BSTEventSink<TESCommandModeGiveCommandEvent>*);

// @f4 0x1404696f0  bscore/bstevent.h:131
struct TESConsciousnessEvent;
template void BSTEventSource<TESConsciousnessEvent>::RegisterSink(BSTEventSink<TESConsciousnessEvent>*);

// @f4 0x1404698a0  bscore/bstevent.h:131
struct TESContainerChangedEvent;
template void BSTEventSource<TESContainerChangedEvent>::RegisterSink(BSTEventSink<TESContainerChangedEvent>*);

// @f4 0x140469a50  bscore/bstevent.h:131
struct TESDeathEvent;
template void BSTEventSource<TESDeathEvent>::RegisterSink(BSTEventSink<TESDeathEvent>*);

// @f4 0x140469c00  bscore/bstevent.h:131
struct TESDeferredKillEvent;
template void BSTEventSource<TESDeferredKillEvent>::RegisterSink(BSTEventSink<TESDeferredKillEvent>*);

// @f4 0x140469db0  bscore/bstevent.h:131
struct TESDestructionStageChangedEvent;
template void BSTEventSource<TESDestructionStageChangedEvent>::RegisterSink(BSTEventSink<TESDestructionStageChangedEvent>*);

// @f4 0x140469f60  bscore/bstevent.h:131
struct TESEnterBleedoutEvent;
template void BSTEventSource<TESEnterBleedoutEvent>::RegisterSink(BSTEventSink<TESEnterBleedoutEvent>*);

// @f4 0x14046a110  bscore/bstevent.h:131
struct TESEnterSneakingEvent;
template void BSTEventSource<TESEnterSneakingEvent>::RegisterSink(BSTEventSink<TESEnterSneakingEvent>*);

// @f4 0x14046a2c0  bscore/bstevent.h:131
struct TESEquipEvent;
template void BSTEventSource<TESEquipEvent>::RegisterSink(BSTEventSink<TESEquipEvent>*);

// @f4 0x14046a470  bscore/bstevent.h:131
struct TESEscortWaitStartEvent;
template void BSTEventSource<TESEscortWaitStartEvent>::RegisterSink(BSTEventSink<TESEscortWaitStartEvent>*);

// @f4 0x14046a620  bscore/bstevent.h:131
struct TESEscortWaitStopEvent;
template void BSTEventSource<TESEscortWaitStopEvent>::RegisterSink(BSTEventSink<TESEscortWaitStopEvent>*);

// @f4 0x14046a7d0  bscore/bstevent.h:131
struct TESExitFurnitureEvent;
template void BSTEventSource<TESExitFurnitureEvent>::RegisterSink(BSTEventSink<TESExitFurnitureEvent>*);

// @f4 0x14046a980  bscore/bstevent.h:131
struct TESFormDeleteEvent;
template void BSTEventSource<TESFormDeleteEvent>::RegisterSink(BSTEventSink<TESFormDeleteEvent>*);

// @f4 0x14046ab30  bscore/bstevent.h:131
struct TESFormIDRemapEvent;
template void BSTEventSource<TESFormIDRemapEvent>::RegisterSink(BSTEventSink<TESFormIDRemapEvent>*);

// @f4 0x14046ace0  bscore/bstevent.h:131
struct TESFurnitureEvent;
template void BSTEventSource<TESFurnitureEvent>::RegisterSink(BSTEventSink<TESFurnitureEvent>*);

// @f4 0x14046ae90  bscore/bstevent.h:131
struct TESGrabReleaseEvent;
template void BSTEventSource<TESGrabReleaseEvent>::RegisterSink(BSTEventSink<TESGrabReleaseEvent>*);

// @f4 0x14046b040  bscore/bstevent.h:131
struct TESInitScriptEvent;
template void BSTEventSource<TESInitScriptEvent>::RegisterSink(BSTEventSink<TESInitScriptEvent>*);

// @f4 0x14046b1f0  bscore/bstevent.h:131
struct TESLimbCrippleEvent;
template void BSTEventSource<TESLimbCrippleEvent>::RegisterSink(BSTEventSink<TESLimbCrippleEvent>*);

// @f4 0x14046b3a0  bscore/bstevent.h:131
struct TESLoadGameEvent;
template void BSTEventSource<TESLoadGameEvent>::RegisterSink(BSTEventSink<TESLoadGameEvent>*);

// @f4 0x14046b550  bscore/bstevent.h:131
struct TESLocationClearedEvent;
template void BSTEventSource<TESLocationClearedEvent>::RegisterSink(BSTEventSink<TESLocationClearedEvent>*);

// @f4 0x14046b700  bscore/bstevent.h:131
struct TESLockChangedEvent;
template void BSTEventSource<TESLockChangedEvent>::RegisterSink(BSTEventSink<TESLockChangedEvent>*);

// @f4 0x14046b8b0  bscore/bstevent.h:131
struct TESMagicEffectApplyEvent;
template void BSTEventSource<TESMagicEffectApplyEvent>::RegisterSink(BSTEventSink<TESMagicEffectApplyEvent>*);

// @f4 0x14046ba60  bscore/bstevent.h:131
struct TESMagicWardHitEvent;
template void BSTEventSource<TESMagicWardHitEvent>::RegisterSink(BSTEventSink<TESMagicWardHitEvent>*);

// @f4 0x14046bc10  bscore/bstevent.h:131
struct TESObjectLoadedEvent;
template void BSTEventSource<TESObjectLoadedEvent>::RegisterSink(BSTEventSink<TESObjectLoadedEvent>*);

// @f4 0x14046bdc0  bscore/bstevent.h:131
struct TESObjectREFRTranslationEvent;
template void BSTEventSource<TESObjectREFRTranslationEvent>::RegisterSink(BSTEventSink<TESObjectREFRTranslationEvent>*);

// @f4 0x14046bf70  bscore/bstevent.h:131
struct TESOnPCDialogueTargetEvent;
template void BSTEventSource<TESOnPCDialogueTargetEvent>::RegisterSink(BSTEventSink<TESOnPCDialogueTargetEvent>*);

// @f4 0x14046c120  bscore/bstevent.h:131
struct TESOpenCloseEvent;
template void BSTEventSource<TESOpenCloseEvent>::RegisterSink(BSTEventSink<TESOpenCloseEvent>*);

// @f4 0x14046c2d0  bscore/bstevent.h:131
struct TESPackageEvent;
template void BSTEventSource<TESPackageEvent>::RegisterSink(BSTEventSink<TESPackageEvent>*);

// @f4 0x14046c480  bscore/bstevent.h:131
struct TESPerkEntryRunEvent;
template void BSTEventSource<TESPerkEntryRunEvent>::RegisterSink(BSTEventSink<TESPerkEntryRunEvent>*);

// @f4 0x14046c630  bscore/bstevent.h:131
struct TESPickNewIdleEvent;
template void BSTEventSource<TESPickNewIdleEvent>::RegisterSink(BSTEventSink<TESPickNewIdleEvent>*);

// @f4 0x14046c7e0  bscore/bstevent.h:131
struct TESPickpocketFailedEvent;
template void BSTEventSource<TESPickpocketFailedEvent>::RegisterSink(BSTEventSink<TESPickpocketFailedEvent>*);

// @f4 0x14046c990  bscore/bstevent.h:131
struct TESQuestInitEvent;
template void BSTEventSource<TESQuestInitEvent>::RegisterSink(BSTEventSink<TESQuestInitEvent>*);

// @f4 0x14046cb40  bscore/bstevent.h:131
struct TESQuestStageEvent;
template void BSTEventSource<TESQuestStageEvent>::RegisterSink(BSTEventSink<TESQuestStageEvent>*);

// @f4 0x14046ccf0  bscore/bstevent.h:131
struct TESQuestStageItemDoneEvent;
template void BSTEventSource<TESQuestStageItemDoneEvent>::RegisterSink(BSTEventSink<TESQuestStageItemDoneEvent>*);

// @f4 0x14046cea0  bscore/bstevent.h:131
struct TESQuestStartStopEvent;
template void BSTEventSource<TESQuestStartStopEvent>::RegisterSink(BSTEventSink<TESQuestStartStopEvent>*);

// @f4 0x14046d050  bscore/bstevent.h:131
struct TESResetEvent;
template void BSTEventSource<TESResetEvent>::RegisterSink(BSTEventSink<TESResetEvent>*);

// @f4 0x14046d200  bscore/bstevent.h:131
struct TESResolveNPCTemplatesEvent;
template void BSTEventSource<TESResolveNPCTemplatesEvent>::RegisterSink(BSTEventSink<TESResolveNPCTemplatesEvent>*);

// @f4 0x14046d3b0  bscore/bstevent.h:131
struct TESSceneActionEvent;
template void BSTEventSource<TESSceneActionEvent>::RegisterSink(BSTEventSink<TESSceneActionEvent>*);

// @f4 0x14046d560  bscore/bstevent.h:131
struct TESSceneEvent;
template void BSTEventSource<TESSceneEvent>::RegisterSink(BSTEventSink<TESSceneEvent>*);

// @f4 0x14046d710  bscore/bstevent.h:131
struct TESScenePhaseEvent;
template void BSTEventSource<TESScenePhaseEvent>::RegisterSink(BSTEventSink<TESScenePhaseEvent>*);

// @f4 0x14046d8c0  bscore/bstevent.h:131
struct TESSellEvent;
template void BSTEventSource<TESSellEvent>::RegisterSink(BSTEventSink<TESSellEvent>*);

// @f4 0x14046da70  bscore/bstevent.h:131
struct TESSleepStartEvent;
template void BSTEventSource<TESSleepStartEvent>::RegisterSink(BSTEventSink<TESSleepStartEvent>*);

// @f4 0x14046dc20  bscore/bstevent.h:131
struct TESSleepStopEvent;
template void BSTEventSource<TESSleepStopEvent>::RegisterSink(BSTEventSink<TESSleepStopEvent>*);

// @f4 0x14046ddd0  bscore/bstevent.h:131
struct TESSpellCastEvent;
template void BSTEventSource<TESSpellCastEvent>::RegisterSink(BSTEventSink<TESSpellCastEvent>*);

// @f4 0x14046df80  bscore/bstevent.h:131
struct TESSwitchRaceCompleteEvent;
template void BSTEventSource<TESSwitchRaceCompleteEvent>::RegisterSink(BSTEventSink<TESSwitchRaceCompleteEvent>*);

// @f4 0x14046e130  bscore/bstevent.h:131
struct TESTopicInfoEvent;
template void BSTEventSource<TESTopicInfoEvent>::RegisterSink(BSTEventSink<TESTopicInfoEvent>*);

// @f4 0x14046e2e0  bscore/bstevent.h:131
struct TESTrackedStatsEvent;
template void BSTEventSource<TESTrackedStatsEvent>::RegisterSink(BSTEventSink<TESTrackedStatsEvent>*);

// @f4 0x14046e490  bscore/bstevent.h:131
struct TESTrapHitEvent;
template void BSTEventSource<TESTrapHitEvent>::RegisterSink(BSTEventSink<TESTrapHitEvent>*);

// @f4 0x14046e640  bscore/bstevent.h:131
struct TESTriggerEnterEvent;
template void BSTEventSource<TESTriggerEnterEvent>::RegisterSink(BSTEventSink<TESTriggerEnterEvent>*);

// @f4 0x14046e7f0  bscore/bstevent.h:131
struct TESTriggerEvent;
template void BSTEventSource<TESTriggerEvent>::RegisterSink(BSTEventSink<TESTriggerEvent>*);

// @f4 0x14046e9a0  bscore/bstevent.h:131
struct TESTriggerLeaveEvent;
template void BSTEventSource<TESTriggerLeaveEvent>::RegisterSink(BSTEventSink<TESTriggerLeaveEvent>*);

// @f4 0x14046eb50  bscore/bstevent.h:131
struct TESUniqueIDChangeEvent;
template void BSTEventSource<TESUniqueIDChangeEvent>::RegisterSink(BSTEventSink<TESUniqueIDChangeEvent>*);

// @f4 0x14046ed00  bscore/bstevent.h:131
struct TESWaitStartEvent;
template void BSTEventSource<TESWaitStartEvent>::RegisterSink(BSTEventSink<TESWaitStartEvent>*);

// @f4 0x14046eeb0  bscore/bstevent.h:131
struct TESWaitStopEvent;
template void BSTEventSource<TESWaitStopEvent>::RegisterSink(BSTEventSink<TESWaitStopEvent>*);

// @f4 0x14046f060  bscore/bstevent.h:131
struct TerminalMenuItemRunEvent;
template void BSTEventSource<TerminalMenuItemRunEvent>::RegisterSink(BSTEventSink<TerminalMenuItemRunEvent>*);

// @f4 0x14046f210  bscore/bstevent.h:131
struct WorkshopNPCTransferEvent;
template void BSTEventSource<WorkshopNPCTransferEvent>::RegisterSink(BSTEventSink<WorkshopNPCTransferEvent>*);

// @f4 0x14046f3c0  bscore/bstevent.h:131
class TESHitEvent;
template void BSTEventSource<TESHitEvent>::RegisterSink(BSTEventSink<TESHitEvent>*);

// @f4 0x14046f590  bscore/BSTArray.inl:1146
struct BGSEventProcessedEvent;
template void BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f5f0  bscore/BSTArray.inl:1146
struct BGSLocationLoadedEvent;
template void BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f650  bscore/BSTArray.inl:1146
struct BGSOnPlayerCompanionDismiss;
template void BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f6b0  bscore/BSTArray.inl:1146
struct BGSOnPlayerCreateRobotEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f710  bscore/BSTArray.inl:1146
struct BGSOnPlayerEnterVertibirdEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f770  bscore/BSTArray.inl:1146
struct BGSOnPlayerFallLongDistances;
template void BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f7d0  bscore/BSTArray.inl:1146
struct BGSOnPlayerFireWeaponEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f830  bscore/BSTArray.inl:1146
struct BGSOnPlayerHealTeammateEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f890  bscore/BSTArray.inl:1146
struct BGSOnPlayerModArmorWeaponEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f8f0  bscore/BSTArray.inl:1146
struct BGSOnPlayerModRobotEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f950  bscore/BSTArray.inl:1146
struct BGSOnPlayerSwimmingEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046f9b0  bscore/BSTArray.inl:1146
struct BGSOnPlayerUseWorkBenchEvent;
template void BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fa10  bscore/BSTArray.inl:1146
struct BGSOnSpeechChallengeAvailable;
template void BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fa70  bscore/BSTArray.inl:1146
struct BGSRadiationDamageEvent;
template void BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fad0  bscore/BSTArray.inl:1146
struct HolotapeChatterEvent;
template void BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fb30  bscore/BSTArray.inl:1146
struct HolotapePlayEvent;
template void BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fb90  bscore/BSTArray.inl:1146
struct TESActivateEvent;
template void BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fbf0  bscore/BSTArray.inl:1146
struct TESActiveEffectApplyRemoveEvent;
template void BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fc50  bscore/BSTArray.inl:1146
struct TESActorLocationChangeEvent;
template void BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fcb0  bscore/BSTArray.inl:1146
struct TESBookReadEvent;
template void BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fd10  bscore/BSTArray.inl:1146
struct TESCellAttachDetachEvent;
template void BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fd70  bscore/BSTArray.inl:1146
struct TESCellFullyLoadedEvent;
template void BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fdd0  bscore/BSTArray.inl:1146
struct TESCellReadyToApplyDecalsEvent;
template void BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fe30  bscore/BSTArray.inl:1146
struct TESCombatEvent;
template void BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fe90  bscore/BSTArray.inl:1146
struct TESCommandModeCompleteCommandEvent;
template void BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046fef0  bscore/BSTArray.inl:1146
struct TESCommandModeEnterEvent;
template void BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046ff50  bscore/BSTArray.inl:1146
struct TESCommandModeExitEvent;
template void BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x14046ffb0  bscore/BSTArray.inl:1146
struct TESCommandModeGiveCommandEvent;
template void BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470010  bscore/BSTArray.inl:1146
struct TESConsciousnessEvent;
template void BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470070  bscore/BSTArray.inl:1146
struct TESContainerChangedEvent;
template void BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404700d0  bscore/BSTArray.inl:1146
struct TESDeathEvent;
template void BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470130  bscore/BSTArray.inl:1146
struct TESDeferredKillEvent;
template void BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470190  bscore/BSTArray.inl:1146
struct TESDestructionStageChangedEvent;
template void BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404701f0  bscore/BSTArray.inl:1146
struct TESEnterBleedoutEvent;
template void BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470250  bscore/BSTArray.inl:1146
struct TESEnterSneakingEvent;
template void BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404702b0  bscore/BSTArray.inl:1146
struct TESEquipEvent;
template void BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470310  bscore/BSTArray.inl:1146
struct TESEscortWaitStartEvent;
template void BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470370  bscore/BSTArray.inl:1146
struct TESEscortWaitStopEvent;
template void BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404703d0  bscore/BSTArray.inl:1146
struct TESExitFurnitureEvent;
template void BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470430  bscore/BSTArray.inl:1146
struct TESFormDeleteEvent;
template void BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470490  bscore/BSTArray.inl:1146
struct TESFormIDRemapEvent;
template void BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404704f0  bscore/BSTArray.inl:1146
struct TESFurnitureEvent;
template void BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470550  bscore/BSTArray.inl:1146
struct TESGrabReleaseEvent;
template void BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404705b0  bscore/BSTArray.inl:1146
struct TESInitScriptEvent;
template void BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470610  bscore/BSTArray.inl:1146
struct TESLimbCrippleEvent;
template void BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470670  bscore/BSTArray.inl:1146
struct TESLoadGameEvent;
template void BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404706d0  bscore/BSTArray.inl:1146
struct TESLocationClearedEvent;
template void BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470730  bscore/BSTArray.inl:1146
struct TESLockChangedEvent;
template void BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140470790  bscore/BSTArray.inl:1146
struct TESMagicEffectApplyEvent;
template void BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
