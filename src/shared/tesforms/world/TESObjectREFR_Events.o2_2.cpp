// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <new>
#include "shared/EventSourceSpinLock.h"
#include "shared/FixedString.h"
#include "shared/InstancePool.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/RefObject.h"
#include "shared/HandleRefObject.h"
#include "fields/TESHitEvent.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "layout/NiPointer_TESObjectREFR.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x140446e00  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESExitFurnitureEvent;
template BSTEventSource<TESExitFurnitureEvent>::BSTEventSource();

// @f4 0x140446e70  bscore/bstevent.h:126
struct TESFormDeleteEvent;
template BSTEventSource<TESFormDeleteEvent>::BSTEventSource();

// @f4 0x140446ee0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESFormIDRemapEvent;
template BSTEventSource<TESFormIDRemapEvent>::BSTEventSource();

// @f4 0x140446f50  bscore/bstevent.h:126
struct TESFurnitureEvent;
template BSTEventSource<TESFurnitureEvent>::BSTEventSource();

// @f4 0x140446fc0  bscore/bstevent.h:126
struct TESGrabReleaseEvent;
template BSTEventSource<TESGrabReleaseEvent>::BSTEventSource();

// @f4 0x140447030  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESInitScriptEvent;
template BSTEventSource<TESInitScriptEvent>::BSTEventSource();

// @f4 0x1404470a0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESLimbCrippleEvent;
template BSTEventSource<TESLimbCrippleEvent>::BSTEventSource();

// @f4 0x140447110  bscore/bstevent.h:126
struct TESLoadGameEvent;
template BSTEventSource<TESLoadGameEvent>::BSTEventSource();

// @f4 0x140447180  bscore/bstevent.h:126
struct TESLocationClearedEvent;
template BSTEventSource<TESLocationClearedEvent>::BSTEventSource();

// @f4 0x1404471f0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESLockChangedEvent;
template BSTEventSource<TESLockChangedEvent>::BSTEventSource();

// @f4 0x140447260  bscore/bstevent.h:126
struct TESMagicEffectApplyEvent;
template BSTEventSource<TESMagicEffectApplyEvent>::BSTEventSource();

// @f4 0x1404472d0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESMagicWardHitEvent;
template BSTEventSource<TESMagicWardHitEvent>::BSTEventSource();

// @f4 0x140447340  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESObjectLoadedEvent;
template BSTEventSource<TESObjectLoadedEvent>::BSTEventSource();

// @f4 0x1404473b0  bscore/bstevent.h:126
struct TESObjectREFRTranslationEvent;
template BSTEventSource<TESObjectREFRTranslationEvent>::BSTEventSource();

// @f4 0x140447420  bscore/bstevent.h:126
struct TESOnPCDialogueTargetEvent;
template BSTEventSource<TESOnPCDialogueTargetEvent>::BSTEventSource();

// @f4 0x140447490  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESOpenCloseEvent;
template BSTEventSource<TESOpenCloseEvent>::BSTEventSource();

// @f4 0x140447500  bscore/bstevent.h:126
struct TESPackageEvent;
template BSTEventSource<TESPackageEvent>::BSTEventSource();

// @f4 0x140447570  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESPerkEntryRunEvent;
template BSTEventSource<TESPerkEntryRunEvent>::BSTEventSource();

// @f4 0x1404475e0  bscore/bstevent.h:126
struct TESPickNewIdleEvent;
template BSTEventSource<TESPickNewIdleEvent>::BSTEventSource();

// @f4 0x140447650  bscore/bstevent.h:126
struct TESPickpocketFailedEvent;
template BSTEventSource<TESPickpocketFailedEvent>::BSTEventSource();

// @f4 0x1404476c0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESQuestInitEvent;
template BSTEventSource<TESQuestInitEvent>::BSTEventSource();

// @f4 0x140447730  bscore/bstevent.h:126
struct TESQuestStageEvent;
template BSTEventSource<TESQuestStageEvent>::BSTEventSource();

// @f4 0x1404477a0  bscore/bstevent.h:126
struct TESQuestStageItemDoneEvent;
template BSTEventSource<TESQuestStageItemDoneEvent>::BSTEventSource();

// @f4 0x140447810  bscore/bstevent.h:126
struct TESQuestStartStopEvent;
template BSTEventSource<TESQuestStartStopEvent>::BSTEventSource();

// @f4 0x140447880  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESResetEvent;
template BSTEventSource<TESResetEvent>::BSTEventSource();

// @f4 0x1404478f0  bscore/bstevent.h:126
struct TESResolveNPCTemplatesEvent;
template BSTEventSource<TESResolveNPCTemplatesEvent>::BSTEventSource();

// @f4 0x140447960  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESSceneActionEvent;
template BSTEventSource<TESSceneActionEvent>::BSTEventSource();

// @f4 0x1404479d0  bscore/bstevent.h:126
struct TESSceneEvent;
template BSTEventSource<TESSceneEvent>::BSTEventSource();

// @f4 0x140447a40  bscore/bstevent.h:126
struct TESScenePhaseEvent;
template BSTEventSource<TESScenePhaseEvent>::BSTEventSource();

// @f4 0x140447ab0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESSellEvent;
template BSTEventSource<TESSellEvent>::BSTEventSource();

// @f4 0x140447b20  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESSleepStartEvent;
template BSTEventSource<TESSleepStartEvent>::BSTEventSource();

// @f4 0x140447b90  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESSleepStopEvent;
template BSTEventSource<TESSleepStopEvent>::BSTEventSource();

// @f4 0x140447c00  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESSpellCastEvent;
template BSTEventSource<TESSpellCastEvent>::BSTEventSource();

// @f4 0x140447c70  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESSwitchRaceCompleteEvent;
template BSTEventSource<TESSwitchRaceCompleteEvent>::BSTEventSource();

// @f4 0x140447ce0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESTopicInfoEvent;
template BSTEventSource<TESTopicInfoEvent>::BSTEventSource();

// @f4 0x140447d50  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESTrackedStatsEvent;
template BSTEventSource<TESTrackedStatsEvent>::BSTEventSource();

// @f4 0x140447dc0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESTrapHitEvent;
template BSTEventSource<TESTrapHitEvent>::BSTEventSource();

// @f4 0x140447e30  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESTriggerEnterEvent;
template BSTEventSource<TESTriggerEnterEvent>::BSTEventSource();

// @f4 0x140447ea0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESTriggerEvent;
template BSTEventSource<TESTriggerEvent>::BSTEventSource();

// @f4 0x140447f10  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESTriggerLeaveEvent;
template BSTEventSource<TESTriggerLeaveEvent>::BSTEventSource();

// @f4 0x140447f80  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESUniqueIDChangeEvent;
template BSTEventSource<TESUniqueIDChangeEvent>::BSTEventSource();

// @f4 0x140447ff0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TESWaitStartEvent;
template BSTEventSource<TESWaitStartEvent>::BSTEventSource();

// @f4 0x140448060  bscore/bstevent.h:126
struct TESWaitStopEvent;
template BSTEventSource<TESWaitStopEvent>::BSTEventSource();

// @f4 0x1404480d0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct TerminalMenuItemRunEvent;
template BSTEventSource<TerminalMenuItemRunEvent>::BSTEventSource();

// @f4 0x140448140  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
struct WorkshopNPCTransferEvent;
template BSTEventSource<WorkshopNPCTransferEvent>::BSTEventSource();

// @f4 0x1404481b0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
class TESHitEvent;
template BSTEventSource<TESHitEvent>::BSTEventSource();

// @f4 0x140448390  shared/tesforms/world/TESObjectREFR_Events.h:149
namespace ns_HolotapeChatterEvent_ctor {
struct HolotapeChatterEvent   // the members used here
{
    layout::NiPointer_TESObjectREFR spRef;   // 0x00
    BSFixedString strChatter;   // 0x08
    float fNumericData;   // 0x10
    char pad14[0x4];
    layout::NiPointer_TESObjectREFR spTapeRef;   // 0x18
    unsigned int uiTapeBaseID;   // 0x20
    unsigned short usTapeUniqueID;   // 0x24
};

uint64_t BSFixedString_ctor_char(uint64_t, uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

HolotapeChatterEvent* HolotapeChatterEvent_ctor(HolotapeChatterEvent* self, layout::NiPointer_TESObjectREFR* aspRef, layout::NiPointer_TESObjectREFR* aspTapeRef, uint64_t apChatter, float afNumericData, uint64_t auiTapeBaseID, uint64_t ausTapeUniqueID)
{
    TESObjectREFR* value101 = aspRef->m_pObject;
    self->spRef.m_pObject = value101;
    TESObjectREFR* value221 = aspRef->m_pObject;
    if (!(value221 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value221)->value);
    }
    self->spRef.m_pObject = value221;
    BSFixedString_ctor_char((reinterpret_cast<uint64_t>(&self->strChatter)), apChatter);
    self->fNumericData = afNumericData;
    TESObjectREFR* value601 = aspTapeRef->m_pObject;
    self->spTapeRef.m_pObject = value601;
    TESObjectREFR* value671 = aspTapeRef->m_pObject;
    if (!(value671 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value671)->value);
    }
    self->spTapeRef.m_pObject = value671;
    self->uiTapeBaseID = static_cast<uint32_t>(auiTapeBaseID);
    self->usTapeUniqueID = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausTapeUniqueID)));
    return self;
}
}   // namespace ns_HolotapeChatterEvent_ctor

