// Functions of game/interface/hud/HUDDataModel in the original source (src: PDB 1.10.155).
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OptionalSourceValue.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "enums/BSEventNotifyControl.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x140a5d100  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_VATSCommandTargetEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_VATSCommandTargetEvent

// @f4 0x140a5d130  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a5d160  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ConditionBoyEvent {
// BSTGlobalEvent::EventSource<ConditionBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceConditionBoyEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ConditionBoyEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceConditionBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceConditionBoyEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent->~BSTGlobalEvent_EventSourceConditionBoyEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ConditionBoyEvent

// @f4 0x140a5d190  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_FaderMenuDisplayState {
// BSTGlobalEvent::EventSource<FaderMenuDisplayState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceFaderMenuDisplayState* BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<FaderMenuDisplayState>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceFaderMenuDisplayStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceFaderMenuDisplayStateSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState->~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_FaderMenuDisplayState

// @f4 0x140a5d1c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerActivatePickRefEvent {
// BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent->~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerActivatePickRefEvent

// @f4 0x140a5d1f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerAutoAimActorEvent {
// BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent->~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerAutoAimActorEvent

// @f4 0x140a5d220  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_SaveLoadMessageStringEvent {
// BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent->~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_SaveLoadMessageStringEvent

// @f4 0x140a5d250  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_SaveLoadMessageTypeEvent {
// BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_SaveLoadMessageTypeEvent

// @f4 0x140a5d280  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_VATSCommandTargetEvent {
// BSTGlobalEvent::EventSource<VATSCommandTargetEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceVATSCommandTargetEvent* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceVATSCommandTargetEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSCommandTargetEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent->~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_VATSCommandTargetEvent

// @f4 0x140a5d2b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent {
// BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent->~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a5d2e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_HUDDataModel_BSTSingletonSDMOpStaticBuffer_KillSDM {
// src: reasoned name. A cached object released through its virtual at slot 1 (+8) with false.
class HUDDataModel {
public:
    virtual void PerformInputProcessing();
    virtual void Release(bool freeMemory);  // slot 1
};

extern HUDDataModel* BSTSingletonSDMBase_pinstanceS_HUDDataModel;  // the cached object

// src: reasoned name. Releases the cached object, if any, and forgets it.
void BSTSingletonSDM_HUDDataModel_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDDataModel) {
        BSTSingletonSDMBase_pinstanceS_HUDDataModel->Release(false);
        BSTSingletonSDMBase_pinstanceS_HUDDataModel = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_HUDDataModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140a5d310  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ColorUpdateEvent {
// BSTGlobalEvent::EventSource<ColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceColorUpdateEvent* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceColorUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceColorUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent->~BSTGlobalEvent_EventSourceColorUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ColorUpdateEvent

// @f4 0x140a5d340  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_DoBeforeNewOrLoadCompletedEvent {
// BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent();
};

extern BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent* BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>>>>
struct BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent) {
        BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent->~BSTGlobalEvent_EventSourceDoBeforeNewOrLoadCompletedEvent();
        BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DoBeforeNewOrLoadCompletedEvent

// @f4 0x140a5d370  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_QueueSurvivalBumpDownMessage {
// BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage();
};

extern BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage* BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>>>>
struct BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessageSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage) {
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage->~BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage();
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_QueueSurvivalBumpDownMessage

// @f4 0x140a5d3a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_RevertPlayerCharacterEvent {
// BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent();
};

extern BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent* BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>>>>
struct BSTGlobalEvent_EventSourceRevertPlayerCharacterEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRevertPlayerCharacterEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent) {
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent->~BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent();
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_RevertPlayerCharacterEvent

// @f4 0x140a5d3d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ConditionBoyEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventConditionBoyEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ConditionBoyEvent

// @f4 0x140a5d400  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_FaderMenuDisplayState {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState->~BSTGlobalEvent_EventSourceBSTValueRequestEventFaderMenuDisplayState();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_FaderMenuDisplayState

// @f4 0x140a5d430  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerActivatePickRefEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActivatePickRefEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerActivatePickRefEvent

// @f4 0x140a5d460  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerAutoAimActorEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAutoAimActorEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerAutoAimActorEvent

// @f4 0x140a5d490  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_SaveLoadMessageStringEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventSaveLoadMessageStringEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_SaveLoadMessageStringEvent

// @f4 0x140a5d4c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_VATSCommandTargetEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSCommandTargetEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_VATSCommandTargetEvent

// @f4 0x140a5d4f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventVATSForcedEnemyHealthPercentEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a5d520  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ConditionBoyEvent {
// BSTGlobalEvent::EventSource<ConditionBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceConditionBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceConditionBoyEvent();
};

extern BSTGlobalEvent_EventSourceConditionBoyEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ConditionBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ConditionBoyEvent>>>>
struct BSTGlobalEvent_EventSourceConditionBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceConditionBoyEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent->~BSTGlobalEvent_EventSourceConditionBoyEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ConditionBoyEvent

// @f4 0x140a5d550  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_FaderMenuDisplayState {
// BSTGlobalEvent::EventSource<FaderMenuDisplayState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceFaderMenuDisplayState {
public:
    virtual ~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
};

extern BSTGlobalEvent_EventSourceFaderMenuDisplayState* BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<FaderMenuDisplayState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<FaderMenuDisplayState>>>>
struct BSTGlobalEvent_EventSourceFaderMenuDisplayStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceFaderMenuDisplayStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState->~BSTGlobalEvent_EventSourceFaderMenuDisplayState();
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_FaderMenuDisplayState

// @f4 0x140a5d580  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerActivatePickRefEvent {
// BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActivatePickRefEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent->~BSTGlobalEvent_EventSourcePlayerActivatePickRefEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerActivatePickRefEvent

// @f4 0x140a5d5b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerAutoAimActorEvent {
// BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAutoAimActorEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent->~BSTGlobalEvent_EventSourcePlayerAutoAimActorEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerAutoAimActorEvent

// @f4 0x140a5d5e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_SaveLoadMessageStringEvent {
// BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>>>>
struct BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageStringEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent->~BSTGlobalEvent_EventSourceSaveLoadMessageStringEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_SaveLoadMessageStringEvent

// @f4 0x140a5d610  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SaveLoadMessageTypeEvent {
// BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
};

extern BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>>>>
struct BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceSaveLoadMessageTypeEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->~BSTGlobalEvent_EventSourceSaveLoadMessageTypeEvent();
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SaveLoadMessageTypeEvent

// @f4 0x140a5d640  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_VATSCommandTargetEvent {
// BSTGlobalEvent::EventSource<VATSCommandTargetEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSCommandTargetEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
};

extern BSTGlobalEvent_EventSourceVATSCommandTargetEvent* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>>>>
struct BSTGlobalEvent_EventSourceVATSCommandTargetEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSCommandTargetEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent->~BSTGlobalEvent_EventSourceVATSCommandTargetEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_VATSCommandTargetEvent

// @f4 0x140a5d670  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_VATSForcedEnemyHealthPercentEvent {
// BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
};