// @f4 0x1404488b0  shared/tesforms/world/TESObjectREFR_Events.h:585
void HitData_ctor();
void BSFixedString_ctor_2(uint64_t, uint64_t);

int64_t TESHitEvent_ctor(int64_t self,int64_t *aspTarget,int64_t *aspCause,uint32_t auiSourceFormID,
                      uint32_t auiProjectileFormID,uint64_t arMaterial)

{
  int64_t value1;

  HitData_ctor();
  *(int64_t *)&((fields::TESHitEvent *)self)->spTarget_m_pObject = *aspTarget;
  value1 = *aspTarget;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 0x28)));
  }
  *(int64_t *)&((fields::TESHitEvent *)self)->spTarget_m_pObject = value1;
  *(int64_t *)&((fields::TESHitEvent *)self)->spCause_m_pObject = *aspCause;
  value1 = *aspCause;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 0x28)));
  }
  *(int64_t *)&((fields::TESHitEvent *)self)->spCause_m_pObject = value1;
  BSFixedString_ctor_2((uint64_t)(self + 0xf0),(uint64_t)(arMaterial));
  ((fields::TESHitEvent *)self)->uiProjectileFormID = auiProjectileFormID;
  ((fields::TESHitEvent *)self)->uiSourceFormID = auiSourceFormID;
  *(uint8_t *)&((fields::TESHitEvent *)self)->bUsesHitData = 0;
  return self;
}

// @f4 0x140448950  shared/tesforms/world/TESObjectREFR_Events.h:592
namespace ns_TESHitEvent_ctor_HitData {
// addr: 0x140448950
// src: public symbol (TESHitEvent::TESHitEvent)

extern "C" void* HitData_ctor_2(void* self, const void* other);
extern "C" void* BSFixedString_ctor(void* self);

struct HitData
{
    HitData(const HitData& other) { HitData_ctor_2(this, &other); }
    uint8_t pad[0xe0];
};

template <class T>
struct NiPointer
{
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

struct BSFixedString
{
    BSFixedString() { BSFixedString_ctor(this); }
    const char* pData;
};

struct TESHitEvent : HitData
{
    NiPointer<void> spTarget;
    NiPointer<void> spCause;
    BSFixedString Material;
    uint32_t uiSourceFormID;
    uint32_t uiProjectileFormID;
    bool bUsesHitData;

    TESHitEvent(const HitData& hitData);
};

TESHitEvent::TESHitEvent(const HitData& arHitData)
    : HitData(arHitData)
    , spTarget(0)
    , spCause(0)
    , Material()
    , uiSourceFormID(0)
    , uiProjectileFormID(0)
    , bUsesHitData(true)
{
}
}   // namespace ns_TESHitEvent_ctor_HitData

// @f4 0x140448d50  shared/tesforms/world/TESObjectREFR_Events.h:1020
namespace ns_TESSleepStartEvent_ctor {
class NiRefObject {
public:
    virtual void FUN_slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad[0x20];
    NiRefObject sub;
};

struct TESSleepStartEvent {
    float fStartTime;
    float fDesiredEndTime;
    TESObjectREFR* hBed;
};

TESSleepStartEvent* TESSleepStartEvent_ctor(TESSleepStartEvent* self, float afStartTime, float afDesiredEndTime, TESObjectREFR** ahBed)
{
    TESObjectREFR* first = *ahBed;
    self->fStartTime = afStartTime;
    self->fDesiredEndTime = afDesiredEndTime;
    self->hBed = first;
    TESObjectREFR* q = *ahBed;
    if (q) _InterlockedIncrement(&q->sub.m_uiRefCount);
    self->hBed = q;
    TESObjectREFR* r = *ahBed;
    if (r) {
        NiRefObject* s = &r->sub;
        if (((_InterlockedExchangeAdd(&s->m_uiRefCount, -1) - 1) & 0x3ff) == 0) s->DeleteThis();
    }
    return self;
}
}   // namespace ns_TESSleepStartEvent_ctor

// @f4 0x140448db0  shared/tesforms/world/TESObjectREFR_Events.h:1006
namespace ns_TESSleepStopEvent_ctor {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unknown000[0x20];
    NiRefObject refCounted;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;
};

struct TESSleepStopEvent
{
    bool bInterrupted;
    uint8_t unknown001[0x7];
    TESObjectREFR* hBed;
};

TESSleepStopEvent& TESSleepStopEvent_ctor(TESSleepStopEvent* result, bool abInterrupted, NiPointer_TESObjectREFR* ahBed)
{
    result->bInterrupted = abInterrupted;
    result->hBed = ahBed->m_pObject;
    TESObjectREFR* object = ahBed->m_pObject;
    if (object != NULL)
        _InterlockedIncrement(&object->refCounted.m_uiRefCount);
    result->hBed = object;
    if (ahBed->m_pObject != NULL)
    {
        NiRefObject* counted = &ahBed->m_pObject->refCounted;
        long count = _InterlockedDecrement(&counted->m_uiRefCount);
        if ((count & 0x3ff) == 0)
            counted->DeleteThis();
    }
    return *result;
}
}   // namespace ns_TESSleepStopEvent_ctor

// @f4 0x140448e90  shared/tesforms/world/TESObjectREFR_Events.h:1077
namespace ns_TESTrackedStatsEvent_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

// Reasoned: constructor (name, value).
struct TESTrackedStatsEvent
{
    TESTrackedStatsEvent(const BSFixedString& name, uint32_t value);

    BSFixedString sStat;  // 0x00
    uint32_t      iValue; // 0x08
};

TESTrackedStatsEvent::TESTrackedStatsEvent(const BSFixedString& arStat, uint32_t aiValue) : sStat(arStat), iValue(aiValue)
{
}
}   // namespace ns_TESTrackedStatsEvent_ctor