extern BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>>>>
struct BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent->~BSTGlobalEvent_EventSourceVATSForcedEnemyHealthPercentEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a5d6a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDDataModel {
struct HUDDataModel
{
    virtual void PerformInputProcessing();
    virtual void unknown008(bool value);
};

extern HUDDataModel* BSTSingletonSDMBase_pinstanceS_HUDDataModel;

void BSTSingletonSDMBase_KillSDM_HUDDataModel()
{
    HUDDataModel* object = BSTSingletonSDMBase_pinstanceS_HUDDataModel;
    if (object != NULL)
    {
        object->unknown008(false);
        BSTSingletonSDMBase_pinstanceS_HUDDataModel = NULL;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDDataModel

// @f4 0x140a5d6d0  bscore/BSTArray.inl:1478
struct ColorUpdateEvent;
template void BSTArray<BSTEventSink<ColorUpdateEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d700  bscore/BSTArray.inl:1478
struct DoBeforeNewOrLoadCompletedEvent;
template void BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d730  bscore/BSTArray.inl:1478
struct QueueSurvivalBumpDownMessage;
template void BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d760  bscore/BSTArray.inl:1478
struct RevertPlayerCharacterEvent;
template void BSTArray<BSTEventSink<RevertPlayerCharacterEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d790  bscore/BSTArray.inl:1478
class ConditionBoyEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d7c0  bscore/BSTArray.inl:1478
class FaderMenuDisplayState;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d7f0  bscore/BSTArray.inl:1478
class PlayerActivatePickRefEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d820  bscore/BSTArray.inl:1478
class PlayerAutoAimActorEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d850  bscore/BSTArray.inl:1478
class SaveLoadMessageStringEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d880  bscore/BSTArray.inl:1478
class VATSCommandTargetEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d8b0  bscore/BSTArray.inl:1478
class VATSForcedEnemyHealthPercentEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d8e0  bscore/BSTArray.inl:1478
class ConditionBoyEvent;
template void BSTArray<BSTEventSink<ConditionBoyEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d910  bscore/BSTArray.inl:1478
class FaderMenuDisplayState;
template void BSTArray<BSTEventSink<FaderMenuDisplayState>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d940  bscore/BSTArray.inl:1478
class PlayerActivatePickRefEvent;
template void BSTArray<BSTEventSink<PlayerActivatePickRefEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d970  bscore/BSTArray.inl:1478
class PlayerAutoAimActorEvent;
template void BSTArray<BSTEventSink<PlayerAutoAimActorEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d9a0  bscore/BSTArray.inl:1478
class SaveLoadMessageStringEvent;
template void BSTArray<BSTEventSink<SaveLoadMessageStringEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5d9d0  bscore/BSTArray.inl:1478
class SaveLoadMessageTypeEvent;
template void BSTArray<BSTEventSink<SaveLoadMessageTypeEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5da00  bscore/BSTArray.inl:1478
class VATSCommandTargetEvent;
template void BSTArray<BSTEventSink<VATSCommandTargetEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5da30  bscore/BSTArray.inl:1478
class VATSForcedEnemyHealthPercentEvent;
template void BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140a5da60  bscore/bstevent.h:207
class FaderMenuDisplayState;
template void BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState> >::Notify(const BSTValueRequestEvent<FaderMenuDisplayState>&);

// @f4 0x140a5dd60  bscore/bstevent.h:207
class PlayerActivatePickRefEvent;
template void BSTEventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >::Notify(const BSTValueRequestEvent<PlayerActivatePickRefEvent>&);

// @f4 0x140a5e060  bscore/bstevent.h:207
class PlayerAutoAimActorEvent;
template void BSTEventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >::Notify(const BSTValueRequestEvent<PlayerAutoAimActorEvent>&);

// @f4 0x140a5e360  bscore/bstevent.h:207
class VATSCommandTargetEvent;
template void BSTEventSource<BSTValueRequestEvent<VATSCommandTargetEvent> >::Notify(const BSTValueRequestEvent<VATSCommandTargetEvent>&);

// @f4 0x140a5e660  bscore/bstevent.h:207
class VATSForcedEnemyHealthPercentEvent;
template void BSTEventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> >::Notify(const BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>&);

// @f4 0x140a5e960  bscore/bstevent.h:207
class ConditionBoyEvent;
template void BSTEventSource<ConditionBoyEvent>::Notify(const ConditionBoyEvent&);

// @f4 0x140a5ec60  bscore/bstevent.h:207
class HUDEnemyHealthDisplayEvent;
template void BSTEventSource<HUDEnemyHealthDisplayEvent>::Notify(const HUDEnemyHealthDisplayEvent&);

// @f4 0x140a5ef60  bscore/bstevent.h:207
class SaveLoadMessageStringEvent;
template void BSTEventSource<SaveLoadMessageStringEvent>::Notify(const SaveLoadMessageStringEvent&);

// @f4 0x140a5f340  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_FaderMenuDisplayState_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

struct Bounds {
    uint32_t left;
    uint32_t top;
    uint32_t right;
    uint32_t bottom;
};

// An optional value.
struct BSTOptional_NiColorA {
    BSTOptional_NiColorA& operator=(const BSTOptional_NiColorA& other) {
        if (&other != this) {
            if (other.hasValue) {
                bool had = hasValue;
                AlignedBuffer = other.AlignedBuffer;
                if (!had) {
                    hasValue = true;
                }
            } else if (hasValue) {
                hasValue = false;
            }
        }
        return *this;
    }

    Bounds AlignedBuffer;
    bool hasValue;
};

struct BSTValueEventSink_FaderMenuDisplayState {
    void BSTValueEventSink_FaderMenuDisplayState_OnEventReceived(const BSTOptional_NiColorA& bounds);

    uint64_t unk00;
    BSTOptional_NiColorA EventDataStruct_OptionalValue;
    bool EventDataStruct_EventReceived;
    uint8_t unk1d[3];
    BSSpinLock DataLock;
};

// Stores new bounds under the lock and marks the state dirty.
void BSTValueEventSink_FaderMenuDisplayState::BSTValueEventSink_FaderMenuDisplayState_OnEventReceived(const BSTOptional_NiColorA& arRHS) {
    BSAutoLock guard(&DataLock);
    EventDataStruct_OptionalValue = arRHS;
    EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_FaderMenuDisplayState_OnEventReceived

// @f4 0x140a5f3f0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerActivatePickRefEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> EventDataStruct_OptionalValue;   // 08
    bool EventDataStruct_EventReceived;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock DataLock;                   // 0C
};

// src: reasoned name. A four-byte event value with its own assignment (an object handle, copied through its
// assignment operator).
class HandleEventValue {
public:
    HandleEventValue& operator=(const HandleEventValue& other)
    {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};

// src: reasoned name (BSTValueEventSink<PlayerActivatePickRefEvent>, called from its ProcessEvent at 0x140a5f680). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_PlayerActivatePickRefEvent_OnEventReceived(ValueEventSinkFields<HandleEventValue>* sink, const OptionalEventValue<HandleEventValue>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_PlayerActivatePickRefEvent_OnEventReceived

// @f4 0x140a5f490  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerAutoAimActorEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> EventDataStruct_OptionalValue;   // 08
    bool EventDataStruct_EventReceived;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock DataLock;                   // 0C
};

// src: reasoned name. A four-byte event value with its own assignment (an object handle, copied through its
// assignment operator).
class HandleEventValue {
public:
    HandleEventValue& operator=(const HandleEventValue& other)
    {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};

// src: reasoned name (BSTValueEventSink<PlayerAutoAimActorEvent>, called from its ProcessEvent at 0x140a5f690). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_PlayerAutoAimActorEvent_OnEventReceived(ValueEventSinkFields<HandleEventValue>* sink, const OptionalEventValue<HandleEventValue>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_PlayerAutoAimActorEvent_OnEventReceived

// @f4 0x140a5f530  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_VATSCommandTargetEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> EventDataStruct_OptionalValue;   // 08
    bool EventDataStruct_EventReceived;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock DataLock;                   // 0C
};

// src: reasoned name. A four-byte event value with its own assignment (an object handle, copied through its
// assignment operator).
class HandleEventValue {
public:
    HandleEventValue& operator=(const HandleEventValue& other)
    {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};

// src: reasoned name (BSTValueEventSink<VATSCommandTargetEvent>, called from its ProcessEvent at 0x140a5f6a0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_VATSCommandTargetEvent_OnEventReceived(ValueEventSinkFields<HandleEventValue>* sink, const OptionalEventValue<HandleEventValue>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_VATSCommandTargetEvent_OnEventReceived

// @f4 0x140a5f5d0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            uint32_t remaining = lockCount - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct BSTOptional_float {
    uint32_t AlignedBuffer;
    bool hasValue;

    BSTOptional_float& operator=(const BSTOptional_float& other)
    {
        if (&other != this) {
            if (other.hasValue) {
                if (hasValue) {
                    AlignedBuffer = other.AlignedBuffer;
                } else {
                    AlignedBuffer = other.AlignedBuffer;
                    hasValue = true;
                }
            } else if (hasValue) {
                hasValue = false;
            }
        }
        return *this;
    }
};

struct BSTValueEventSink_VATSForcedEnemyHealthPercentEvent {
    void SetValue(const BSTOptional_float& newValue);

    void* vtable;
    BSTOptional_float EventDataStruct_OptionalValue;
    bool EventDataStruct_EventReceived;
    BSSpinLock DataLock;
};

// src: reasoned name (assigns the optional value under the lock and marks it dirty)
void BSTValueEventSink_VATSForcedEnemyHealthPercentEvent::SetValue(const BSTOptional_float& arRHS)
{
    BSAutoLock guard(&DataLock);
    EventDataStruct_OptionalValue = arRHS;
    EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_OnEventReceived

// @f4 0x140a5f670  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_FaderMenuDisplayState_ProcessEvent {
void BSTValueEventSink_FaderMenuDisplayState_OnEventReceived();

int BSTValueEventSink_FaderMenuDisplayState_ProcessEvent()
{
    BSTValueEventSink_FaderMenuDisplayState_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_FaderMenuDisplayState_ProcessEvent

// @f4 0x140a5f680  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerActivatePickRefEvent_ProcessEvent {
void BSTValueEventSink_PlayerActivatePickRefEvent_OnEventReceived();

int BSTValueEventSink_PlayerActivatePickRefEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerActivatePickRefEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerActivatePickRefEvent_ProcessEvent

// @f4 0x140a5f690  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerAutoAimActorEvent_ProcessEvent {
void BSTValueEventSink_PlayerAutoAimActorEvent_OnEventReceived();

int BSTValueEventSink_PlayerAutoAimActorEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerAutoAimActorEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerAutoAimActorEvent_ProcessEvent

// @f4 0x140a5f6a0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_VATSCommandTargetEvent_ProcessEvent {
void BSTValueEventSink_VATSCommandTargetEvent_OnEventReceived();

int BSTValueEventSink_VATSCommandTargetEvent_ProcessEvent()
{
    BSTValueEventSink_VATSCommandTargetEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_VATSCommandTargetEvent_ProcessEvent

// @f4 0x140a5f6b0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_OnEventReceived();

int BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_ProcessEvent()
{
    BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_OnEventReceived();
    return Continue;
}

// @f4 0x140a5f6c0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ConditionBoyEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ConditionBoyEvent): the event; its value is two four-byte words.
class ConditionBoyEvent {
public:
    uint32_t value[2];
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: reasoned name. BSTValueEventSource<Event> seen as its fields when the value is followed directly by its
// flag and the lock (four-byte aligned values).
template <class Event>
struct PackedValueSourceFields {
    void* vtable;      // 00
    Event value;       // 08
    bool present;      // after the value
    BSSpinLock lock;   // next four-byte boundary
};

// src: RTTI (slot 1 of BSTValueEventSource<ConditionBoyEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ConditionBoyEvent_ProcessEvent(PackedValueSourceFields<ConditionBoyEvent>* source, const BSTValueRequestEvent<ConditionBoyEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ConditionBoyEvent>* requester = static_cast<ValueEventReceiver<ConditionBoyEvent>*>(arEvent->requester);
    if (source->present) {
        ValueEventReceiver<ConditionBoyEvent>::Send(requester, BSTValueEvent<ConditionBoyEvent>(source->value), 0);
    } else {
        ValueEventReceiver<ConditionBoyEvent>::Send(requester, BSTValueEvent<ConditionBoyEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ConditionBoyEvent_ProcessEvent

// @f4 0x140a5f860  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (PlayerAmmoCountEvent): the event; its value is two four-byte words.
class PlayerAmmoCountEvent {
public:
    uint32_t value[2];
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: reasoned name. BSTValueEventSource<Event> seen as its fields when the value is followed directly by its
// flag and the lock (four-byte aligned values).
template <class Event>
struct PackedValueSourceFields {
    void* vtable;      // 00
    Event value;       // 08
    bool present;      // after the value
    BSSpinLock lock;   // next four-byte boundary
};

// src: RTTI (slot 1 of BSTValueEventSource<PlayerAmmoCountEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_PlayerAmmoCountEvent_ProcessEvent(PackedValueSourceFields<PlayerAmmoCountEvent>* source, const BSTValueRequestEvent<PlayerAmmoCountEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<PlayerAmmoCountEvent>* requester = static_cast<ValueEventReceiver<PlayerAmmoCountEvent>*>(arEvent->requester);
    if (source->present) {
        ValueEventReceiver<PlayerAmmoCountEvent>::Send(requester, BSTValueEvent<PlayerAmmoCountEvent>(source->value), 0);
    } else {
        ValueEventReceiver<PlayerAmmoCountEvent>::Send(requester, BSTValueEvent<PlayerAmmoCountEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_PlayerAmmoCountEvent_ProcessEvent

// @f4 0x140a5f9f0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ColorUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ColorUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ColorUpdateEvent >* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ColorUpdateEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ColorUpdateEvent_ProcessEvent

// @f4 0x140a5fa30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct DoBeforeNewOrLoadCompletedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent >* BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent) {
        BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ProcessEvent

// @f4 0x140a5fa70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct QueueSurvivalBumpDownMessage;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage >* BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage) {
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage->~EventSource();
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ProcessEvent

// @f4 0x140a5fab0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct RevertPlayerCharacterEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent >* BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent) {
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ProcessEvent

// @f4 0x140a5faf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ConditionBoyEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ConditionBoyEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ConditionBoyEvent

// @f4 0x140a5fb30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_FaderMenuDisplayState {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class FaderMenuDisplayState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_FaderMenuDisplayState

// @f4 0x140a5fb70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerActivatePickRefEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerActivatePickRefEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerActivatePickRefEvent

// @f4 0x140a5fbb0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerAutoAimActorEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerAutoAimActorEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerAutoAimActorEvent

// @f4 0x140a5fbf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_SaveLoadMessageStringEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class SaveLoadMessageStringEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_SaveLoadMessageStringEvent

// @f4 0x140a5fc30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_VATSCommandTargetEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class VATSCommandTargetEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_VATSCommandTargetEvent

// @f4 0x140a5fc70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class VATSForcedEnemyHealthPercentEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a5fcb0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ConditionBoyEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ConditionBoyEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ConditionBoyEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ConditionBoyEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ConditionBoyEvent_ProcessEvent

// @f4 0x140a5fcf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_FaderMenuDisplayState_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class FaderMenuDisplayState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<FaderMenuDisplayState >* BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<FaderMenuDisplayState >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_FaderMenuDisplayState_ProcessEvent

// @f4 0x140a5fd30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerActivatePickRefEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ProcessEvent

// @f4 0x140a5fd70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerAutoAimActorEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ProcessEvent

// @f4 0x140a5fdb0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class SaveLoadMessageStringEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ProcessEvent

// @f4 0x140a5fdf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class SaveLoadMessageTypeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent >* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ProcessEvent

// @f4 0x140a5fe30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_VATSCommandTargetEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class VATSCommandTargetEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<VATSCommandTargetEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<VATSCommandTargetEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_VATSCommandTargetEvent_ProcessEvent

// @f4 0x140a5fe70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_VATSForcedEnemyHealthPercentEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class VATSForcedEnemyHealthPercentEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a607a0  bscore/bstevent.h:131
struct ColorUpdateEvent;
template void BSTEventSource<ColorUpdateEvent>::RegisterSink(BSTEventSink<ColorUpdateEvent>*);

// @f4 0x140a60950  bscore/bstevent.h:131
struct DoBeforeNewOrLoadCompletedEvent;
template void BSTEventSource<DoBeforeNewOrLoadCompletedEvent>::RegisterSink(BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*);

// @f4 0x140a60b00  bscore/bstevent.h:131
struct QueueSurvivalBumpDownMessage;
template void BSTEventSource<QueueSurvivalBumpDownMessage>::RegisterSink(BSTEventSink<QueueSurvivalBumpDownMessage>*);

// @f4 0x140a60cb0  bscore/bstevent.h:131
struct RevertPlayerCharacterEvent;
template void BSTEventSource<RevertPlayerCharacterEvent>::RegisterSink(BSTEventSink<RevertPlayerCharacterEvent>*);

// @f4 0x140a60e60  bscore/bstevent.h:131
class ConditionBoyEvent;
template void BSTEventSource<BSTValueRequestEvent<ConditionBoyEvent> >::RegisterSink(BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*);

// @f4 0x140a61010  bscore/bstevent.h:131
class HUDEnemyHealthDisplayEvent;
template void BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::RegisterSink(BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*);

// @f4 0x140a611c0  bscore/bstevent.h:131
class PlayerAmmoCountEvent;
template void BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::RegisterSink(BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>*);

// @f4 0x140a61370  bscore/bstevent.h:131
class SaveLoadMessageStringEvent;
template void BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >::RegisterSink(BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*);

// @f4 0x140a61520  bscore/bstevent.h:131
class FaderMenuDisplayState;
template void BSTEventSource<FaderMenuDisplayState>::RegisterSink(BSTEventSink<FaderMenuDisplayState>*);

// @f4 0x140a616d0  bscore/bstevent.h:131
class PlayerActivatePickRefEvent;
template void BSTEventSource<PlayerActivatePickRefEvent>::RegisterSink(BSTEventSink<PlayerActivatePickRefEvent>*);

// @f4 0x140a61880  bscore/bstevent.h:131
class PlayerAutoAimActorEvent;
template void BSTEventSource<PlayerAutoAimActorEvent>::RegisterSink(BSTEventSink<PlayerAutoAimActorEvent>*);

// @f4 0x140a61a30  bscore/bstevent.h:131
class SaveLoadMessageTypeEvent;
template void BSTEventSource<SaveLoadMessageTypeEvent>::RegisterSink(BSTEventSink<SaveLoadMessageTypeEvent>*);

// @f4 0x140a61be0  bscore/bstevent.h:131
class VATSCommandTargetEvent;
template void BSTEventSource<VATSCommandTargetEvent>::RegisterSink(BSTEventSink<VATSCommandTargetEvent>*);

// @f4 0x140a61d90  bscore/bstevent.h:131
// A list of pointers held in the engine's growable array.
class VATSForcedEnemyHealthPercentEvent;
template void BSTEventSource<VATSForcedEnemyHealthPercentEvent>::RegisterSink(BSTEventSink<VATSForcedEnemyHealthPercentEvent>*);

// @f4 0x140a61f40  bscore/BSTArray.inl:1146
struct ColorUpdateEvent;
template void BSTArray<BSTEventSink<ColorUpdateEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a61fa0  bscore/BSTArray.inl:1146
struct DoBeforeNewOrLoadCompletedEvent;
template void BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62000  bscore/BSTArray.inl:1146
struct QueueSurvivalBumpDownMessage;
template void BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62060  bscore/BSTArray.inl:1146
struct RevertPlayerCharacterEvent;
template void BSTArray<BSTEventSink<RevertPlayerCharacterEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a620c0  bscore/BSTArray.inl:1146
class ConditionBoyEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62120  bscore/BSTArray.inl:1146
class FaderMenuDisplayState;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62180  bscore/BSTArray.inl:1146
class PlayerActivatePickRefEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a621e0  bscore/BSTArray.inl:1146
class PlayerAutoAimActorEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62240  bscore/BSTArray.inl:1146
class SaveLoadMessageStringEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a622a0  bscore/BSTArray.inl:1146
class VATSCommandTargetEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62300  bscore/BSTArray.inl:1146
class VATSForcedEnemyHealthPercentEvent;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62360  bscore/BSTArray.inl:1146
class ConditionBoyEvent;
template void BSTArray<BSTEventSink<ConditionBoyEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a623c0  bscore/BSTArray.inl:1146
class FaderMenuDisplayState;
template void BSTArray<BSTEventSink<FaderMenuDisplayState>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62420  bscore/BSTArray.inl:1146
class PlayerActivatePickRefEvent;
template void BSTArray<BSTEventSink<PlayerActivatePickRefEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62480  bscore/BSTArray.inl:1146
class PlayerAutoAimActorEvent;
template void BSTArray<BSTEventSink<PlayerAutoAimActorEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a624e0  bscore/BSTArray.inl:1146
class SaveLoadMessageStringEvent;
template void BSTArray<BSTEventSink<SaveLoadMessageStringEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62540  bscore/BSTArray.inl:1146
class SaveLoadMessageTypeEvent;
template void BSTArray<BSTEventSink<SaveLoadMessageTypeEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a625a0  bscore/BSTArray.inl:1146
class VATSCommandTargetEvent;
template void BSTArray<BSTEventSink<VATSCommandTargetEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62600  bscore/BSTArray.inl:1146
class VATSForcedEnemyHealthPercentEvent;
template void BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140a62670  bscore/BSTOptional.h:242
extern "C" void BSFixedStringCS_operator_assign(void* self);
extern "C" void BSFixedString_operator_assign(void* a, void* b);
extern "C" void BSFixedStringCS_ctor_2(void* self);
extern "C" void BSFixedString_ctor_2(void* a, void* b);

struct Cls {
    uint8_t unk00[0x8];
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" void BSTOptional_SaveLoadMessageStringData_SetValue(Cls* self, Cls* other)
{
    if (self->unk10 != 0) {
        BSFixedStringCS_operator_assign(self);
        BSFixedString_operator_assign(&self->unk08, &other->unk08);
        return;
    }
    BSFixedStringCS_ctor_2(self);
    BSFixedString_ctor_2(&self->unk08, &other->unk08);
    self->unk10 = 1;
}

// @f4 0x140a62750  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_ConditionBoyEvent_SetValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for an eight-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct BSTValueEventSource_ConditionBoyEvent {
    void* vtable;      // 00
    uint64_t OptionalValue_AlignedBuffer;    // 08
    bool OptionalValue_hasValue;      // 10
    char pad11[3];     // 11
    BSSpinLock DataLock;   // 14
};

void BSTValueEventSource_ConditionBoyEvent_BroadcastEvent(BSTValueEventSource_ConditionBoyEvent* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_ConditionBoyEvent_SetValue(BSTValueEventSource_ConditionBoyEvent* source, const uint64_t* arValue)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_AlignedBuffer = *arValue;
    } else {
        source->OptionalValue_AlignedBuffer = *arValue;
        source->OptionalValue_hasValue = true;
    }
    BSTValueEventSource_ConditionBoyEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ConditionBoyEvent_SetValue

// @f4 0x140a62870  bscore/BSTOptional.h:275
namespace ns_BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor_SetValueIfDifferent {
struct BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor;
bool nsStatsMenuUtils_ConditionBoyFunctor_operator_eq(BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor* self) throw();

struct BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor
{
    void* value;        // 0x00
    bool hasValue;       // 0x08

    int IsBusy() { if (hasValue && nsStatsMenuUtils_ConditionBoyFunctor_operator_eq(this)) return 1; return 0; }
    bool BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor_SetValueIfDifferent(void* const* source);
};

bool BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor::BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor_SetValueIfDifferent(void* const* arValue)
{
    bool bisDifferent = (uint8_t)IsBusy() == 0;
    if (bisDifferent)
    {
        if (hasValue)
            value = *arValue;
        else
        {
            void** p = &value;
            *p = *arValue;
            hasValue = true;
        }
    }
    return bisDifferent;
}
}   // namespace ns_BSTOptional_nsStatsMenuUtils_ConditionBoyFunctor_SetValueIfDifferent

// @f4 0x140a62990  bscore/bstevent.h:166
struct ColorUpdateEvent;
template void BSTEventSource<ColorUpdateEvent>::UnregisterSink(BSTEventSink<ColorUpdateEvent>*);

// @f4 0x140a62b30  bscore/bstevent.h:166
struct DoBeforeNewOrLoadCompletedEvent;
template void BSTEventSource<DoBeforeNewOrLoadCompletedEvent>::UnregisterSink(BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*);

// @f4 0x140a62cd0  bscore/bstevent.h:166
struct QueueSurvivalBumpDownMessage;
template void BSTEventSource<QueueSurvivalBumpDownMessage>::UnregisterSink(BSTEventSink<QueueSurvivalBumpDownMessage>*);

// @f4 0x140a62e70  bscore/bstevent.h:166
struct RevertPlayerCharacterEvent;
template void BSTEventSource<RevertPlayerCharacterEvent>::UnregisterSink(BSTEventSink<RevertPlayerCharacterEvent>*);

// @f4 0x140a63010  bscore/bstevent.h:166
class ConditionBoyEvent;
template void BSTEventSource<BSTValueRequestEvent<ConditionBoyEvent> >::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*);

// @f4 0x140a631b0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_HUDEnemyHealthDisplayEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a63350  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerAmmoCountEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_PlayerAmmoCountEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAmmoCountEvent_UnregisterSink

// @f4 0x140a634f0  bscore/bstevent.h:166
class SaveLoadMessageStringEvent;
template void BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >::UnregisterSink(BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*);

// @f4 0x140a63690  bscore/bstevent.h:166
class FaderMenuDisplayState;
template void BSTEventSource<FaderMenuDisplayState>::UnregisterSink(BSTEventSink<FaderMenuDisplayState>*);

// @f4 0x140a63830  bscore/bstevent.h:166
class PlayerActivatePickRefEvent;
template void BSTEventSource<PlayerActivatePickRefEvent>::UnregisterSink(BSTEventSink<PlayerActivatePickRefEvent>*);

// @f4 0x140a639d0  bscore/bstevent.h:166
class PlayerAutoAimActorEvent;
template void BSTEventSource<PlayerAutoAimActorEvent>::UnregisterSink(BSTEventSink<PlayerAutoAimActorEvent>*);

// @f4 0x140a63b70  bscore/bstevent.h:166
class SaveLoadMessageTypeEvent;
template void BSTEventSource<SaveLoadMessageTypeEvent>::UnregisterSink(BSTEventSink<SaveLoadMessageTypeEvent>*);

// @f4 0x140a63d10  bscore/bstevent.h:166
class VATSCommandTargetEvent;
template void BSTEventSource<VATSCommandTargetEvent>::UnregisterSink(BSTEventSink<VATSCommandTargetEvent>*);

// @f4 0x140a63eb0  bscore/bstevent.h:166
class VATSForcedEnemyHealthPercentEvent;
template void BSTEventSource<VATSForcedEnemyHealthPercentEvent>::UnregisterSink(BSTEventSink<VATSForcedEnemyHealthPercentEvent>*);

// @f4 0x142a7f9f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDDataModel {
extern float DEG_1_HUDDataModel;
extern float DEG_15_HUDDataModel;

void init_DEG_15_HUDDataModel()
{
	DEG_15_HUDDataModel = 15.0f * DEG_1_HUDDataModel;
}
}   // namespace ns_init_DEG_15_HUDDataModel

// @f4 0x142a7fa10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDDataModel {
extern float DEG_TO_RAD_HUDDataModel;
extern float DEG_1_HUDDataModel;

void init_DEG_1_HUDDataModel()
{
    DEG_1_HUDDataModel = DEG_TO_RAD_HUDDataModel;
}
}   // namespace ns_init_DEG_1_HUDDataModel

// @f4 0x142a7fa30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDDataModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDDataModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDDataModel, 0);
}

// @f4 0x142a7fb00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDDataModel {
extern float fHk2BSScaleSC_HUDDataModel;
extern float fBS2HkScaleSC_HUDDataModel;

float init_bhkConvert_fBS2HkScaleSC_HUDDataModel()
{
    fBS2HkScaleSC_HUDDataModel = 1.0f / fHk2BSScaleSC_HUDDataModel;
    return 1.0f / fHk2BSScaleSC_HUDDataModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDDataModel

// @f4 0x142a7fb20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDDataModel {
extern float DEG_15_HUDDataModel;
extern float fMaxAngleToConsiderForwardC_HUDDataModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDDataModel()
{
    fMaxAngleToConsiderForwardC_HUDDataModel = DEG_15_HUDDataModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDDataModel

// @f4 0x142a7fb40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDDataModel {
extern float DEG_1_HUDDataModel;
extern float fSmallAngleS_HUDDataModel;

void init_Movement_Constants_fSmallAngleS_HUDDataModel()
{
    fSmallAngleS_HUDDataModel = DEG_1_HUDDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDDataModel

// @f4 0x142a7fb60  bspathfinding/MovementDefines.h:208
extern float DEG_1_HUDDataModel;
extern float fSmallAngleSpeedS_HUDDataModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDDataModel()
{
    fSmallAngleSpeedS_HUDDataModel = DEG_1_HUDDataModel;
}

// @f4 0x142a7fc40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDDataModel {
extern float fBS2HkScaleSC_HUDDataModel;
extern float vBS2HkScaleSC_HUDDataModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDDataModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDDataModel;

void init_bhkConvert_vBS2HkScaleSC_HUDDataModel()
{
    const float component = fBS2HkScaleSC_HUDDataModel;
    vBS2HkScaleSC_HUDDataModel = component;
    vBS2HkScaleSC_m128_f32_1_HUDDataModel = component;
    vBS2HkScaleSC_m128_f32_2_HUDDataModel = component;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDDataModel

// @f4 0x142a7fc70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDDataModel {
extern float fHk2BSScaleSC_HUDDataModel;
extern float vHk2BSScaleSC_HUDDataModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDDataModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDDataModel;

void init_bhkConvert_vHk2BSScaleSC_HUDDataModel()
{
	vHk2BSScaleSC_HUDDataModel = fHk2BSScaleSC_HUDDataModel;
	vHk2BSScaleSC_m128_f32_1_HUDDataModel = fHk2BSScaleSC_HUDDataModel;
	vHk2BSScaleSC_m128_f32_2_HUDDataModel = fHk2BSScaleSC_HUDDataModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDDataModel

// @f4 0x142bca0e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