// @f4 0x140449060  bscore/BSTArray.inl:155
struct BGSEventProcessedEvent;
template BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404490a0  bscore/BSTArray.inl:155
struct BGSLocationLoadedEvent;
template BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404490e0  bscore/BSTArray.inl:155
struct BGSOnPlayerCompanionDismiss;
template BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449120  bscore/BSTArray.inl:155
struct BGSOnPlayerCreateRobotEvent;
template BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449160  bscore/BSTArray.inl:155
struct BGSOnPlayerEnterVertibirdEvent;
template BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404491a0  bscore/BSTArray.inl:155
struct BGSOnPlayerFallLongDistances;
template BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404491e0  bscore/BSTArray.inl:155
struct BGSOnPlayerFireWeaponEvent;
template BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449220  bscore/BSTArray.inl:155
struct BGSOnPlayerHealTeammateEvent;
template BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449260  bscore/BSTArray.inl:155
struct BGSOnPlayerModArmorWeaponEvent;
template BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404492a0  bscore/BSTArray.inl:155
struct BGSOnPlayerModRobotEvent;
template BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404492e0  bscore/BSTArray.inl:155
struct BGSOnPlayerSwimmingEvent;
template BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449320  bscore/BSTArray.inl:155
struct BGSOnPlayerUseWorkBenchEvent;
template BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449360  bscore/BSTArray.inl:155
struct BGSOnSpeechChallengeAvailable;
template BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404493a0  bscore/BSTArray.inl:155
struct BGSRadiationDamageEvent;
template BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404493e0  bscore/BSTArray.inl:155
struct HolotapeChatterEvent;
template BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449420  bscore/BSTArray.inl:155
struct HolotapePlayEvent;
template BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449460  bscore/BSTArray.inl:155
struct TESActivateEvent;
template BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404494a0  bscore/BSTArray.inl:155
struct TESActiveEffectApplyRemoveEvent;
template BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404494e0  bscore/BSTArray.inl:155
struct TESActorLocationChangeEvent;
template BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449520  bscore/BSTArray.inl:155
struct TESBookReadEvent;
template BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449560  bscore/BSTArray.inl:155
struct TESCellAttachDetachEvent;
template BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404495a0  bscore/BSTArray.inl:155
struct TESCellFullyLoadedEvent;
template BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404495e0  bscore/BSTArray.inl:155
struct TESCellReadyToApplyDecalsEvent;
template BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449620  bscore/BSTArray.inl:155
struct TESCombatEvent;
template BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449660  bscore/BSTArray.inl:155
struct TESCommandModeCompleteCommandEvent;
template BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404496a0  bscore/BSTArray.inl:155
struct TESCommandModeEnterEvent;
template BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404496e0  bscore/BSTArray.inl:155
struct TESCommandModeExitEvent;
template BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449720  bscore/BSTArray.inl:155
struct TESCommandModeGiveCommandEvent;
template BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449760  bscore/BSTArray.inl:155
struct TESConsciousnessEvent;
template BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404497a0  bscore/BSTArray.inl:155
struct TESContainerChangedEvent;
template BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404497e0  bscore/BSTArray.inl:155
struct TESDeathEvent;
template BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449820  bscore/BSTArray.inl:155
struct TESDeferredKillEvent;
template BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449860  bscore/BSTArray.inl:155
struct TESDestructionStageChangedEvent;
template BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404498a0  bscore/BSTArray.inl:155
struct TESEnterBleedoutEvent;
template BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404498e0  bscore/BSTArray.inl:155
struct TESEnterSneakingEvent;
template BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449920  bscore/BSTArray.inl:155
struct TESEquipEvent;
template BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449960  bscore/BSTArray.inl:155
struct TESEscortWaitStartEvent;
template BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404499a0  bscore/BSTArray.inl:155
struct TESEscortWaitStopEvent;
template BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404499e0  bscore/BSTArray.inl:155
struct TESExitFurnitureEvent;
template BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449a20  bscore/BSTArray.inl:155
struct TESFormDeleteEvent;
template BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449a60  bscore/BSTArray.inl:155
struct TESFormIDRemapEvent;
template BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449aa0  bscore/BSTArray.inl:155
struct TESFurnitureEvent;
template BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449ae0  bscore/BSTArray.inl:155
struct TESGrabReleaseEvent;
template BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449b20  bscore/BSTArray.inl:155
struct TESInitScriptEvent;
template BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449b60  bscore/BSTArray.inl:155
struct TESLimbCrippleEvent;
template BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449ba0  bscore/BSTArray.inl:155
struct TESLoadGameEvent;
template BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449be0  bscore/BSTArray.inl:155
struct TESLocationClearedEvent;
template BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449c20  bscore/BSTArray.inl:155
struct TESLockChangedEvent;
template BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449c60  bscore/BSTArray.inl:155
struct TESMagicEffectApplyEvent;
template BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449ca0  bscore/BSTArray.inl:155
struct TESMagicWardHitEvent;
template BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449ce0  bscore/BSTArray.inl:155
struct TESObjectLoadedEvent;
template BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449d20  bscore/BSTArray.inl:155
struct TESObjectREFRTranslationEvent;
template BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449d60  bscore/BSTArray.inl:155
struct TESOnPCDialogueTargetEvent;
template BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449da0  bscore/BSTArray.inl:155
struct TESOpenCloseEvent;
template BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449de0  bscore/BSTArray.inl:155
struct TESPackageEvent;
template BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449e20  bscore/BSTArray.inl:155
struct TESPerkEntryRunEvent;
template BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449e60  bscore/BSTArray.inl:155
struct TESPickNewIdleEvent;
template BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449ea0  bscore/BSTArray.inl:155
struct TESPickpocketFailedEvent;
template BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449ee0  bscore/BSTArray.inl:155
struct TESQuestInitEvent;
template BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449f20  bscore/BSTArray.inl:155
struct TESQuestStageEvent;
template BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449f60  bscore/BSTArray.inl:155
struct TESQuestStageItemDoneEvent;
template BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449fa0  bscore/BSTArray.inl:155
struct TESQuestStartStopEvent;
template BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140449fe0  bscore/BSTArray.inl:155
struct TESResetEvent;
template BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a020  bscore/BSTArray.inl:155
struct TESResolveNPCTemplatesEvent;
template BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a060  bscore/BSTArray.inl:155
struct TESSceneActionEvent;
template BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a0a0  bscore/BSTArray.inl:155
struct TESSceneEvent;
template BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a0e0  bscore/BSTArray.inl:155
struct TESScenePhaseEvent;
template BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a120  bscore/BSTArray.inl:155
struct TESSellEvent;
template BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a160  bscore/BSTArray.inl:155
struct TESSleepStartEvent;
template BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a1a0  bscore/BSTArray.inl:155
struct TESSleepStopEvent;
template BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a1e0  bscore/BSTArray.inl:155
struct TESSpellCastEvent;
template BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a220  bscore/BSTArray.inl:155
struct TESSwitchRaceCompleteEvent;
template BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a260  bscore/BSTArray.inl:155
struct TESTopicInfoEvent;
template BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a2a0  bscore/BSTArray.inl:155
struct TESTrackedStatsEvent;
template BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a2e0  bscore/BSTArray.inl:155
struct TESTrapHitEvent;
template BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a320  bscore/BSTArray.inl:155
struct TESTriggerEnterEvent;
template BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a360  bscore/BSTArray.inl:155
struct TESTriggerEvent;
template BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a3a0  bscore/BSTArray.inl:155
struct TESTriggerLeaveEvent;
template BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a3e0  bscore/BSTArray.inl:155
struct TESUniqueIDChangeEvent;
template BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a420  bscore/BSTArray.inl:155
struct TESWaitStartEvent;
template BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a460  bscore/BSTArray.inl:155
struct TESWaitStopEvent;
template BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a4a0  bscore/BSTArray.inl:155
struct TerminalMenuItemRunEvent;
template BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a4e0  bscore/BSTArray.inl:155
struct WorkshopNPCTransferEvent;
template BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044a520  bscore/BSTArray.inl:155
class TESHitEvent;
template BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14044afe0
struct BGSEventProcessedEvent;
template BSTEventSource<BGSEventProcessedEvent>::~BSTEventSource();

// @f4 0x14044b080
struct BGSLocationLoadedEvent;
template BSTEventSource<BGSLocationLoadedEvent>::~BSTEventSource();

// @f4 0x14044b120
struct BGSOnPlayerCompanionDismiss;
template BSTEventSource<BGSOnPlayerCompanionDismiss>::~BSTEventSource();

// @f4 0x14044b1c0
struct BGSOnPlayerCreateRobotEvent;
template BSTEventSource<BGSOnPlayerCreateRobotEvent>::~BSTEventSource();

// @f4 0x14044b260
struct BGSOnPlayerEnterVertibirdEvent;
template BSTEventSource<BGSOnPlayerEnterVertibirdEvent>::~BSTEventSource();

// @f4 0x14044b300
struct BGSOnPlayerFallLongDistances;
template BSTEventSource<BGSOnPlayerFallLongDistances>::~BSTEventSource();

// @f4 0x14044b3a0
struct BGSOnPlayerFireWeaponEvent;
template BSTEventSource<BGSOnPlayerFireWeaponEvent>::~BSTEventSource();

// @f4 0x14044b440
struct BGSOnPlayerHealTeammateEvent;
template BSTEventSource<BGSOnPlayerHealTeammateEvent>::~BSTEventSource();

// @f4 0x14044b4e0
struct BGSOnPlayerModArmorWeaponEvent;
template BSTEventSource<BGSOnPlayerModArmorWeaponEvent>::~BSTEventSource();

// @f4 0x14044b580
struct BGSOnPlayerModRobotEvent;
template BSTEventSource<BGSOnPlayerModRobotEvent>::~BSTEventSource();

// @f4 0x14044b620
struct BGSOnPlayerSwimmingEvent;
template BSTEventSource<BGSOnPlayerSwimmingEvent>::~BSTEventSource();

// @f4 0x14044b6c0
struct BGSOnPlayerUseWorkBenchEvent;
template BSTEventSource<BGSOnPlayerUseWorkBenchEvent>::~BSTEventSource();

// @f4 0x14044b760
struct BGSOnSpeechChallengeAvailable;
template BSTEventSource<BGSOnSpeechChallengeAvailable>::~BSTEventSource();

// @f4 0x14044b800
struct BGSRadiationDamageEvent;
template BSTEventSource<BGSRadiationDamageEvent>::~BSTEventSource();

// @f4 0x14044b8a0
struct HolotapeChatterEvent;
template BSTEventSource<HolotapeChatterEvent>::~BSTEventSource();

// @f4 0x14044b940
struct HolotapePlayEvent;
template BSTEventSource<HolotapePlayEvent>::~BSTEventSource();

// @f4 0x14044b9e0
struct TESActivateEvent;
template BSTEventSource<TESActivateEvent>::~BSTEventSource();

// @f4 0x14044ba80
struct TESActiveEffectApplyRemoveEvent;
template BSTEventSource<TESActiveEffectApplyRemoveEvent>::~BSTEventSource();

// @f4 0x14044bb20
struct TESActorLocationChangeEvent;
template BSTEventSource<TESActorLocationChangeEvent>::~BSTEventSource();

// @f4 0x14044bbc0
struct TESBookReadEvent;
template BSTEventSource<TESBookReadEvent>::~BSTEventSource();

// @f4 0x14044bc60
struct TESCellAttachDetachEvent;
template BSTEventSource<TESCellAttachDetachEvent>::~BSTEventSource();

// @f4 0x14044bd00
struct TESCellFullyLoadedEvent;
template BSTEventSource<TESCellFullyLoadedEvent>::~BSTEventSource();

// @f4 0x14044bda0
struct TESCellReadyToApplyDecalsEvent;
template BSTEventSource<TESCellReadyToApplyDecalsEvent>::~BSTEventSource();

// @f4 0x14044be40
struct TESCombatEvent;
template BSTEventSource<TESCombatEvent>::~BSTEventSource();

// @f4 0x14044bee0
struct TESCommandModeCompleteCommandEvent;
template BSTEventSource<TESCommandModeCompleteCommandEvent>::~BSTEventSource();

// @f4 0x14044bf80
struct TESCommandModeEnterEvent;
template BSTEventSource<TESCommandModeEnterEvent>::~BSTEventSource();

// @f4 0x14044c020
struct TESCommandModeExitEvent;
template BSTEventSource<TESCommandModeExitEvent>::~BSTEventSource();

// @f4 0x14044c0c0
struct TESCommandModeGiveCommandEvent;
template BSTEventSource<TESCommandModeGiveCommandEvent>::~BSTEventSource();

// @f4 0x14044c160
struct TESConsciousnessEvent;
template BSTEventSource<TESConsciousnessEvent>::~BSTEventSource();

// @f4 0x14044c200
struct TESContainerChangedEvent;
template BSTEventSource<TESContainerChangedEvent>::~BSTEventSource();

// @f4 0x14044c2a0
struct TESDeathEvent;
template BSTEventSource<TESDeathEvent>::~BSTEventSource();

// @f4 0x14044c340
struct TESDeferredKillEvent;
template BSTEventSource<TESDeferredKillEvent>::~BSTEventSource();

// @f4 0x14044c3e0
struct TESDestructionStageChangedEvent;
template BSTEventSource<TESDestructionStageChangedEvent>::~BSTEventSource();

// @f4 0x14044c480
struct TESEnterBleedoutEvent;
template BSTEventSource<TESEnterBleedoutEvent>::~BSTEventSource();

// @f4 0x14044c520
struct TESEnterSneakingEvent;
template BSTEventSource<TESEnterSneakingEvent>::~BSTEventSource();

// @f4 0x14044c5c0
struct TESEquipEvent;
template BSTEventSource<TESEquipEvent>::~BSTEventSource();

// @f4 0x14044c660
struct TESEscortWaitStartEvent;
template BSTEventSource<TESEscortWaitStartEvent>::~BSTEventSource();

// @f4 0x14044c700
struct TESEscortWaitStopEvent;
template BSTEventSource<TESEscortWaitStopEvent>::~BSTEventSource();

// @f4 0x14044c7a0
struct TESExitFurnitureEvent;
template BSTEventSource<TESExitFurnitureEvent>::~BSTEventSource();

// @f4 0x14044c840
struct TESFormDeleteEvent;
template BSTEventSource<TESFormDeleteEvent>::~BSTEventSource();

// @f4 0x14044c8e0
struct TESFormIDRemapEvent;
template BSTEventSource<TESFormIDRemapEvent>::~BSTEventSource();

// @f4 0x14044c980
struct TESFurnitureEvent;
template BSTEventSource<TESFurnitureEvent>::~BSTEventSource();

// @f4 0x14044ca20
struct TESGrabReleaseEvent;
template BSTEventSource<TESGrabReleaseEvent>::~BSTEventSource();

// @f4 0x14044cac0
struct TESInitScriptEvent;
template BSTEventSource<TESInitScriptEvent>::~BSTEventSource();

// @f4 0x14044cb60
struct TESLimbCrippleEvent;
template BSTEventSource<TESLimbCrippleEvent>::~BSTEventSource();

// @f4 0x14044cc00
struct TESLoadGameEvent;
template BSTEventSource<TESLoadGameEvent>::~BSTEventSource();

// @f4 0x14044cca0
struct TESLocationClearedEvent;
template BSTEventSource<TESLocationClearedEvent>::~BSTEventSource();

// @f4 0x14044cd40
struct TESLockChangedEvent;
template BSTEventSource<TESLockChangedEvent>::~BSTEventSource();

// @f4 0x14044cde0
struct TESMagicEffectApplyEvent;
template BSTEventSource<TESMagicEffectApplyEvent>::~BSTEventSource();

// @f4 0x14044ce80
struct TESMagicWardHitEvent;
template BSTEventSource<TESMagicWardHitEvent>::~BSTEventSource();

// @f4 0x14044cf20
struct TESObjectLoadedEvent;
template BSTEventSource<TESObjectLoadedEvent>::~BSTEventSource();

// @f4 0x14044cfc0
struct TESObjectREFRTranslationEvent;
template BSTEventSource<TESObjectREFRTranslationEvent>::~BSTEventSource();

// @f4 0x14044d060
struct TESOnPCDialogueTargetEvent;
template BSTEventSource<TESOnPCDialogueTargetEvent>::~BSTEventSource();

// @f4 0x14044d100
struct TESOpenCloseEvent;
template BSTEventSource<TESOpenCloseEvent>::~BSTEventSource();

// @f4 0x14044d1a0
struct TESPackageEvent;
template BSTEventSource<TESPackageEvent>::~BSTEventSource();

// @f4 0x14044d240
struct TESPerkEntryRunEvent;
template BSTEventSource<TESPerkEntryRunEvent>::~BSTEventSource();

// @f4 0x14044d2e0
struct TESPickNewIdleEvent;
template BSTEventSource<TESPickNewIdleEvent>::~BSTEventSource();

// @f4 0x14044d380
struct TESPickpocketFailedEvent;
template BSTEventSource<TESPickpocketFailedEvent>::~BSTEventSource();

// @f4 0x14044d420
struct TESQuestInitEvent;
template BSTEventSource<TESQuestInitEvent>::~BSTEventSource();

// @f4 0x14044d4c0
struct TESQuestStageEvent;
template BSTEventSource<TESQuestStageEvent>::~BSTEventSource();

// @f4 0x14044d560
struct TESQuestStageItemDoneEvent;
template BSTEventSource<TESQuestStageItemDoneEvent>::~BSTEventSource();

// @f4 0x14044d600
struct TESQuestStartStopEvent;
template BSTEventSource<TESQuestStartStopEvent>::~BSTEventSource();

// @f4 0x14044d6a0
struct TESResetEvent;
template BSTEventSource<TESResetEvent>::~BSTEventSource();

// @f4 0x14044d740
struct TESResolveNPCTemplatesEvent;
template BSTEventSource<TESResolveNPCTemplatesEvent>::~BSTEventSource();

// @f4 0x14044d7e0
struct TESSceneActionEvent;
template BSTEventSource<TESSceneActionEvent>::~BSTEventSource();

// @f4 0x14044d880
struct TESSceneEvent;
template BSTEventSource<TESSceneEvent>::~BSTEventSource();

// @f4 0x14044d920
struct TESScenePhaseEvent;
template BSTEventSource<TESScenePhaseEvent>::~BSTEventSource();

// @f4 0x14044d9c0
struct TESSellEvent;
template BSTEventSource<TESSellEvent>::~BSTEventSource();

// @f4 0x14044da60
struct TESSleepStartEvent;
template BSTEventSource<TESSleepStartEvent>::~BSTEventSource();

// @f4 0x14044db00
struct TESSleepStopEvent;
template BSTEventSource<TESSleepStopEvent>::~BSTEventSource();

// @f4 0x14044dba0
struct TESSpellCastEvent;
template BSTEventSource<TESSpellCastEvent>::~BSTEventSource();

// @f4 0x14044dc40
struct TESSwitchRaceCompleteEvent;
template BSTEventSource<TESSwitchRaceCompleteEvent>::~BSTEventSource();

// @f4 0x14044dce0
struct TESTopicInfoEvent;
template BSTEventSource<TESTopicInfoEvent>::~BSTEventSource();

// @f4 0x14044dd80
struct TESTrackedStatsEvent;
template BSTEventSource<TESTrackedStatsEvent>::~BSTEventSource();

// @f4 0x14044de20
struct TESTrapHitEvent;
template BSTEventSource<TESTrapHitEvent>::~BSTEventSource();

// @f4 0x14044dec0
struct TESTriggerEnterEvent;
template BSTEventSource<TESTriggerEnterEvent>::~BSTEventSource();

// @f4 0x14044df60
struct TESTriggerEvent;
template BSTEventSource<TESTriggerEvent>::~BSTEventSource();

// @f4 0x14044e000
struct TESTriggerLeaveEvent;
template BSTEventSource<TESTriggerLeaveEvent>::~BSTEventSource();

// @f4 0x14044e0a0
struct TESUniqueIDChangeEvent;
template BSTEventSource<TESUniqueIDChangeEvent>::~BSTEventSource();

// @f4 0x14044e140
struct TESWaitStartEvent;
template BSTEventSource<TESWaitStartEvent>::~BSTEventSource();

// @f4 0x14044e1e0
struct TESWaitStopEvent;
template BSTEventSource<TESWaitStopEvent>::~BSTEventSource();

// @f4 0x14044e280
struct TerminalMenuItemRunEvent;
template BSTEventSource<TerminalMenuItemRunEvent>::~BSTEventSource();

// @f4 0x14044e320
struct WorkshopNPCTransferEvent;
template BSTEventSource<WorkshopNPCTransferEvent>::~BSTEventSource();

// @f4 0x14044e3c0
class TESHitEvent;
template BSTEventSource<TESHitEvent>::~BSTEventSource();

// @f4 0x14044e600
namespace ns_HolotapeChatterEvent_dtor {
void BSFixedString_dtor(FixedString* string);

// Reference count embedded in a script object; the low ten bits count references.
class NiRefObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08
};

// Script object; its reference count part is at 0x20.
struct TESObjectREFR
{
    uint8_t pad00[0x20];
    NiRefObject refCount;  // 0x20
};

// Drops one reference; destroys the object when no references remain.
inline void ReleaseObject(TESObjectREFR* object)
{
    if (object)
    {
        NiRefObject* refCount = &object->refCount;
        if (((_InterlockedExchangeAdd(&refCount->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            refCount->DeleteThis();
    }
}

// A script binding: object, name and a second object.
struct HolotapeChatterEvent
{
    TESObjectREFR* spRef;       // 0x00
    FixedString strChatter;           // 0x08
    uint64_t unk10;
    TESObjectREFR* spTapeRef;  // 0x18

    void HolotapeChatterEvent_dtor();
};

// Destructor body: releases the bound object, the name and the object.
void HolotapeChatterEvent::HolotapeChatterEvent_dtor()
{
    ReleaseObject(spTapeRef);
    BSFixedString_dtor(&strChatter);
    ReleaseObject(spRef);
}
}   // namespace ns_HolotapeChatterEvent_dtor

// @f4 0x14044e670
namespace ns_HolotapePlayEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct HolotapePlayEvent {
    TESObjectREFR* spHolotapeOriginalRef;
    TESObjectREFR* spTerminal;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void HolotapePlayEvent_dtor(HolotapePlayEvent* p) {
    DecRef(p->spTerminal);
    DecRef(p->spHolotapeOriginalRef);
}
}   // namespace ns_HolotapePlayEvent_dtor

// @f4 0x14044e6d0
namespace ns_TESActivateEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESActivateEvent {
    TESObjectREFR* hObjectActivated;
    TESObjectREFR* hActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESActivateEvent_dtor(TESActivateEvent* p) {
    DecRef(p->hActionRef);
    DecRef(p->hObjectActivated);
}
}   // namespace ns_TESActivateEvent_dtor

// @f4 0x14044e730
namespace ns_TESActiveEffectApplyRemoveEvent_dtor {
class NiRefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject counted;  // 0x20
};

struct TESActiveEffectApplyRemoveEvent
{
    TESObjectREFR* hCaster;    // 0x00
    TESObjectREFR* hTarget;   // 0x08

    void TESActiveEffectApplyRemoveEvent_dtor();
};

void TESActiveEffectApplyRemoveEvent::TESActiveEffectApplyRemoveEvent_dtor()
{
    TESObjectREFR* s = hTarget;
    if (s)
    {
        NiRefObject* c = &s->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
    }
    TESObjectREFR* f = hCaster;
    if (f)
    {
        NiRefObject* c = &f->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
    }
}
}   // namespace ns_TESActiveEffectApplyRemoveEvent_dtor

// @f4 0x14044e820
namespace ns_TESCombatEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESCombatEvent {
    TESObjectREFR* hActor;
    TESObjectREFR* hTargetActor;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESCombatEvent_dtor(TESCombatEvent* p) {
    DecRef(p->hTargetActor);
    DecRef(p->hActor);
}
}   // namespace ns_TESCombatEvent_dtor

// @f4 0x14044e880
namespace ns_TESCommandModeCompleteCommandEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESCommandModeCompleteCommandEvent {
    TESObjectREFR* hSubject;
    TESObjectREFR* hTarget;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESCommandModeCompleteCommandEvent_dtor(TESCommandModeCompleteCommandEvent* p) {
    DecRef(p->hTarget);
    DecRef(p->hSubject);
}
}   // namespace ns_TESCommandModeCompleteCommandEvent_dtor

// @f4 0x14044e940
namespace ns_TESCommandModeGiveCommandEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESCommandModeGiveCommandEvent {
    TESObjectREFR* hSubject;
    TESObjectREFR* hTarget;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESCommandModeGiveCommandEvent_dtor(TESCommandModeGiveCommandEvent* p) {
    DecRef(p->hTarget);
    DecRef(p->hSubject);
}
}   // namespace ns_TESCommandModeGiveCommandEvent_dtor

// @f4 0x14044e9d0
namespace ns_TESDeathEvent_dtor {

struct TESObjectREFR
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
};

struct TESDeathEvent
{
    TESObjectREFR* hActorDying;    // 0x00
    TESObjectREFR* hActorKiller;   // 0x08
};

void TESDeathEvent_dtor(TESDeathEvent* self)
{
    TESObjectREFR* b = self->hActorKiller;
    if (b)
    {
        HandleRefObject* ref = &b->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    TESObjectREFR* a = self->hActorDying;
    if (a)
    {
        HandleRefObject* ref = &a->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_TESDeathEvent_dtor

// @f4 0x14044ea30
namespace ns_TESDeferredKillEvent_dtor {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        const uint32_t remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if (!(remaining & 0x3ff))
        {
            DeleteThis();
        }
    }
};

struct TESObjectREFR
{
    std::aligned_storage<0x20, 8>::type objectState;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject)
        {
            m_pObject->handle.Release();
        }
    }
};

struct TESDeferredKillEvent
{
    NiPointer_TESObjectREFR hActorDying;
    NiPointer_TESObjectREFR hActorKiller;
};

void TESDeferredKillEvent_dtor(TESDeferredKillEvent* references)
{
    references->hActorKiller.Release();
    references->hActorDying.Release();
}
}   // namespace ns_TESDeferredKillEvent_dtor

// @f4 0x14044ebb0
namespace ns_TESExitFurnitureEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESExitFurnitureEvent {
    TESObjectREFR* spFurnitureExited;
    TESObjectREFR* spActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESExitFurnitureEvent_dtor(TESExitFurnitureEvent* p) {
    DecRef(p->spActionRef);
    DecRef(p->spFurnitureExited);
}
}   // namespace ns_TESExitFurnitureEvent_dtor

// @f4 0x14044ec10
namespace ns_TESFurnitureEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESFurnitureEvent {
    TESObjectREFR* hActor;
    TESObjectREFR* hTargetFurniture;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESFurnitureEvent_dtor(TESFurnitureEvent* p) {
    DecRef(p->hTargetFurniture);
    DecRef(p->hActor);
}
}   // namespace ns_TESFurnitureEvent_dtor

// @f4 0x14044eca0
namespace ns_TESHitEvent_dtor {

void HitData_dtor(void* self);
void BSFixedString_dtor(BSFixedString* name);

struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unk00[0x20];
    NiRefObject block;
};

struct TESHitEvent
{
    uint8_t unk00[0xe0];
    TESObjectREFR* spTarget;
    TESObjectREFR* spCause;
    BSFixedString Material;
};

static inline void ReleaseHolder(TESObjectREFR* holder)
{
    if (!holder)
        return;
    NiRefObject* block = &holder->block;
    long remaining = _InterlockedDecrement((long*)&block->m_uiRefCount);
    if ((remaining & 0x3ff) == 0)
        block->DeleteThis();
}

void TESHitEvent_dtor(TESHitEvent* self)
{
    BSFixedString_dtor(&self->Material);
    ReleaseHolder(self->spCause);
    ReleaseHolder(self->spTarget);
    HitData_dtor(self);
}
}   // namespace ns_TESHitEvent_dtor

// @f4 0x14044edb0
namespace ns_TESMagicEffectApplyEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESMagicEffectApplyEvent {
    TESObjectREFR* hTarget;
    TESObjectREFR* hCaster;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESMagicEffectApplyEvent_dtor(TESMagicEffectApplyEvent* p) {
    DecRef(p->hCaster);
    DecRef(p->hTarget);
}
}   // namespace ns_TESMagicEffectApplyEvent_dtor

// @f4 0x14044ee10
namespace ns_TESMagicWardHitEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESMagicWardHitEvent {
    TESObjectREFR* spTarget;
    TESObjectREFR* spCaster;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESMagicWardHitEvent_dtor(TESMagicWardHitEvent* p) {
    DecRef(p->spCaster);
    DecRef(p->spTarget);
}
}   // namespace ns_TESMagicWardHitEvent_dtor

// @f4 0x14044eed0
namespace ns_TESOpenCloseEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESOpenCloseEvent {
    TESObjectREFR* pRef;
    TESObjectREFR* pActiveRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESOpenCloseEvent_dtor(TESOpenCloseEvent* p) {
    DecRef(p->pActiveRef);
    DecRef(p->pRef);
}
}   // namespace ns_TESOpenCloseEvent_dtor

// @f4 0x14044ef60
namespace ns_TESPerkEntryRunEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESPerkEntryRunEvent {
    TESObjectREFR* pTargetRef;
    TESObjectREFR* pPerkOwner;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESPerkEntryRunEvent_dtor(TESPerkEntryRunEvent* p) {
    DecRef(p->pPerkOwner);
    DecRef(p->pTargetRef);
}
}   // namespace ns_TESPerkEntryRunEvent_dtor

// @f4 0x14044f1c0
namespace ns_TESTopicInfoEvent_dtor {
struct IEventCallback
{
    virtual ~IEventCallback();
    long uiRefCount;
};

struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR
{
    uint8_t unknown000[0x20];
    NiRefObject unknown020;
};

struct TESTopicInfoEvent
{
    TESObjectREFR* hSpeakerRef_m_pObject;
    IEventCallback* pCallback_pPtr;
};

void TESTopicInfoEvent_dtor(TESTopicInfoEvent* object)
{
    IEventCallback* counted = object->pCallback_pPtr;
    if (counted)
    {
        if (_InterlockedDecrement(&counted->uiRefCount) == 0)
            delete counted;
    }
    TESObjectREFR* handleOwner = object->hSpeakerRef_m_pObject;
    if (handleOwner)
    {
        NiRefObject* handle = &handleOwner->unknown020;
        if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
            handle->DeleteThis();
    }
}
}   // namespace ns_TESTopicInfoEvent_dtor

// @f4 0x14044f230
namespace ns_TESTrapHitEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESTrapHitEvent {
    TESObjectREFR* hTrigger;
    TESObjectREFR* hActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESTrapHitEvent_dtor(TESTrapHitEvent* p) {
    DecRef(p->hActionRef);
    DecRef(p->hTrigger);
}
}   // namespace ns_TESTrapHitEvent_dtor

// @f4 0x14044f290
namespace ns_TESTriggerEnterEvent_dtor {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class TESFileArray;
struct TESObjectREFR
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t formState;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject)
        {
            NiRefObject& handle = m_pObject->handle;
            const long count = _InterlockedExchangeAdd(&handle.m_uiRefCount, -1) - 1;
            if ((count & 0x3ff) == 0)
                handle.DeleteThis();
        }
    }
};

struct TESTriggerEnterEvent
{
    NiPointer_TESObjectREFR hTrigger;
    NiPointer_TESObjectREFR hActionRef;
};

void TESTriggerEnterEvent_dtor(TESTriggerEnterEvent* pair)
{
    pair->hActionRef.Release();
    pair->hTrigger.Release();
}
}   // namespace ns_TESTriggerEnterEvent_dtor

// @f4 0x14044f2f0
namespace ns_TESTriggerEvent_dtor {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class TESFileArray;
struct TESObjectREFR
{
    const void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    void Release() const
    {
        if (m_pObject)
        {
            NiRefObject* reference = &m_pObject->handle;
            if ((_InterlockedDecrement(&reference->m_uiRefCount) & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

struct TESTriggerEvent
{
    NiPointer_TESObjectREFR hTrigger;
    NiPointer_TESObjectREFR hActionRef;
};

void TESTriggerEvent_dtor(TESTriggerEvent* pair)
{
    pair->hActionRef.Release();
    pair->hTrigger.Release();
}
}   // namespace ns_TESTriggerEvent_dtor

// @f4 0x14044f350
namespace ns_TESTriggerLeaveEvent_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct TESTriggerLeaveEvent {
    TESObjectREFR* hTrigger;
    TESObjectREFR* hActionRef;
};
static inline void DecRef(TESObjectREFR* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            r->DeleteThis();
        }
    }
}
void TESTriggerLeaveEvent_dtor(TESTriggerLeaveEvent* p) {
    DecRef(p->hActionRef);
    DecRef(p->hTrigger);
}
}   // namespace ns_TESTriggerLeaveEvent_dtor

// @f4 0x14044f400  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_REFREventCallbacks(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_REFREventCallbacks(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x140450ee0
namespace ns_REFREventCallbacks_IEventCallback_scalar_deleting_dtor {
// REFREventCallbacks_IEventCallback_scalar_deleting_dtor: REFREventCallbacks::IEventCallback, virtual function slot 0 (the deleting
// destructor). Returns the object to its pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback() {}

        IEventCallback* REFREventCallbacks_IEventCallback_scalar_deleting_dtor(unsigned int a_flags);
    };
}

REFREventCallbacks::IEventCallback* REFREventCallbacks::IEventCallback::REFREventCallbacks_IEventCallback_scalar_deleting_dtor(unsigned int a_flags)
{
    this->IEventCallback::~IEventCallback();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_scalar_deleting_dtor

// @f4 0x140450f30
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char REFREventCallbacks_IEventCallbackFactory_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* REFREventCallbacks_IEventCallbackFactory_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &REFREventCallbacks_IEventCallbackFactory_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}


// @f4 0x140450f90  bscore/BSTArray.inl:584
struct BGSEventProcessedEvent;
template unsigned int BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSEventProcessedEvent>* const&);

// @f4 0x140450ff0  bscore/BSTArray.inl:584
struct BGSLocationLoadedEvent;
template unsigned int BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSLocationLoadedEvent>* const&);

// @f4 0x140451050  bscore/BSTArray.inl:584
struct BGSOnPlayerCompanionDismiss;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerCompanionDismiss>* const&);

// @f4 0x1404510b0  bscore/BSTArray.inl:584
struct BGSOnPlayerCreateRobotEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerCreateRobotEvent>* const&);

// @f4 0x140451110  bscore/BSTArray.inl:584
struct BGSOnPlayerEnterVertibirdEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* const&);

// @f4 0x140451170  bscore/BSTArray.inl:584
struct BGSOnPlayerFallLongDistances;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerFallLongDistances>* const&);

// @f4 0x1404511d0  bscore/BSTArray.inl:584
struct BGSOnPlayerFireWeaponEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerFireWeaponEvent>* const&);

// @f4 0x140451230  bscore/BSTArray.inl:584
struct BGSOnPlayerHealTeammateEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerHealTeammateEvent>* const&);

// @f4 0x140451290  bscore/BSTArray.inl:584
struct BGSOnPlayerModArmorWeaponEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* const&);

// @f4 0x1404512f0  bscore/BSTArray.inl:584
struct BGSOnPlayerModRobotEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerModRobotEvent>* const&);

// @f4 0x140451350  bscore/BSTArray.inl:584
struct BGSOnPlayerSwimmingEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerSwimmingEvent>* const&);

// @f4 0x1404513b0  bscore/BSTArray.inl:584
struct BGSOnPlayerUseWorkBenchEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* const&);

// @f4 0x140451410  bscore/BSTArray.inl:584
struct BGSOnSpeechChallengeAvailable;
template unsigned int BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSOnSpeechChallengeAvailable>* const&);

// @f4 0x140451470  bscore/BSTArray.inl:584
struct BGSRadiationDamageEvent;
template unsigned int BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSRadiationDamageEvent>* const&);

// @f4 0x1404514d0  bscore/BSTArray.inl:584
struct HolotapeChatterEvent;
template unsigned int BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<HolotapeChatterEvent>* const&);

// @f4 0x140451530  bscore/BSTArray.inl:584
struct HolotapePlayEvent;
template unsigned int BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<HolotapePlayEvent>* const&);

// @f4 0x140451590  bscore/BSTArray.inl:584
struct TESActivateEvent;
template unsigned int BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESActivateEvent>* const&);

// @f4 0x1404515f0  bscore/BSTArray.inl:584
struct TESActiveEffectApplyRemoveEvent;
template unsigned int BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESActiveEffectApplyRemoveEvent>* const&);

// @f4 0x140451650  bscore/BSTArray.inl:584
struct TESActorLocationChangeEvent;
template unsigned int BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESActorLocationChangeEvent>* const&);

// @f4 0x1404516b0  bscore/BSTArray.inl:584
struct TESBookReadEvent;
template unsigned int BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESBookReadEvent>* const&);

// @f4 0x140451710  bscore/BSTArray.inl:584
struct TESCellAttachDetachEvent;
template unsigned int BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCellAttachDetachEvent>* const&);

// @f4 0x140451770  bscore/BSTArray.inl:584
struct TESCellFullyLoadedEvent;
template unsigned int BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCellFullyLoadedEvent>* const&);

// @f4 0x1404517d0  bscore/BSTArray.inl:584
struct TESCellReadyToApplyDecalsEvent;
template unsigned int BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCellReadyToApplyDecalsEvent>* const&);

// @f4 0x140451830  bscore/BSTArray.inl:584
struct TESCombatEvent;
template unsigned int BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCombatEvent>* const&);

// @f4 0x140451890  bscore/BSTArray.inl:584
struct TESCommandModeCompleteCommandEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCommandModeCompleteCommandEvent>* const&);

// @f4 0x1404518f0  bscore/BSTArray.inl:584
struct TESCommandModeEnterEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCommandModeEnterEvent>* const&);

// @f4 0x140451950  bscore/BSTArray.inl:584
struct TESCommandModeExitEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCommandModeExitEvent>* const&);

// @f4 0x1404519b0  bscore/BSTArray.inl:584
struct TESCommandModeGiveCommandEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESCommandModeGiveCommandEvent>* const&);

// @f4 0x140451a10  bscore/BSTArray.inl:584
struct TESConsciousnessEvent;
template unsigned int BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESConsciousnessEvent>* const&);

// @f4 0x140451a70  bscore/BSTArray.inl:584
struct TESContainerChangedEvent;
template unsigned int BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESContainerChangedEvent>* const&);

// @f4 0x140451ad0  bscore/BSTArray.inl:584
struct TESDeathEvent;
template unsigned int BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESDeathEvent>* const&);

// @f4 0x140451b30  bscore/BSTArray.inl:584
struct TESDeferredKillEvent;
template unsigned int BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESDeferredKillEvent>* const&);

// @f4 0x140451b90  bscore/BSTArray.inl:584
struct TESDestructionStageChangedEvent;
template unsigned int BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESDestructionStageChangedEvent>* const&);

// @f4 0x140451bf0  bscore/BSTArray.inl:584
struct TESEnterBleedoutEvent;
template unsigned int BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESEnterBleedoutEvent>* const&);

// @f4 0x140451c50  bscore/BSTArray.inl:584
struct TESEnterSneakingEvent;
template unsigned int BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESEnterSneakingEvent>* const&);

// @f4 0x140451cb0  bscore/BSTArray.inl:584
struct TESEquipEvent;
template unsigned int BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESEquipEvent>* const&);

// @f4 0x140451d10  bscore/BSTArray.inl:584
struct TESEscortWaitStartEvent;
template unsigned int BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESEscortWaitStartEvent>* const&);

// @f4 0x140451d70  bscore/BSTArray.inl:584
struct TESEscortWaitStopEvent;
template unsigned int BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESEscortWaitStopEvent>* const&);

// @f4 0x140451dd0  bscore/BSTArray.inl:584
struct TESExitFurnitureEvent;
template unsigned int BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESExitFurnitureEvent>* const&);

// @f4 0x140451e30  bscore/BSTArray.inl:584
struct TESFormDeleteEvent;
template unsigned int BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESFormDeleteEvent>* const&);

// @f4 0x140451e90  bscore/BSTArray.inl:584
struct TESFormIDRemapEvent;
template unsigned int BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESFormIDRemapEvent>* const&);

// @f4 0x140451ef0  bscore/BSTArray.inl:584
struct TESFurnitureEvent;
template unsigned int BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESFurnitureEvent>* const&);

// @f4 0x140451f50  bscore/BSTArray.inl:584
struct TESGrabReleaseEvent;
template unsigned int BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESGrabReleaseEvent>* const&);

// @f4 0x140451fb0  bscore/BSTArray.inl:584
struct TESInitScriptEvent;
template unsigned int BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESInitScriptEvent>* const&);

// @f4 0x140452010  bscore/BSTArray.inl:584
struct TESLimbCrippleEvent;
template unsigned int BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESLimbCrippleEvent>* const&);

// @f4 0x140452070  bscore/BSTArray.inl:584
struct TESLoadGameEvent;
template unsigned int BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESLoadGameEvent>* const&);

// @f4 0x1404520d0  bscore/BSTArray.inl:584
struct TESLocationClearedEvent;
template unsigned int BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESLocationClearedEvent>* const&);

// @f4 0x140452130  bscore/BSTArray.inl:584
struct TESLockChangedEvent;
template unsigned int BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESLockChangedEvent>* const&);

// @f4 0x140452190  bscore/BSTArray.inl:584
struct TESMagicEffectApplyEvent;
template unsigned int BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESMagicEffectApplyEvent>* const&);

// @f4 0x1404521f0  bscore/BSTArray.inl:584
struct TESMagicWardHitEvent;
template unsigned int BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESMagicWardHitEvent>* const&);

// @f4 0x140452250  bscore/BSTArray.inl:584
struct TESObjectLoadedEvent;
template unsigned int BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESObjectLoadedEvent>* const&);

// @f4 0x1404522b0  bscore/BSTArray.inl:584
struct TESObjectREFRTranslationEvent;
template unsigned int BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESObjectREFRTranslationEvent>* const&);

// @f4 0x140452310  bscore/BSTArray.inl:584
struct TESOnPCDialogueTargetEvent;
template unsigned int BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESOnPCDialogueTargetEvent>* const&);

// @f4 0x140452370  bscore/BSTArray.inl:584
struct TESOpenCloseEvent;
template unsigned int BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESOpenCloseEvent>* const&);

// @f4 0x1404523d0  bscore/BSTArray.inl:584
struct TESPackageEvent;
template unsigned int BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESPackageEvent>* const&);

// @f4 0x140452430  bscore/BSTArray.inl:584
struct TESPerkEntryRunEvent;
template unsigned int BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESPerkEntryRunEvent>* const&);

// @f4 0x140452490  bscore/BSTArray.inl:584
struct TESPickNewIdleEvent;
template unsigned int BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESPickNewIdleEvent>* const&);

// @f4 0x1404524f0  bscore/BSTArray.inl:584
struct TESPickpocketFailedEvent;
template unsigned int BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESPickpocketFailedEvent>* const&);

// @f4 0x140452550  bscore/BSTArray.inl:584
struct TESQuestInitEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESQuestInitEvent>* const&);

// @f4 0x1404525b0  bscore/BSTArray.inl:584
struct TESQuestStageEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESQuestStageEvent>* const&);

// @f4 0x140452610  bscore/BSTArray.inl:584
struct TESQuestStageItemDoneEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESQuestStageItemDoneEvent>* const&);

// @f4 0x140452670  bscore/BSTArray.inl:584
struct TESQuestStartStopEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESQuestStartStopEvent>* const&);

// @f4 0x1404526d0  bscore/BSTArray.inl:584
struct TESResetEvent;
template unsigned int BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESResetEvent>* const&);

// @f4 0x140452730  bscore/BSTArray.inl:584
struct TESResolveNPCTemplatesEvent;
template unsigned int BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESResolveNPCTemplatesEvent>* const&);

// @f4 0x140452790  bscore/BSTArray.inl:584
struct TESSceneActionEvent;
template unsigned int BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSceneActionEvent>* const&);

// @f4 0x1404527f0  bscore/BSTArray.inl:584
struct TESSceneEvent;
template unsigned int BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSceneEvent>* const&);

// @f4 0x140452850  bscore/BSTArray.inl:584
struct TESScenePhaseEvent;
template unsigned int BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESScenePhaseEvent>* const&);

// @f4 0x1404528b0  bscore/BSTArray.inl:584
struct TESSellEvent;
template unsigned int BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSellEvent>* const&);

// @f4 0x140452910  bscore/BSTArray.inl:584
struct TESSleepStartEvent;
template unsigned int BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSleepStartEvent>* const&);

// @f4 0x140452970  bscore/BSTArray.inl:584
struct TESSleepStopEvent;
template unsigned int BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSleepStopEvent>* const&);

// @f4 0x1404529d0  bscore/BSTArray.inl:584
struct TESSpellCastEvent;
template unsigned int BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSpellCastEvent>* const&);

// @f4 0x140452a30  bscore/BSTArray.inl:584
struct TESSwitchRaceCompleteEvent;
template unsigned int BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESSwitchRaceCompleteEvent>* const&);

// @f4 0x140452a90  bscore/BSTArray.inl:584
struct TESTopicInfoEvent;
template unsigned int BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESTopicInfoEvent>* const&);

// @f4 0x140452af0  bscore/BSTArray.inl:584
struct TESTrackedStatsEvent;
template unsigned int BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESTrackedStatsEvent>* const&);

// @f4 0x140452b50  bscore/BSTArray.inl:584
struct TESTrapHitEvent;
template unsigned int BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESTrapHitEvent>* const&);

// @f4 0x140452bb0  bscore/BSTArray.inl:584
struct TESTriggerEnterEvent;
template unsigned int BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESTriggerEnterEvent>* const&);

// @f4 0x140452c10  bscore/BSTArray.inl:584
struct TESTriggerEvent;
template unsigned int BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESTriggerEvent>* const&);

// @f4 0x140452c70  bscore/BSTArray.inl:584
struct TESTriggerLeaveEvent;
template unsigned int BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESTriggerLeaveEvent>* const&);

// @f4 0x140452cd0  bscore/BSTArray.inl:584
struct TESUniqueIDChangeEvent;
template unsigned int BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESUniqueIDChangeEvent>* const&);

// @f4 0x140452d30  bscore/BSTArray.inl:584
struct TESWaitStartEvent;
template unsigned int BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESWaitStartEvent>* const&);

// @f4 0x140452d90  bscore/BSTArray.inl:584
struct TESWaitStopEvent;
template unsigned int BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESWaitStopEvent>* const&);

// @f4 0x140452df0  bscore/BSTArray.inl:584
struct TerminalMenuItemRunEvent;
template unsigned int BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TerminalMenuItemRunEvent>* const&);

// @f4 0x140452e50  bscore/BSTArray.inl:584
struct WorkshopNPCTransferEvent;
template unsigned int BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<WorkshopNPCTransferEvent>* const&);

// @f4 0x140452eb0  bscore/BSTArray.inl:584
class TESHitEvent;
template unsigned int BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<TESHitEvent>* const&);

// @f4 0x140452f10  bscore/BSTArray.inl:731
struct BGSEventProcessedEvent;
template unsigned int BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140452f50  bscore/BSTArray.inl:731
struct BGSLocationLoadedEvent;
template unsigned int BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140452f90  bscore/BSTArray.inl:731
struct BGSOnPlayerCompanionDismiss;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140452fd0  bscore/BSTArray.inl:731
struct BGSOnPlayerCreateRobotEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453010  bscore/BSTArray.inl:731
struct BGSOnPlayerEnterVertibirdEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453050  bscore/BSTArray.inl:731
struct BGSOnPlayerFallLongDistances;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453090  bscore/BSTArray.inl:731
struct BGSOnPlayerFireWeaponEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404530d0  bscore/BSTArray.inl:731
struct BGSOnPlayerHealTeammateEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453110  bscore/BSTArray.inl:731
struct BGSOnPlayerModArmorWeaponEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453150  bscore/BSTArray.inl:731
struct BGSOnPlayerModRobotEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453190  bscore/BSTArray.inl:731
struct BGSOnPlayerSwimmingEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404531d0  bscore/BSTArray.inl:731
struct BGSOnPlayerUseWorkBenchEvent;
template unsigned int BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453210  bscore/BSTArray.inl:731
struct BGSOnSpeechChallengeAvailable;
template unsigned int BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453250  bscore/BSTArray.inl:731
struct BGSRadiationDamageEvent;
template unsigned int BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453290  bscore/BSTArray.inl:731
struct HolotapeChatterEvent;
template unsigned int BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404532d0  bscore/BSTArray.inl:731
struct HolotapePlayEvent;
template unsigned int BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453310  bscore/BSTArray.inl:731
struct TESActivateEvent;
template unsigned int BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453350  bscore/BSTArray.inl:731
struct TESActiveEffectApplyRemoveEvent;
template unsigned int BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453390  bscore/BSTArray.inl:731
struct TESActorLocationChangeEvent;
template unsigned int BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404533d0  bscore/BSTArray.inl:731
struct TESBookReadEvent;
template unsigned int BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453410  bscore/BSTArray.inl:731
struct TESCellAttachDetachEvent;
template unsigned int BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453450  bscore/BSTArray.inl:731
struct TESCellFullyLoadedEvent;
template unsigned int BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453490  bscore/BSTArray.inl:731
struct TESCellReadyToApplyDecalsEvent;
template unsigned int BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404534d0  bscore/BSTArray.inl:731
struct TESCombatEvent;
template unsigned int BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453510  bscore/BSTArray.inl:731
struct TESCommandModeCompleteCommandEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453550  bscore/BSTArray.inl:731
struct TESCommandModeEnterEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453590  bscore/BSTArray.inl:731
struct TESCommandModeExitEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404535d0  bscore/BSTArray.inl:731
struct TESCommandModeGiveCommandEvent;
template unsigned int BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453610  bscore/BSTArray.inl:731
struct TESConsciousnessEvent;
template unsigned int BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453650  bscore/BSTArray.inl:731
struct TESContainerChangedEvent;
template unsigned int BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453690  bscore/BSTArray.inl:731
struct TESDeathEvent;
template unsigned int BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404536d0  bscore/BSTArray.inl:731
struct TESDeferredKillEvent;
template unsigned int BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453710  bscore/BSTArray.inl:731
struct TESDestructionStageChangedEvent;
template unsigned int BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453750  bscore/BSTArray.inl:731
struct TESEnterBleedoutEvent;
template unsigned int BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453790  bscore/BSTArray.inl:731
struct TESEnterSneakingEvent;
template unsigned int BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404537d0  bscore/BSTArray.inl:731
struct TESEquipEvent;
template unsigned int BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453810  bscore/BSTArray.inl:731
struct TESEscortWaitStartEvent;
template unsigned int BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453850  bscore/BSTArray.inl:731
struct TESEscortWaitStopEvent;
template unsigned int BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453890  bscore/BSTArray.inl:731
struct TESExitFurnitureEvent;
template unsigned int BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404538d0  bscore/BSTArray.inl:731
struct TESFormDeleteEvent;
template unsigned int BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453910  bscore/BSTArray.inl:731
struct TESFormIDRemapEvent;
template unsigned int BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453950  bscore/BSTArray.inl:731
struct TESFurnitureEvent;
template unsigned int BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453990  bscore/BSTArray.inl:731
struct TESGrabReleaseEvent;
template unsigned int BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404539d0  bscore/BSTArray.inl:731
struct TESInitScriptEvent;
template unsigned int BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453a10  bscore/BSTArray.inl:731
struct TESLimbCrippleEvent;
template unsigned int BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453a50  bscore/BSTArray.inl:731
struct TESLoadGameEvent;
template unsigned int BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453a90  bscore/BSTArray.inl:731
struct TESLocationClearedEvent;
template unsigned int BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453ad0  bscore/BSTArray.inl:731
struct TESLockChangedEvent;
template unsigned int BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453b10  bscore/BSTArray.inl:731
struct TESMagicEffectApplyEvent;
template unsigned int BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453b50  bscore/BSTArray.inl:731
struct TESMagicWardHitEvent;
template unsigned int BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453b90  bscore/BSTArray.inl:731
struct TESObjectLoadedEvent;
template unsigned int BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453bd0  bscore/BSTArray.inl:731
struct TESObjectREFRTranslationEvent;
template unsigned int BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453c10  bscore/BSTArray.inl:731
struct TESOnPCDialogueTargetEvent;
template unsigned int BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453c50  bscore/BSTArray.inl:731
struct TESOpenCloseEvent;
template unsigned int BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453c90  bscore/BSTArray.inl:731
struct TESPackageEvent;
template unsigned int BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453cd0  bscore/BSTArray.inl:731
struct TESPerkEntryRunEvent;
template unsigned int BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453d10  bscore/BSTArray.inl:731
struct TESPickNewIdleEvent;
template unsigned int BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453d50  bscore/BSTArray.inl:731
struct TESPickpocketFailedEvent;
template unsigned int BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453d90  bscore/BSTArray.inl:731
struct TESQuestInitEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453dd0  bscore/BSTArray.inl:731
struct TESQuestStageEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453e10  bscore/BSTArray.inl:731
struct TESQuestStageItemDoneEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453e50  bscore/BSTArray.inl:731
struct TESQuestStartStopEvent;
template unsigned int BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453e90  bscore/BSTArray.inl:731
struct TESResetEvent;
template unsigned int BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453ed0  bscore/BSTArray.inl:731
struct TESResolveNPCTemplatesEvent;
template unsigned int BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453f10  bscore/BSTArray.inl:731
struct TESSceneActionEvent;
template unsigned int BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453f50  bscore/BSTArray.inl:731
struct TESSceneEvent;
template unsigned int BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453f90  bscore/BSTArray.inl:731
struct TESScenePhaseEvent;
template unsigned int BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140453fd0  bscore/BSTArray.inl:731
struct TESSellEvent;
template unsigned int BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454010  bscore/BSTArray.inl:731
struct TESSleepStartEvent;
template unsigned int BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454050  bscore/BSTArray.inl:731
struct TESSleepStopEvent;
template unsigned int BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140454090  bscore/BSTArray.inl:731
struct TESSpellCastEvent;
template unsigned int BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404540d0  bscore/BSTArray.inl:731
struct TESSwitchRaceCompleteEvent;
template unsigned int BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>::AddUninitialized();
