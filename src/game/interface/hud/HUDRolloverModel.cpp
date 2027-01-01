// Functions of game/interface/hud/HUDRolloverModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "BSTArray.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueState.h"
#include "shared/Form.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/HUDRolloverIsCrime.h"
#include "shared/HeldLazyCache.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "shared/RolloverSuppressedEvent.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BGSEquipIndex.h"
#include "types/ExtraDataList.h"
#include "types/ShowRolloverParameters.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UserEvents.h"
#include "types/MultiActivateManager.h"
#include "types/BSFixedStringCS.h"
#include "layout/AutoLoadDoorRolloverData.h"
#include "layout/BGSLocalizedString.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

template <class L, class R> struct ArrayEqualFunctor;
struct HUDCommmandModeEvent;
struct HUDReinitializedEvent;
struct AutoLoadDoorRolloverEvent;
struct PickRefStateChangedEvent;
class CompanionMenuEnabled;
class InventoryUpdateEvent;
class PlayerCommandTypeEvent;
class QuickContainerStateRequiresUpdate;
class PipboyLightEvent;

// @f4 0x140ab6060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRolloverModel_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRolloverModel_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_3917b636_operator_call

// @f4 0x140ab60b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRolloverModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_4b841932_operator_call

// @f4 0x140ab66a0  game/interface/hud/HUDRolloverModel.cpp:107
namespace ns_HUDRolloverModel_UpdateHUDModel {
void BSSpinLock_Lock(BSSpinLock*, uint32_t);
struct SpinGuard {
    BSSpinLock* lock;
    SpinGuard(BSSpinLock& value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
    ~SpinGuard() {
        if (lock) {
            unsigned count = lock->lockCount;
            long* depth = (long*)&lock->lockCount;
            unsigned remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(depth, remaining, count);
            } else {
                _InterlockedDecrement(depth);
            }
        }
    }
};

template <size_t ValueSize, size_t Gap>
struct EventSlot {
    char value[ValueSize];
    bool changed;
    char state[Gap - 1];
    BSSpinLock lock;
    bool Consume() {
        SpinGuard guard(lock);
        bool previous = changed;
        changed = false;
        return previous;
    }
};

struct HUDRolloverModel {
    char base[0x20];
    char QuickContainerModel[0x288];
    EventSlot<10, 2> pickRef;
    char pickState[0x378 - 0x2bc];
    EventSlot<16, 8> extraData;
    EventSlot<10, 2> hudReinitialized;
    char reinitializeState[4];
    EventSlot<0x48, 8> ViewCasterUpdate;
    EventSlot<0x20, 8> AutoLoadDoorRollover;
    EventSlot<16, 4> commandType;
    char commandState[4];
    EventSlot<16, 4> multiActivate;
    char activateState[4];
    EventSlot<10, 2> companionMenu;
    char companionState[4];
    EventSlot<16, 4> inventory;
    char inventoryState[4];
    EventSlot<10, 2> quickContainer;
    char containerState[4];
    EventSlot<10, 2> suppressed;
    char suppressedState[4];
    EventSlot<10, 2> pipboyActive;
};

struct PipboyLightEvent { bool OptionalValue_AlignedBuffer, hasValue; };
struct GlobalEvents { char base[16]; char sources; };
struct LightSource { char base[16]; char listeners; };
struct PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern GlobalEvents* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern LightSource* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
extern LightSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent;
void HUDQuickContainerDataModel_UpdateHUDModel(void*);
void HUDRolloverModel_DoUpdateActivatePrompt(HUDRolloverModel*);
void SendHUDMessage_OnPlayerSetWeaponState();
bool PlayerCharacter_IsPipboyLightOn(PlayerCharacter*);
LightSource* BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(LightSource*, void*);
void BSTEventSource_PipboyLightEvent_Notify(void*, const PipboyLightEvent&);

// src: HUDRolloverModel and its event sink RTTI, including the Pipboy light event source.
void UpdateRolloverChanges(HUDRolloverModel& hud) {
    bool pick = hud.pickRef.Consume();
    bool door = hud.AutoLoadDoorRollover.Consume();
    bool command = hud.commandType.Consume();
    bool view = hud.ViewCasterUpdate.Consume();
    bool activate = hud.multiActivate.Consume();
    bool companion = hud.companionMenu.Consume();
    bool reinitialized = hud.hudReinitialized.Consume();
    bool inventory = hud.inventory.Consume();
    bool container = hud.quickContainer.Consume();
    bool suppress = hud.suppressed.Consume();
    bool pipboy = hud.pipboyActive.Consume();
    bool changed = pick || door || command || view || activate || companion || reinitialized ||
                   inventory || container || suppress || pipboy;
    if (changed)
        HUDQuickContainerDataModel_UpdateHUDModel(hud.QuickContainerModel);
    bool extra = hud.extraData.Consume();
    if (changed || extra)
        HUDRolloverModel_DoUpdateActivatePrompt(&hud);
    if (reinitialized) {
        SendHUDMessage_OnPlayerSetWeaponState();
        PipboyLightEvent event = { PlayerCharacter_IsPipboyLightOn(pPlayer), true };
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->sources);
        BSTEventSource_PipboyLightEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent->listeners, event);
    }
}
}   // namespace ns_HUDRolloverModel_UpdateHUDModel

// @f4 0x140ab6aa0  game/interface/hud/HUDRolloverModel.cpp:771
namespace ns_HUDRolloverModel_ProcessInputEventQueue {
class InputEvent {
public:
    enum INPUT_EVENT_TYPE {
        kButton,
        kMouseMove,
        kCursorMove,
        kCharacter,
        kThumbstick,
        kDeviceConnect,
        kKinect
    };
    enum HANDLED_RESULT { kUnhandled, kContinueProcessing, kHandled };

    virtual ~InputEvent();

    int eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class ButtonEvent : public InputEvent {};
class MouseMoveEvent : public InputEvent {};
class CursorMoveEvent : public InputEvent {};
class CharacterEvent : public InputEvent {};
class ThumbstickEvent : public InputEvent {};
class DeviceConnectEvent : public InputEvent {};
class KinectEvent : public InputEvent {};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const KinectEvent* event);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);
    virtual void OnCharacterEvent(const CharacterEvent* event);
    virtual void OnButtonEvent(const ButtonEvent* event);

protected:
    void ProcessEvent(const InputEvent* event)
    {
        if (inputEventHandlingEnabled && event && event->eHandled != InputEvent::kHandled && ShouldHandleEvent(event)) {
            switch (event->eEventType) {
            case InputEvent::kButton:
                OnButtonEvent(static_cast<const ButtonEvent*>(event));
                break;
            case InputEvent::kCharacter:
                OnCharacterEvent(static_cast<const CharacterEvent*>(event));
                break;
            case InputEvent::kMouseMove:
                OnMouseMoveEvent(static_cast<const MouseMoveEvent*>(event));
                break;
            case InputEvent::kCursorMove:
                OnCursorMoveEvent(static_cast<const CursorMoveEvent*>(event));
                break;
            case InputEvent::kThumbstick:
                OnThumbstickEvent(static_cast<const ThumbstickEvent*>(event));
                break;
            case InputEvent::kDeviceConnect:
                OnDeviceConnectEvent(static_cast<const DeviceConnectEvent*>(event));
                break;
            case InputEvent::kKinect:
                OnKinectEvent(static_cast<const KinectEvent*>(event));
                break;
            }
        }
    }

private:
    bool inputEventHandlingEnabled;
};

struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
enum BSEventNotifyControl : int;


class HUDQuickContainerDataModel {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);
};

class HUDRolloverModel : public BSTEventSink<TESCommandModeEnterEvent>,
                         public BSTEventSink<TESCommandModeExitEvent>,
                         public BSInputEventUser {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);

private:
    HUDQuickContainerDataModel QuickContainerModel;
};

// src: PC_PDB_2019 0x140ab6aa0
void HUDRolloverModel::ProcessInputEventQueue(const InputEvent* apQueueHead)
{
    QuickContainerModel.ProcessInputEventQueue(apQueueHead);
    for (const InputEvent* pcurrEvent = apQueueHead; pcurrEvent; pcurrEvent = pcurrEvent->pNext) {
        BSInputEventUser::ProcessEvent(pcurrEvent);
    }
}
}   // namespace ns_HUDRolloverModel_ProcessInputEventQueue

// @f4 0x140ab8470  game/interface/hud/HUDRolloverModel.cpp:790
namespace ns_HUDRolloverModel_HandleEvent {
class ButtonEvent;
class HUDRolloverModel;
extern int UserEvents_QSecondaryActivate_local_static_guard;
extern int UserEvents_QSpecialActivate_local_static_guard;
extern unsigned char UserEvents_QSecondaryActivate_SecondaryActivateStr[];
extern unsigned char UserEvents_QSpecialActivate_SpecialActivateStr[];
unsigned char HUDRolloverModel_TryToHandleButtonEvent(void*, void*, void*, int);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr();
void atexit_UserEvents_QSpecialActivate_SpecialActivateStr();

void HUDRolloverModel_HandleEvent(void* apArg1, void* apEvent)
{
    if ((UserEvents_QSpecialActivate_local_static_guard & 1) == 0)
    {
        UserEvents_QSpecialActivate_local_static_guard = UserEvents_QSpecialActivate_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSpecialActivate_SpecialActivateStr, "SpecialActivate");
        atexit_atonexit(atexit_UserEvents_QSpecialActivate_SpecialActivateStr);
    }
    bool handled = HUDRolloverModel_TryToHandleButtonEvent((uint8_t*)apArg1 - 0x10, apEvent, UserEvents_QSpecialActivate_SpecialActivateStr, MultiActivateManager::BTN_A);
    if (!handled)
    {
        if ((UserEvents_QSecondaryActivate_local_static_guard & 1) == 0)
        {
            UserEvents_QSecondaryActivate_local_static_guard = UserEvents_QSecondaryActivate_local_static_guard | 1;
            BSFixedString_ctor_char(UserEvents_QSecondaryActivate_SecondaryActivateStr, "SecondaryActivate");
            atexit_atonexit(atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr);
        }
        HUDRolloverModel_TryToHandleButtonEvent((uint8_t*)apArg1 - 0x10, apEvent, UserEvents_QSecondaryActivate_SecondaryActivateStr, MultiActivateManager::BTN_B);
    }
}
}   // namespace ns_HUDRolloverModel_HandleEvent

// @f4 0x140ab8610  game/interface/hud/HUDRolloverModel.cpp:90
namespace ns_HUDRolloverModel_ProcessEvent_TESCommandModeEnterEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BSTValueEventSource_HUDCommmandModeEvent {
    uint8_t unk00[8];
    uint8_t OptionalValue_AlignedBuffer;
    uint8_t OptionalValue_hasValue;
    uint8_t unka[2];
    BSSpinLock DataLock;
};

struct HUDRolloverModel {
    uint8_t unk00[0x4f8];
    BSTValueEventSource_HUDCommmandModeEvent InHUDCommandMode;
};

extern "C" void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(BSTValueEventSource_HUDCommmandModeEvent* sub);

uint32_t HUDRolloverModel_ProcessEvent_TESCommandModeEnterEvent(HUDRolloverModel* self) {
    BSTValueEventSource_HUDCommmandModeEvent* sub = &self->InHUDCommandMode;
    LockGuard guard(&sub->DataLock);
    if (sub->OptionalValue_hasValue) {
        sub->OptionalValue_AlignedBuffer = 1;
    } else {
        sub->OptionalValue_AlignedBuffer = 1;
        sub->OptionalValue_hasValue = 1;
    }
    BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(sub);
    return Continue;
}
}   // namespace ns_HUDRolloverModel_ProcessEvent_TESCommandModeEnterEvent

// @f4 0x140ab8690  game/interface/hud/HUDRolloverModel.cpp:96
namespace ns_HUDRolloverModel_ProcessEvent_TESCommandModeExitEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);
void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(void* object);

struct BSTValueEventSource_HUDCommmandModeEvent {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t OptionalValue_AlignedBuffer;
    uint8_t OptionalValue_hasValue;
    uint8_t unk0a;
    uint8_t unk0b;
    BSSpinLock DataLock;
};

struct HUDRolloverModel {
    uint8_t unk000[0x4f0];
    BSTValueEventSource_HUDCommmandModeEvent state;
};

int HUDRolloverModel_ProcessEvent_TESCommandModeExitEvent(HUDRolloverModel* owner)
{
    BSTValueEventSource_HUDCommmandModeEvent* state = &owner->state;
    BSSpinLock* lock = &state->DataLock;

    BSSpinLock_Lock(lock, 0);

    if (state->OptionalValue_hasValue != 0)
    {
        state->OptionalValue_AlignedBuffer = 0;
    }
    else
    {
        state->OptionalValue_AlignedBuffer = 0;
        state->OptionalValue_hasValue = 1;
    }

    BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(state);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return Continue;
}
}   // namespace ns_HUDRolloverModel_ProcessEvent_TESCommandModeExitEvent

// @f4 0x140ab8720  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int HUDRolloverModel_lambda_6cb27cb8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140ab8750  game/ai/AIProcess.h:1395
namespace ns_HUDRolloverModel_lambda_83030965_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int HUDRolloverModel_lambda_83030965_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_HUDRolloverModel_lambda_83030965_operator_call

// @f4 0x140ab8770  game/interface/hud/HUDRolloverModel.cpp:162
namespace ns_GetActivateText {
extern "C" {
    void TESObjectREFR_GetActivateText(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
};

TargetObject* GetActivateText(TargetObject* self, void* arPickRef) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    TESObjectREFR_GetActivateText(arPickRef, self);
    return self;
}
}   // namespace ns_GetActivateText

// @f4 0x140ab87a0  game/interface/hud/HUDRolloverModel.cpp:174
namespace ns_EntryPoint_FilterActivation {
class TaskManager;
extern TaskManager* pPlayer;  // the object the event is sent to

void BGSEntryPoint_HandleEntryPoint(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event

// src: reasoned name. Asks for a float about the subject with event 0x4a (zero when unanswered).
float EntryPoint_FilterActivation(void* arPickRefInstance)
{
    float entryPointResult = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x4a, pPlayer, arPickRefInstance, &entryPointResult);
    return entryPointResult;
}
}   // namespace ns_EntryPoint_FilterActivation

// @f4 0x140ab87e0  game/interface/hud/HUDRolloverModel.cpp:187
namespace ns_EntryPoint_GetPerkActivateText {
class TaskManager;
extern TaskManager* pPlayer;  // the object the event is sent to

void BGSEntryPoint_HandleEntryPoint(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event

// src: reasoned name. What event 0x51 fills: a pointer and a word.
struct BSStringT_char_1 {
    void* pString;    // 00
    uint32_t value;  // 08
};

// src: reasoned name (a getter returning a small struct). Asks for the answer about the subject with event 0x51.
BSStringT_char_1* EntryPoint_GetPerkActivateText(BSStringT_char_1* answer, void* arPickRefInstance)
{
    answer->pString = 0;
    answer->value = 0;
    BGSEntryPoint_HandleEntryPoint(0x51, pPlayer, arPickRefInstance, answer);
    return answer;
}
}   // namespace ns_EntryPoint_GetPerkActivateText

// @f4 0x140ab8830  game/interface/hud/HUDRolloverModel.cpp:203
namespace ns_HUDRolloverModel_lambda_59617e42_operator_call {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x3b0.
struct ValueSource3B0 {
    char unk00[0x3b0];
    char value[1];  // 3b0
};

void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder3B0 {
    ValueSource3B0* __this;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* HUDRolloverModel_lambda_59617e42_operator_call(const ValueSourceHolder3B0* holder, CopiedValue* out)
{
    BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(holder->__this->value, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_59617e42_operator_call

// @f4 0x140ab8870  game/interface/hud/HUDRolloverModel.cpp:204
namespace ns_HUDRolloverModel_lambda_6888dd3e_operator_call {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x4c8.
struct ValueSource4C8 {
    char unk00[0x4c8];
    char value[1];  // 4c8
};

void BSTValueEventSink_RolloverSuppressedEvent_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder4C8 {
    ValueSource4C8* __this;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* HUDRolloverModel_lambda_6888dd3e_operator_call(const ValueSourceHolder4C8* holder, CopiedValue* out)
{
    BSTValueEventSink_RolloverSuppressedEvent_CopyEventData(holder->__this->value, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_6888dd3e_operator_call

// @f4 0x140ab88b0  game/interface/hud/HUDRolloverModel.cpp:205
namespace ns_HUDRolloverModel_lambda_e9b5912b_operator_call {
class BSTCachedCalculation;
struct lambda_e9b5912b { BSTCachedCalculation* copyrolloverSuppressed; };   // the members used here

void* __fastcall BSTCachedCalculation_lambda_6888dd3e_operator_call(void* a1);

bool __fastcall HUDRolloverModel_lambda_e9b5912b_operator_call(lambda_e9b5912b* self) {
    void* pResult = BSTCachedCalculation_lambda_6888dd3e_operator_call(self->copyrolloverSuppressed);
    if (*(uint8_t*)((uint8_t*)pResult + 1) != 0) {
        void* pResult2 = BSTCachedCalculation_lambda_6888dd3e_operator_call(self->copyrolloverSuppressed);
        if (*(uint8_t*)pResult2 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_e9b5912b_operator_call

// @f4 0x140ab88f0  game/interface/hud/HUDRolloverModel.cpp:206
class TestedGlobal;

extern TestedGlobal* BSTSingletonSDMBase_pinstanceS_PipboyManager;  // the object tested

bool PipboyManager_QPipboyActive(TestedGlobal* object);  // the test

// src: reasoned name (one instance of a test template). True when the global object exists and passes 0x140c1ffd0.
bool HUDRolloverModel_lambda_93f6bb60_operator_call()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager && PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager)) {
        return true;
    }
    return false;
}

// @f4 0x140ab8920  game/interface/hud/HUDRolloverModel.cpp:206
namespace ns_HUDRolloverModel_lambda_93f6bb60_helper_func_cdecl {
class TestedGlobal;

extern TestedGlobal* BSTSingletonSDMBase_pinstanceS_PipboyManager;  // the object tested

bool PipboyManager_QPipboyActive(TestedGlobal* object);  // the test

// src: reasoned name (one instance of a test template). True when the global object exists and passes 0x140c1ffd0.
bool HUDRolloverModel_lambda_93f6bb60_helper_func_cdecl()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager && PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager)) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_93f6bb60_helper_func_cdecl

// @f4 0x140ab8970  game/interface/hud/HUDRolloverModel.cpp:208
namespace ns_HUDRolloverModel_lambda_e27444fe_operator_call {
struct Object;
struct Type1_0;
struct Localm58;
struct Type3_50;
struct ViewCasterData;

struct Object
{
	Type1_0* viewCasterEvent;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x24];
	unsigned char u48;
	char pad49[0x7];
	Type3_50* p50;
};

struct Localm58
{
	char pad00[0x50];
};

struct Member3b0_Type3_50
{
	char data[0x8];
};

struct Type3_50
{
	char pad00[0x3b0];
	Member3b0_Type3_50 k3b0;
};

struct ViewCasterData
{
	unsigned int hActivatePickRef;
	unsigned int hMagnetismRef;
	unsigned int hTelekinesisPickRef;
	unsigned int hDialoguePickRef;
	unsigned __int64 pAVObject;
	unsigned __int64 pShapeCastAVObject;
	unsigned int uiCollisionGroup;
};

void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(void*, void*);
void BSTOptional_SetValue(Type1_0*, void*);

ViewCasterData* HUDRolloverModel_lambda_e27444fe_operator_call(Object* apThis, ViewCasterData* apArg1)
{
	Localm58 kLocalm58;
	Type1_0* v0 = apThis->viewCasterEvent;
	if (!v0->u48)
	{
	BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(&v0->p50->k3b0, &kLocalm58);
	BSTOptional_SetValue(v0, &kLocalm58);
	}
	apArg1->hActivatePickRef = v0->u0;
	apArg1->hMagnetismRef = v0->u4;
	apArg1->hTelekinesisPickRef = v0->u8;
	apArg1->hDialoguePickRef = v0->uc;
	apArg1->pAVObject = v0->u10;
	apArg1->pShapeCastAVObject = v0->u18;
	apArg1->uiCollisionGroup = v0->u20;
	return apArg1;
}
}   // namespace ns_HUDRolloverModel_lambda_e27444fe_operator_call

// @f4 0x140ab8a00  game/interface/hud/HUDRolloverModel.cpp:209
namespace ns_HUDRolloverModel_lambda_cd9435bf_operator_call {
class LookupGetterKey;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct ViewCasterData {
    uint32_t hActivatePickRef;  // 0
};

ViewCasterData* BSTCachedCalculation_lambda_e27444fe_operator_call(LookupGetterKey* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter {
public:
    LookupGetterValue HUDRolloverModel_lambda_cd9435bf_operator_call();

    LookupGetterKey* currentVCData;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue LookupGetter::HUDRolloverModel_lambda_cd9435bf_operator_call()
{
    LookupGetterValue result;
    result.value = BSTCachedCalculation_lambda_e27444fe_operator_call(currentVCData)->hActivatePickRef;
    return result;
}
}   // namespace ns_HUDRolloverModel_lambda_cd9435bf_operator_call

// @f4 0x140ab8a40  game/interface/hud/HUDRolloverModel.cpp:210
namespace ns_HUDRolloverModel_lambda_f242fd34_operator_call {
extern "C" void* BSTCachedCalculation_lambda_e27444fe_operator_call(void* self);

struct Cls {
    void* currentVCData;
};

extern "C" uint32_t* HUDRolloverModel_lambda_f242fd34_operator_call(Cls* self, uint32_t* out)
{
    void* result = BSTCachedCalculation_lambda_e27444fe_operator_call(self->currentVCData);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8);
    *out = value;
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_f242fd34_operator_call

// @f4 0x140ab8a80  game/interface/hud/HUDRolloverModel.cpp:211
namespace ns_HUDRolloverModel_lambda_bcc29f0d_operator_call {
extern "C" void* BSTCachedCalculation_lambda_e27444fe_operator_call(void* self);

struct Cls {
    void* currentVCData;
};

extern "C" uint32_t* HUDRolloverModel_lambda_bcc29f0d_operator_call(Cls* self, uint32_t* out)
{
    void* result = BSTCachedCalculation_lambda_e27444fe_operator_call(self->currentVCData);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0xc);
    *out = value;
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_bcc29f0d_operator_call

// @f4 0x140ab8ae0  game/interface/hud/HUDRolloverModel.cpp:213
namespace ns_HUDRolloverModel_lambda_176625ce_operator_call {
void BuildABot_QBuildRobot(void*, void*);

void* HUDRolloverModel_lambda_176625ce_operator_call(void* apArg1, void* apArg2)
{
    BuildABot_QBuildRobot(apArg2, apArg2);
    return apArg2;
}
}   // namespace ns_HUDRolloverModel_lambda_176625ce_operator_call

// @f4 0x140ab8b00  game/interface/hud/HUDRolloverModel.cpp:213
namespace ns_HUDRolloverModel_lambda_176625ce_helper_func_cdecl {
void BuildABot_QBuildRobot(void* apThis);

void* HUDRolloverModel_lambda_176625ce_helper_func_cdecl(void* apThis)
{
	BuildABot_QBuildRobot(apThis);
	return apThis;
}
}   // namespace ns_HUDRolloverModel_lambda_176625ce_helper_func_cdecl

// @f4 0x140ab8b40  game/interface/hud/HUDRolloverModel.cpp:215
namespace ns_HUDRolloverModel_lambda_18a986fe_operator_call {
extern "C" uint32_t* BSTCachedCalculation_lambda_e27444fe_operator_call(void* self);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void* out);

struct HUDRolloverModel_lambda_18a986fe_operator_call_Struct
{
    uint32_t unk00;
    uint8_t unk04;
    uint64_t unk08;
};

extern "C" void* HUDRolloverModel_lambda_18a986fe_operator_call(HUDRolloverModel_lambda_18a986fe_operator_call_Struct** self, void* out)
{
    HUDRolloverModel_lambda_18a986fe_operator_call_Struct* obj = *self;
    if (obj->unk04 == 0) {
        uint32_t* val = BSTCachedCalculation_lambda_e27444fe_operator_call((void*)obj->unk08);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        obj->unk00 = *val;
        if (obj->unk04 == 0) {
            obj->unk04 = 1;
        }
    }
    *(uint64_t*)out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(obj, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_18a986fe_operator_call

// @f4 0x140ab8bb0  game/interface/hud/HUDRolloverModel.cpp:216
namespace ns_HUDRolloverModel_lambda_38c007ce_operator_call {
// Returns the reference behind a lazily cached handle: the first call fills the cache from the source's current
// target (BSTCachedCalculation_lambda_e27444fe_operator_call, handle at +8), then the handle is resolved into a smart pointer (BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive, the
// handle manager's GetSmartPointer). Real names unknown.


// src: modding community (NiPointer<T>; only construction is needed here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: modding community (BSPointerHandle<T>)
struct ObjectRefHandle
{
    uint32_t iBits;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ObjectRefHandle& handle, NiPointer<TESObjectREFR>& refr);   // GetSmartPointer

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return AlignedBuffer; }

    BSTOptional& operator=(const T& newValue)
    {
        AlignedBuffer = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T AlignedBuffer;   // 00
    bool hasValue;   // 04
};

struct ViewCasterData
{
    char unk00[0x08];
    ObjectRefHandle hTelekinesisPickRef;   // 08
};

struct Source;
ViewCasterData* BSTCachedCalculation_lambda_e27444fe_operator_call(Source* source);

struct Cache
{
    BSTOptional<ObjectRefHandle> handle;   // 00
    Source* Functor;                        // 08
};

struct Getter
{
    NiPointer<TESObjectREFR> GetReference() const;

    Cache* htelekinesisPickRef;   // 00
};

NiPointer<TESObjectREFR> Getter::GetReference() const
{
    Cache* data = htelekinesisPickRef;
    if (!data->handle.has_value())
        data->handle = BSTCachedCalculation_lambda_e27444fe_operator_call(data->Functor)->hTelekinesisPickRef;
    NiPointer<TESObjectREFR> refr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(data->handle.value(), refr);
    return refr;
}
}   // namespace ns_HUDRolloverModel_lambda_38c007ce_operator_call

// @f4 0x140ab8c20  game/interface/hud/HUDRolloverModel.cpp:217
namespace ns_HUDRolloverModel_lambda_ce70b206_operator_call {
// Returns the reference behind a lazily cached handle: the first call fills the cache from the source's current
// target (BSTCachedCalculation_lambda_e27444fe_operator_call, handle at +0xc), then the handle is resolved into a smart pointer (BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive, the
// handle manager's GetSmartPointer). Real names unknown.


// src: modding community (NiPointer<T>; only construction is needed here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: modding community (BSPointerHandle<T>)
struct ObjectRefHandle
{
    uint32_t iBits;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ObjectRefHandle& handle, NiPointer<TESObjectREFR>& refr);   // GetSmartPointer

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return AlignedBuffer; }

    BSTOptional& operator=(const T& newValue)
    {
        AlignedBuffer = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T AlignedBuffer;   // 00
    bool hasValue;   // 04
};

struct ViewCasterData
{
    char unk00[0x0c];
    ObjectRefHandle hDialoguePickRef;   // 0c
};

struct Source;
ViewCasterData* BSTCachedCalculation_lambda_e27444fe_operator_call(Source* source);

struct Cache
{
    BSTOptional<ObjectRefHandle> handle;   // 00
    Source* Functor;                        // 08
};

struct Getter
{
    NiPointer<TESObjectREFR> GetReference() const;

    Cache* hdialoguePickRef;   // 00
};

NiPointer<TESObjectREFR> Getter::GetReference() const
{
    Cache* data = hdialoguePickRef;
    if (!data->handle.has_value())
        data->handle = BSTCachedCalculation_lambda_e27444fe_operator_call(data->Functor)->hDialoguePickRef;
    NiPointer<TESObjectREFR> refr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(data->handle.value(), refr);
    return refr;
}
}   // namespace ns_HUDRolloverModel_lambda_ce70b206_operator_call

// @f4 0x140ab8d10  game/interface/hud/HUDRolloverModel.cpp:220
namespace ns_HUDRolloverModel_lambda_a41a3c1f_operator_call {
extern "C" void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(void* self, void* out);
extern "C" void BSTOptional_SetValue(void* self, void* in);
extern "C" void* BSTCachedCalculation_lambda_18a986fe_operator_call(void* self);

struct Obj {
    uint8_t unk00[0x38];
    uint8_t unk38;
    uint8_t unk39[0x0f];
    uint8_t unk48;
    uint8_t unk49[0x07];
    void* unk50;
};

struct Outer {
    Obj* viewCasterEvent;
    void* spplayerActivatePickRef;
};

extern "C" bool HUDRolloverModel_lambda_a41a3c1f_operator_call(Outer* self)
{
    Obj* obj = self->viewCasterEvent;
    if (obj->unk48 == 0) {
        uint8_t buf[0x50];
        BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(static_cast<uint8_t*>(obj->unk50) + 0x3b0, buf);
        BSTOptional_SetValue(obj, buf);
    }
    if (obj->unk38 != 0) {
        void* p = BSTCachedCalculation_lambda_18a986fe_operator_call(self->spplayerActivatePickRef);
        if (*reinterpret_cast<void**>(p) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_a41a3c1f_operator_call

// @f4 0x140ab8db0  game/interface/hud/HUDRolloverModel.cpp:221
namespace ns_HUDRolloverModel_lambda_a39b6857_operator_call {
extern "C" void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(void* self, void* out);
extern "C" void BSTOptional_SetValue(void* self, void* in);
extern "C" void* BSTCachedCalculation_lambda_38c007ce_operator_call(void* self);

struct Obj {
    uint8_t unk00[0x38];
    uint8_t unk38;
    uint8_t unk39[0x0f];
    uint8_t unk48;
    uint8_t unk49[0x07];
    void* unk50;
};

struct Outer {
    Obj* viewCasterEvent;
    void* sptelekinesisPickRef;
};

extern "C" bool HUDRolloverModel_lambda_a39b6857_operator_call(Outer* self)
{
    Obj* obj = self->viewCasterEvent;
    if (obj->unk48 == 0) {
        uint8_t buf[0x50];
        BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(static_cast<uint8_t*>(obj->unk50) + 0x3b0, buf);
        BSTOptional_SetValue(obj, buf);
    }
    if (obj->unk38 != 0) {
        void* p = BSTCachedCalculation_lambda_38c007ce_operator_call(self->sptelekinesisPickRef);
        if (*reinterpret_cast<void**>(p) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_a39b6857_operator_call

// @f4 0x140ab8e50  game/interface/hud/HUDRolloverModel.cpp:222
namespace ns_HUDRolloverModel_lambda_51191e85_operator_call {
// HUDRolloverModel_lambda_51191e85_operator_call
struct Buffer {
    char data[0x50];
};

struct Inner {
    char data[0x10];
};

struct Source {
    char pad[0x3b0];
    Inner inner;      // 0x3b0
};

struct Target {
    char pad0[0x38];
    bool ready;             // 0x38
    char pad1[0xf];
    bool filled;            // 0x48
    char pad2[7];
    Source* source;   // 0x50
};

struct Context {
    Target* viewCasterEvent;   // 0x00
    void* spdialoguePickRef;               // 0x08
};

void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(Inner* src, Buffer* out);
void BSTOptional_SetValue(Target* target, Buffer* in);
void** BSTCachedCalculation_lambda_ce70b206_operator_call(void* lookup);

bool HUDRolloverModel_lambda_51191e85_operator_call(Context* ctx)
{
    Target* t = ctx->viewCasterEvent;
    if (!t->filled) {
        Buffer buf;
        BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(&t->source->inner, &buf);
        BSTOptional_SetValue(t, &buf);
    }
    if (t->ready) {
        void** r = BSTCachedCalculation_lambda_ce70b206_operator_call(ctx->spdialoguePickRef);
        if (*r)
            return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_51191e85_operator_call

// @f4 0x140ab8ee0  game/interface/hud/HUDRolloverModel.cpp:223
class LookupKey8EE0;
void** BSTCachedCalculation_lambda_eb92ed9c_operator_call(LookupKey8EE0* key);  // the slot for the key

// src: reasoned name. Whether the held key's slot holds something.
bool HUDRolloverModel_lambda_1bd0bb56_operator_call(LookupKey8EE0* const* holder)
{
    return *BSTCachedCalculation_lambda_eb92ed9c_operator_call(*holder) != 0;
}

// @f4 0x140ab8f30  game/interface/hud/HUDRolloverModel.cpp:226
namespace ns_HUDRolloverModel_lambda_f68d4242_operator_call {
// HUDRolloverModel.cpp: a [&] lambda choosing a rollover reference from three cached
// conditions, each paired with a cached handle taken from the view caster data.

extern int BSUntypedPointerHandle_21_5_hNull;   // the invalid handle value

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;

    ObjectRefHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }
};

class NiAVObject;
struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    ObjectRefHandle hActivate;   // 0C
    NiAVObject*           pUnk10;      // 10
    NiAVObject*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool HUDRolloverModel_lambda_a41a3c1f_operator_call(const void* apCalculation);
bool HUDRolloverModel_lambda_a39b6857_operator_call(const void* apCalculation);
bool HUDRolloverModel_lambda_51191e85_operator_call(const void* apCalculation);

struct ConditionA { typedef bool result_type; void* viewCasterEvent; bool operator()() const { return HUDRolloverModel_lambda_a41a3c1f_operator_call(this); } };
struct ConditionB { typedef bool result_type; void* viewCasterEvent; bool operator()() const { return HUDRolloverModel_lambda_a39b6857_operator_call(this); } };
struct ConditionC { typedef bool result_type; void* viewCasterEvent; bool operator()() const { return HUDRolloverModel_lambda_51191e85_operator_call(this); } };

struct CasterHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hCaster; }
};

struct TargetHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct ActivateHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hActivate; }
};

struct RolloverRefLambda
{
    BSTCachedCalculation<ConditionA>*     hasPlayerActivatePickRef;   // 00
    BSTCachedCalculation<CasterHandle>*   hplayerActivatePickRef;       // 08
    BSTCachedCalculation<ConditionB>*     hasTelekinesisPickRef;   // 10
    BSTCachedCalculation<TargetHandle>*   htelekinesisPickRef;       // 18
    BSTCachedCalculation<ConditionC>*     hasDialoguePickRef;   // 20
    BSTCachedCalculation<ActivateHandle>* hdialoguePickRef;     // 28

    ObjectRefHandle HUDRolloverModel_lambda_f68d4242_operator_call() const;
};

// src: PC_PDB_2019 0x140ab8f30
ObjectRefHandle RolloverRefLambda::HUDRolloverModel_lambda_f68d4242_operator_call() const
{
    ObjectRefHandle hResult;
    if ((*hasPlayerActivatePickRef)())
        hResult = (*hplayerActivatePickRef)();
    else if ((*hasTelekinesisPickRef)())
        hResult = (*htelekinesisPickRef)();
    else if ((*hasDialoguePickRef)())
        hResult = (*hdialoguePickRef)();
    return hResult;
}
}   // namespace ns_HUDRolloverModel_lambda_f68d4242_operator_call

// @f4 0x140ab9040  game/interface/hud/HUDRolloverModel.cpp:245
namespace ns_HUDRolloverModel_lambda_d0d58322_operator_call {
class CopySource;
struct CopyResult;

void HUDRolloverModel_lambda_f68d4242_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* getNextPickRef;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDRolloverModel_lambda_d0d58322_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDRolloverModel_lambda_f68d4242_operator_call(holder->getNextPickRef, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_d0d58322_operator_call

// @f4 0x140ab9070  game/interface/hud/HUDRolloverModel.cpp:246
namespace ns_HUDRolloverModel_lambda_074410dc_operator_call {
struct Reference;

struct Handle { uint32_t value; };
struct Source { int pad; };
void HUDRolloverModel_lambda_f68d4242_operator_call(Source* source, Handle* result);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const Handle* handle, Reference** reference);
struct HandleCache
{
    Handle AlignedBuffer;
    bool hasValue;
    Source* Functor;
};
struct HandleOwner
{
    HandleCache* activatePickRefHandle;
    Reference** HUDRolloverModel_lambda_074410dc_operator_call(Reference** out);
};
Reference** HandleOwner::HUDRolloverModel_lambda_074410dc_operator_call(Reference** out)
{
    HandleCache* c = activatePickRefHandle;
    if (!c->hasValue)
    {
        Handle value;
        HUDRolloverModel_lambda_f68d4242_operator_call(c->Functor, &value);
        Handle* h = &c->AlignedBuffer;
        if (c->hasValue)
            *h = value;
        else
        {
            *h = value;
            c->hasValue = true;
        }
    }
    *out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&c->AlignedBuffer, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_074410dc_operator_call

// @f4 0x140ab90e0  game/interface/hud/HUDRolloverModel.cpp:248
namespace ns_HUDRolloverModel_lambda_d824e8ea_operator_call {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 spPickRef;
};

struct Result0
{
	unsigned __int64 u0;
};

Result0* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);
void BGSObjectInstance_ctor_TESForm(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 HUDRolloverModel_lambda_d824e8ea_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	Result0* r0 = BSTCachedCalculation_lambda_074410dc_operator_call(apThis->spPickRef);
	BGSObjectInstance_ctor_TESForm(auiArg1, r0->u0, 0);
	return auiArg1;
}
}   // namespace ns_HUDRolloverModel_lambda_d824e8ea_operator_call

// @f4 0x140ab9110  game/interface/hud/HUDRolloverModel.cpp:252
namespace ns_HUDRolloverModel_lambda_f2190dfd_operator_call {
class TaskManager;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;  // the manager

// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name. The evaluator at +0x58 of the manager (vtable slot 1 gives a value for a subject).
class Actor {
public:
    virtual void V00();
    virtual float GetActorValue(void* subject);  // 08
};

// src: reasoned name. The view of the manager used here.
struct TaskManagerEvaluatorView {
    char unk00[0x58];
    Actor evaluator;  // 58
};

// src: reasoned name (one of a pair of copies). Whether the manager's evaluator gives a positive value for the
// source's record field.
bool HUDRolloverModel_lambda_f2190dfd_operator_call(void* source)
{
    TaskManagerEvaluatorView* manager = (TaskManagerEvaluatorView*)pPlayer;
    void* field = BSTSingletonImplicit_ActorValue_QInstance(source)->field;
    return manager->evaluator.GetActorValue(field) > 0.0f;
}
}   // namespace ns_HUDRolloverModel_lambda_f2190dfd_operator_call

// @f4 0x140ab9150  game/interface/hud/HUDRolloverModel.cpp:252
namespace ns_HUDRolloverModel_lambda_f2190dfd_helper_func_cdecl {
class TaskManager;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;  // the manager

// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name. The evaluator at +0x58 of the manager (vtable slot 1 gives a value for a subject).
class Actor {
public:
    virtual void V00();
    virtual float GetActorValue(void* subject);  // 08
};

// src: reasoned name. The view of the manager used here.
struct TaskManagerEvaluatorView {
    char unk00[0x58];
    Actor evaluator;  // 58
};

// src: reasoned name (one of a pair of copies). Whether the manager's evaluator gives a positive value for the
// source's record field.
bool HUDRolloverModel_lambda_f2190dfd_helper_func_cdecl(void* source)
{
    TaskManagerEvaluatorView* manager = (TaskManagerEvaluatorView*)pPlayer;
    void* field = BSTSingletonImplicit_ActorValue_QInstance(source)->field;
    return manager->evaluator.GetActorValue(field) > 0.0f;
}
}   // namespace ns_HUDRolloverModel_lambda_f2190dfd_helper_func_cdecl

// @f4 0x140ab91c0  game/interface/hud/HUDRolloverModel.cpp:253
namespace ns_HUDRolloverModel_lambda_b33565bc_operator_call {
// HUDRolloverModel.cpp: a [&] lambda over four cached calculations.

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct BSPointerHandle_TESObjectREFR
{
    uint32_t iBits;

    BSPointerHandle_TESObjectREFR() {}
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& arRhs) : iBits(arRhs.iBits) {}
    BSPointerHandle_TESObjectREFR& operator=(const BSPointerHandle_TESObjectREFR& arRhs) { iBits = arRhs.iBits; return *this; }

    bool operator==(const BSPointerHandle_TESObjectREFR& arRhs) const { return iBits == arRhs.iBits; }
};

class NiAVObject;
struct ViewCasterData
{
    BSPointerHandle_TESObjectREFR hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    BSPointerHandle_TESObjectREFR hTarget;     // 08
    uint32_t        uiUnk0C;     // 0C
    NiAVObject*           pUnk10;      // 10
    NiAVObject*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool HUDRolloverModel_lambda_a39b6857_operator_call(const void* apCalculation);
struct RolloverRefLambda
{
    BSPointerHandle_TESObjectREFR HUDRolloverModel_lambda_f68d4242_operator_call() const;
};
const bool& BSTCachedCalculation_lambda_f2190dfd_operator_call(void* apCachedCalculation);

struct ShowCalculation
{
    typedef bool result_type;
    void* viewCasterEvent;
    bool operator()() const { return HUDRolloverModel_lambda_a39b6857_operator_call(this); }
};

struct RolloverRefCalculation
{
    typedef BSPointerHandle_TESObjectREFR result_type;
    const RolloverRefLambda* pLambda;
    BSPointerHandle_TESObjectREFR operator()() const { return pLambda->HUDRolloverModel_lambda_f68d4242_operator_call(); }
};

struct ViewCasterTargetCalculation
{
    typedef BSPointerHandle_TESObjectREFR result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const BSPointerHandle_TESObjectREFR& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct Closure
{
    BSTCachedCalculation<ShowCalculation>*             hasTelekinesisPickRef;        // 00
    BSTCachedCalculation<RolloverRefCalculation>*      activatePickRefHandle; // 08
    BSTCachedCalculation<ViewCasterTargetCalculation>* htelekinesisPickRef;  // 10
    void*                                              playerDoingTelekinesis;   // 18
};

// src: PC_PDB_2019 0x140ab91c0
bool HUDRolloverModel_lambda_b33565bc_operator_call(const Closure* apClosure)
{
    return (*apClosure->hasTelekinesisPickRef)() && (*apClosure->activatePickRefHandle)() == (*apClosure->htelekinesisPickRef)() && BSTCachedCalculation_lambda_f2190dfd_operator_call(apClosure->playerDoingTelekinesis);
}
}   // namespace ns_HUDRolloverModel_lambda_b33565bc_operator_call

// @f4 0x140ab92a0  game/interface/hud/HUDRolloverModel.cpp:254
namespace ns_HUDRolloverModel_lambda_4fb85a08_operator_call {
struct Object2
{
    uint8_t AlignedBuffer;
    uint8_t hasValue;
    uint8_t pad2[0x6];
    void* Functor_viewCasterEvent;
};

struct ViewCasterData
{
    uint32_t hActivatePickRef;
    uint32_t hMagnetismRef;
    uint32_t hTelekinesisPickRef;
    uint32_t hDialoguePickRef;
};

struct Cache
{
    uint32_t AlignedBuffer;
    uint8_t hasValue;
    uint8_t pad5[0x3];
    void* Functor;
};

struct Object
{
    Object2* hasDialoguePickRef;
    Cache* activatePickRefHandle;
    Cache* hdialoguePickRef;
};

struct Scratch
{
    volatile uint32_t value;
};

unsigned char HUDRolloverModel_lambda_51191e85_operator_call(void*);
ViewCasterData* BSTCachedCalculation_lambda_e27444fe_operator_call(void*);
void* HUDRolloverModel_lambda_f68d4242_operator_call(void*, void*);

bool HUDRolloverModel_lambda_4fb85a08_operator_call(Object* apArg1)
{
    Object2* condition = apArg1->hasDialoguePickRef;
    if (condition->hasValue == 0)
    {
        condition->AlignedBuffer = HUDRolloverModel_lambda_51191e85_operator_call((uint8_t*)condition + 8);
        if (condition->hasValue == 0)
        {
            condition->hasValue = 1;
        }
    }

    if (condition->AlignedBuffer != 0)
    {
        Cache* viewCasterData = apArg1->hdialoguePickRef;
        if (viewCasterData->hasValue == 0)
        {
            ViewCasterData* result = BSTCachedCalculation_lambda_e27444fe_operator_call(viewCasterData->Functor);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            viewCasterData->AlignedBuffer = result->hDialoguePickRef;
            if (viewCasterData->hasValue == 0)
            {
                viewCasterData->hasValue = 1;
            }
        }

        Cache* otherData = apArg1->activatePickRefHandle;
        if (otherData->hasValue == 0)
        {
            Scratch scratch;
            HUDRolloverModel_lambda_f68d4242_operator_call(otherData->Functor, const_cast<uint32_t*>(&scratch.value));
            otherData->AlignedBuffer = scratch.value;
            if (otherData->hasValue == 0)
            {
                otherData->hasValue = 1;
            }
        }

        if (otherData->AlignedBuffer == viewCasterData->AlignedBuffer)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_4fb85a08_operator_call

// @f4 0x140ab9370  game/interface/hud/HUDRolloverModel.cpp:255
namespace ns_HUDRolloverModel_lambda_3aaf97cb_operator_call {
struct Object;
struct Object2;
struct Object3;
struct BSPointerHandleSmartPointer;
struct Object5;
struct Object6;

struct Object
{
    Object2* buildABotEnabled;
    Object3* hasBuildABotPickRef;
    Object6* activatePickRefHandle;
    Object5* hbuildABotPickRef;
};

struct Object2
{
    unsigned char AlignedBuffer;
    unsigned char hasValue;
};

struct Object3
{
    unsigned char AlignedBuffer;
    unsigned char hasValue;
    uint8_t pad2[0x6];
    void* Functor;
};

struct BSPointerHandleSmartPointer
{
    void* m_pObject;
};

struct Object5
{
    int AlignedBuffer;
    unsigned char hasValue;
};

struct Object6
{
    int AlignedBuffer;
    unsigned char hasValue;
    uint8_t pad5[0x3];
    void* Functor;
};

struct BSPointerHandle_TESObjectREFR
{
    volatile int iBits;
};

unsigned char BuildABot_QEnabled(Object*);
void* BuildABot_QBuildRobot(void*);
void* HUDRolloverModel_lambda_f68d4242_operator_call(void*, void*);
BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_eb92ed9c_operator_call(void*);

bool HUDRolloverModel_lambda_3aaf97cb_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->buildABotEnabled;
    if (apArg1->buildABotEnabled->hasValue == 0)
    {
        Object2* value = apArg1->buildABotEnabled;
        unsigned char result = BuildABot_QEnabled(apArg1);
        value->AlignedBuffer = result;
        if (value->hasValue == 0)
        {
            value->hasValue = 1;
        }
        value3 = value;
    }
    void* value15 = value3;
    if (value3->AlignedBuffer != 0)
    {
        Object3* value7 = apArg1->hasBuildABotPickRef;
        if (apArg1->hasBuildABotPickRef->hasValue == 0)
        {
            Object3* value4 = apArg1->hasBuildABotPickRef;
            BSPointerHandleSmartPointer* result2 = BSTCachedCalculation_lambda_eb92ed9c_operator_call(apArg1->hasBuildABotPickRef->Functor);
            value4->AlignedBuffer = (result2->m_pObject != 0);
            if (value4->hasValue == 0)
            {
                value4->hasValue = 1;
            }
            value7 = value4;
        }
        void* value14 = value7;
        if (value7->AlignedBuffer != 0)
        {
            Object5* value10 = apArg1->hbuildABotPickRef;
            if (apArg1->hbuildABotPickRef->hasValue == 0)
            {
                Object5* value8 = apArg1->hbuildABotPickRef;
                BSPointerHandle_TESObjectREFR robotHandle;
                BuildABot_QBuildRobot(&robotHandle);
                int robotValue = robotHandle.iBits;
                (&value8->AlignedBuffer)[0] = robotValue;
                if (value8->hasValue == 0)
                {
                    (&value8->hasValue)[0] = 1;
                }
                value10 = value8;
            }
            Object6* value13 = apArg1->activatePickRefHandle;
            if (apArg1->activatePickRefHandle->hasValue == 0)
            {
                Object6* value11 = apArg1->activatePickRefHandle;
                BSPointerHandle_TESObjectREFR componentHandle;
                HUDRolloverModel_lambda_f68d4242_operator_call(apArg1->activatePickRefHandle->Functor, &componentHandle);
                int componentValue = componentHandle.iBits;
                (&value11->AlignedBuffer)[0] = componentValue;
                if (value11->hasValue == 0)
                {
                    (&value11->hasValue)[0] = 1;
                }
                value13 = value11;
            }
            if (value13->AlignedBuffer == value10->AlignedBuffer)
            {
                return true;
            }
            value14 = value13;
        }
        value15 = value14;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_3aaf97cb_operator_call

// @f4 0x140ab9470  game/interface/hud/HUDRolloverModel.cpp:257
namespace ns_HUDRolloverModel_lambda_f4087031_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* telekinesisUsed;
	Type2_8* dialogueRefUsed;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char HUDRolloverModel_lambda_b33565bc_operator_call(void*);
unsigned char HUDRolloverModel_lambda_4fb85a08_operator_call(void*);

unsigned char HUDRolloverModel_lambda_f4087031_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->telekinesisUsed;
	if (!v0->hasValue)
	{
	unsigned char r0 = HUDRolloverModel_lambda_b33565bc_operator_call(&v0->k8);
	v0->AlignedBuffer = (unsigned char)r0;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	if (!v0->AlignedBuffer)
	{
	Type2_8* v1 = apThis->dialogueRefUsed;
	if (!v1->hasValue)
	{
	unsigned char r1 = HUDRolloverModel_lambda_4fb85a08_operator_call(&apThis->dialogueRefUsed->k8);
	v1->AlignedBuffer = (unsigned char)r1;
	if (!v1->hasValue)
	{
	v1->hasValue = 1;
	}
	}
	if (!v1->AlignedBuffer)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_HUDRolloverModel_lambda_f4087031_operator_call

// @f4 0x140ab9500  game/interface/hud/HUDRolloverModel.cpp:259
namespace ns_HUDRolloverModel_lambda_1ee20242_operator_call {
class ChainKey;
class BSPointerHandleSmartPointer;
class ChainTarget;

BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_074410dc_operator_call(ChainKey* key);    // finds the link for the key
void* GetAsActor_TESForm(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* spPickRef;  // 00
};

// src: reasoned name. A link whose first field is its target.
class BSPointerHandleSmartPointer {
public:
    ChainTarget* m_pObject;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* HUDRolloverModel_lambda_1ee20242_operator_call(const ChainHolder* holder)
{
    return GetAsActor_TESForm(BSTCachedCalculation_lambda_074410dc_operator_call(holder->spPickRef)->m_pObject);
}
}   // namespace ns_HUDRolloverModel_lambda_1ee20242_operator_call

// @f4 0x140ab9530  game/interface/hud/HUDRolloverModel.cpp:260
namespace ns_HUDRolloverModel_lambda_f1836b7b_operator_call {
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDRolloverModel_lambda_f1836b7b_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return GetCached(cache) != 0;
}
}   // namespace ns_HUDRolloverModel_lambda_f1836b7b_operator_call

// @f4 0x140ab9610  game/interface/hud/HUDRolloverModel.cpp:263
namespace ns_HUDRolloverModel_lambda_33556d3a_operator_call {
extern "C" void* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* self);
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);
extern "C" void* GetAsActor_TESForm(void* self);
extern "C" bool Actor_IsInCombatWithActor(void* self, void* arg);
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;

struct Cls {
    void* pickRefIsActor;
    uint8_t unk08[8];
};

struct Cls_b {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

extern "C" bool HUDRolloverModel_lambda_33556d3a_operator_call(Cls* self)
{
    void* rax = BSTCachedCalculation_lambda_f1836b7b_operator_call(self->pickRefIsActor);
    if (*reinterpret_cast<uint8_t*>(rax) != 0) {
        Cls_b* rbx = reinterpret_cast<Cls_b*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8));
        void* rdi = pPlayer;
        if (rbx->unk08 == 0) {
            void* r = BSTCachedCalculation_lambda_074410dc_operator_call(rbx->unk10);
            void* v = GetAsActor_TESForm(*reinterpret_cast<void**>(r));
            rbx->unk00 = v;
            if (rbx->unk08 == 0) {
                rbx->unk08 = 1;
            }
        }
        bool al = Actor_IsInCombatWithActor(rbx->unk00, rdi);
        if (al) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_33556d3a_operator_call

// @f4 0x140ab9790  game/interface/hud/HUDRolloverModel.cpp:267
namespace ns_HUDRolloverModel_lambda_9ea4cd3c_operator_call {
class LookupKey;

// src: reasoned name. An object whose virtual at slot 0x31 (+0x188) is called.
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();  // slot 0x31
};

// src: reasoned name. What the lookup returns: a pointer to the object.
struct BSPointerHandleSmartPointer {
    TESObjectREFR* m_pObject;
};

BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_074410dc_operator_call(LookupKey* key);  // finds the object for the key

// src: reasoned name. Holds a lookup key.
struct LookupHolder {
    LookupKey* spPickRef;  // 00
};

// src: reasoned name (one instance of a forwarding template). Calls slot 0x31 of the held key's object.
void HUDRolloverModel_lambda_9ea4cd3c_operator_call(const LookupHolder* holder)
{
    BSTCachedCalculation_lambda_074410dc_operator_call(holder->spPickRef)->m_pObject->IsWater();
}
}   // namespace ns_HUDRolloverModel_lambda_9ea4cd3c_operator_call

// @f4 0x140ab9820  game/interface/hud/HUDRolloverModel.cpp:270
namespace ns_HUDRolloverModel_lambda_13823755_operator_call {
extern uint64_t GetAsActor_TESForm(uint64_t);
extern uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);

bool HUDRolloverModel_lambda_13823755_operator_call(int64_t *self)
{
  uint64_t *value1;
  int64_t tESForm;

  self = (int64_t *)*self;
  if ((char)self[1] == '\0') {
    value1 = (uint64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(self[2]));
    tESForm = GetAsActor_TESForm((uint64_t)(*value1));
    *self = tESForm;
    if ((char)self[1] == '\0') {
      *(uint8_t *)(self + 1) = 1;
    }
  }
  return ((*(uint32_t *)(*self + 0x43c) >> 1) & 1) ? true : false;
}
}   // namespace ns_HUDRolloverModel_lambda_13823755_operator_call

// @f4 0x140ab9880  game/interface/hud/HUDRolloverModel.cpp:271
namespace ns_HUDRolloverModel_lambda_8d2ff190_operator_call {
extern uint64_t GetAsActor_TESForm(uint64_t);
extern uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);

class TESNPC;
struct Actor {
  TESNPC* GetNPC() const;
};

struct Holder {
  Actor* value;
  bool hasValue;
  void* Functor;
};

bool HUDRolloverModel_lambda_8d2ff190_operator_call(Holder** self)
{
  Holder* holder = *self;
  if (!holder->hasValue) {
    uint64_t* result = (uint64_t*)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)holder->Functor);
    Actor* actor = (Actor*)GetAsActor_TESForm((uint64_t)*result);
    holder->value = actor;
    if (!holder->hasValue)
      holder->hasValue = true;
  }
  TESNPC* npc = holder->value->GetNPC();
  uint32_t flags = *(uint32_t*)((char*)npc + 0x70);
  return ((flags >> 0x17) & 1) ? true : false;
}
}   // namespace ns_HUDRolloverModel_lambda_8d2ff190_operator_call

// @f4 0x140ab98e0  game/interface/hud/HUDRolloverModel.cpp:272
namespace ns_HUDRolloverModel_lambda_21324943_operator_call {
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct PointerView_300 {
    char unk[0x300];
    void* pointer;  // 300
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDRolloverModel_lambda_21324943_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<PointerView_300*>(GetCached(cache))->pointer != 0;
}
}   // namespace ns_HUDRolloverModel_lambda_21324943_operator_call

// @f4 0x140ab9940  game/interface/hud/HUDRolloverModel.cpp:273
namespace ns_HUDRolloverModel_lambda_7fab286b_operator_call {
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDRolloverModel_lambda_7fab286b_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xc0000;
}
}   // namespace ns_HUDRolloverModel_lambda_7fab286b_operator_call

// @f4 0x140ab99b0  game/interface/hud/HUDRolloverModel.cpp:274
namespace ns_HUDRolloverModel_lambda_cdaa485b_operator_call {
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDRolloverModel_lambda_cdaa485b_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0;
}
}   // namespace ns_HUDRolloverModel_lambda_cdaa485b_operator_call

// @f4 0x140ab9b10  game/interface/hud/HUDRolloverModel.cpp:278
namespace ns_HUDRolloverModel_lambda_b156a8d1_operator_call {
class TaskLookupKey;
class TaskLookupValue;
class TaskManager;

extern TaskManager* pPlayer;  // the manager the call goes to

TaskLookupValue** BSTCachedCalculation_lambda_074410dc_operator_call(TaskLookupKey* key);  // the slot for the key
void PlayerCharacter_CanActivateAtADistance(TaskManager* manager, TaskLookupValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Looks the held key up and passes what its slot
// holds to 0x140eba720 on the manager.
void HUDRolloverModel_lambda_b156a8d1_operator_call(TaskLookupKey** holder)
{
    PlayerCharacter_CanActivateAtADistance(pPlayer, *BSTCachedCalculation_lambda_074410dc_operator_call(*holder));
}
}   // namespace ns_HUDRolloverModel_lambda_b156a8d1_operator_call

// @f4 0x140ab9bb0  game/interface/hud/HUDRolloverModel.cpp:281
namespace ns_HUDRolloverModel_lambda_33a57347_operator_call {
struct Object;
struct Result0;
struct Type2_8;
struct Result1;
struct Type4_10;

struct Object
{
	unsigned __int64 pickRefIsActor;
	Type2_8* pickRefActor;
	Type4_10* pactorDoingPlayerCommand;
};

struct Result0
{
	unsigned char u0;
};

struct Type2_8
{
	unsigned __int64 AlignedBuffer;
	unsigned char hasValue;
	char pad09[0x7];
	unsigned __int64 Functor;
};

struct Result1
{
	unsigned __int64 u0;
};

struct Type4_10
{
	unsigned __int64 AlignedBuffer;
	unsigned char hasValue;
};

extern unsigned __int64 pPlayer;
Result0* BSTCachedCalculation_lambda_f1836b7b_operator_call(unsigned __int64);
Result1* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);
unsigned __int64 GetAsActor_TESForm(unsigned __int64);
unsigned __int64 PlayerCharacter_GetActorDoingPlayerCommand(unsigned __int64);

unsigned char HUDRolloverModel_lambda_33a57347_operator_call(Object* apThis)
{
	Result0* r0 = BSTCachedCalculation_lambda_f1836b7b_operator_call(apThis->pickRefIsActor);
	if (r0->u0)
	{
	Type2_8* v0 = apThis->pickRefActor;
	if (!v0->hasValue)
	{
	Result1* u102 = BSTCachedCalculation_lambda_074410dc_operator_call(apThis->pickRefActor->Functor);
	unsigned __int64 r2 = GetAsActor_TESForm(u102->u0);
	v0->AlignedBuffer = r2;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	Type4_10* p102 = apThis->pactorDoingPlayerCommand;
	if (!p102->hasValue)
	{
	unsigned __int64 actorDoingPlayerCommand = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
	p102->AlignedBuffer = actorDoingPlayerCommand;
	if (!p102->hasValue)
	{
	p102->hasValue = 1;
	}
	}
	unsigned __int64 v2 = p102->AlignedBuffer;
	if (v0->AlignedBuffer == v2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_33a57347_operator_call

// @f4 0x140ab9c60  game/interface/hud/HUDRolloverModel.cpp:283
namespace ns_HUDRolloverModel_lambda_6a9bf61a_operator_call {
extern "C" void* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* self);
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);
extern "C" void* GetAsActor_TESForm(void* self);
extern "C" bool Actor_GetCanDoFavor(void* self, uint32_t flags);

struct Cls {
    void* pickRefIsActor;
    uint8_t unk08[8];
};

struct Cls_b {
    void* unk00;
    uint8_t hasValue;
    uint8_t unk09[7];
    void* Functor;
};

extern "C" bool HUDRolloverModel_lambda_6a9bf61a_operator_call(Cls* self)
{
    void* p = BSTCachedCalculation_lambda_f1836b7b_operator_call(self->pickRefIsActor);
    if (*reinterpret_cast<uint8_t*>(p) != 0) {
        Cls_b* b = *reinterpret_cast<Cls_b**>(reinterpret_cast<uint8_t*>(self) + 8);
        if (b->hasValue == 0) {
            void* q = BSTCachedCalculation_lambda_074410dc_operator_call(b->Functor);
            void* r = GetAsActor_TESForm(*reinterpret_cast<void**>(q));
            b->unk00 = r;
            if (b->hasValue == 0) {
                b->hasValue = 1;
            }
        }
        if (Actor_GetCanDoFavor(b->unk00, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_6a9bf61a_operator_call

// @f4 0x140ab9ce0  game/interface/hud/HUDRolloverModel.cpp:284
namespace ns_HUDRolloverModel_lambda_634c9550_operator_call {
extern "C" void* PlayerCharacter_GetActorDoingPlayerCommand(void* self);
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;

struct HUDRolloverModel_lambda_634c9550_operator_call_Inner {
    void* unk00;
    uint8_t hasValue;
};

struct HUDRolloverModel_lambda_634c9550_operator_call_Outer {
    HUDRolloverModel_lambda_634c9550_operator_call_Inner* pactorDoingPlayerCommand;
};

extern "C" bool HUDRolloverModel_lambda_634c9550_operator_call(HUDRolloverModel_lambda_634c9550_operator_call_Outer* self)
{
    HUDRolloverModel_lambda_634c9550_operator_call_Inner* inner = self->pactorDoingPlayerCommand;
    if (inner->hasValue == 0) {
        void* result = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
        inner->unk00 = result;
        if (inner->hasValue == 0) {
            inner->hasValue = 1;
        }
    }
    void* obj = inner->unk00;
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x130);
    return (flags & 0x1E0000U) == 0xE0000U;
}
}   // namespace ns_HUDRolloverModel_lambda_634c9550_operator_call

// @f4 0x140ab9d40  game/interface/hud/HUDRolloverModel.cpp:285
namespace ns_HUDRolloverModel_lambda_ccbb3670_operator_call {
struct Actor
{
    char pad00[0x43c];
    uint32_t uiFlags;     // 0x43c

    bool IsX() const { return (uiFlags >> 9) & 1; }
};

struct LazyPtr
{
    Actor* value;  // 0x00
    bool hasValue;                 // 0x08
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer;
Actor* PlayerCharacter_GetActorDoingPlayerCommand(void* arg) throw();

bool HUDRolloverModel_lambda_ccbb3670_operator_call(LazyPtr** self)
{
    LazyPtr* lazy = *self;
    if (!lazy->hasValue)
    {
        Actor* v = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
        lazy->value = v;
        if (!lazy->hasValue)
            lazy->hasValue = true;
    }
    uint32_t f = lazy->value->uiFlags; return (f >> 9) & 1 ? true : false;
}
}   // namespace ns_HUDRolloverModel_lambda_ccbb3670_operator_call

// @f4 0x140ab9db0  game/interface/hud/HUDRolloverModel.cpp:286
namespace ns_HUDRolloverModel_lambda_cbd5779d_operator_call {
// An optional value.
template <class T>
struct Optional {
    Optional& operator=(const T& other) {
        value = other;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct ProcessLists;
struct PlayerCharacter;
extern ProcessLists* pPlayer;
PlayerCharacter* PlayerCharacter_GetActorDoingPlayerCommand(ProcessLists* lists);

struct LazyPlayer {
    PlayerCharacter* Get() {
        if (!cached.hasValue) {
            cached = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
        }
        return cached.value;
    }

    Optional<PlayerCharacter*> cached;
};

struct ConditionA;
struct ConditionB;
bool* BSTCachedCalculation_lambda_634c9550_operator_call(ConditionA* condition);
bool* BSTCachedCalculation_lambda_ccbb3670_operator_call(ConditionB* condition);

struct PlayerCheck {
    bool HUDRolloverModel_lambda_cbd5779d_operator_call();

    LazyPlayer* pactorDoingPlayerCommand;
    ConditionA* commandedActorIsEssentialDown;
    ConditionB* commandedActorCanEssentialDownSpeak;
};

// True when there is a player and either the first condition is off or the second is on.
bool PlayerCheck::HUDRolloverModel_lambda_cbd5779d_operator_call() {
    if (pactorDoingPlayerCommand->Get()) {
        if (!*BSTCachedCalculation_lambda_634c9550_operator_call(commandedActorIsEssentialDown) || *BSTCachedCalculation_lambda_ccbb3670_operator_call(commandedActorCanEssentialDownSpeak)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_cbd5779d_operator_call

// @f4 0x140ab9e40  game/interface/hud/HUDRolloverModel.cpp:287
namespace ns_HUDRolloverModel_lambda_61e1e618_operator_call {
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;
extern "C" void* PlayerCharacter_GetActorDoingPlayerCommand(void* arg);
extern "C" void TESObjectREFR_GetDisplayFullName(void* arg);

struct HUDRolloverModel_lambda_61e1e618_operator_call_Struct {
    void* unk00;
    uint8_t hasValue;
};

extern "C" void HUDRolloverModel_lambda_61e1e618_operator_call(HUDRolloverModel_lambda_61e1e618_operator_call_Struct** self)
{
    HUDRolloverModel_lambda_61e1e618_operator_call_Struct* obj = *self;
    if (obj->hasValue == 0) {
        void* result = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
        obj->unk00 = result;
        if (obj->hasValue == 0) {
            obj->hasValue = 1;
        }
    }
    TESObjectREFR_GetDisplayFullName(obj->unk00);
}
}   // namespace ns_HUDRolloverModel_lambda_61e1e618_operator_call

// @f4 0x140ab9ea0  game/interface/hud/HUDRolloverModel.cpp:288
namespace ns_HUDRolloverModel_lambda_b74c8fcc_operator_call {
struct Object;
struct Type1_0;
struct BSPointerHandleSmartPointer;
class TESObjectREFR;
struct Type4_8;

struct Object
{
	Type1_0* pickRefIsWater;
	Type4_8* hasActorDoingPlayerCommand;
};

struct Type1_0
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	unsigned __int64 Functor;
};

struct BSPointerHandleSmartPointer
{
	TESObjectREFR* m_pObject;
};

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual unsigned char IsWater();
};

struct Member8_Type4_8
{
	char data[0x8];
};

struct Type4_8
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type4_8 k8;
};

BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);
unsigned char HUDRolloverModel_lambda_cbd5779d_operator_call(void*);

unsigned char HUDRolloverModel_lambda_b74c8fcc_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->pickRefIsWater;
	if (!v0->hasValue)
	{
	BSPointerHandleSmartPointer* r0 = BSTCachedCalculation_lambda_074410dc_operator_call(v0->Functor);
	unsigned char r1 = r0->m_pObject->IsWater();
	v0->AlignedBuffer = (unsigned char)r1;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	if (v0->AlignedBuffer)
	{
	Type4_8* v1 = apThis->hasActorDoingPlayerCommand;
	if (!v1->hasValue)
	{
	unsigned char r2 = HUDRolloverModel_lambda_cbd5779d_operator_call(&apThis->hasActorDoingPlayerCommand->k8);
	v1->AlignedBuffer = (unsigned char)r2;
	if (!v1->hasValue)
	{
	v1->hasValue = 1;
	}
	}
	if (!v1->AlignedBuffer)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_b74c8fcc_operator_call

// @f4 0x140ab9f30  game/interface/hud/HUDRolloverModel.cpp:290
void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(uint64_t, uint64_t);
void BSTOptional_SetValue(uint64_t, uint64_t);

uint8_t HUDRolloverModel_lambda_46d9b811_operator_call(int64_t *self)

{

  int64_t value1;

  uint8_t value2 [80];

  value1 = *self;

  if (*(char *)(value1 + 0x48) == '\0') {

    BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData((uint64_t)(*(int64_t *)(value1 + 0x50) + 0x3b0),(uint64_t)(value2));

    BSTOptional_SetValue((uint64_t)(value1),(uint64_t)(value2));

  }

  if (*(char *)(value1 + 0x38) != '\0') {

    value1 = *self;

    if (*(char *)(value1 + 0x48) == '\0') {

      BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData((uint64_t)(*(int64_t *)(value1 + 0x50) + 0x3b0),(uint64_t)(value2));

      BSTOptional_SetValue((uint64_t)(value1),(uint64_t)(value2));

    }

    if (*(char *)(value1 + 0x28) != '\0') {

      return 1;

    }

  }

  return 0;

}

// @f4 0x140ab9fe0  game/interface/hud/HUDRolloverModel.cpp:291
namespace ns_HUDRolloverModel_lambda_9bcf67cd_operator_call {
// Block whose word at 0x10 carries the flag in bit 23.
struct TESObjectREFR
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t iFormFlags;  // 0x10
};

TESObjectREFR** BSTCachedCalculation_lambda_074410dc_operator_call(void* object);

// Tells whether the flag of the state found through the object's key is set.
bool HUDRolloverModel_lambda_9bcf67cd_operator_call(void** object)
{
    TESObjectREFR* block = *BSTCachedCalculation_lambda_074410dc_operator_call(*object);
    if ((block->iFormFlags >> 0x17) & 1)
        return true;
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_9bcf67cd_operator_call

// @f4 0x140aba120  game/interface/hud/HUDRolloverModel.cpp:294
namespace ns_HUDRolloverModel_lambda_803b1499_operator_call {
struct TESObjectREFR;

// Extra data flag that hides the activation prompt.
enum ExtraFlag // src: PDB 1.10.155
{
    EXTRA_FLAG_BLOCK_ACTIVATE_TEXT = 8
};

// Cached value of a calculation over a reference pointer.
struct BSPointerHandleSmartPointer // src: PDB 1.10.155 (NiPointer<TESObjectREFR>)
{
    TESObjectREFR *m_pObject; // 0x00
};

struct TESObjectREFR // src: CommonLibF4
{
    unsigned char m_pad000[0x100];
    ExtraDataList *spExtraList; // 0x100 (BSTSmartPointer<ExtraDataList>)
};

// Functor of the inner boolean calculation.
struct BoolFunctor // src: PDB 1.10.155
{
    void *pkeyword;  // 0x00
    void *spPickRef; // 0x08
};

// Boolean calculation result with a lazy value.
struct BoolCalculation // src: PDB 1.10.155 (BSTCachedCalculation)
{
    bool AlignedBuffer;    // 0x00
    bool hasValue; // 0x01
    unsigned char m_pad002[6];
    BoolFunctor Functor; // 0x08
};

// The cached-calculation functor this operator() belongs to.
struct OuterFunctor // src: PDB 1.10.155
{
    void *spPickRef;             // 0x00
    BoolCalculation *keywordCheck; // 0x08
};

extern BSPointerHandleSmartPointer *BSTCachedCalculation_lambda_074410dc_operator_call(void *calculation);
extern bool ExtraDataList_GetExtraFlag(ExtraDataList *extraData, ExtraFlag flag);
extern bool HUDRolloverModel_lambda_3e3c1b40_operator_call(BoolFunctor *functor);

// src: PDB 1.10.155 <lambda_803b14990a23ca92a2a5bba6fa0715c5>::operator()
bool HUDRolloverModel_lambda_803b1499_operator_call(OuterFunctor *self)
{
    ExtraDataList *extraList = BSTCachedCalculation_lambda_074410dc_operator_call(self->spPickRef)->m_pObject->spExtraList;
    if ( !ExtraDataList_GetExtraFlag(extraList, EXTRA_FLAG_BLOCK_ACTIVATE_TEXT) )
    {
        BoolCalculation *cache = self->keywordCheck;
        if ( !cache->hasValue )
        {
            bool value = HUDRolloverModel_lambda_3e3c1b40_operator_call(&cache->Functor);
            cache->AlignedBuffer = value;
            if ( !cache->hasValue )
                cache->hasValue = true;
        }
        if ( !cache->AlignedBuffer )
            return false;
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_803b1499_operator_call

// @f4 0x140aba1b0  game/interface/hud/HUDRolloverModel.cpp:297
namespace ns_HUDRolloverModel_lambda_27307e64_operator_call {
extern "C" uint8_t* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* self);
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);
extern "C" void* GetAsActor_TESForm(void* self);

struct HUDRolloverModel_lambda_27307e64_operator_call_Inner {
    void* unk00;
    uint8_t hasValue;
    uint8_t unk09[7];
    void* Functor;
};

struct HUDRolloverModel_lambda_27307e64_operator_call_Outer {
    void* pickRefIsActor;
    HUDRolloverModel_lambda_27307e64_operator_call_Inner* pickRefActor;
};

extern "C" bool HUDRolloverModel_lambda_27307e64_operator_call(HUDRolloverModel_lambda_27307e64_operator_call_Outer* self)
{
    uint8_t* p = BSTCachedCalculation_lambda_f1836b7b_operator_call(self->pickRefIsActor);
    if (*p != 0) {
        HUDRolloverModel_lambda_27307e64_operator_call_Inner* inner = self->pickRefActor;
        if (inner->hasValue == 0) {
            void* r = BSTCachedCalculation_lambda_074410dc_operator_call(inner->Functor);
            void* v = GetAsActor_TESForm(*(void**)r);
            inner->unk00 = v;
            if (inner->hasValue == 0) {
                inner->hasValue = 1;
            }
        }
        uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner->unk00) + 0x130);
        flags &= 0x1e0000;
        if (flags == 0xe0000) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_27307e64_operator_call

// @f4 0x140aba240  game/interface/hud/HUDRolloverModel.cpp:298
namespace ns_HUDRolloverModel_lambda_54915b0c_operator_call {
// The object the cached value points at.  src: reasoned name
struct CachedValue
{
    char pad0[0x130];
    unsigned int m_uiField130;  // +0x130
};

// The lazy source the value is cached in.  src: reasoned name
struct CachedSource
{
    CachedValue* m_pValue;    // +0x00
    unsigned char hasValue;   // +0x08
    char pad09[7];            // +0x09
    void* Functor;           // +0x10
};

// The object the check runs on.  src: reasoned name
struct CheckOwner
{
    void* pickRefIsActor;        // +0x00
    CachedSource* pickRefActor;  // +0x08
};

void* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* aSelf);
void** BSTCachedCalculation_lambda_074410dc_operator_call(void* aOwner);
CachedValue* GetAsActor_TESForm(void* aItem);

// True when the owner is enabled and the cached value has the expected kind.
// src: reasoned name
bool HUDRolloverModel_lambda_54915b0c_operator_call(CheckOwner* self)
{
    if (*(unsigned char*)BSTCachedCalculation_lambda_f1836b7b_operator_call(self->pickRefIsActor) != 0)
    {
        CachedSource* source = self->pickRefActor;
        if (!source->hasValue)
        {
            source->m_pValue = GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(source->Functor));
            if (!source->hasValue)
                source->hasValue = 1;
        }
        if ((source->m_pValue->m_uiField130 & 0x1E0000) == 0x100000)
            return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_54915b0c_operator_call

// @f4 0x140aba2d0  game/interface/hud/HUDRolloverModel.cpp:299
namespace ns_HUDRolloverModel_lambda_0428deb9_operator_call {
// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* pickRefIsActor;             // 00
    HeldLazyCache* pickRefActor;   // 08
};

LazyBoolValue* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* test);  // fills the lazy test on first use
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Whether flag bit 26 is set.
inline bool HasFlag26(CachedObject* object)
{
    return (reinterpret_cast<FlagsView_2d0*>(object)->flags >> 26) & 1;
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool HUDRolloverModel_lambda_0428deb9_operator_call(LazyTestAndObject* functor)
{
    if (BSTCachedCalculation_lambda_f1836b7b_operator_call(functor->pickRefIsActor)->value && HasFlag26(GetCached(functor->pickRefActor))) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_0428deb9_operator_call

// @f4 0x140aba360  game/interface/hud/HUDRolloverModel.cpp:300
namespace ns_HUDRolloverModel_lambda_bca777f3_operator_call {
// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* pickRefIsActor;             // 00
    HeldLazyCache* pickRefActor;   // 08
};

LazyBoolValue* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* test);  // fills the lazy test on first use
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_43c {
    char unk[0x43c];
    uint32_t flags;  // 43c
};

// Whether flag bit 9 is set.
inline bool HasFlag9(CachedObject* object)
{
    return (reinterpret_cast<FlagsView_43c*>(object)->flags >> 9) & 1;
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool HUDRolloverModel_lambda_bca777f3_operator_call(LazyTestAndObject* functor)
{
    if (BSTCachedCalculation_lambda_f1836b7b_operator_call(functor->pickRefIsActor)->value && HasFlag9(GetCached(functor->pickRefActor))) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_bca777f3_operator_call

// @f4 0x140aba3f0  game/interface/hud/HUDRolloverModel.cpp:301
namespace ns_HUDRolloverModel_lambda_de2e7829_operator_call {
// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* pickRefIsActor;             // 00
    HeldLazyCache* pickRefActor;   // 08
};

LazyBoolValue* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* test);  // fills the lazy test on first use
CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

bool ActorUtils_PlayerCanCommandHealTarget(CachedObject* object);  // the further test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool HUDRolloverModel_lambda_de2e7829_operator_call(LazyTestAndObject* functor)
{
    if (BSTCachedCalculation_lambda_f1836b7b_operator_call(functor->pickRefIsActor)->value && ActorUtils_PlayerCanCommandHealTarget(GetCached(functor->pickRefActor))) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_de2e7829_operator_call

// @f4 0x140aba460  game/interface/hud/HUDRolloverModel.cpp:303
namespace ns_HUDRolloverModel_lambda_bcb0777f_operator_call {
class TaskManager;
extern TaskManager* pPlayer;  // the object the event is sent to

void BGSEntryPoint_HandleEntryPoint(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event
void* BSTCachedCalculation_lambda_d824e8ea_operator_call(void* source);  // the subject for the source

// src: reasoned name. Holds the source.
struct SubjectSourceHolder {
    void* pickRefInstance;  // 00
};

// src: reasoned name. Asks for a float about the holder's subject with event 0x4a (zero when unanswered).
float HUDRolloverModel_lambda_bcb0777f_operator_call(SubjectSourceHolder* holder)
{
    void* subject = BSTCachedCalculation_lambda_d824e8ea_operator_call(holder->pickRefInstance);
    float result = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x4a, pPlayer, subject, &result);
    return result;
}
}   // namespace ns_HUDRolloverModel_lambda_bcb0777f_operator_call

// @f4 0x140aba570  game/interface/hud/HUDRolloverModel.cpp:307
namespace ns_HUDRolloverModel_lambda_eb2c4bf4_operator_call {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 pickRefInstance;
};

struct Arg1
{
	unsigned __int64 pString;
	unsigned int u8;
};

extern unsigned __int64 pPlayer;
unsigned __int64 BSTCachedCalculation_lambda_d824e8ea_operator_call(unsigned __int64);
void BGSEntryPoint_HandleEntryPoint(unsigned int, unsigned __int64, unsigned __int64, Arg1*);

Arg1* HUDRolloverModel_lambda_eb2c4bf4_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->pickRefInstance;
	unsigned __int64 r0 = BSTCachedCalculation_lambda_d824e8ea_operator_call(v0);
	unsigned __int64 v1 = r0;
	apArg1->pString = 0;
	apArg1->u8 = 0;
	BGSEntryPoint_HandleEntryPoint(0x51, pPlayer, v1, apArg1);
	return apArg1;
}
}   // namespace ns_HUDRolloverModel_lambda_eb2c4bf4_operator_call

// @f4 0x140aba5d0  game/interface/hud/HUDRolloverModel.cpp:308
namespace ns_HUDRolloverModel_lambda_8c4b69ea_operator_call {
uint64_t BSTCachedCalculation_lambda_eb2c4bf4_operator_call(uint64_t);

uint8_t HUDRolloverModel_lambda_8c4b69ea_operator_call(uint64_t *self)

{

  char *value1;

  int64_t value2;

  value1 = (char *)*self;

  if (value1[1] == '\0') {

    value1[0] = '\x01';

    value1[1] = '\x01';

  }

  if (*value1 != '\0') {

    value2 = BSTCachedCalculation_lambda_eb2c4bf4_operator_call((uint64_t)(self[1]));

    if (*(short *)(value2 + 8) != 0) {

      return static_cast<uint8_t>(1);

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace ns_HUDRolloverModel_lambda_8c4b69ea_operator_call

// @f4 0x140aba620  game/interface/hud/HUDRolloverModel.cpp:310
namespace ns_HUDRolloverModel_lambda_9c0f91c2_operator_call {
struct Object;
struct Result0;
struct Arg1;

struct Object
{
	unsigned __int64 spPickRef;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 pString;
	unsigned int u8;
};

Result0* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);
void TESObjectREFR_GetActivateText(unsigned __int64, Arg1*);

Arg1* HUDRolloverModel_lambda_9c0f91c2_operator_call(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = BSTCachedCalculation_lambda_074410dc_operator_call(apThis->spPickRef);
	unsigned __int64 v0 = r0->u0;
	apArg1->pString = 0;
	apArg1->u8 = 0;
	TESObjectREFR_GetActivateText(v0, apArg1);
	return apArg1;
}
}   // namespace ns_HUDRolloverModel_lambda_9c0f91c2_operator_call

// @f4 0x140aba670  game/interface/hud/HUDRolloverModel.cpp:311
namespace ns_HUDRolloverModel_lambda_cb0ee611_operator_call {
class LookupKeyA670;
// src: reasoned name. What the lookup returns; its 16-bit value at +8 is tested.
struct BSStringT_char_1 {
    char unk00[8];
    uint16_t sLen;  // 08
};

BSStringT_char_1* BSTCachedCalculation_lambda_9c0f91c2_operator_call(LookupKeyA670* key);  // finds the value for the key

// src: reasoned name. Whether the held key's value is not zero.
bool HUDRolloverModel_lambda_cb0ee611_operator_call(LookupKeyA670* const* holder)
{
    return BSTCachedCalculation_lambda_9c0f91c2_operator_call(*holder)->sLen != 0;
}
}   // namespace ns_HUDRolloverModel_lambda_cb0ee611_operator_call

// @f4 0x140aba6b0  game/interface/hud/HUDRolloverModel.cpp:315
namespace ns_HUDRolloverModel_lambda_b9f595b1_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Result1;

struct Object
{
	Type1_0* pickRefIsActorDoingPlayerCommand;
	Type2_8* pickRefActor;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Type2_8
{
	unsigned __int64 AlignedBuffer;
	unsigned char hasValue;
	char pad09[0x7];
	unsigned __int64 Functor;
};

struct Result1
{
	unsigned __int64 u0;
};

unsigned char HUDRolloverModel_lambda_33a57347_operator_call(void*);
Result1* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);
unsigned __int64 GetAsActor_TESForm(unsigned __int64);
unsigned char ActorUtils_IsInRoboticsExpertCommandMode(unsigned __int64);

unsigned char HUDRolloverModel_lambda_b9f595b1_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->pickRefIsActorDoingPlayerCommand;
	if (!v0->hasValue)
	{
	unsigned char r0 = HUDRolloverModel_lambda_33a57347_operator_call(&v0->k8);
	v0->AlignedBuffer = (unsigned char)r0;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	if (v0->AlignedBuffer)
	{
	Type2_8* v1 = apThis->pickRefActor;
	if (!v1->hasValue)
	{
	Result1* u102 = BSTCachedCalculation_lambda_074410dc_operator_call(v1->Functor);
	unsigned __int64 r2 = GetAsActor_TESForm(u102->u0);
	v1->AlignedBuffer = r2;
	if (!v1->hasValue)
	{
	v1->hasValue = 1;
	}
	}
	unsigned char r3 = ActorUtils_IsInRoboticsExpertCommandMode(v1->AlignedBuffer);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_b9f595b1_operator_call

// @f4 0x140aba770  game/interface/hud/HUDRolloverModel.cpp:317
namespace ns_HUDRolloverModel_lambda_ffd5fc98_operator_call {
// src: PDB 1.10.155 0x140aba770 (function name)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by
// their offset)



// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* GetAsActor_TESForm(TESForm* apForm);

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca55d0
    bool PlayerCanCommandHealTarget(const Actor& arActor);
}

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *&AlignedBuffer; }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};


// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_074410dcc3ce31d6802da231c5da58b1;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_f1836b7b055ebbb1e533311ab360df81;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_074410dcc3ce31d6802da231c5da58b1
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    BSTCachedCalculation<class lambda_d0d58322d3b4799b11583f63f6222ee9>& activatePickRefHandle; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& BSTCachedCalculation_lambda_074410dc_operator_call();

    lambda_074410dcc3ce31d6802da231c5da58b1 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_1ee2024255ac0b03dad68359438f6a67
{
public:
    Actor* operator()() const { return GetAsActor_TESForm(spPickRef.BSTCachedCalculation_lambda_074410dc_operator_call()); }

    BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>& spPickRef; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_1ee2024255ac0b03dad68359438f6a67 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_f1836b7b055ebbb1e533311ab360df81
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81> : protected BSTOptional<bool>
{
public:
    // BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    bool& BSTCachedCalculation_lambda_f1836b7b_operator_call();

    lambda_f1836b7b055ebbb1e533311ab360df81 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_de2e78296680cee40c0ba07f7abfa906
{
public:
    bool operator()() const
    {
        return pickRefIsActor.BSTCachedCalculation_lambda_f1836b7b_operator_call() && ActorUtils::PlayerCanCommandHealTarget(*pickRefActor());
    }

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_de2e78296680cee40c0ba07f7abfa906 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9c60 (the shared map has no name at this address)
bool HUDRolloverModel_lambda_6a9bf61a_operator_call(const class lambda_6a9bf61a07403d15e32d451c0a13a74c* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_6a9bf61a07403d15e32d451c0a13a74c
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_6a9bf61a_operator_call(&Functor));
        return this->QValue();
    }

    lambda_6a9bf61a07403d15e32d451c0a13a74c Functor; // 08
};

// src: PDB 1.10.155 0x140ab9f30 (the shared map has no name at this address)
bool HUDRolloverModel_lambda_46d9b811_operator_call(const class lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_46d9b811_operator_call(&Functor));
        return this->QValue();
    }

    lambda_46d9b811a0317e3fbecbfe2986656634 Functor; // 08
};

// src: PDB 1.10.155 0x140aba6b0 (the shared map has no name at this address)
bool HUDRolloverModel_lambda_b9f595b1_operator_call(const class lambda_b9f595b149132af044412d54a73e03d1* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;                     // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_b9f595b1_operator_call(&Functor));
        return this->QValue();
    }

    lambda_b9f595b149132af044412d54a73e03d1 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9db0 (the shared map has no name at this address)
bool HUDRolloverModel_lambda_cbd5779d_operator_call(const class lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;              // 00
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;         // 08
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak; // 10
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_cbd5779d_operator_call(&Functor));
        return this->QValue();
    }

    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;             // 00
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;              // 08
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;           // 10
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;       // 18
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;       // 20
};

// src: PDB 1.10.155 0x140aba770 (the lambda's call operator)
bool lambda_ffd5fc989af2362490fe5078ce0c7b78::operator()() const
{
    return targetActorCanDoFavor() || (playerShouldActivate() ? (targetActorNeedsStimpak() || inRoboticsExpertCommandMode()) : hasActorDoingPlayerCommand());
}
}   // namespace ns_HUDRolloverModel_lambda_ffd5fc98_operator_call

// @f4 0x140aba8c0  game/interface/hud/HUDRolloverModel.cpp:318
namespace ns_HUDRolloverModel_lambda_6145f1ed_operator_call {
// addr: 0x140aba8c0
// src: public symbols, PC_PDB_2019 0x140aba8c0
// HUDRolloverModel.cpp lambda: reads the cached value under the model's lock.

struct HUDRolloverModel
{
    uint8_t pad000[0x440];
    uint32_t PlayerCurrentCommandType_EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
    uint8_t pad445[7];
    BSSpinLock PlayerCurrentCommandType_DataLock;
};

struct Lambda
{
    uint32_t HUDRolloverModel_lambda_6145f1ed_operator_call();

    HUDRolloverModel* __this;
};

uint32_t Lambda::HUDRolloverModel_lambda_6145f1ed_operator_call()
{
    HUDRolloverModel* model = __this;
    uint32_t result[3];
    BSAutoLock<BSSpinLock> guard(model->PlayerCurrentCommandType_DataLock);
    if (model->hasValue)
    {
        result[0] = model->PlayerCurrentCommandType_EventDataStruct_OptionalValue_AlignedBuffer;
    }
    return result[0];
}
}   // namespace ns_HUDRolloverModel_lambda_6145f1ed_operator_call

// @f4 0x140aba960  game/interface/hud/HUDRolloverModel.cpp:319
namespace ns_HUDRolloverModel_lambda_0ce233d3_operator_call {
int HUDRolloverModel_lambda_6145f1ed_operator_call(void* src);
void** BSTCachedCalculation_lambda_074410dc_operator_call(void* p);
void UIUtils_GetHUDTextForCommandOnTarget(int a, void* b);

struct LazyInt {
    int AlignedBuffer;
    bool hasValue;
    char pad[3];
    char Functor[8];

    int Get()
    {
        if (!hasValue) {
            int v = HUDRolloverModel_lambda_6145f1ed_operator_call(Functor);
            AlignedBuffer = v;
            if (!hasValue)
                hasValue = true;
        }
        return AlignedBuffer;
    }
};

struct Holder {
    LazyInt* currentCommandType;
    void* spPickRef;
};

void HUDRolloverModel_lambda_0ce233d3_operator_call(Holder* self)
{
    void* b = *BSTCachedCalculation_lambda_074410dc_operator_call(self->spPickRef);
    UIUtils_GetHUDTextForCommandOnTarget(self->currentCommandType->Get(), b);
}
}   // namespace ns_HUDRolloverModel_lambda_0ce233d3_operator_call

// @f4 0x140aba9d0  game/interface/hud/HUDRolloverModel.cpp:320
namespace ns_HUDRolloverModel_lambda_38a82a0e_operator_call {
// A lazily filled character cached in a stream reader.  src: layout from the
// read pattern (value at +0, ready flag at +4, source pointer at +8).
struct CachedCharReader {
    int32_t AlignedBuffer;
    bool hasValue;
    void* Functor;
};

struct CharReaderHolder {
    CachedCharReader* currentCommandType;
};

int HUDRolloverModel_lambda_6145f1ed_operator_call(void** source);

bool HUDRolloverModel_lambda_38a82a0e_operator_call(CharReaderHolder* holder)
{
    CachedCharReader* reader = holder->currentCommandType;
    if (!reader->hasValue)
    {
        reader->AlignedBuffer = HUDRolloverModel_lambda_6145f1ed_operator_call(&reader->Functor);
        if (!reader->hasValue)
            reader->hasValue = true;
    }
    if (reader->AlignedBuffer != 0)
    {
        reader = holder->currentCommandType;
        if (!reader->hasValue)
        {
            reader->AlignedBuffer = HUDRolloverModel_lambda_6145f1ed_operator_call(&reader->Functor);
            if (!reader->hasValue)
                reader->hasValue = true;
        }
        if (reader->AlignedBuffer != 13) return true;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_38a82a0e_operator_call

// @f4 0x140abaa70  game/interface/hud/HUDRolloverModel.cpp:325
namespace ns_HUDRolloverModel_lambda_8b438fae_operator_call {
// addr: 0x140abaa70
// src: reasoned name, PC_PDB_2019 0x140abaa70 lambda in HUDRolloverModel

struct Process;

struct TESTopic
{
    char pad00[0x32];
    unsigned short m_Data_iSubtype;  // 0x32
};

struct TESTopicInfo
{
    char pad00[0x20];
    TESTopic* pParentTopic;  // 0x20
    char pad28[0x1c];
    unsigned char flags;  // 0x44
};

struct DialogueItem
{
    char pad00[0x18];
    TESTopicInfo* pInfo;  // 0x18
};

struct Actor
{
    char pad000[0x300];
    Process* pCurrentProcess;  // 0x300
};

struct Lazy
{
    Actor* value;
    bool hasValue;
    void* Functor;
};

struct Lambda
{
    void* pickRefIsActor;
    Lazy* pickRefActor;
};

extern bool* BSTCachedCalculation_lambda_f1836b7b_operator_call(void* p);
extern void** BSTCachedCalculation_lambda_074410dc_operator_call(void* p);
extern Actor* GetAsActor_TESForm(void* p);
extern void* AIProcess_GetGreetingInfo(Process* p);  // AIProcess::GetGreetingInfo

bool HUDRolloverModel_lambda_8b438fae_operator_call(Lambda* self)
{
    if (*BSTCachedCalculation_lambda_f1836b7b_operator_call(self->pickRefIsActor))
    {
    Lazy* lazy = self->pickRefActor;
    if (!lazy->hasValue)
    {
        Actor* v = GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(lazy->Functor));
        if (lazy->hasValue)
        {
            lazy->value = v;
        }
        else
        {
            lazy->value = v;
            lazy->hasValue = true;
        }
    }
        Process* pprocess = lazy->value->pCurrentProcess;
        if (pprocess)
        {
            DialogueItem* pdialogueItem = (DialogueItem*)AIProcess_GetGreetingInfo(pprocess);
            if (pdialogueItem && pdialogueItem->pInfo)
            {
                TESTopicInfo* pdialogueInfo = pdialogueItem->pInfo;
                if ((pdialogueInfo->flags & 1) || (pdialogueInfo->pParentTopic && pdialogueInfo->pParentTopic->m_Data_iSubtype == 0x17))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_8b438fae_operator_call

// @f4 0x140abab90  game/interface/hud/HUDRolloverModel.cpp:348
namespace ns_HUDRolloverModel_lambda_d446bb1e_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* isValidCommandType; // +0x0
    Object3* isStartingConversation; // +0x8
    Object4* menuTopicManagerHasDialogueMenuOpen; // +0x10
};

struct Object2
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    void* Functor; // +0x8
};

struct Object3
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    void* Functor; // +0x8
};

struct Object4
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

struct Object5
{
    uint8_t pad0[0x4c];
    unsigned char m4c; // +0x4c
};

extern Object5* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
unsigned char HUDRolloverModel_lambda_38a82a0e_operator_call(void*);
unsigned char HUDRolloverModel_lambda_8b438fae_operator_call(void*);

bool HUDRolloverModel_lambda_d446bb1e_operator_call(Object* apArg1)
{
    Object2* value2 = apArg1->isValidCommandType;
    if (apArg1->isValidCommandType->hasValue == 0)
    {
        Object2* value = apArg1->isValidCommandType;
        value->AlignedBuffer = HUDRolloverModel_lambda_38a82a0e_operator_call(&apArg1->isValidCommandType->Functor);
        if (value->hasValue == 0)
        {
            value->hasValue = 1;
        }
        value2 = value;
    }
    void* value8 = value2;
    if (value2->AlignedBuffer != 0)
    {
        Object3* value4 = apArg1->isStartingConversation;
        if (apArg1->isStartingConversation->hasValue == 0)
        {
            Object3* value3 = apArg1->isStartingConversation;
            value3->AlignedBuffer = HUDRolloverModel_lambda_8b438fae_operator_call(apArg1->isStartingConversation->Functor);
            if (value3->hasValue == 0)
            {
                value3->hasValue = 1;
            }
            value4 = value3;
        }
        if (value4->AlignedBuffer == 0)
        {
            Object4* value7 = apArg1->menuTopicManagerHasDialogueMenuOpen;
            if (apArg1->menuTopicManagerHasDialogueMenuOpen->hasValue == 0)
            {
                Object4* value5 = apArg1->menuTopicManagerHasDialogueMenuOpen;
                apArg1->menuTopicManagerHasDialogueMenuOpen->AlignedBuffer = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->m4c;
                value5->hasValue = 1;
                value7 = value5;
            }
            if (value7->AlignedBuffer == 0)
            {
                return false;
            }
        }
        value8 = value4;
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_d446bb1e_operator_call

// @f4 0x140abac40  game/interface/hud/HUDRolloverModel.cpp:350
namespace ns_HUDRolloverModel_lambda_5b6056a2_operator_call {
class TaskLookupKey;
class TaskLookupValue;
class TaskManager;

extern TaskManager* pPlayer;  // the manager the call goes to

TaskLookupValue** BSTCachedCalculation_lambda_074410dc_operator_call(TaskLookupKey* key);  // the slot for the key
void PlayerCharacter_CloseEnoughForPlayerToActivate(TaskManager* manager, TaskLookupValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Looks the held key up and passes what its slot
// holds to 0x140eb71f0 on the manager.
void HUDRolloverModel_lambda_5b6056a2_operator_call(TaskLookupKey** holder)
{
    PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer, *BSTCachedCalculation_lambda_074410dc_operator_call(*holder));
}
}   // namespace ns_HUDRolloverModel_lambda_5b6056a2_operator_call

// @f4 0x140abac90  game/interface/hud/HUDRolloverModel.cpp:351
namespace ns_HUDRolloverModel_lambda_06ab170b_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Result2;

struct Object
{
	Type1_0* hasActorDoingPlayerCommand;
	Type2_8* pickRefIsActorDoingPlayerCommand;
	Type3_10* targetIsCloseEnoughToPlayerToActivate;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	unsigned __int64 Functor;
};

struct Result2
{
	unsigned __int64 u0;
};

extern unsigned __int64 pPlayer;
unsigned char HUDRolloverModel_lambda_cbd5779d_operator_call(void*);
unsigned char HUDRolloverModel_lambda_33a57347_operator_call(void*);
Result2* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(unsigned __int64, unsigned __int64);

unsigned char HUDRolloverModel_lambda_06ab170b_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->hasActorDoingPlayerCommand;
	if (!v0->hasValue)
	{
	unsigned char r0 = HUDRolloverModel_lambda_cbd5779d_operator_call(&v0->k8);
	v0->AlignedBuffer = (unsigned char)r0;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	if (v0->AlignedBuffer)
	{
	Type2_8* v1 = apThis->pickRefIsActorDoingPlayerCommand;
	if (!v1->hasValue)
	{
	unsigned char r1 = HUDRolloverModel_lambda_33a57347_operator_call(&apThis->pickRefIsActorDoingPlayerCommand->k8);
	v1->AlignedBuffer = (unsigned char)r1;
	if (!v1->hasValue)
	{
	v1->hasValue = 1;
	}
	}
	if (v1->AlignedBuffer)
	{
	Type3_10* p102 = apThis->targetIsCloseEnoughToPlayerToActivate;
	if (!p102->hasValue)
	{
	Result2* r2 = BSTCachedCalculation_lambda_074410dc_operator_call(apThis->targetIsCloseEnoughToPlayerToActivate->Functor);
	unsigned char r3 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer, r2->u0);
	p102->AlignedBuffer = (unsigned char)r3;
	if (!p102->hasValue)
	{
	p102->hasValue = 1;
	}
	}
	if (p102->AlignedBuffer)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_06ab170b_operator_call

// @f4 0x140abad50  game/interface/hud/HUDRolloverModel.cpp:352
namespace ns_HUDRolloverModel_lambda_17c8e172_operator_call {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x458.
struct ValueSource458 {
    char unk00[0x458];
    char value[1];  // 458
};

void BSTValueEventSink_MultiActivateUseRolloverEvent_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder458 {
    ValueSource458* __this;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* HUDRolloverModel_lambda_17c8e172_operator_call(const ValueSourceHolder458* holder, CopiedValue* out)
{
    BSTValueEventSink_MultiActivateUseRolloverEvent_CopyEventData(holder->__this->value, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_17c8e172_operator_call

// @f4 0x140abada0  game/interface/hud/HUDRolloverModel.cpp:353
namespace ns_HUDRolloverModel_lambda_34357358_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct BSTValueEventSink_BSTEventValueData;

struct Object
{
    Object2* playerIsGrabbing; // +0x0
    Object4* suppressMultiActivate; // +0x8
    void* multiActivateEventData; // +0x10
};

struct Object2
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

struct Object3
{
    uint8_t pad0[0xce8];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x18]; // +0x8
};

struct BSTValueEventSink_BSTEventValueData
{
    uint8_t pad0[0x4];
    unsigned char OptionalValue_hasValue; // +0x4
};

extern Object3* pPlayer;
unsigned char HUDRolloverModel_lambda_06ab170b_operator_call(void*, void*);
BSTValueEventSink_BSTEventValueData* BSTCachedCalculation_lambda_17c8e172_operator_call(void*);

bool HUDRolloverModel_lambda_34357358_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->playerIsGrabbing;
    if (apArg1->playerIsGrabbing->hasValue == 0)
    {
        Object2* value = apArg1->playerIsGrabbing;
        apArg1->playerIsGrabbing->AlignedBuffer = (pPlayer->mce8 == 1);
        value->hasValue = 1;
        value3 = value;
    }
    if (value3->AlignedBuffer == 0)
    {
        Object4* value5 = apArg1->suppressMultiActivate;
        if (apArg1->suppressMultiActivate->hasValue == 0)
        {
            Object4* value4 = apArg1->suppressMultiActivate;
            value4->AlignedBuffer = HUDRolloverModel_lambda_06ab170b_operator_call(apArg1->suppressMultiActivate->Functor, value3);
            if (value4->hasValue == 0)
            {
                value4->hasValue = 1;
            }
            value5 = value4;
        }
        if (value5->AlignedBuffer == 0 && BSTCachedCalculation_lambda_17c8e172_operator_call(apArg1->multiActivateEventData)->OptionalValue_hasValue != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_34357358_operator_call

// @f4 0x140abae40  game/interface/hud/HUDRolloverModel.cpp:360
namespace ns_HUDRolloverModel_lambda_2b8d0fee_operator_call {

extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void* str, const char* text, size_t length) throw();

struct HUDRolloverNameEntry
{
    char* text;
    uint16_t length;
    uint16_t capacity;
    void* refCounted;
    uint32_t value18;
    uint8_t flag1c;

    HUDRolloverNameEntry(const HUDRolloverNameEntry& other) throw()
    {
        text = 0;
        length = 0;
        capacity = 0;
        const char* src = "";
        if (other.text)
            src = other.text;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, src, 0);
        refCounted = other.refCounted;
        if (other.refCounted)
            _InterlockedIncrement((long*)((uint8_t*)other.refCounted + 8));
        value18 = other.value18;
        flag1c = other.flag1c;
    }
};

struct HUDRolloverSource
{
    uint32_t flags;
    uint32_t unk04;
    HUDRolloverNameEntry inlineEntry;
};

struct HUDRolloverHolder
{
    HUDRolloverSource* source;
};

struct lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b
{
    HUDRolloverNameEntry operator()() const;
};

// src: PC_PDB_2019 0x140abae40
// src: PC_PDB_2019 0x140abae40
HUDRolloverNameEntry lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b::operator()() const
{
    HUDRolloverSource* source = ((HUDRolloverHolder*)this)->source;
    const HUDRolloverNameEntry* entry;
    if ((source->flags & 0x80000000u) != 0)
        entry = &source->inlineEntry;
    else
        entry = *(HUDRolloverNameEntry**)((uint8_t*)source + 8);
    return *entry;
}
}   // namespace ns_HUDRolloverModel_lambda_2b8d0fee_operator_call

// @f4 0x140abaed0  game/interface/hud/HUDRolloverModel.cpp:361
namespace ns_HUDRolloverModel_lambda_9752f469_operator_call {
// Returns a copy of the info block (+0x20) of the first entry in the referenced small array (BSTSmallArray layout:
// top bit of the capacity word marks the inline buffer): its BSString text (set via BSStringT_char_1_DynamicMemoryManagementPol_Set, "" when empty),
// counted object, value and flag. Real names unknown.


// src: modding community (BSStringT<char>)
struct LocalBSString
{
    LocalBSString(const LocalBSString& other) : data(0), length(0), capacity(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.data ? other.data : "", 0);
    }
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint32_t length) throw();

    char* data;         // 00
    uint16_t length;    // 08
    uint16_t capacity;  // 0a
};

// src: Gamebryo (NiRefObject)
struct LocalNiRefObject
{
    void* vtable;                 // 00
    volatile long m_uiRefCount;   // 08
};

// src: Gamebryo (NiPointer<T> copy)
struct LocalNiPointer
{
    LocalNiPointer(const LocalNiPointer& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uiRefCount);
    }

    LocalNiRefObject* m_pObject;
};

struct Info
{
    LocalBSString text;          // 00
    LocalNiPointer object;       // 10
    uint32_t value;                  // 18
    bool flag;                       // 1c
};

struct Entry
{
    char unk00[0x20];
    Info info;              // 20
};

struct EntrySmallArray
{
    const Entry& front() const
    {
        const Entry* items = (capacity & 0x80000000) ? (const Entry*)local : (const Entry*)heap;
        return items[0];
    }

    uint32_t capacity;   // 00
    union
    {
        void* heap;      // 08
        char local[8];
    };
};

struct Owner
{
    Info GetFirstInfo() const;

    EntrySmallArray* CachedMultiActivateButtons;   // 00
};

Info Owner::GetFirstInfo() const
{
    return CachedMultiActivateButtons->front().info;
}
}   // namespace ns_HUDRolloverModel_lambda_9752f469_operator_call

// @f4 0x140abaf60  game/interface/hud/HUDRolloverModel.cpp:362
namespace ns_HUDRolloverModel_lambda_504b000d_operator_call {
class LookupKeyAF60;
uint32_t* BSTCachedCalculation_lambda_17c8e172_operator_call(LookupKeyAF60* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t HUDRolloverModel_lambda_504b000d_operator_call(LookupKeyAF60* const* holder)
{
    return *BSTCachedCalculation_lambda_17c8e172_operator_call(*holder);
}
}   // namespace ns_HUDRolloverModel_lambda_504b000d_operator_call

// @f4 0x140abafe0  game/interface/hud/HUDRolloverModel.cpp:364
namespace ns_HUDRolloverModel_lambda_cde4dfa0_operator_call {
extern "C" uint8_t BSInputEnableManager_UserEventEnabled(void* self, uint32_t value);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

struct HUDRolloverModel_lambda_cde4dfa0_operator_call_Struct {
    uint8_t AlignedBuffer;
    uint8_t hasValue;
};

extern "C" uint8_t HUDRolloverModel_lambda_cde4dfa0_operator_call(HUDRolloverModel_lambda_cde4dfa0_operator_call_Struct** self)
{
    HUDRolloverModel_lambda_cde4dfa0_operator_call_Struct* obj = *self;
    if (obj->hasValue == 0) {
        uint8_t result = BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0xC);
        obj->AlignedBuffer = result;
        if (obj->hasValue == 0) {
            obj->hasValue = 1;
            return result;
        }
    }
    return obj->AlignedBuffer;
}
}   // namespace ns_HUDRolloverModel_lambda_cde4dfa0_operator_call

// @f4 0x140abb050  game/interface/hud/HUDRolloverModel.cpp:365
namespace ns_HUDRolloverModel_lambda_ea3ec669_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Result2;
struct MultiActivateManager_ButtonInfo;

struct Object
{
	Type1_0* userEventActivationEnabled;
	Type2_8* useMultiActivateButtons;
	Type3_10* multiActivateMode;
	unsigned __int64 secondMultiActivatebutton;
};

struct Type1_0
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	unsigned int AlignedBuffer;
	unsigned char hasValue;
	char pad05[0x3];
	unsigned __int64 Functor;
};

struct Result2
{
	unsigned int u0;
};

struct MultiActivateManager_ButtonInfo
{
	char pad00[0x1c];
	unsigned char IsEnabled;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
unsigned char BSInputEnableManager_UserEventEnabled(unsigned __int64, unsigned int);
unsigned char HUDRolloverModel_lambda_34357358_operator_call(void*);
Result2* BSTCachedCalculation_lambda_17c8e172_operator_call(unsigned __int64);
MultiActivateManager_ButtonInfo* BSTCachedCalculation_lambda_9752f469_operator_call(unsigned __int64);

unsigned char HUDRolloverModel_lambda_ea3ec669_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->userEventActivationEnabled;
	if (!v0->hasValue)
	{
	unsigned char userEventEnabled = BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0xc);
	v0->AlignedBuffer = (unsigned char)userEventEnabled;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	if (v0->AlignedBuffer)
	{
	Type2_8* v1 = apThis->useMultiActivateButtons;
	if (!v1->hasValue)
	{
	unsigned char r1 = HUDRolloverModel_lambda_34357358_operator_call(&apThis->useMultiActivateButtons->k8);
	v1->AlignedBuffer = (unsigned char)r1;
	if (!v1->hasValue)
	{
	v1->hasValue = 1;
	}
	}
	if (v1->AlignedBuffer)
	{
	Type3_10* p102 = apThis->multiActivateMode;
	if (!p102->hasValue)
	{
	Result2* r2 = BSTCachedCalculation_lambda_17c8e172_operator_call(apThis->multiActivateMode->Functor);
	p102->AlignedBuffer = r2->u0;
	if (!p102->hasValue)
	{
	p102->hasValue = 1;
	}
	}
	if (p102->AlignedBuffer == 1)
	{
	MultiActivateManager_ButtonInfo* u182 = BSTCachedCalculation_lambda_9752f469_operator_call(apThis->secondMultiActivatebutton);
	if (u182->IsEnabled)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_ea3ec669_operator_call

// @f4 0x140abb130  game/interface/hud/HUDRolloverModel.cpp:367
namespace ns_HUDRolloverModel_lambda_e3d1ba53_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Result1;

struct Object
{
	Type1_0* useMultiActivateButtons;
	Type2_8* multiActivateMode;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char AlignedBuffer;
	unsigned char hasValue;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Type2_8
{
	unsigned int AlignedBuffer;
	unsigned char hasValue;
	char pad05[0x3];
	unsigned __int64 Functor;
};

struct Result1
{
	unsigned int u0;
};

unsigned char HUDRolloverModel_lambda_34357358_operator_call(void*);
Result1* BSTCachedCalculation_lambda_17c8e172_operator_call(unsigned __int64);

unsigned char HUDRolloverModel_lambda_e3d1ba53_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->useMultiActivateButtons;
	if (!v0->hasValue)
	{
	unsigned char r0 = HUDRolloverModel_lambda_34357358_operator_call(&v0->k8);
	v0->AlignedBuffer = (unsigned char)r0;
	if (!v0->hasValue)
	{
	v0->hasValue = 1;
	}
	}
	if (v0->AlignedBuffer)
	{
	Type2_8* v1 = apThis->multiActivateMode;
	if (!v1->hasValue)
	{
	Result1* r1 = BSTCachedCalculation_lambda_17c8e172_operator_call(apThis->multiActivateMode->Functor);
	v1->AlignedBuffer = r1->u0;
	if (!v1->hasValue)
	{
	v1->hasValue = 1;
	}
	}
	if (!v1->AlignedBuffer)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_e3d1ba53_operator_call

// @f4 0x140abb210  game/interface/hud/HUDRolloverModel.cpp:379
namespace ns_HUDRolloverModel_lambda_8d899252_operator_call {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct BSPointerHandleSmartPointer;
struct TESObjectREFR;
struct Object15;

struct Object
{
    Object2* playerIsGrabbing; // +0x0
    Object4* buildabotRefUsed; // +0x8
    Object5* useCommandText; // +0x10
    Object6* useMultiActivateButtons; // +0x18
    Object7* playerInIronSights; // +0x20
    Object8* supportsIronSightsActivate; // +0x28
    Object9* pickRefActorInCombatWithPlayer; // +0x30
    Object10* playerIsOnMount; // +0x38
    Object11* playerInPowerArmor; // +0x40
    Object12* pickRefIsWater; // +0x48
    Object15* activationEventEnabled; // +0x50
};

struct Object2
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

struct Object3
{
    uint8_t pad0[0x134];
    int m134; // +0x134
    uint8_t pad138[0xbb0];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x20]; // +0x8
};

struct Object5
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x28]; // +0x8
};

struct Object6
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x18]; // +0x8
};

struct Object7
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

struct Object8
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x10]; // +0x8
};

struct Object9
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x10]; // +0x8
};

struct Object10
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

struct Object11
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

struct Object12
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    void* Functor; // +0x8
};

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject; // +0x0
};

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual unsigned char IsWater();
};

struct Object15
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

extern Object3* pPlayer;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
unsigned char Actor_IsOnMount(void*);
unsigned char PowerArmor_QActorInPowerArmor(void*);
unsigned char HUDRolloverModel_lambda_3aaf97cb_operator_call(void*);
unsigned char HUDRolloverModel_lambda_33556d3a_operator_call(void*);
unsigned char HUDRolloverModel_lambda_ffd5fc98_operator_call(void*);
unsigned char HUDRolloverModel_lambda_34357358_operator_call(void*);
unsigned char HUDRolloverModel_lambda_e3d1ba53_operator_call(void*, void*);
BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_074410dc_operator_call(void*);
unsigned char BSInputEnableManager_OtherEventEnabled(void*, int);

bool HUDRolloverModel_lambda_8d899252_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->playerIsGrabbing;
    if (apArg1->playerIsGrabbing->hasValue == 0)
    {
        Object2* value = apArg1->playerIsGrabbing;
        apArg1->playerIsGrabbing->AlignedBuffer = (pPlayer->mce8 == 1);
        value->hasValue = 1;
        value3 = value;
    }
    void* value48 = apArg1;
    if (value3->AlignedBuffer == 0)
    {
        Object4* value6 = apArg1->buildabotRefUsed;
        if (apArg1->buildabotRefUsed->hasValue == 0)
        {
            Object4* value4 = apArg1->buildabotRefUsed;
            unsigned char result = HUDRolloverModel_lambda_3aaf97cb_operator_call(apArg1->buildabotRefUsed->Functor);
            value4->AlignedBuffer = result;
            if (value4->hasValue == 0)
            {
                value4->hasValue = 1;
            }
            value6 = value4;
        }
        void* value46 = apArg1;
        void* value47 = value6;
        if (value6->AlignedBuffer == 0)
        {
            Object5* value9 = apArg1->useCommandText;
            if (apArg1->useCommandText->hasValue == 0)
            {
                Object5* value7 = apArg1->useCommandText;
                unsigned char result2 = HUDRolloverModel_lambda_ffd5fc98_operator_call(apArg1->useCommandText->Functor);
                value7->AlignedBuffer = result2;
                if (value7->hasValue == 0)
                {
                    value7->hasValue = 1;
                }
                value9 = value7;
            }
            void* value44 = apArg1;
            void* value45 = value9;
            if (value9->AlignedBuffer == 0)
            {
                Object6* value12 = apArg1->useMultiActivateButtons;
                if (apArg1->useMultiActivateButtons->hasValue == 0)
                {
                    Object6* value10 = apArg1->useMultiActivateButtons;
                    unsigned char result3 = HUDRolloverModel_lambda_34357358_operator_call(apArg1->useMultiActivateButtons->Functor);
                    value10->AlignedBuffer = result3;
                    if (value10->hasValue == 0)
                    {
                        value10->hasValue = 1;
                    }
                    value12 = value10;
                }
                void* value42 = apArg1;
                void* value43 = value12;
                if (value12->AlignedBuffer == 0)
                {
                    Object7* value16 = apArg1->playerInIronSights;
                    if (apArg1->playerInIronSights->hasValue == 0)
                    {
                        Object7* value13 = apArg1->playerInIronSights;
                        apArg1->playerInIronSights->AlignedBuffer = ((((((unsigned int)pPlayer->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
                        value13->hasValue = 1;
                        value16 = value13;
                    }
                    void* value20 = value12;
                    if (value16->AlignedBuffer != 0)
                    {
                        Object8* value19 = apArg1->supportsIronSightsActivate;
                        if (apArg1->supportsIronSightsActivate->hasValue == 0)
                        {
                            Object8* value17 = apArg1->supportsIronSightsActivate;
                            unsigned char result4 = HUDRolloverModel_lambda_e3d1ba53_operator_call(apArg1->supportsIronSightsActivate->Functor, value16);
                            value17->AlignedBuffer = result4;
                            if (value17->hasValue == 0)
                            {
                                value17->hasValue = 1;
                            }
                            value19 = value17;
                        }
                        if (value19->AlignedBuffer == 0)
                        {
                            return true;
                        }
                        value20 = value19;
                    }
                    Object9* value23 = apArg1->pickRefActorInCombatWithPlayer;
                    if (apArg1->pickRefActorInCombatWithPlayer->hasValue == 0)
                    {
                        Object9* value21 = apArg1->pickRefActorInCombatWithPlayer;
                        unsigned char result5 = HUDRolloverModel_lambda_33556d3a_operator_call(apArg1->pickRefActorInCombatWithPlayer->Functor);
                        value21->AlignedBuffer = result5;
                        if (value21->hasValue == 0)
                        {
                            value21->hasValue = 1;
                        }
                        value23 = value21;
                    }
                    void* value40 = apArg1;
                    void* value41 = value23;
                    if (value23->AlignedBuffer == 0)
                    {
                        Object10* value26 = apArg1->playerIsOnMount;
                        if (apArg1->playerIsOnMount->hasValue == 0)
                        {
                            Object10* value24 = apArg1->playerIsOnMount;
                            unsigned char result6 = Actor_IsOnMount(pPlayer);
                            value24->AlignedBuffer = result6;
                            if (value24->hasValue == 0)
                            {
                                value24->hasValue = 1;
                            }
                            value26 = value24;
                        }
                        void* value38 = apArg1;
                        void* value39 = value26;
                        if (value26->AlignedBuffer == 0)
                        {
                            Object11* value29 = apArg1->playerInPowerArmor;
                            if (apArg1->playerInPowerArmor->hasValue == 0)
                            {
                                Object11* value27 = apArg1->playerInPowerArmor;
                                unsigned char result7 = PowerArmor_QActorInPowerArmor(pPlayer);
                                value27->AlignedBuffer = result7;
                                if (value27->hasValue == 0)
                                {
                                    value27->hasValue = 1;
                                }
                                value29 = value27;
                            }
                            void* value34 = value29;
                            if (value29->AlignedBuffer != 0)
                            {
                                Object12* value33 = apArg1->pickRefIsWater;
                                if (apArg1->pickRefIsWater->hasValue == 0)
                                {
                                    Object12* value30 = apArg1->pickRefIsWater;
                                    BSPointerHandleSmartPointer* result8 = BSTCachedCalculation_lambda_074410dc_operator_call(apArg1->pickRefIsWater->Functor);
                                    unsigned char result9 = result8->m_pObject->IsWater();
                                    value30->AlignedBuffer = result9;
                                    if (value30->hasValue == 0)
                                    {
                                        value30->hasValue = 1;
                                    }
                                    value33 = value30;
                                }
                                if (value33->AlignedBuffer != 0)
                                {
                                    return true;
                                }
                                value34 = value33;
                            }
                            Object15* value37 = apArg1->activationEventEnabled;
                            if (apArg1->activationEventEnabled->hasValue == 0)
                            {
                                Object15* value35 = apArg1->activationEventEnabled;
                                unsigned char result10 = BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 2);
                                value35->AlignedBuffer = result10;
                                if (value35->hasValue == 0)
                                {
                                    value35->hasValue = 1;
                                }
                                value37 = value35;
                            }
                            if (value37->AlignedBuffer != 0)
                            {
                                return false;
                            }
                            value38 = value37;
                            value39 = value34;
                        }
                        value40 = value38;
                        value41 = value39;
                    }
                    value42 = value40;
                    value43 = value41;
                }
                value44 = value42;
                value45 = value43;
            }
            value46 = value44;
            value47 = value45;
        }
        value48 = value46;
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_8d899252_operator_call

// @f4 0x140abb470  game/interface/hud/HUDRolloverModel.cpp:387
namespace ns_HUDRolloverModel_lambda_f36bc0b5_operator_call {
// A boolean worked out on first use and kept.  src: reasoned
template <class Source>
struct CachedFlag {
    void Set(bool newValue)
    {
        value = newValue;
        if (!known) {
            known = true;
        }
    }

    __forceinline const bool& Get()
    {
        if (!known) {
            Set(source.Compute());
        }
        return value;
    }

    bool value;
    bool known;
    Source source;
};

struct Item;
struct ItemList;
struct Checker;
struct FirstTest;
struct SecondTest;

extern ItemList* pPlayer;
Item** BSTCachedCalculation_lambda_074410dc_operator_call(void* holder);
bool PlayerCharacter_CanActivateAtADistance(ItemList* list, Item* item);
bool HUDRolloverModel_lambda_27307e64_operator_call(FirstTest* test);
bool HUDRolloverModel_lambda_bca777f3_operator_call(SecondTest* test);

// Checks whether the item held by the holder is in the list.  src: reasoned
struct ListedTest {
    bool Compute() { return PlayerCharacter_CanActivateAtADistance(pPlayer, *BSTCachedCalculation_lambda_074410dc_operator_call(holder)); }

    void* holder;
};

struct FirstTest {
    bool Compute() { return HUDRolloverModel_lambda_27307e64_operator_call(this); }

    void* pickRefIsActor;
};

struct SecondTest {
    bool Compute() { return HUDRolloverModel_lambda_bca777f3_operator_call(this); }

    void* pickRefIsActor;
};

const bool& BSTCachedCalculation_lambda_f1836b7b_operator_call(void* flag);
const bool& BSTCachedCalculation_lambda_13823755_operator_call(void* flag);
const bool& BSTCachedCalculation_lambda_8d2ff190_operator_call(void* flag);
const bool& BSTCachedCalculation_lambda_21324943_operator_call(void* flag);
const bool& BSTCachedCalculation_lambda_7fab286b_operator_call(void* flag);
const bool& BSTCachedCalculation_lambda_cdaa485b_operator_call(void* flag);

// A set of conditions, each worked out once.  src: reasoned
struct Conditions {
    bool HUDRolloverModel_lambda_f36bc0b5_operator_call();

    void* pickRefIsActor;
    void* pickRefIsMount;
    void* pickRefIsNPCNoActivation;
    void* pickRefActorHasAIProcess;
    void* pickRefActorRestrained;
    void* pickRefActorAlive;
    CachedFlag<ListedTest>* playerCanActivatePickRefAtDistance;
    CachedFlag<FirstTest>* pickRefActorIsEssentialDown;
    CachedFlag<SecondTest>* pickRefActorCanEssentialDownSpeak;
};

// Combines the conditions into one answer.
bool Conditions::HUDRolloverModel_lambda_f36bc0b5_operator_call()
{
    return !BSTCachedCalculation_lambda_f1836b7b_operator_call(pickRefIsActor) || BSTCachedCalculation_lambda_13823755_operator_call(pickRefIsMount) ||
           (!BSTCachedCalculation_lambda_8d2ff190_operator_call(pickRefIsNPCNoActivation) && BSTCachedCalculation_lambda_21324943_operator_call(pickRefActorHasAIProcess) && (BSTCachedCalculation_lambda_7fab286b_operator_call(pickRefActorRestrained) || BSTCachedCalculation_lambda_cdaa485b_operator_call(pickRefActorAlive))) ||
           playerCanActivatePickRefAtDistance->Get() || (pickRefActorIsEssentialDown->Get() && pickRefActorCanEssentialDownSpeak->Get());
}
}   // namespace ns_HUDRolloverModel_lambda_f36bc0b5_operator_call

// @f4 0x140abb5d0  game/interface/hud/HUDRolloverModel.cpp:397
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_8d899252_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_f36bc0b5_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_235c8588_operator_call(uint64_t);
uint64_t BSTCachedCalculation_lambda_f1836b7b_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_803b1499_operator_call(uint64_t);
uint64_t BSTCachedCalculation_lambda_9c0f91c2_operator_call(uint64_t);

uint8_t HUDRolloverModel_lambda_f869deba_operator_call(uint64_t *self)

{
  uint8_t *destination1;
  char value2;
  int64_t *value3;
  char *destination4;
  int64_t value5;

  value3 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(*self));
  if (*value3 != 0) {
    destination4 = (char *)self[1];
    if (destination4[1] == '\0') {
      value2 = (char)(HUDRolloverModel_lambda_8d899252_operator_call((uint64_t)(destination4 + 8)));
      *destination4 = value2;
      if (destination4[1] == '\0') {
        destination4[1] = '\x01';
      }
    }
    if (*destination4 == '\0') {
      destination4 = (char *)self[2];
      if (destination4[1] == '\0') {
        value2 = (char)(HUDRolloverModel_lambda_f36bc0b5_operator_call((uint64_t)(destination4 + 8)));
        *destination4 = value2;
        if (destination4[1] == '\0') {
          destination4[1] = '\x01';
        }
      }
      if (*destination4 != '\0') {
        destination4 = (char *)self[3];
        if (destination4[1] == '\0') {
          value2 = (char)(HUDRolloverModel_lambda_235c8588_operator_call((uint64_t)(destination4 + 8)));
          *destination4 = value2;
          if (destination4[1] == '\0') {
            destination4[1] = '\x01';
          }
        }
        if (*destination4 != '\0') {
          destination1 = (uint8_t *)self[4];
          if (destination1[1] == 0) {
            value3 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(*(uint64_t *)(destination1 + 8)));
            *destination1 = (uint8_t)(*(uint32_t *)(*value3 + 0x10) >> 0x17) & 1;
            if (destination1[1] == 0) {
              destination1[1] = 1;
            }
          }
          if ((*destination1 != 0) && (destination4 = (char *)BSTCachedCalculation_lambda_f1836b7b_operator_call((uint64_t)(self[5])), *destination4 == '\0')) {
            return static_cast<uint8_t>(0);
          }
          destination4 = (char *)self[6];
          if (destination4[1] == '\0') {
            value2 = (char)(HUDRolloverModel_lambda_803b1499_operator_call((uint64_t)(destination4 + 8)));
            *destination4 = value2;
            if (destination4[1] == '\0') {
              destination4[1] = '\x01';
            }
          }
          if (*destination4 == '\0') {
            destination4 = (char *)self[7];
            if (destination4[1] == '\0') {
              value5 = BSTCachedCalculation_lambda_9c0f91c2_operator_call((uint64_t)(*(uint64_t *)(destination4 + 8)));
              *destination4 = *(short *)(value5 + 8) != 0;
              if (destination4[1] == '\0') {
                destination4[1] = '\x01';
              }
            }
            if (*destination4 != '\0') {
              return static_cast<uint8_t>(1);
            }
          }
        }
      }
    }
  }
  return static_cast<uint8_t>(0);
}

// @f4 0x140abb8e0  game/interface/hud/HUDRolloverModel.cpp:428
namespace ns_HUDRolloverModel_lambda_2a81b530_operator_call {
class CopySource;
struct CopyResult;

void HUDRolloverModel_lambda_708fe2cb_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* getValidatedAutoLoadDoorName;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDRolloverModel_lambda_2a81b530_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDRolloverModel_lambda_708fe2cb_operator_call(holder->getValidatedAutoLoadDoorName, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_2a81b530_operator_call

// @f4 0x140abb910  game/interface/hud/HUDRolloverModel.cpp:429
namespace ns_HUDRolloverModel_lambda_4a847f2b_operator_call {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct BSTOptional_BGSLocalizedString {
    char unk00[0x8];
    uint8_t hasValue;  // 8
};

BSTOptional_BGSLocalizedString* BSTCachedCalculation_lambda_2a81b530_operator_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* autoLoadDoorText;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t HUDRolloverModel_lambda_4a847f2b_operator_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_lambda_2a81b530_operator_call(holder->autoLoadDoorText)->hasValue;
}
}   // namespace ns_HUDRolloverModel_lambda_4a847f2b_operator_call

// @f4 0x140abb940  game/interface/hud/HUDRolloverModel.cpp:431
namespace ns_HUDRolloverModel_lambda_28436c97_operator_call {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x478.
struct ValueSource478 {
    char unk00[0x478];
    char value[1];  // 478
};

void BSTValueEventSink_CompanionMenuEnabled_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder478 {
    ValueSource478* __this;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* HUDRolloverModel_lambda_28436c97_operator_call(const ValueSourceHolder478* holder, CopiedValue* out)
{
    BSTValueEventSink_CompanionMenuEnabled_CopyEventData(holder->__this->value, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_28436c97_operator_call

// @f4 0x140abb980  game/interface/hud/HUDRolloverModel.cpp:432
namespace ns_HUDRolloverModel_lambda_5a817c84_operator_call {
class BSTCachedCalculation;
struct lambda_5a817c84 { BSTCachedCalculation* companionMenuEvent; };   // the members used here

extern "C" uint8_t* BSTCachedCalculation_lambda_28436c97_operator_call(void* self);

extern "C" bool HUDRolloverModel_lambda_5a817c84_operator_call(lambda_5a817c84* self)
{
    uint8_t* p = BSTCachedCalculation_lambda_28436c97_operator_call(self->companionMenuEvent);
    if (p[1] != 0) {
        uint8_t* q = BSTCachedCalculation_lambda_28436c97_operator_call(self->companionMenuEvent);
        if (q[0] != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_5a817c84_operator_call

// @f4 0x140abba20  game/interface/hud/HUDRolloverModel.cpp:439
namespace ns_HUDRolloverModel_lambda_f9cf8c49_operator_call {
// src: PC_PDB_2019 0x140abba20

struct PipboyManager
{
    uint8_t unk00;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

bool PipboyManager_QPipboyActive(PipboyManager* manager);

struct EventData
{
    uint8_t value;
    uint8_t initialized;
};

EventData& BSTCachedCalculation_lambda_6888dd3e_operator_call(void* sink);
EventData& BSTCachedCalculation_lambda_28436c97_operator_call(void* sink);

bool HUDRolloverModel_lambda_a7aca241_operator_call(void* target);
bool HUDRolloverModel_lambda_4fb85a08_operator_call(void* target);
bool HUDRolloverModel_lambda_34357358_operator_call(void* target);
bool HUDRolloverModel_lambda_ffd5fc98_operator_call(void* target);
bool HUDRolloverModel_lambda_d446bb1e_operator_call(void* target);
bool HUDRolloverModel_lambda_f869deba_operator_call(void* target);

struct BSTOptional_BGSLocalizedString
{
    uint64_t AlignedBuffer;
    uint8_t hasValue;
};

BSTOptional_BGSLocalizedString* BSTCachedCalculation_lambda_2a81b530_operator_call(void* sink);

struct LazyBool
{
    uint8_t value;
    uint8_t computed;
    uint16_t unk02;
    uint32_t unk04;
    union
    {
        void* object;
        uint8_t storage;
    };
};

static inline void CompleteLazy(LazyBool* lazy, uint8_t value)
{
    lazy->value = value;
    if (!lazy->computed)
        lazy->computed = 1;
}

struct Conditions
{
    LazyBool* pipboyActive;
    LazyBool* rolloverSuppressed;
    LazyBool* pickRefIsQuickContainer;
    LazyBool* showingCompanionMenu;
    LazyBool* dialogueRefUsed;
    LazyBool* useMultiActivateButtons;
    LazyBool* useCommandText;
    LazyBool* suppressCommandText;
    LazyBool* useActivateText;
    LazyBool* useAutoLoadDoorText;
};

bool HUDRolloverModel_lambda_f9cf8c49_operator_call(Conditions* conditions)
{
    LazyBool* lazy = conditions->pipboyActive;
    if (!lazy->computed)
    {
        PipboyManager* manager = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        uint8_t value = manager != 0 && PipboyManager_QPipboyActive(manager);
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->rolloverSuppressed;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_lambda_6888dd3e_operator_call(lazy->object).initialized &&
                        BSTCachedCalculation_lambda_6888dd3e_operator_call(lazy->object).value != 0;
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->pickRefIsQuickContainer;
    if (!lazy->computed)
    {
        uint8_t value = HUDRolloverModel_lambda_a7aca241_operator_call(&lazy->storage);
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->showingCompanionMenu;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_lambda_28436c97_operator_call(lazy->object).initialized &&
                        BSTCachedCalculation_lambda_28436c97_operator_call(lazy->object).value != 0;
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->dialogueRefUsed;
    if (!lazy->computed)
    {
        uint8_t value = HUDRolloverModel_lambda_4fb85a08_operator_call(&lazy->storage);
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->useMultiActivateButtons;
    if (!lazy->computed)
    {
        uint8_t value = HUDRolloverModel_lambda_34357358_operator_call(&lazy->storage);
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_true;

    lazy = conditions->useCommandText;
    if (!lazy->computed)
    {
        uint8_t value = HUDRolloverModel_lambda_ffd5fc98_operator_call(&lazy->storage);
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
    {
        lazy = conditions->suppressCommandText;
        if (!lazy->computed)
        {
            uint8_t value = HUDRolloverModel_lambda_d446bb1e_operator_call(&lazy->storage);
            CompleteLazy(lazy, value);
        }
        if (!lazy->value)
            goto exit_true;
    }

    lazy = conditions->useActivateText;
    if (!lazy->computed)
    {
        uint8_t value = HUDRolloverModel_lambda_f869deba_operator_call(&lazy->storage);
        CompleteLazy(lazy, value);
    }
    if (lazy->value)
        goto exit_true;

    lazy = conditions->useAutoLoadDoorText;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_lambda_2a81b530_operator_call(lazy->object)->hasValue;
        CompleteLazy(lazy, value);
    }
    if (!lazy->value)
        goto exit_false;
    goto exit_true;
exit_true:
    return true;
exit_false:
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_f9cf8c49_operator_call

// @f4 0x140abbc30  game/interface/hud/HUDRolloverModel.cpp:441
namespace ns_HUDRolloverModel_lambda_98a736ae_operator_call {
struct BSStringT_char_1 {
    void* pString;
    uint32_t length;
};


void* BSTCachedCalculation_lambda_2b8d0fee_operator_call(void* source);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT_char_1* result, const char* text, unsigned int flags);

BSStringT_char_1* HUDRolloverModel_lambda_98a736ae_operator_call(void** source, BSStringT_char_1* result)
{
    void* resolved = BSTCachedCalculation_lambda_2b8d0fee_operator_call(*source);
    result->pString = 0;
    result->length = 0;
    const char* text = "";
    void* candidate = *(void**)resolved;
    if (candidate != 0)
        text = (const char*)candidate;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(result, text, 0);
    return result;
}
}   // namespace ns_HUDRolloverModel_lambda_98a736ae_operator_call

// @f4 0x140abbc90  game/interface/hud/HUDRolloverModel.cpp:442
namespace ns_HUDRolloverModel_lambda_9e6a14c7_operator_call {
extern "C" {
    void* BSTCachedCalculation_lambda_98a736ae_operator_call(void* p);
}

struct CachedResult {
    const char* m_text;       // +0x00
    unsigned short m_len;     // +0x08
};

struct Lambda {
    void* firstMultiString;             // +0x00
};

// src: PC_PDB_2019 0x140abbc90
bool HUDRolloverModel_lambda_9e6a14c7_operator_call(Lambda* self)
{
    CachedResult* r = (CachedResult*)BSTCachedCalculation_lambda_98a736ae_operator_call(self->firstMultiString);
    size_t found = (size_t)-1;
    unsigned int n = (unsigned int)((r->m_len == 0xffffu) ? strlen(r->m_text) : r->m_len);
    size_t i = n;
    --i;
    while (i < (size_t)-1 && found == (size_t)-1) {
        const char* s = r->m_text ? r->m_text : "";
        if (s[i] == '\n') found = i;
        --i;
    }
    return found != (size_t)-1;
}
}   // namespace ns_HUDRolloverModel_lambda_9e6a14c7_operator_call

// @f4 0x140abbe90  game/interface/hud/HUDRolloverModel.cpp:477
namespace ns_HUDRolloverModel_lambda_b5fa5026_operator_call {
struct CachedBool
{
    bool value;
    bool initialized;
    unsigned char padding[6];
    void* calculation;
};

struct CachedInteger
{
    unsigned int AlignedBuffer;
    bool hasValue;
    unsigned char padding[3];
    __int64 Functor;
};

struct CachedActor
{
    void* value;
    bool initialized;
    unsigned char padding[7];
};

struct BSTOptional_BGSLocalizedString
{
    void* value;
    bool hasValue;
};

extern "C"
{
    extern unsigned __int64 pPlayer;
    bool __fastcall HUDRolloverModel_lambda_34357358_operator_call(void* calculation);
    bool __fastcall HUDRolloverModel_lambda_9e6a14c7_operator_call(void* calculation);
    bool __fastcall HUDRolloverModel_lambda_ffd5fc98_operator_call(void* calculation);
    __int64 __fastcall HUDRolloverModel_lambda_6145f1ed_operator_call(__int64* calculation);
    bool __fastcall HUDRolloverModel_lambda_f869deba_operator_call(void* calculation);
    CachedActor* __fastcall BSTCachedCalculation_lambda_074410dc_operator_call(void* calculation);
    BSTOptional_BGSLocalizedString* __fastcall BSTCachedCalculation_lambda_2a81b530_operator_call(__int64 calculation);
    __int64 __fastcall PlayerCharacter_GetActorDoingPlayerCommand(unsigned __int64 actor);
}

struct lambda_b5fa502623b3fc2c6fdd19d9b5a412f6
{
    CachedBool* useMultiActivateButtons;
    CachedBool* firstMultiStringHasToken;
    void* spPickRef;
    CachedBool* useCommandText;
    CachedInteger* currentCommandType;
    CachedActor* pactorDoingPlayerCommand;
    CachedBool* useActivateText;
    CachedBool* useAutoLoadDoorText;

    __int64 operator()();
};

// src: PC_PDB_2019 0x140abbe90
__int64 lambda_b5fa502623b3fc2c6fdd19d9b5a412f6::operator()()
{
    unsigned int result = 0;
    CachedBool* cached = useMultiActivateButtons;
    if (!cached->initialized)
    {
        cached->value = HUDRolloverModel_lambda_34357358_operator_call(&cached->calculation);
        if (!cached->initialized)
            cached->initialized = true;
    }

    if (cached->value)
    {
        cached = firstMultiStringHasToken;
        if (!cached->initialized)
        {
            cached->value = HUDRolloverModel_lambda_9e6a14c7_operator_call(&cached->calculation);
            if (!cached->initialized)
                cached->initialized = true;
        }
        if (cached->value)
            result = 1;
        else if (BSTCachedCalculation_lambda_074410dc_operator_call(spPickRef)->value != nullptr)
            result = 2;
    }
    else
    {
        cached = useCommandText;
        if (!cached->initialized)
        {
            cached->value = HUDRolloverModel_lambda_ffd5fc98_operator_call(&cached->calculation);
            if (!cached->initialized)
                cached->initialized = true;
        }

        if (cached->value)
        {
            CachedInteger* cachedInt = currentCommandType;
            if (!cachedInt->hasValue)
            {
                cachedInt->AlignedBuffer = static_cast<unsigned int>(HUDRolloverModel_lambda_6145f1ed_operator_call(&cachedInt->Functor));
                if (!cachedInt->hasValue)
                    cachedInt->hasValue = true;
            }
            if (cachedInt->AlignedBuffer != 9)
            {
                CachedActor* cachedActor = pactorDoingPlayerCommand;
                if (!cachedActor->initialized)
                {
                    cachedActor->value = reinterpret_cast<void*>(PlayerCharacter_GetActorDoingPlayerCommand(pPlayer));
                    if (!cachedActor->initialized)
                        cachedActor->initialized = true;
                }
                if (cachedActor->value)
                    result = 3;
                else if (BSTCachedCalculation_lambda_074410dc_operator_call(spPickRef)->value != nullptr)
                    result = 2;
            }
        }
        else
        {
            cached = useActivateText;
            if (!cached->initialized)
            {
                cached->value = HUDRolloverModel_lambda_f869deba_operator_call(&cached->calculation);
                if (!cached->initialized)
                    cached->initialized = true;
            }
            if (cached->value)
                result = 4;
            else
            {
                cached = useAutoLoadDoorText;
                if (!cached->initialized)
                {
                    cached->value = BSTCachedCalculation_lambda_2a81b530_operator_call(reinterpret_cast<__int64>(cached->calculation))->hasValue;
                    if (!cached->initialized)
                        cached->initialized = true;
                }
                if (cached->value)
                    result = 5;
            }
        }
    }
    return result;
}
}   // namespace ns_HUDRolloverModel_lambda_b5fa5026_operator_call

// @f4 0x140abc080  game/interface/hud/HUDRolloverModel.cpp:520
namespace ns_HUDRolloverModel_lambda_0dc22272_operator_call {
template<class C, int N, class Policy> class BSStringT {
public:
    BSStringT& operator+=(const C*);
    C* pString;
    unsigned short sLen, sMaxLen;
};
namespace detail { template<class C, int B> class BSFixedString { public: const C* data; }; }
const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, 1>&);
struct CachedCategory { unsigned int AlignedBuffer; bool hasValue; void* Functor; };
struct HUDNameContext { CachedCategory* nextRolloverNounState; void* firstMultiActivateButton; void* spPickRef; void* commandedActorDisplayName; void* getActivateButtonText; void* autoLoadDoorText; };
unsigned int HUDRolloverModel_lambda_b5fa5026_operator_call(void*);
const char* HUDRolloverModel_lambda_58e7e61a_operator_call(void*);
TESObjectREFR** BSTCachedCalculation_lambda_074410dc_operator_call(void*);
const detail::BSFixedString<char, 1>* BSTCachedCalculation_lambda_2a81b530_operator_call(void*);
const char** BSTCachedCalculation_lambda_2b8d0fee_operator_call(void*);
const char** BSTCachedCalculation_lambda_61e1e618_operator_call(void*);

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
BSString* HUDRolloverModel_lambda_0dc22272_operator_call(HUDNameContext* context, BSString* result)
{
    result->pString = 0;
    result->sLen = 0;
    result->sMaxLen = 0;
    CachedCategory* category = context->nextRolloverNounState;
    if (!category->hasValue) {
        category->AlignedBuffer = HUDRolloverModel_lambda_b5fa5026_operator_call(category->Functor);
        if (!category->hasValue) category->hasValue = true;
    }
    char ptemp[512];
    switch (category->AlignedBuffer) {
    case 1: {
        char* remainder = 0;
        const char* value = *BSTCachedCalculation_lambda_2b8d0fee_operator_call(context->firstMultiActivateButton);
        strcpy_s(ptemp, sizeof(ptemp), value ? value : "");
        *result += strtok_s(ptemp, "\n", &remainder);
        break;
    }
    case 2:
        *result += (*BSTCachedCalculation_lambda_074410dc_operator_call(context->spPickRef))->GetDisplayFullName();
        break;
    case 3:
        *result += *BSTCachedCalculation_lambda_61e1e618_operator_call(context->commandedActorDisplayName);
        break;
    case 4: {
        char* remainder = 0;
        strcpy_s(ptemp, sizeof(ptemp), HUDRolloverModel_lambda_58e7e61a_operator_call(context->getActivateButtonText));
        *result += strtok_s(ptemp, "\n", &remainder);
        break;
    }
    case 5:
        *result += GetTextAfterLocalizationId(*BSTCachedCalculation_lambda_2a81b530_operator_call(context->autoLoadDoorText));
        break;
    }
    return result;
}
}   // namespace ns_HUDRolloverModel_lambda_0dc22272_operator_call

// @f4 0x140abc1c0  game/interface/hud/HUDRolloverModel.cpp:566
namespace ns_HUDRolloverModel_lambda_c1fd63a3_operator_call {
class CopySource;
struct CopyResult;

void HUDRolloverModel_lambda_0dc22272_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* getRolloverNoun;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDRolloverModel_lambda_c1fd63a3_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDRolloverModel_lambda_0dc22272_operator_call(holder->getRolloverNoun, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_c1fd63a3_operator_call

// @f4 0x140abc240  game/interface/hud/HUDRolloverModel.cpp:569
namespace ns_HUDRolloverModel_lambda_0e508ef3_operator_call {
namespace {

struct LazyValue {
    uint8_t AlignedBuffer;
    uint8_t hasValue;
    uint16_t pad0;
    uint32_t pad1;
    uint64_t Functor;
};

struct RolloverQuery {
    LazyValue* useMultiActivateButtons;       // 0x00
    LazyValue* firstMultiStringHasToken;   // 0x08
    void* firstMultiActivateButton;     // 0x10
    void* firstMultiString;      // 0x18
    LazyValue* useCommandText;      // 0x20
    void* spPickRef;       // 0x28
    LazyValue* pickRefIsActorDoingPlayerCommand; // 0x30
    void* currentCommandType;      // 0x38
    void* commandModeText;       // 0x40
    LazyValue* useActivateText;        // 0x48
    void* getActivateButtonText;         // 0x50
};

struct OutputString {
    char* pString;
    uint32_t length;
};

template <uint8_t (*Compute)(uint64_t*)>
bool Resolve(LazyValue* field)
{
    if (!field->hasValue) {
        field->AlignedBuffer = Compute(&field->Functor);
        if (!field->hasValue)
            field->hasValue = 1;
    }
    return field->AlignedBuffer != 0;
}

} // namespace

extern "C" {

uint8_t HUDRolloverModel_lambda_34357358_operator_call(uint64_t*);
uint8_t HUDRolloverModel_lambda_9e6a14c7_operator_call(uint64_t*);
uint8_t HUDRolloverModel_lambda_ffd5fc98_operator_call(uint64_t*);
uint8_t HUDRolloverModel_lambda_33a57347_operator_call(uint64_t*);
uint8_t HUDRolloverModel_lambda_f869deba_operator_call(uint64_t*);
void* BSTCachedCalculation_lambda_2b8d0fee_operator_call(void*);
void* BSTCachedCalculation_lambda_98a736ae_operator_call(void*);
void** BSTCachedCalculation_lambda_074410dc_operator_call(void*);
uint32_t* BSTCachedCalculation_lambda_6145f1ed_operator_call(void*);
const char** BSTCachedCalculation_lambda_0ce233d3_operator_call(void*);
const char* HUDRolloverModel_lambda_58e7e61a_operator_call(void*);
const char* TESObjectREFR_GetDisplayFullName(void*);
void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(OutputString*, const char*);
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(OutputString*, const char*, const char*, const char*);
}

OutputString* HUDRolloverModel_lambda_0e508ef3_operator_call(RolloverQuery* query, OutputString* output) // src: PC_PDB_2019 0x140abc240
{
    output->pString = nullptr;
    output->length = 0;

    char ptemp[0x200];
    const char* text = nullptr;
    char* pstrtokRemainder;

    if (Resolve<HUDRolloverModel_lambda_34357358_operator_call>(query->useMultiActivateButtons)) {
        if (Resolve<HUDRolloverModel_lambda_9e6a14c7_operator_call>(query->firstMultiStringHasToken)) {
            pstrtokRemainder = nullptr;
            const char** info = static_cast<const char**>(BSTCachedCalculation_lambda_2b8d0fee_operator_call(query->firstMultiActivateButton));
            text = *info ? *info : "";
            strcpy_s(ptemp, 0x200, text);
            strtok_s(ptemp, "\n", &pstrtokRemainder);
            text = pstrtokRemainder;
        } else {
            const char** info = static_cast<const char**>(BSTCachedCalculation_lambda_98a736ae_operator_call(query->firstMultiString));
            text = *info ? *info : "";
        }
    } else if (Resolve<HUDRolloverModel_lambda_ffd5fc98_operator_call>(query->useCommandText)) {
        if (*BSTCachedCalculation_lambda_074410dc_operator_call(query->spPickRef) == nullptr) {
            text = *BSTCachedCalculation_lambda_0ce233d3_operator_call(query->commandModeText);
        } else if (Resolve<HUDRolloverModel_lambda_33a57347_operator_call>(query->pickRefIsActorDoingPlayerCommand)
                   || *BSTCachedCalculation_lambda_6145f1ed_operator_call(query->currentCommandType) == 1
                   || *BSTCachedCalculation_lambda_6145f1ed_operator_call(query->currentCommandType) == 3) {
            text = *BSTCachedCalculation_lambda_0ce233d3_operator_call(query->commandModeText);
        } else {
            void* object = *BSTCachedCalculation_lambda_074410dc_operator_call(query->spPickRef);
            const char** prefix = BSTCachedCalculation_lambda_0ce233d3_operator_call(query->commandModeText);
            const char* name = TESObjectREFR_GetDisplayFullName(object);
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(output, "%s %s", *prefix, name);
            return output;
        }
    } else if (Resolve<HUDRolloverModel_lambda_f869deba_operator_call>(query->useActivateText)) {
        pstrtokRemainder = nullptr;
        text = HUDRolloverModel_lambda_58e7e61a_operator_call(query->getActivateButtonText);
        strcpy_s(ptemp, 0x200, text);
        strtok_s(ptemp, "\n", &pstrtokRemainder);
        text = pstrtokRemainder;
    } else {
        return output;
    }

    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(output, text);
    return output;
}
}   // namespace ns_HUDRolloverModel_lambda_0e508ef3_operator_call

// @f4 0x140abc460  game/interface/hud/HUDRolloverModel.cpp:608
namespace ns_HUDRolloverModel_lambda_de86d76b_operator_call {
class CopySource;
struct CopyResult;

void HUDRolloverModel_lambda_0e508ef3_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* getRolloverVerb;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDRolloverModel_lambda_de86d76b_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDRolloverModel_lambda_0e508ef3_operator_call(holder->getRolloverVerb, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_de86d76b_operator_call

// @f4 0x140abc4a0  game/interface/hud/HUDRolloverModel.cpp:611
namespace ns_HUDRolloverModel_lambda_f9dbb486_operator_call {
uint64_t BSTCachedCalculation_lambda_9752f469_operator_call(uint64_t);
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(uint64_t, uint64_t);
uint64_t BSTCachedCalculation_lambda_17c8e172_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_34357358_operator_call(uint64_t);


struct ObservedLayout2 {
    uint64_t pString;
    uint32_t field8;
};

struct ObservedLayout1 {
    uint64_t useMultiActivateButtons;
    uint64_t multiActivateMode;
    uint64_t secondMultiActivatebutton;
};

uint64_t HUDRolloverModel_lambda_f9dbb486_operator_call(const ObservedLayout1* typed1, ObservedLayout2* typed2)
{
    typed2->pString = static_cast<uint64_t>(0);
    typed2->field8 = 0;
    const uint64_t value291 = typed1->useMultiActivateButtons;
    const uint8_t value321 = *reinterpret_cast<const uint8_t*>(value291 + 0x1);
    if (!(value321 != static_cast<uint8_t>(0))) {
        const uint64_t callResult411 = HUDRolloverModel_lambda_34357358_operator_call(value291 + 0x8);
        const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value291 + 0x1);
        *reinterpret_cast<uint8_t*>(value291) = static_cast<uint8_t>(callResult411);
        if (!(value461 != 0)) {
            *reinterpret_cast<uint8_t*>(value291 + 0x1) = 1;
        }
    }
    const uint8_t value581 = *reinterpret_cast<const uint8_t*>(value291);
    if (!(value581 == 0)) {
        const uint64_t value631 = typed1->multiActivateMode;
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value631 + 0x4);
        if (!(value671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value631 + 0x8);
            const uint64_t callResult771 = BSTCachedCalculation_lambda_17c8e172_operator_call(value731);
            const uint8_t value821 = *reinterpret_cast<const uint8_t*>(value631 + 0x4);
            const uint32_t value861 = *reinterpret_cast<const uint32_t*>(callResult771);
            *reinterpret_cast<uint32_t*>(value631) = value861;
            if (!(value821 != 0)) {
                *reinterpret_cast<uint8_t*>(value631 + 0x4) = 1;
            }
        }
        const uint32_t value961 = *reinterpret_cast<const uint32_t*>(value631);
        if (!(value961 != 1)) {
            const uint64_t value1011 = typed1->secondMultiActivatebutton;
            const uint64_t callResult1051 = BSTCachedCalculation_lambda_9752f469_operator_call(value1011);
            const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(callResult1051);
            BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(reinterpret_cast<uintptr_t>(typed2), (value1171 != 0) ? value1171 : reinterpret_cast<uintptr_t>(""));
        }
    }
    return reinterpret_cast<uintptr_t>(typed2);
}
}   // namespace ns_HUDRolloverModel_lambda_f9dbb486_operator_call

// @f4 0x140abc550  game/interface/hud/HUDRolloverModel.cpp:619
namespace ns_HUDRolloverModel_lambda_ec15795b_operator_call {
class CopySource;
struct CopyResult;

void HUDRolloverModel_lambda_f9dbb486_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* getRolloverVerbSecondary;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDRolloverModel_lambda_ec15795b_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDRolloverModel_lambda_f9dbb486_operator_call(holder->getRolloverVerbSecondary, out);
    return out;
}
}   // namespace ns_HUDRolloverModel_lambda_ec15795b_operator_call

// @f4 0x140abc580  game/interface/hud/HUDRolloverModel.cpp:622
namespace ns_HUDRolloverModel_lambda_47efb7d6_operator_call {
// Leaf of the world-location accessor: follows the stored handle through the
// cache lookup and returns the value carried by the resolved record.
// HUDRolloverModel_lambda_47efb7d6_operator_call  (provenance: no bound symbol; address-named)

// Resolved record: payload of interest sits at offset 0xe0.
struct ResolvedRecord {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    uint64_t value;  // offset 0xe0
};

struct CachedHandle {
    ResolvedRecord* record;  // offset 0
};

struct Holder {
    CachedHandle* spPickRef;  // offset 0
};

extern "C" CachedHandle* BSTCachedCalculation_lambda_074410dc_operator_call(CachedHandle* handle);

uint64_t HUDRolloverModel_lambda_47efb7d6_operator_call(Holder* self) {
    CachedHandle* handle = BSTCachedCalculation_lambda_074410dc_operator_call(self->spPickRef);
    return handle->record->value;
}
}   // namespace ns_HUDRolloverModel_lambda_47efb7d6_operator_call

// @f4 0x140abc5c0  game/interface/hud/HUDRolloverModel.cpp:623
namespace ns_HUDRolloverModel_lambda_5adeb368_operator_call {
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);

uint32_t HUDRolloverModel_lambda_5adeb368_operator_call(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
    if (!(value91 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        const uint64_t callResult191 = BSTCachedCalculation_lambda_074410dc_operator_call(value151);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(callResult191);
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value281 + 0xe0);
        *reinterpret_cast<uint64_t*>(value61) = value311;
        if (!(value241 != 0)) {
            *reinterpret_cast<uint8_t*>(value61 + 0x8) = 1;
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value61);
    const uint8_t value501 = *reinterpret_cast<const uint8_t*>(value471 + 0x1a);
    return static_cast<uint32_t>(value501);
}
}   // namespace ns_HUDRolloverModel_lambda_5adeb368_operator_call

// @f4 0x140abc630  game/interface/hud/HUDRolloverModel.cpp:624
namespace ns_HUDRolloverModel_lambda_693ba1a7_operator_call {
class LookupKey;
class StateKey;

// src: reasoned name. What the first lookup returns: a pointer that is null when nothing is there.
struct BSPointerHandleSmartPointer {
    void* m_pObject;
};

BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_074410dc_operator_call(LookupKey* key);  // finds the object for the key
uint32_t* BSTCachedCalculation_lambda_5adeb368_operator_call(StateKey* key);      // the state for the key

// src: reasoned name. Holds an object key and a state key.
struct StateQuery {
    LookupKey* spPickRef;  // 00
    StateKey* objectRefFormType;    // 08
};

// src: reasoned name. Whether the object exists and its state is 0x32.
bool HUDRolloverModel_lambda_693ba1a7_operator_call(const StateQuery* query)
{
    return BSTCachedCalculation_lambda_074410dc_operator_call(query->spPickRef)->m_pObject && *BSTCachedCalculation_lambda_5adeb368_operator_call(query->objectRefFormType) == 0x32;
}
}   // namespace ns_HUDRolloverModel_lambda_693ba1a7_operator_call

// @f4 0x140abc690  game/interface/hud/HUDRolloverModel.cpp:625
namespace ns_HUDRolloverModel_lambda_bda0d8e5_operator_call {
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);
uint64_t BSTCachedCalculation_lambda_5adeb368_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_ffd5fc98_operator_call(uint64_t);

uint8_t HUDRolloverModel_lambda_bda0d8e5_operator_call(uint64_t *self)

{
  char *destination1;
  int64_t *destination2;
  int *value3;
  char value4;

  destination1 = (char *)*self;
  if (destination1[1] != '\0') goto done;
  destination2 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(*(uint64_t *)(destination1 + 8)));
  if (*destination2 == 0) {
finish:
    value4 = '\0';
  }
  else {
    value3 = (int *)BSTCachedCalculation_lambda_5adeb368_operator_call((uint64_t)(*(uint64_t *)(destination1 + 0x10)));
    if (*value3 != 0x32) goto finish;
    value4 = '\x01';
  }
  *destination1 = value4;
  if (destination1[1] == '\0') {
    destination1[1] = '\x01';
  }
done:
  if (*destination1 != '\0') {
    destination1 = (char *)self[1];
    if (destination1[1] == '\0') {
      value4 = (char)(HUDRolloverModel_lambda_ffd5fc98_operator_call((uint64_t)(destination1 + 8)));
      *destination1 = value4;
      if (destination1[1] == '\0') {
        destination1[1] = '\x01';
      }
    }
    if (*destination1 == '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_bda0d8e5_operator_call

// @f4 0x140abc730  game/interface/hud/HUDRolloverModel.cpp:627
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);
uint64_t ExtraDataList_GetLegendaryMod(uint64_t);

uint8_t HUDRolloverModel_lambda_18519540_operator_call(uint64_t *self)

{

  int64_t *value1;

  int64_t legendaryMod;

  value1 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(*self));

  if (*value1 != 0) {

    value1 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(*self));

    legendaryMod = ExtraDataList_GetLegendaryMod((uint64_t)(*(uint64_t *)(*value1 + 0x100)));

    if (legendaryMod != 0) {

      return 1;

    }

  }

  return 0;

}

// @f4 0x140abc7a0  game/interface/hud/HUDRolloverModel.cpp:628
namespace ns_HUDRolloverModel_lambda_5a1c4b39_operator_call {
struct Object;
struct Object2;
struct BSPointerHandleSmartPointer;
struct TESObjectREFR;
struct Object5;

struct Object
{
    Object2* legendary; // +0x0
    Object5* nextRolloverNounState; // +0x8
};

struct Object2
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    void* Functor; // +0x8
};

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject; // +0x0
};

struct TESObjectREFR
{
    uint8_t pad0[0x100];
    void* spExtraList; // +0x100
};

struct Object5
{
    int AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x4
    uint8_t pad5[0x3];
    void* Functor; // +0x8
};

void* ExtraDataList_GetLegendaryMod(void*);
int HUDRolloverModel_lambda_b5fa5026_operator_call(void*);
BSPointerHandleSmartPointer* BSTCachedCalculation_lambda_074410dc_operator_call(void*);

bool HUDRolloverModel_lambda_5a1c4b39_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->legendary;
    if (apArg1->legendary->hasValue == 0)
    {
        Object2* value = apArg1->legendary;
        unsigned char value2;
        if (BSTCachedCalculation_lambda_074410dc_operator_call(apArg1->legendary->Functor)->m_pObject != 0 && ExtraDataList_GetLegendaryMod(BSTCachedCalculation_lambda_074410dc_operator_call(value->Functor)->m_pObject->spExtraList) != 0)
        {
            value2 = 1;
        }
        else
        {
            value2 = 0;
        }
        value->AlignedBuffer = value2;
        if (value->hasValue == 0)
        {
            value->hasValue = 1;
        }
        value3 = value;
    }
    void* value6 = value3;
    if (value3->AlignedBuffer != 0)
    {
        Object5* value5 = apArg1->nextRolloverNounState;
        if (apArg1->nextRolloverNounState->hasValue == 0)
        {
            Object5* value4 = apArg1->nextRolloverNounState;
            value4->AlignedBuffer = HUDRolloverModel_lambda_b5fa5026_operator_call(apArg1->nextRolloverNounState->Functor);
            if (value4->hasValue == 0)
            {
                value4->hasValue = 1;
            }
            value5 = value4;
        }
        if (value5->AlignedBuffer != 3)
        {
            return true;
        }
        value6 = value5;
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_5a1c4b39_operator_call

// @f4 0x140abc850  game/interface/hud/HUDRolloverModel.cpp:631
namespace ns_HUDRolloverModel_lambda_6e5246ae_operator_call {
// The object reached through the outer pointer holds a pointer to a record whose
// leading integer is examined here.
struct Abc850Record {
    int type;
};

struct Abc850Source {};

struct Abc850Outer {
    Abc850Source* objectRefFormType;
};

Abc850Record* BSTCachedCalculation_lambda_5adeb368_operator_call(Abc850Source* source);

bool HUDRolloverModel_lambda_6e5246ae_operator_call(Abc850Outer* outer) {
    return BSTCachedCalculation_lambda_5adeb368_operator_call(outer->objectRefFormType)->type == 0x29;
}
}   // namespace ns_HUDRolloverModel_lambda_6e5246ae_operator_call

// @f4 0x140abc880  game/interface/hud/HUDRolloverModel.cpp:632
namespace ns_HUDRolloverModel_lambda_983ee647_operator_call {
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);

uint64_t HUDRolloverModel_lambda_983ee647_operator_call(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
    if (!(value91 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        const uint64_t callResult191 = BSTCachedCalculation_lambda_074410dc_operator_call(value151);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(callResult191);
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value281 + 0xe0);
        *reinterpret_cast<uint64_t*>(value61) = value311;
        if (!(value241 != 0)) {
            *reinterpret_cast<uint8_t*>(value61 + 0x8) = 1;
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value61);
    if ((value471 == 0) || !((*reinterpret_cast<const uint8_t*>(value471 + 0x1a)) == 0x29)) {
        return static_cast<uint64_t>(0);
    } else {
        return value471;
    }
}
}   // namespace ns_HUDRolloverModel_lambda_983ee647_operator_call

// @f4 0x140abc8f0  game/interface/hud/HUDRolloverModel.cpp:633
namespace ns_HUDRolloverModel_lambda_3ca64c34_operator_call {
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);
uint64_t BSTCachedCalculation_lambda_5adeb368_operator_call(uint64_t);
uint64_t BSTCachedCalculation_lambda_983ee647_operator_call(uint64_t);

uint64_t HUDRolloverModel_lambda_3ca64c34_operator_call(uint64_t *self)
{
    char *v1;
    struct { uint64_t *v; } w_v2;
    int *v3;
    int64_t *v4;

    v1 = (char *)*self;
    if (v1[1] == '\0') {
        v3 = (int *)BSTCachedCalculation_lambda_5adeb368_operator_call(*(uint64_t *)(v1 + 8));
        *v1 = *v3 == 0x29;
        if (v1[1] == '\0') {
            v1[1] = '\x01';
        }
    }
    if (*v1 != '\0') {
        v4 = (int64_t *)BSTCachedCalculation_lambda_983ee647_operator_call(self[1]);
        return *(uint64_t *)(*v4 + 0x158);
    }
    w_v2.v = (uint64_t *)self[2];
    if (*(char *)(w_v2.v + 1) == '\0') {
        v4 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call(w_v2.v[2]);
        *w_v2.v = *(uint64_t *)(*v4 + 0xe0);
        if (*(char *)(w_v2.v + 1) == '\0') {
            *(uint8_t *)(w_v2.v + 1) = 1;
        }
    }
    return *w_v2.v;
}
}   // namespace ns_HUDRolloverModel_lambda_3ca64c34_operator_call

// @f4 0x140abc9b0  game/interface/hud/HUDRolloverModel.cpp:635
namespace ns_HUDRolloverModel_lambda_54868a8e_operator_call {
extern uint64_t BSTSingletonSDMBase_pinstanceS_FavoritesManager;
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);
uint64_t HUDRolloverModel_lambda_3ca64c34_operator_call(uint64_t);
uint64_t FavoritesManager_DoesItemProvideComponentForFavoritedItem(uint64_t, uint64_t);

uint8_t HUDRolloverModel_lambda_54868a8e_operator_call(uint64_t *self)

{
  uint64_t *destination1;
  int64_t *value2;
  uint64_t value3;
  char doesItemProvideComponentForFavoritedItem;

  value2 = (int64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((uint64_t)(*self));
  if (*value2 != 0) {
    destination1 = (uint64_t *)self[1];
    if (*(char *)(destination1 + 1) == '\0') {
      value3 = HUDRolloverModel_lambda_3ca64c34_operator_call((uint64_t)(destination1 + 2));
      *destination1 = value3;
      if (*(char *)(destination1 + 1) == '\0') {
        *(uint8_t *)(destination1 + 1) = 1;
      }
    }
    doesItemProvideComponentForFavoritedItem = (char)(FavoritesManager_DoesItemProvideComponentForFavoritedItem((uint64_t)(BSTSingletonSDMBase_pinstanceS_FavoritesManager),(uint64_t)(*destination1)));
    if (doesItemProvideComponentForFavoritedItem != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace ns_HUDRolloverModel_lambda_54868a8e_operator_call

// @f4 0x140abca30  game/interface/hud/HUDRolloverModel.cpp:638
namespace ns_HUDRolloverModel_lambda_6153a362_operator_call {
typedef uint64_t code_t(...);

extern uint64_t sDisarm_uValue_str;
int64_t * BSTCachedCalculation_lambda_074410dc_operator_call(int64_t *a1);
int64_t * BSTCachedCalculation_lambda_de86d76b_operator_call(int64_t *a1);

bool HUDRolloverModel_lambda_6153a362_operator_call(uint64_t *self)
{
  char *pc1;
  uint8_t *_Str2;
  uint64_t *pu3;
  int64_t l4;
  int64_t *pl5;
  char *_Str1;
  bool b6;

  pu3 = (uint64_t *)BSTCachedCalculation_lambda_074410dc_operator_call((int64_t *)(*self));
  l4 = (**(code_t **)(*(int64_t *)*pu3 + 0x5b0))(*pu3);
  if (l4 != 0) {
    _Str2 = (uint8_t *)(sDisarm_uValue_str);
    pl5 = BSTCachedCalculation_lambda_de86d76b_operator_call((int64_t *)(self[1]));
    pc1 = (char *)*pl5;
    _Str1 = "";
    if (pc1 != (char *)0x0) {
      _Str1 = pc1;
    }
    b6 = false;
    if (_Str2 != (uint8_t *)0x0) {
      if (_stricmp(_Str1, (const char *)_Str2) == 0) {
        b6 = true;
      }
    } else if (pc1 == (char *)0x0) {
      b6 = true;
    }
    if (b6) {
      return true;
    }
  }
  return false;
}
}   // namespace ns_HUDRolloverModel_lambda_6153a362_operator_call

// @f4 0x140abcac0  game/interface/hud/HUDRolloverModel.cpp:640
namespace ns_HUDRolloverModel_lambda_2d8a3232_operator_call {
extern "C" const char* sPickpocket_uValue_str;

struct BSStringT_char_1 {
    const char* pString;

    int Compare(const char* other) const {
        const char* s = pString ? pString : "";
        if (other) {
            return _stricmp(s, other);
        }
        return (pString != 0) ? 1 : 0;
    }
};

extern "C" const BSStringT_char_1* BSTCachedCalculation_lambda_de86d76b_operator_call(void* obj);

struct Holder {
    void* nextRolloverVerb;
};

extern "C" bool HUDRolloverModel_lambda_2d8a3232_operator_call(const Holder* self) {
    const char* target = sPickpocket_uValue_str;
    const BSStringT_char_1* w = BSTCachedCalculation_lambda_de86d76b_operator_call(self->nextRolloverVerb);
    return w->Compare(target) == 0;
}
}   // namespace ns_HUDRolloverModel_lambda_2d8a3232_operator_call

// @f4 0x140abcb50  game/interface/hud/HUDRolloverModel.cpp:641
namespace ns_HUDRolloverModel_lambda_ea7887a4_operator_call {
struct Sub { char pad[8]; };

bool HUDRolloverModel_lambda_2d8a3232_operator_call(void* sub);
bool HUDRolloverModel_lambda_6153a362_operator_call(void* sub);
TESObjectREFR** BSTCachedCalculation_lambda_074410dc_operator_call(void* owner);
bool TESObjectREFR_IsCrimeToActivate(TESObjectREFR* item);

struct Lazy {
    bool value;
    bool valid;
    char pad[6];
    Sub sub;
};

struct Owner {
    Lazy* isPickpocket;
    void* spPickRef;
    Lazy* isDisarmingProjectile;

    bool HUDRolloverModel_lambda_ea7887a4_operator_call();
};

bool Owner::HUDRolloverModel_lambda_ea7887a4_operator_call() {
    Lazy* a = isPickpocket;
    if (!a->valid) {
        bool v = HUDRolloverModel_lambda_2d8a3232_operator_call(&a->sub);
        a->value = v;
        if (!a->valid) a->valid = true;
    }
    if (!a->value) {
        if (*BSTCachedCalculation_lambda_074410dc_operator_call(spPickRef) != 0) {
            Lazy* b = isDisarmingProjectile;
            if (!b->valid) {
                bool v = HUDRolloverModel_lambda_6153a362_operator_call(&b->sub);
                b->value = v;
                if (!b->valid) b->valid = true;
            }
            if (!b->value && TESObjectREFR_IsCrimeToActivate(*BSTCachedCalculation_lambda_074410dc_operator_call(spPickRef))) return true;
        }
        return false;
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_ea7887a4_operator_call

// @f4 0x140abcc00  game/interface/hud/HUDRolloverModel.cpp:643
namespace ns_HUDRolloverModel_lambda_ab4b45d3_operator_call {
int BSFixedString_QLength(void* p);

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct HUDRolloverModel
{
    char pad0[0x528];
    char member[0x540 - 0x528];     // 0x528
    bool CurrentRolloverState_OptionalValue_hasValue;                     // 0x540
    char pad1[0x548 - 0x541];
    BSSpinLock CurrentRolloverState_DataLock;                // 0x548
};

struct Holder
{
    HUDRolloverModel* __this;

    bool HUDRolloverModel_lambda_ab4b45d3_operator_call();
};

bool Holder::HUDRolloverModel_lambda_ab4b45d3_operator_call()
{
    HUDRolloverModel* d = __this;
    bool ready;
    {
        BSAutoLock guard(&d->CurrentRolloverState_DataLock);
        ready = d->CurrentRolloverState_OptionalValue_hasValue;
    }
    return ready && BSFixedString_QLength(__this->member);
}
}   // namespace ns_HUDRolloverModel_lambda_ab4b45d3_operator_call

// @f4 0x140abccb0  game/interface/hud/HUDRolloverModel.cpp:646
namespace ns_HUDRolloverModel_lambda_c5c594b1_operator_call {
// Resolves the value held in the first lazily-initialized slot.
bool HUDRolloverModel_lambda_34357358_operator_call(void* sub);
// Resolves the integer held in the second lazily-initialized slot.
int* BSTCachedCalculation_lambda_17c8e172_operator_call(void* sub);

// Sub-object whose address is handed to the first resolver.
struct SubA {
    char unk00;
};

// A byte-sized cached value with a one-shot guard, sub-object at offset 8.
struct CacheA {
    bool AlignedBuffer;        // 0x0
    bool hasValue;  // 0x1
    int unk04;         // 0x4
    SubA sub;          // 0x8
};

// A 32-bit cached value with a one-shot guard, resolver pointer at offset 8.
struct CacheB {
    int AlignedBuffer;         // 0x0
    bool hasValue;  // 0x4
    void* Functor;         // 0x8
};

// Owner holding the two lazily-initialized slots.
struct Owner {
    CacheA* useMultiActivateButtons;   // 0x0
    CacheB* multiActivateMode;  // 0x8
};

int HUDRolloverModel_lambda_c5c594b1_operator_call(Owner* self) {
    CacheA* a = self->useMultiActivateButtons;
    if (!a->hasValue) {
        a->AlignedBuffer = HUDRolloverModel_lambda_34357358_operator_call(&a->sub);
        if (!a->hasValue)
            a->hasValue = true;
    }
    if (a->AlignedBuffer) {
        CacheB* b = self->multiActivateMode;
        if (!b->hasValue) {
            b->AlignedBuffer = *BSTCachedCalculation_lambda_17c8e172_operator_call(b->Functor);
            if (!b->hasValue)
                b->hasValue = true;
        }
        switch (b->AlignedBuffer) {
        case 0:
            return UserEvents::ICI_SPECIALACTIVATEROLLOVER;
        case 1:
            return UserEvents::ICI_TWOBUTTONROLLOVER;
        }
    }
    return UserEvents::ICI_NONE;
}
}   // namespace ns_HUDRolloverModel_lambda_c5c594b1_operator_call

// @f4 0x140abcd70  game/interface/hud/HUDRolloverModel.cpp:664
namespace ns_HUDRolloverModel_lambda_d183f9fc_operator_call {
// addr: 0x140abcd70
// src: public symbols, PC_PDB_2019 0x140abcd70

struct LockedFlag
{
    bool IsSet()
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        return OptionalValue_hasValue;
    }

    bool OptionalValue_hasValue;
    uint8_t pad01[7];
    BSSpinLock DataLock;
};

struct HUDRolloverModel
{
    uint8_t pad000[0x538];
    uint32_t value;
    uint8_t pad53C[4];
    LockedFlag valid;
};

struct Lambda
{
    uint32_t HUDRolloverModel_lambda_d183f9fc_operator_call();

    HUDRolloverModel* __this;
};

uint32_t Lambda::HUDRolloverModel_lambda_d183f9fc_operator_call()
{
    if (__this->valid.IsSet())
    {
        return __this->value;
    }
    return UserEvents::ICI_NONE;
}
}   // namespace ns_HUDRolloverModel_lambda_d183f9fc_operator_call

// @f4 0x140abce20  game/interface/hud/HUDRolloverModel.cpp:679
namespace ns_HUDRolloverModel_lambda_bb72c6e1_operator_call {
extern "C" int HUDRolloverModel_lambda_d183f9fc_operator_call(void* self);
extern "C" int HUDRolloverModel_lambda_c5c594b1_operator_call(void* self);

struct Cls {
    void* currentInputContextOverride;
    void* nextInputContextOverride;
};

struct Node {
    int AlignedBuffer;
    uint8_t hasValue;
    uint8_t unk_field_1[3];
    void* Functor;
};

extern "C" bool HUDRolloverModel_lambda_bb72c6e1_operator_call(Cls* self)
{
    Node* a = static_cast<Node*>(self->currentInputContextOverride);
    if (a->hasValue == 0) {
        int r = HUDRolloverModel_lambda_d183f9fc_operator_call(&a->Functor);
        a->AlignedBuffer = r;
        if (a->hasValue == 0) {
            a->hasValue = 1;
        }
    }
    Node* b = static_cast<Node*>(self->nextInputContextOverride);
    if (b->hasValue == 0) {
        int r = HUDRolloverModel_lambda_c5c594b1_operator_call(b->Functor);
        b->AlignedBuffer = r;
        if (b->hasValue == 0) {
            b->hasValue = 1;
        }
    }
    return a->AlignedBuffer != b->AlignedBuffer;
}
}   // namespace ns_HUDRolloverModel_lambda_bb72c6e1_operator_call

// @f4 0x140abcec0  game/interface/hud/HUDRolloverModel.cpp:715
namespace ns_HUDRolloverModel_lambda_8022aa1e_operator_call {
enum CrosshairMode
{
    INVALID = 0,
    HOLSTERED = 1,
    MELEE = 2,
    HAND_TO_HAND = 3,
    GUN = 4,
    ADS_NO_SCOPE = 5,
    ADS = 6,
    COMMAND = 7,
    ACTIVATE = 8
};

template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *&AlignedBuffer; }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

template <class TFunctor>
class BSTCachedCalculation;

class HUDRolloverModel;
class lambda_93f6bb602d78c5515970ab71c23b7e0a;
class lambda_e9b5912bfaf07e2906df034070109dc4;
class lambda_5a817c840c9f9d8a8a0880b297b4e4ed;
class lambda_4fb85a08f9654f1b5e6f6ea5af460f37;
class lambda_34357358392e405b1fc4c5107cadc693;
class lambda_d446bb1e501fc3edb675fd42c15d57eb;
class lambda_f869debaeec46f69b86f8ad22d64165d;
class lambda_4a847f2b1b62f6b42ea0048b4261237a;
class lambda_ffd5fc989af2362490fe5078ce0c7b78;
class lambda_cbd5779dc508b30efb9b5e3d90f1c272;
class lambda_46d9b811a0317e3fbecbfe2986656634;
class lambda_b9f595b149132af044412d54a73e03d1;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_6a9bf61a07403d15e32d451c0a13a74c;
class lambda_de2e78296680cee40c0ba07f7abfa906;

bool HUDRolloverModel_lambda_a7aca241_operator_call(const class lambda_a7aca2418be375bbf678a8f5ed5d5859* apClosure);

class lambda_a7aca2418be375bbf678a8f5ed5d5859
{
public:
    bool operator()() const;
    HUDRolloverModel* __this;
};

template <>
class BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_a7aca241_operator_call(&Functor));
        return this->QValue();
    }
    lambda_a7aca2418be375bbf678a8f5ed5d5859 Functor;
};

bool HUDRolloverModel_lambda_f9cf8c49_operator_call(const class lambda_f9cf8c493007a86a599fa5a389cc1725* apClosure);

class lambda_f9cf8c493007a86a599fa5a389cc1725
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_93f6bb602d78c5515970ab71c23b7e0a>& pipboyActive;
    BSTCachedCalculation<lambda_e9b5912bfaf07e2906df034070109dc4>& rolloverSuppressed;
    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_5a817c840c9f9d8a8a0880b297b4e4ed>& showingCompanionMenu;
    BSTCachedCalculation<lambda_4fb85a08f9654f1b5e6f6ea5af460f37>& dialogueRefUsed;
    BSTCachedCalculation<lambda_34357358392e405b1fc4c5107cadc693>& useMultiActivateButtons;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_d446bb1e501fc3edb675fd42c15d57eb>& suppressCommandText;
    BSTCachedCalculation<lambda_f869debaeec46f69b86f8ad22d64165d>& useActivateText;
    BSTCachedCalculation<lambda_4a847f2b1b62f6b42ea0048b4261237a>& useAutoLoadDoorText;
};

template <>
class BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_f9cf8c49_operator_call(&Functor));
        return this->QValue();
    }
    lambda_f9cf8c493007a86a599fa5a389cc1725 Functor;
};

class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
};

template <>
class BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }
    lambda_ffd5fc989af2362490fe5078ce0c7b78 Functor;
};

bool HUDRolloverModel_lambda_cbd5779d_operator_call(const lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak;
};

template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_cbd5779d_operator_call(&Functor));
        return this->QValue();
    }
    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor;
};

bool HUDRolloverModel_lambda_46d9b811_operator_call(const lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent;
};

template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_46d9b811_operator_call(&Functor));
        return this->QValue();
    }
    lambda_46d9b811a0317e3fbecbfe2986656634 Functor;
};

bool HUDRolloverModel_lambda_b9f595b1_operator_call(const lambda_b9f595b149132af044412d54a73e03d1* apClosure);

class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;
};

template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDRolloverModel_lambda_b9f595b1_operator_call(&Functor));
        return this->QValue();
    }
    lambda_b9f595b149132af044412d54a73e03d1 Functor;
};

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    uint8_t unknown00C[0x4];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};


class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
        uint8_t unknown010[0x100];
        unsigned int uiFlags;
        uint8_t unknown114[0x23];
        char eType;
    };
    uint8_t unknown068[0x130];
    InstanceData WeaponData;
};

enum WEAPON_STATE
{
    WEAPON_SHEATHED = 0,
    WEAPON_WANT_TO_DRAW = 1,
    WEAPON_DRAWING = 2,
    WEAPON_DRAWN = 3,
    WEAPON_WANT_TO_SHEATH = 4,
    WEAPON_SHEATHING = 5,
    WEAPON_STATE_COUNT = 6
};

enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

class ActorState
{
public:
    WEAPON_STATE GetWeaponState() const { return WEAPON_STATE(nWeaponState); }
    GUN_STATE QGunState() const { return GUN_STATE(nGunState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};



class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter : public Actor
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class lambda_8022aa1ecef21b90f81b2e7ef14cf80a
{
public:
    CrosshairMode operator()() const;

    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725>& showRollover;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
};

// src: PC_PDB_2019 0x140abcec0
CrosshairMode lambda_8022aa1ecef21b90f81b2e7ef14cf80a::operator()() const
{
    CrosshairMode mode = ACTIVATE;
    if (pickRefIsQuickContainer())
    {
        mode = ACTIVATE;
    }
    else if (showRollover())
    {
        if (useCommandText() && hasActorDoingPlayerCommand() && (!playerShouldActivate() || inRoboticsExpertCommandMode()))
        {
            mode = COMMAND;
        }
        else
        {
            mode = ACTIVATE;
        }
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> weaponInstance = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        const WEAPON_STATE weaponState = pPlayer->GetWeaponState();
        // Q14: Bind the base pointer after the first state read so VC11
        // reloads the packed state only on the ranged crosshair path.
        const ActorState* playerState = pPlayer.m_pObject;
        if (weaponState != WEAPON_WANT_TO_DRAW && weaponState != WEAPON_DRAWING && weaponState != WEAPON_DRAWN)
        {
            mode = HOLSTERED;
        }
        else
        {
            TESObjectWEAP* pWeapon = weaponInstance.QObject();
            if (!pWeapon)
            {
                mode = HAND_TO_HAND;
            }
            else if (static_cast<unsigned int>(pWeapon->WeaponData.eType + 1) <= 7)
            {
                mode = MELEE;
            }
            else
            {
                const bool sighted = playerState->QGunState() == GUN_STATE_SIGHTED ||
                                     playerState->QGunState() == GUN_STATE_FIRING_SIGHTED;
                if (sighted)
                {
                    const TESObjectWEAP::InstanceData* pInstanceData = weaponInstance.QInstanceData();
                    mode = (pInstanceData ? pInstanceData->GetFlags(0x200000)
                                          : pWeapon->WeaponData.GetFlags(0x200000)) ? ADS : ADS_NO_SCOPE;
                }
                else
                {
                    mode = GUN;
                }
            }
        }
    }
    return mode;
}
}   // namespace ns_HUDRolloverModel_lambda_8022aa1e_operator_call

// @f4 0x140abd110  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRolloverModel_lambda_03c7709e_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x140abd190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRolloverModel_lambda_92b90809_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRolloverModel_lambda_92b90809_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_92b90809_operator_call

// @f4 0x140abd210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRolloverModel_lambda_c4c4193c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRolloverModel_lambda_c4c4193c_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_c4c4193c_operator_call

// @f4 0x140abd290  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRolloverModel_lambda_06bcbbef_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, layout::BSResource_Entry_NiTexture* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRolloverModel_lambda_06bcbbef_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiTexture* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRolloverModel_lambda_06bcbbef_operator_call

// @f4 0x140abd310  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, layout::BSResource_Entry_BSShaderData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRolloverModel_lambda_e89e96f0_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSShaderData* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x140abd3a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_e5a74b3b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRolloverModel_lambda_e5a74b3b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_e5a74b3b_operator_call

// @f4 0x140abd3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_e5a74b3b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRolloverModel_lambda_e5a74b3b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_e5a74b3b_helper_func_cdecl

// @f4 0x140abd470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_1c457169_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDRolloverModel_lambda_1c457169_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_1c457169_operator_call

// @f4 0x140abd490  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRolloverModel_lambda_1c457169_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x140abd4c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_421ebae4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRolloverModel_lambda_421ebae4_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_421ebae4_operator_call

// @f4 0x140abd510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_421ebae4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRolloverModel_lambda_421ebae4_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_421ebae4_helper_func_cdecl

// @f4 0x140abd570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_662011aa_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool HUDRolloverModel_lambda_662011aa_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_662011aa_operator_call

// @f4 0x140abd590  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRolloverModel_lambda_662011aa_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}

// @f4 0x140abd5c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_b73f5f79_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool HUDRolloverModel_lambda_b73f5f79_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_b73f5f79_operator_call

// @f4 0x140abd5e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRolloverModel_lambda_b73f5f79_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRolloverModel_lambda_b73f5f79_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_HUDRolloverModel_lambda_b73f5f79_helper_func_cdecl

// @f4 0x140abd650  game/ai/AIProcess.h:1441
namespace ns_HUDRolloverModel_lambda_19554d22_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int HUDRolloverModel_lambda_19554d22_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_HUDRolloverModel_lambda_19554d22_operator_call

// @f4 0x140abd690  game/ai/AIProcess.h:1453
namespace ns_HUDRolloverModel_lambda_43fc41bf_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int HUDRolloverModel_lambda_43fc41bf_operator_call(void *object) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *reinterpret_cast<void **>(first);
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(second);
  return BSContainer::Continue;
}
}   // namespace ns_HUDRolloverModel_lambda_43fc41bf_operator_call

// @f4 0x140abd6d0  game/ai/AIProcess.h:1441
namespace ns_HUDRolloverModel_lambda_1410aff3_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int HUDRolloverModel_lambda_1410aff3_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_HUDRolloverModel_lambda_1410aff3_operator_call

// @f4 0x140abe560  bscore/bstarrayalg.h:197
namespace ns_Find_HUDCommmandModeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDCommmandModeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<HUDCommmandModeEvent>*,BSTEventSink<HUDCommmandModeEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDCommmandModeEvent_ArrayEqualFunctor

// @f4 0x140abe5b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDCommmandModeEvent {
struct BSTArray_BSTEventSink_HUDCommmandModeEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_HUDCommmandModeEvent(BSTArray_BSTEventSink_HUDCommmandModeEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDCommmandModeEvent

// @f4 0x140abe600  bscore/bstarrayalg.h:197
namespace ns_Find_HUDReinitializedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDReinitializedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<HUDReinitializedEvent>*,BSTEventSink<HUDReinitializedEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDReinitializedEvent_ArrayEqualFunctor

// @f4 0x140abe650  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDReinitializedEvent {
struct BSTArray_BSTEventSink_HUDReinitializedEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_HUDReinitializedEvent(BSTArray_BSTEventSink_HUDReinitializedEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDReinitializedEvent

// @f4 0x140abe6a0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*,BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ArrayEqualFunctor

// @f4 0x140abe6f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140abe740  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDCommmandModeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDCommmandModeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent> >*,BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDCommmandModeEvent_ArrayEqualFunctor

// @f4 0x140abe790  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140abe7e0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDReinitializedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDReinitializedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent> >*,BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDReinitializedEvent_ArrayEqualFunctor

// @f4 0x140abe830  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDReinitializedEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDReinitializedEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140abe880  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PickRefStateChangedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_PickRefStateChangedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent> >*,BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PickRefStateChangedEvent_ArrayEqualFunctor

// @f4 0x140abe8d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PickRefStateChangedEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_PickRefStateChangedEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140abe920  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_CompanionMenuEnabled_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_CompanionMenuEnabled_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled> >*,BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_CompanionMenuEnabled_ArrayEqualFunctor

// @f4 0x140abe970  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140abe9c0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_InventoryUpdateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_InventoryUpdateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> >*,BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_InventoryUpdateEvent_ArrayEqualFunctor

// @f4 0x140abea10  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_InventoryUpdateEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_InventoryUpdateEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140abea60  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PlayerCommandTypeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_PlayerCommandTypeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> >*,BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PlayerCommandTypeEvent_ArrayEqualFunctor

// @f4 0x140abeab0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140abeb00  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_QuickContainerStateRequiresUpdate_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_QuickContainerStateRequiresUpdate_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >*,BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_QuickContainerStateRequiresUpdate_ArrayEqualFunctor

// @f4 0x140abeb50  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_QuickContainerStateRequiresUpdate(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140abeba0  bscore/bstarrayalg.h:197
namespace ns_Find_InventoryUpdateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_InventoryUpdateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<InventoryUpdateEvent>*,BSTEventSink<InventoryUpdateEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_InventoryUpdateEvent_ArrayEqualFunctor

// @f4 0x140abebf0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_InventoryUpdateEvent {
struct BSTArray_BSTEventSink_InventoryUpdateEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_InventoryUpdateEvent(BSTArray_BSTEventSink_InventoryUpdateEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_InventoryUpdateEvent

// @f4 0x140abec40  bscore/bstarrayalg.h:197
namespace ns_Find_PipboyLightEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PipboyLightEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<PipboyLightEvent>*,BSTEventSink<PipboyLightEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PipboyLightEvent_ArrayEqualFunctor

// @f4 0x140abec90  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PipboyLightEvent {
struct BSTArray_BSTEventSink_PipboyLightEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_PipboyLightEvent(BSTArray_BSTEventSink_PipboyLightEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PipboyLightEvent

// @f4 0x140abece0  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerCommandTypeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PlayerCommandTypeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<PlayerCommandTypeEvent>*,BSTEventSink<PlayerCommandTypeEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerCommandTypeEvent_ArrayEqualFunctor

// @f4 0x140abed30  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerCommandTypeEvent {
struct BSTArray_BSTEventSink_PlayerCommandTypeEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_PlayerCommandTypeEvent(BSTArray_BSTEventSink_PlayerCommandTypeEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerCommandTypeEvent

// @f4 0x140abeda0  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;
void* BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDCommmandModeEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent, apArg1);
    }
}

// @f4 0x140abedd0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDReinitializedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
void* BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDReinitializedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDReinitializedEvent

// @f4 0x140abee00  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
void* BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140abee30  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDCommmandModeEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDCommmandModeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDCommmandModeEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDCommmandModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140abee60  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDReinitializedEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent, apArg1);
    }
}

// @f4 0x140abee90  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PickRefStateChangedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
void* BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PickRefStateChangedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140abeec0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CompanionMenuEnabled {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
void* BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CompanionMenuEnabled(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140abeef0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_InventoryUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;
void* BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_InventoryUpdateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140abef20  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
void* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PlayerCommandTypeEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, apArg1);
    }
}

// @f4 0x140abef50  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;
void* BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140abef80  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_InventoryUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
void* BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_InventoryUpdateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_InventoryUpdateEvent

// @f4 0x140abefb0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PipboyLightEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
void* BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PipboyLightEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PipboyLightEvent

// @f4 0x140abefe0  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
void* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PlayerCommandTypeEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent, apArg1);
    }
}

// @f4 0x140abf010  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDCommmandModeEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;
void* BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDCommmandModeEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDCommmandModeEvent

// @f4 0x140abf040  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDReinitializedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
void* BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDReinitializedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDReinitializedEvent

// @f4 0x140abf070  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
void* BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140abf0a0  bscore/bstsingleton.h:111
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDCommmandModeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDCommmandModeEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDCommmandModeEvent, apArg1);
    }
}

// @f4 0x140abf0d0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDReinitializedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDReinitializedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140abf100  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PickRefStateChangedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
void* BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PickRefStateChangedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140abf130  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CompanionMenuEnabled {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
void* BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CompanionMenuEnabled(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140abf160  bscore/bstsingleton.h:111
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;
void* BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_InventoryUpdateEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent, apArg1);
    }
}

// @f4 0x140abf190  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerCommandTypeEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
void* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerCommandTypeEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140abf1c0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;
void* BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140abf1f0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_InventoryUpdateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
void* BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_InventoryUpdateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_InventoryUpdateEvent

// @f4 0x140abf220  bscore/bstsingleton.h:111
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
void* BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_PipboyLightEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent, apArg1);
    }
}

// @f4 0x140abf250  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerCommandTypeEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
void* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_PlayerCommandTypeEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PlayerCommandTypeEvent

// @f4 0x140abf280  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDCommmandModeEvent_ArrayEqualFunctor {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDCommmandModeEvent>*, BSTEventSink<HUDCommmandModeEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDCommmandModeEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDCommmandModeEvent* a, const BSTEventSinkHUDCommmandModeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDCommmandModeEventPtrArray& arArray, BSTEventSinkHUDCommmandModeEvent*& arValue, BSTEventSinkHUDCommmandModeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDCommmandModeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDCommmandModeEvent_ArrayEqualFunctor

// @f4 0x140abf2e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDCommmandModeEvent {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDCommmandModeEventPtrArray& arArray, BSTEventSinkHUDCommmandModeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDCommmandModeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDCommmandModeEvent

// @f4 0x140abf340  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDReinitializedEvent_ArrayEqualFunctor {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDReinitializedEvent>*, BSTEventSink<HUDReinitializedEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDReinitializedEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDReinitializedEvent* a, const BSTEventSinkHUDReinitializedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDReinitializedEventPtrArray& arArray, BSTEventSinkHUDReinitializedEvent*& arValue, BSTEventSinkHUDReinitializedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDReinitializedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDReinitializedEvent_ArrayEqualFunctor

// @f4 0x140abf3a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDReinitializedEvent {
// Private type for IsInArray_BSTEventSink_HUDReinitializedEvent (shared headers do not define it yet — Q5 debt).
struct BSTArray_BSTEventSink_HUDReinitializedEvent__ptr {
    void** pBuffer;              // 0x000
    char pad0008[8];
    unsigned int iSize;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_BSTEventSink_HUDReinitializedEvent(BSTArray_BSTEventSink_HUDReinitializedEvent__ptr* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->iSize; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->pBuffer[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDReinitializedEvent

// @f4 0x140abf400  bscore/bstarrayalg.h:305
struct EventListener;

struct ListenerList
{
    EventListener** entries;
    size_t capacity;
    uint32_t count;

    bool IsInArray_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ArrayEqualFunctor(EventListener* const& listener,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*,BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*>& arFunctor) const;
};

bool ListenerList::IsInArray_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ArrayEqualFunctor(EventListener* const& listener,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*,BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*>& arFunctor) const
{
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = 0; index < count && found == missing; ++index)
    {
        if (entries[index] == listener)
            found = index;
    }
    return found != missing;
}

// @f4 0x140abf460  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool IsInArray_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(void* const& value) const;
};

// Returns whether the array holds the given pointer.
bool PointerArray::IsInArray_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(void* const& arValue) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            if (*reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(entries) + byteOffset) == arValue)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140abf4c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDCommmandModeEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent* a, const BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent*& arValue, BSTEventSinkBSTValueRequestEventHUDCommmandModeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDCommmandModeEvent_ArrayEqualFunctor

// @f4 0x140abf520  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140abf580  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDReinitializedEvent_ArrayEqualFunctor {
// A dynamic array of 8-byte elements. The storage pointer is at offset 0
// and the element count is at offset 0x10.  // src: reasoned from the machine code
struct BSTArray
{
    void** pBuffer;      // 0x00
    uint32_t iAllocSize;   // 0x08
    uint32_t unk0c;   // 0x0C
    uint32_t iSize;   // 0x10
};

// Reports whether the array holds the pointer given by address.
bool IsInArray_BSTValueRequestEvent_HUDReinitializedEvent(BSTArray* arArray, void** arValue,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent> >*,BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent> >*>& arFunctor)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i)
    {
        if (arArray->pBuffer[i] == *arValue)
            index = i;
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDReinitializedEvent_ArrayEqualFunctor

// @f4 0x140abf5e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDReinitializedEvent {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventHUDReinitializedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDReinitializedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140abf640  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PickRefStateChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent* a, const BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent*& arValue, BSTEventSinkBSTValueRequestEventPickRefStateChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PickRefStateChangedEvent_ArrayEqualFunctor

// @f4 0x140abf6a0  bscore/bstarrayalg.h:310
// IsInArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*>  // src: PDB 1.10.155
struct SinkArray {
    void** pBuffer;
    unsigned long long pad;
    unsigned int iSize;
};

bool IsInArray_BSTValueRequestEvent_PickRefStateChangedEvent(SinkArray* arArray, void** arValue)
{
    unsigned int iSize = arArray->iSize;
    int foundIndex = -1;
    unsigned int index = 0;
    for (; index < iSize && foundIndex == -1; ++index) {
        if (arArray->pBuffer[index] == *arValue)
            foundIndex = (int)index;
    }
    return foundIndex != -1;
}

// @f4 0x140abf700  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_CompanionMenuEnabled_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCompanionMenuEnabled* a, const BSTEventSinkBSTValueRequestEventCompanionMenuEnabled* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray& arArray, BSTEventSinkBSTValueRequestEventCompanionMenuEnabled*& arValue, BSTEventSinkBSTValueRequestEventCompanionMenuEnabledEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventCompanionMenuEnabled**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_CompanionMenuEnabled_ArrayEqualFunctor

// @f4 0x140abf760  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray& arArray, BSTEventSinkBSTValueRequestEventCompanionMenuEnabled*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCompanionMenuEnabled**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140abf7c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_InventoryUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventInventoryUpdateEvent* a, const BSTEventSinkBSTValueRequestEventInventoryUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*& arValue, BSTEventSinkBSTValueRequestEventInventoryUpdateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventInventoryUpdateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_InventoryUpdateEvent_ArrayEqualFunctor

// @f4 0x140abf820  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_InventoryUpdateEvent {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventInventoryUpdateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140abf880  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PlayerCommandTypeEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent* a, const BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*& arValue, BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PlayerCommandTypeEvent_ArrayEqualFunctor

// @f4 0x140abf8e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140abf940  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_QuickContainerStateRequiresUpdate_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdateEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate* a, const BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray& arArray, BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*& arValue, BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_QuickContainerStateRequiresUpdate_ArrayEqualFunctor

// @f4 0x140abf9a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray& arArray, BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140abfa00  bscore/bstarrayalg.h:305
namespace ns_IsInArray_InventoryUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryUpdateEvent>*, BSTEventSink<InventoryUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryUpdateEvent* a, const BSTEventSinkInventoryUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkInventoryUpdateEventPtrArray& arArray, BSTEventSinkInventoryUpdateEvent*& arValue, BSTEventSinkInventoryUpdateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkInventoryUpdateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_InventoryUpdateEvent_ArrayEqualFunctor

// @f4 0x140abfa60  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_InventoryUpdateEvent {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInventoryUpdateEventPtrArray& arArray, BSTEventSinkInventoryUpdateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryUpdateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InventoryUpdateEvent

// @f4 0x140abfac0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PipboyLightEvent_ArrayEqualFunctor {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PipboyLightEvent>*, BSTEventSink<PipboyLightEvent>*>: tells whether two items are the same.
struct BSTEventSinkPipboyLightEventEqualFunctor {
    bool operator()(const BSTEventSinkPipboyLightEvent* a, const BSTEventSinkPipboyLightEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPipboyLightEventPtrArray& arArray, BSTEventSinkPipboyLightEvent*& arValue, BSTEventSinkPipboyLightEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPipboyLightEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PipboyLightEvent_ArrayEqualFunctor

// @f4 0x140abfb20  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PipboyLightEvent {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPipboyLightEventPtrArray& arArray, BSTEventSinkPipboyLightEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPipboyLightEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PipboyLightEvent

// @f4 0x140abfb80  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerCommandTypeEvent_ArrayEqualFunctor {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerCommandTypeEvent>*, BSTEventSink<PlayerCommandTypeEvent>*>: tells whether two items are the same.
struct BSTEventSinkPlayerCommandTypeEventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerCommandTypeEvent* a, const BSTEventSinkPlayerCommandTypeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerCommandTypeEventPtrArray& arArray, BSTEventSinkPlayerCommandTypeEvent*& arValue, BSTEventSinkPlayerCommandTypeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerCommandTypeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCommandTypeEvent_ArrayEqualFunctor

// @f4 0x140abfbe0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerCommandTypeEvent {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerCommandTypeEventPtrArray& arArray, BSTEventSinkPlayerCommandTypeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerCommandTypeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerCommandTypeEvent

// @f4 0x140abfc40  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDCommmandModeEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent[];
Manager* BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDCommmandModeEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDCommmandModeEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = manager;
    }
    BSTEventSource_HUDCommmandModeEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDCommmandModeEvent

// @f4 0x140abfc90  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDRolloverIsCrime {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime;
Owner* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDRolloverIsCrime_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDRolloverIsCrime(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDRolloverIsCrime_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDRolloverIsCrime

// @f4 0x140abfce0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140abfd30  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDReinitializedEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent;
Owner* BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDReinitializedEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140abfd80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PickRefStateChangedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_PickRefStateChangedEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140abfdd0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CompanionMenuEnabled {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled;
Owner* BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_CompanionMenuEnabled(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140abfe20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_InventoryUpdateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent;
Owner* BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_InventoryUpdateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140abfe70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerCommandTypeEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140abfec0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDRolloverModel {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;
Owner* BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(Pool* pool, Part* part);
void BSTEventSource_Notify_QuickContainerStateRequiresUpdate(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDRolloverModel(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_Notify_QuickContainerStateRequiresUpdate(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDRolloverModel

// @f4 0x140abff10  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_RolloverSuppressedEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent;
Owner* BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_RolloverSuppressedEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140abff60  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDRolloverStateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent;
Owner* BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDRolloverStateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDRolloverStateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDRolloverStateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDRolloverStateEvent

// @f4 0x140abffb0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PipboyLightEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent[];
Manager* BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(void* storage, void* source);
void BSTEventSource_PipboyLightEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_PipboyLightEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = manager;
    }
    BSTEventSource_PipboyLightEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PipboyLightEvent

// @f4 0x140ac0000  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerActivatePickRefEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActivatePickRefEvent;
Owner* BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerActivatePickRefEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerActivatePickRefEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent = BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActivatePickRefEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PlayerActivatePickRefEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerActivatePickRefEvent

// @f4 0x140ac0050  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerCrosshairModeEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent;
Owner* BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerCrosshairModeEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerCrosshairModeEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PlayerCrosshairModeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerCrosshairModeEvent

// @f4 0x140ac0140  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_PickRefStateChangedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
Manager* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void* storage, void* source);
void BSTEventSource_PickRefStateChangedEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_PickRefStateChangedEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = manager;
    }
    BSTEventSource_PickRefStateChangedEvent_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_PickRefStateChangedEvent

// @f4 0x140ac0370  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_InventoryUpdateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent[];
Manager* BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(void* storage, void* source);
void BSTEventSource_InventoryUpdateEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_InventoryUpdateEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = manager;
    }
    BSTEventSource_InventoryUpdateEvent_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_InventoryUpdateEvent

// @f4 0x140ac0750  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_ctor {
struct ArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;
};

struct ArrayLength
{
    uint32_t iSize;
};

struct Array
{
    ArrayStorage storage;
    ArrayLength length;

    Array* BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_ctor();
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(ArrayLength* length);

Array* Array::BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&length);
    return this;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ac0770  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ac0790  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140ac07b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDCommmandModeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDCommmandModeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDCommmandModeEvent

// @f4 0x140ac07d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDReinitializedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDReinitializedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDReinitializedEvent

// @f4 0x140ac07f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_PickRefStateChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_PickRefStateChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140ac0810  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CompanionMenuEnabled {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_CompanionMenuEnabled(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_CompanionMenuEnabled

// @f4 0x140ac0830  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InventoryUpdateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_InventoryUpdateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_InventoryUpdateEvent

// @f4 0x140ac0850  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerCommandTypeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCommandTypeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCommandTypeEvent

// @f4 0x140ac0870  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140ac0890  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ac08b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ac08d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ac16b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDCommmandModeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_HUDCommmandModeEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_HUDCommmandModeEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_HUDCommmandModeEvent::BSTEventSource_HUDCommmandModeEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_HUDCommmandModeEvent_ctor

// @f4 0x140ac1720  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDReinitializedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_HUDReinitializedEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_HUDReinitializedEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_HUDReinitializedEvent::BSTEventSource_HUDReinitializedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_HUDReinitializedEvent_ctor

// @f4 0x140ac1790  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent::BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_ctor

// @f4 0x140ac1800  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent::BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_ctor

// @f4 0x140ac1870  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent::BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_ctor

// @f4 0x140ac18e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent::BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_ctor

// @f4 0x140ac1950  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled::BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_ctor

// @f4 0x140ac19c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_ctor {
// BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent {
    BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent* BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_ctor();

    BSSpinLock  mLock;    // 00
    Array pSinksA;   // 08
    Array pPendingRegistersA;  // 20
    Array pPendingUnregistersA;   // 38
    bool            cNotifying;    // 50
};

BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent* BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent::BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_ctor()
{
    mLock.owningThread = 0;
    mLock.lockCount = 0;
    mLock.state;  // read back once
    pSinksA.Array::Array();
    pPendingRegistersA.Array::Array();
    pPendingUnregistersA.Array::Array();
    cNotifying = false;
    return this;
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_ctor

// @f4 0x140ac1a30  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent::BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_ctor

// @f4 0x140ac1aa0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ctor_QuickContainerStateRequiresUpdate {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

// Starts unlocked with empty lists.
BSTEventSource::BSTEventSource() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_ctor_QuickContainerStateRequiresUpdate

// @f4 0x140ac1b10  bscore/bstevent.h:126
namespace ns_BSTEventSource_InventoryUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_InventoryUpdateEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_InventoryUpdateEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_InventoryUpdateEvent::BSTEventSource_InventoryUpdateEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_InventoryUpdateEvent_ctor

// @f4 0x140ac1b80  bscore/bstevent.h:126
namespace ns_BSTEventSource_PipboyLightEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_PipboyLightEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_PipboyLightEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_PipboyLightEvent::BSTEventSource_PipboyLightEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_PipboyLightEvent_ctor

// @f4 0x140ac1bf0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerCommandTypeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_PlayerCommandTypeEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_PlayerCommandTypeEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_PlayerCommandTypeEvent::BSTEventSource_PlayerCommandTypeEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_ctor

// @f4 0x140ac1ca0  bscore/BSTOptional.h:142
namespace ns_BSTOptional_AutoLoadDoorRolloverData_ctor_HUDRolloverModel {
void BSFixedStringCS_ctor_2(void* string, const void* other);  // copies one string

// src: reasoned name. An optional {id, string}: the value is set when the flag at +0x10 is.
struct OptionalIdString {
    uint32_t id;      // 00
    char unk04[4];
    void* string;     // 08
    bool hasValue;    // 10
};

// src: reasoned name (an optional's copy constructor, written out). Copies the value when the other one has it.
OptionalIdString* BSTOptional_AutoLoadDoorRolloverData_ctor_HUDRolloverModel(OptionalIdString* optional, const OptionalIdString* arRHS)
{
    optional->hasValue = false;
    if (arRHS->hasValue) {
        optional->id = arRHS->id;
        BSFixedStringCS_ctor_2(&optional->string, &arRHS->string);
        optional->hasValue = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_ctor_HUDRolloverModel

// @f4 0x140ac1d20  bscore/BSTOptional.h:142
namespace ns_BSTOptional_BGSLocalizedString_ctor {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalCopiedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_ctor_2(OptionalCopiedF8* optional, const OptionalCopiedF8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF8* BSTOptional_BGSLocalizedString_ctor(OptionalCopiedF8* optional, const OptionalCopiedF8* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        BSFixedStringCS_ctor_2(optional, arRHS);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_BGSLocalizedString_ctor

// @f4 0x140ac1db0  bscore/BSTOptional.h:155
namespace ns_BSTOptional_ShowRolloverParameters_ctor_HUDRolloverModel {
extern "C" {
    void ShowRolloverParameters_ctor_HUDRollover(void* param, const ShowRolloverParameters&);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint8_t flag;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint32_t unk_field_12;
    uint16_t unk_field_13;
    uint8_t unk_field_14;
};

TargetObject* BSTOptional_ShowRolloverParameters_ctor_HUDRolloverModel(TargetObject* self, const ShowRolloverParameters& arValue) {
    ((uint8_t*)self)[0x28] = 0;
    ShowRolloverParameters_ctor_HUDRollover(self, arValue);
    ((uint8_t*)self)[0x28] = 1;
    return self;
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_ctor_HUDRolloverModel

// @f4 0x140ac2420  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_ShowRolloverParameters_ctor {
extern "C" {
    void ShowRolloverParameters_ctor_HUDRollover(void* param, const ShowRolloverParameters&);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint8_t flag;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint32_t unk_field_12;
    uint16_t unk_field_13;
    uint8_t unk_field_14;
};

TargetObject* BSTValueEvent_ShowRolloverParameters_ctor(TargetObject* self, const ShowRolloverParameters& arEventValue) {
    ((uint8_t*)self)[0x28] = 0;
    ShowRolloverParameters_ctor_HUDRollover(self, arEventValue);
    ((uint8_t*)self)[0x28] = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_ShowRolloverParameters_ctor

// @f4 0x140ac2470  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_ctor {
// vtable of BSTValueEventSink<AutoLoadDoorRolloverEvent> (src: RTTI)
extern const void* const BSTValueEventSink_AutoLoadDoorRolloverEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_AutoLoadDoorRolloverEvent_vftable) {}
};

// BSTValueEventSink<AutoLoadDoorRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_AutoLoadDoorRolloverEvent {
public: // members
    BSTValueEventSink_AutoLoadDoorRolloverEvent();

    SinkVtableSlot vtable;
    uint8_t EventDataStruct_OptionalValue_AlignedBuffer[16];
    SinkFlag hasValue;
    uint8_t pad19[7];
    SinkFlag EventDataStruct_EventReceived;
    uint8_t pad21[7];
    SinkLock DataLock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_AutoLoadDoorRolloverEvent_RegisterSink(void* source, BSTValueEventSink_AutoLoadDoorRolloverEvent* sink);
void BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify(void* source, BSTValueEventSink_AutoLoadDoorRolloverEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<AutoLoadDoorRolloverEvent> (registers with the value event source)
BSTValueEventSink_AutoLoadDoorRolloverEvent::BSTValueEventSink_AutoLoadDoorRolloverEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = source;
    }
    BSTEventSource_AutoLoadDoorRolloverEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_AutoLoadDoorRolloverEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_AutoLoadDoorRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_ctor

// @f4 0x140ac2520  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDReinitializedEvent_ctor {
// Value event HUDReinitializedEvent.  src: RTTI
struct HUDReinitializedEvent {
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* rValueEventSink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(void* buffer, void* manager);
void BSTEventSource_HUDReinitializedEvent_RegisterSink(void* source, BSTEventSink<HUDReinitializedEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify(void* source, BSTValueRequestEvent<HUDReinitializedEvent>* event);

template <>
BSTValueEventSink<HUDReinitializedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = holder;
    }
    BSTEventSource_HUDReinitializedEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<HUDReinitializedEvent> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDReinitializedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_HUDReinitializedEvent_ctor

// @f4 0x140ac25d0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PickRefStateChangedEvent_ctor {
struct PickRefStateChangedEvent;

template<class Event>
class BSTValueEventSink
{
    struct SpinLock
    {
        volatile uint32_t ownerThread;
        volatile uint32_t depth;

        SpinLock()
        {
            ownerThread = 0;
            depth = 0;
        }
    };

public:
    BSTValueEventSink() : state()
    {
    }

    virtual ~BSTValueEventSink();
    virtual void ProcessEvent(const Event& event);
    BSTValueEventSink* BSTValueEventSink_PickRefStateChangedEvent_ctor();

private:
    struct ValueState
    {
        bool subscribed;
        bool hasValue;
        bool valueChanged;
        SpinLock valueLock;

        ValueState() : hasValue(false), valueChanged(false) {}
    };
    ValueState state;
};

struct EventSource
{
    uint32_t mLock_OwningThread;
    uint32_t mLock_uiLockCount;
};

struct GlobalEventSource
{
    const void* dispatch;
    void* shutdownListener;
    EventSource channel;
};

typedef BSTValueEventSink<PickRefStateChangedEvent> PickStateSink;

extern GlobalEventSource* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern GlobalEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern GlobalEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
extern GlobalEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
extern GlobalEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent;

GlobalEventSource* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(GlobalEventSource* storage, EventSource* shutdownEvents);
GlobalEventSource* BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(GlobalEventSource* storage, EventSource* shutdownEvents);
void BSTEventSource_PickRefStateChangedEvent_RegisterSink(EventSource* source, PickStateSink* sink);
void BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify(EventSource* source, PickStateSink* const& sink);

template<>
PickStateSink* PickStateSink::BSTValueEventSink_PickRefStateChangedEvent_ctor()
{
    this->BSTValueEventSink::BSTValueEventSink();

    GlobalEventSource* stateEvents = BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
    if (!stateEvents)
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = stateEvents = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->channel);
    BSTEventSource_PickRefStateChangedEvent_RegisterSink(&stateEvents->channel, this);

    GlobalEventSource* valueRequests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
    PickStateSink* listener = this;
    if (!valueRequests)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = valueRequests = BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->channel);
    BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify(&valueRequests->channel, listener);
    return this;
}
}   // namespace ns_BSTValueEventSink_PickRefStateChangedEvent_ctor

// @f4 0x140ac2680  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_CompanionMenuEnabled_ctor {
// Value event CompanionMenuEnabled.  src: RTTI
class CompanionMenuEnabled {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* rValueEventSink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(void* buffer, void* manager);
void BSTEventSource_CompanionMenuEnabled_RegisterSink(void* source, BSTEventSink<CompanionMenuEnabled>* sink);
void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify(void* source, BSTValueRequestEvent<CompanionMenuEnabled>* event);

template <>
BSTValueEventSink<CompanionMenuEnabled>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = holder;
    }
    BSTEventSource_CompanionMenuEnabled_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CompanionMenuEnabled> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_ctor

// @f4 0x140ac2730  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_InventoryUpdateEvent_ctor {
// vtable of BSTValueEventSink<InventoryUpdateEvent> (src: RTTI)
extern const void* const BSTValueEventSink_InventoryUpdateEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_InventoryUpdateEvent_vftable) {}
};

// BSTValueEventSink<InventoryUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_InventoryUpdateEvent {
public: // members
    BSTValueEventSink_InventoryUpdateEvent();

    SinkVtableSlot vtable;
    uint8_t EventDataStruct_OptionalValue_AlignedBuffer[4];
    SinkFlag hasValue;
    uint8_t pad0d[3];
    SinkFlag EventDataStruct_EventReceived;
    uint8_t pad11[3];
    SinkLock DataLock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_InventoryUpdateEvent_RegisterSink(void* source, BSTValueEventSink_InventoryUpdateEvent* sink);
void BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify(void* source, BSTValueEventSink_InventoryUpdateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<InventoryUpdateEvent> (registers with the value event source)
BSTValueEventSink_InventoryUpdateEvent::BSTValueEventSink_InventoryUpdateEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = source;
    }
    BSTEventSource_InventoryUpdateEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_InventoryUpdateEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_InventoryUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_InventoryUpdateEvent_ctor

// @f4 0x140ac27e0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_ctor {
// Value event PlayerCommandTypeEvent.  src: RTTI
class PlayerCommandTypeEvent {
public:
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* rValueEventSink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct_OptionalValue;
    bool EventDataStruct_EventReceived;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(void* buffer, void* manager);
void BSTEventSource_PlayerCommandTypeEvent_RegisterSink(void* source, BSTEventSink<PlayerCommandTypeEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify(void* source, BSTValueRequestEvent<PlayerCommandTypeEvent>* event);

template <>
BSTValueEventSink<PlayerCommandTypeEvent>::BSTValueEventSink() : EventDataStruct_EventReceived(false)
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCommandTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = holder;
    }
    BSTEventSource_PlayerCommandTypeEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<PlayerCommandTypeEvent> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_ctor

// @f4 0x140ac2890  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_ctor {
// Value event QuickContainerStateRequiresUpdate.  src: RTTI
class QuickContainerStateRequiresUpdate {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* rValueEventSink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(void* buffer, void* manager);
void BSTEventSource_QuickContainerStateRequiresUpdate_RegisterSink(void* source, BSTEventSink<QuickContainerStateRequiresUpdate>* sink);
void BSTEventSource_Notify_QuickContainerStateRequiresUpdate(void* source, BSTValueRequestEvent<QuickContainerStateRequiresUpdate>* event);

template <>
BSTValueEventSink<QuickContainerStateRequiresUpdate>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = holder;
    }
    BSTEventSource_QuickContainerStateRequiresUpdate_RegisterSink(holder->source, this);

    BSTValueRequestEvent<QuickContainerStateRequiresUpdate> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateRequiresUpdate, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = requestHolder;
    }
    BSTEventSource_Notify_QuickContainerStateRequiresUpdate(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_ctor

// @f4 0x140ac2940  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_ctor {

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* rValueEventSink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(void* buffer, void* manager);
void BSTEventSource_RolloverSuppressedEvent_RegisterSink(void* source, BSTEventSink<RolloverSuppressedEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify(void* source, BSTValueRequestEvent<RolloverSuppressedEvent>* event);

template <>
BSTValueEventSink<RolloverSuppressedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = holder;
    }
    BSTEventSource_RolloverSuppressedEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<RolloverSuppressedEvent> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_ctor

// @f4 0x140ac29f0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_ctor {
extern "C" void* BSTValueEventSource_HUDCommmandModeEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDCommmandModeEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDCommmandModeEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x2];
    LockFields DataLock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_UHUDCommmandModeEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDCommmandModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent + 0x10, this);
    BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_ctor

// @f4 0x140ac2a60  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ctor {
extern "C" void* BSTValueEventSource_HUDRolloverIsCrime_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDRolloverIsCrime_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x2];
    LockFields DataLock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_UHUDRolloverIsCrime_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime + 0x10, this);
    BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ctor

// @f4 0x140ac2ad0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ctor {
extern "C" void* BSTValueEventSource_HUDRolloverStateEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x28];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDRolloverStateEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields DataLock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDRolloverStateEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent + 0x10, this);
    BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ctor

// @f4 0x140ac2b40  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ctor {
class PlayerActivatePickRefEvent;



template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* sink) throw();
};

class BSTGlobalEvent
{
public:
    template <class Event>
    class EventSource
    {
    public:
        EventSource(void* owner) throw();
        static void* operator new(size_t, void* p) throw() { return p; }

        char pad[0x10];
        BSTEventSource<Event> source;       // 0x10
    };
};

typedef BSTValueRequestEvent<PlayerActivatePickRefEvent> PickRefRequest;

struct LocalDataLock : BSSpinLock
{
    LocalDataLock() throw() { owningThread = 0; lockCount = 0; }
};

struct OptionalHandle
{
    OptionalHandle() throw() : hasValue(false) {}
    uint32_t handle;
    bool hasValue;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    BSTValueEventSource() throw();
    void BroadcastEvent() throw();

    OptionalHandle OptionalValue;     // 0x08
    LocalDataLock DataLock;  // 0x10
};

typedef BSTGlobalEvent::EventSource<PickRefRequest> PickRefSource;

extern PickRefSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActivatePickRefEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 0x140ac2b40
template <>
BSTValueEventSource<PlayerActivatePickRefEvent>::BSTValueEventSource() throw()
{
    PickRefSource* reg = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent;
    if (!reg)
    {
        reg = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActivatePickRefEvent) PickRefSource(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent = reg;
    }
    reg->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ctor

// @f4 0x140ac3590
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_AutoLoadDoorRolloverEvent {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTValueEventSink_AutoLoadDoorRolloverEvent_BSTEventValueData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t OptionalValue_hasValue;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t EventReceived;
};

extern "C" BSTValueEventSink_AutoLoadDoorRolloverEvent_BSTEventValueData* BSTValueEventSink_BSTEventValueData_ctor_AutoLoadDoorRolloverEvent(BSTValueEventSink_AutoLoadDoorRolloverEvent_BSTEventValueData* self, BSTValueEventSink_AutoLoadDoorRolloverEvent_BSTEventValueData* other)
{
    self->OptionalValue_hasValue = 0;
    if (other->OptionalValue_hasValue != 0) {
        self->unk00 = other->unk00;
        BSFixedStringCS_ctor_2(&self->unk08, &other->unk08);
        self->OptionalValue_hasValue = 1;
    }
    self->EventReceived = other->EventReceived;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_AutoLoadDoorRolloverEvent

// @f4 0x140ac3720  game/interface/hud/HUDEvents.h:306
namespace ns_HUDRolloverStateEvent_ctor {
extern "C" {
    void ShowRolloverParameters_ctor_HUDRollover(void* param, const ShowRolloverParameters&);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint8_t flag;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint32_t unk_field_12;
    uint16_t unk_field_13;
    uint8_t unk_field_14;
};

TargetObject* HUDRolloverStateEvent_ctor(TargetObject* self, const ShowRolloverParameters& arValue) {
    ((uint8_t*)self)[0x28] = 0;
    ShowRolloverParameters_ctor_HUDRollover(self, arValue);
    ((uint8_t*)self)[0x28] = 1;
    return self;
}
}   // namespace ns_HUDRolloverStateEvent_ctor

// @f4 0x140ac37a0
namespace ns_ShowRolloverParameters_ctor_HUDRolloverModel {

void BSFixedString_ctor(void* part);  // constructs one part

// src: reasoned name (one instance of a constructor, written out as a free function). Constructs the three parts and returns the record.
ShowRolloverParameters* ShowRolloverParameters_ctor_HUDRolloverModel(ShowRolloverParameters* record)
{
    BSFixedString_ctor(&record->RolloverNoun);
    BSFixedString_ctor(&record->ActivateButtonText);
    BSFixedString_ctor(&record->ActivateButtonTextSecondary);
    return record;
}
}   // namespace ns_ShowRolloverParameters_ctor_HUDRolloverModel

// @f4 0x140ac37d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDCommmandModeEventPtrArray::BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ac3810  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDReinitializedEventPtrArray::BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ac3850  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140ac3890  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDCommmandModeEvent {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDCommmandModeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::BSTArray_dtor_HUDCommmandModeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDCommmandModeEvent

// @f4 0x140ac38d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDReinitializedEvent {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDReinitializedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::BSTArray_dtor_HUDReinitializedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDReinitializedEvent

// @f4 0x140ac3910  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_PickRefStateChangedEvent {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_PickRefStateChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_PickRefStateChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140ac3950  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CompanionMenuEnabled {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CompanionMenuEnabled();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray::BSTArray_dtor_CompanionMenuEnabled()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CompanionMenuEnabled

// @f4 0x140ac3990  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InventoryUpdateEvent {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_InventoryUpdateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::BSTArray_dtor_InventoryUpdateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_InventoryUpdateEvent

// @f4 0x140ac39d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerCommandTypeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCommandTypeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::BSTArray_dtor_PlayerCommandTypeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCommandTypeEvent

// @f4 0x140ac3a10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140ac3a50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryUpdateEventPtrArray::BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ac3a90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPipboyLightEventPtrArray::BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ac3ad0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCommandTypeEventPtrArray::BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ac3cf0
namespace ns_BSTCachedCalculation_lambda_074410dc_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool hasValue;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_074410dc_dtor(OptionalHandleRef* optional)
{
    if (optional->hasValue) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_074410dc_dtor

// @f4 0x140ac3d90
namespace ns_BSTCachedCalculation_lambda_18a986fe_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool hasValue;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_18a986fe_dtor(OptionalHandleRef* optional)
{
    if (optional->hasValue) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_18a986fe_dtor

// @f4 0x140ac3e60
namespace ns_BSTCachedCalculation_lambda_2a81b530_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint8_t field_00[8];
    uint8_t flag_08;
    uint8_t field_09[7];
    uint8_t flag_10;
};

void BSTCachedCalculation_lambda_2a81b530_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        if (self->flag_08 != 0) {
            BSFixedStringCS_dtor(self);
            self->flag_08 = 0;
        }
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_2a81b530_dtor

// @f4 0x140ac3e90
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTCachedCalculation_lambda_2b8d0fee_dtor(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}

// @f4 0x140ac3f20
namespace ns_BSTCachedCalculation_lambda_38c007ce_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool hasValue;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_38c007ce_dtor(OptionalHandleRef* optional)
{
    if (optional->hasValue) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_38c007ce_dtor

// @f4 0x140ac41a0
namespace ns_BSTCachedCalculation_lambda_9752f469_dtor {
// src: reasoned name. An object holding a resource that is released once, tracked by a flag at +0x20.
class HeldResource {
public:
    void MultiActivateManager_ButtonInfo_dtor();  // releases the resource
    void BSTCachedCalculation_lambda_9752f469_dtor();

    char unk00[0x20];
    bool hasValue;  // 20
};

// Releases the resource if it is held and clears the flag.
void HeldResource::BSTCachedCalculation_lambda_9752f469_dtor()
{
    if (hasValue) {
        MultiActivateManager_ButtonInfo_dtor();
        hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_9752f469_dtor

// @f4 0x140ac4390
namespace ns_BSTCachedCalculation_lambda_ce70b206_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool hasValue;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_ce70b206_dtor(OptionalHandleRef* optional)
{
    if (optional->hasValue) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_ce70b206_dtor

// @f4 0x140ac4410
namespace ns_BSTCachedCalculation_lambda_d824e8ea_dtor {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    TBO_InstanceData* object;  // 08
    bool hasValue;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTCachedCalculation_lambda_d824e8ea_dtor(OptionalIntrusivePtrF10* optional)
{
    if (optional->hasValue) {
        TBO_InstanceData* object = optional->object;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_d824e8ea_dtor

// @f4 0x140ac44e0
namespace ns_BSTCachedCalculation_lambda_eb92ed9c_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool hasValue;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_eb92ed9c_dtor(OptionalHandleRef* optional)
{
    if (optional->hasValue) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_eb92ed9c_dtor

// @f4 0x140ac46d0
namespace ns_BSTEventSource_HUDCommmandModeEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_HUDCommmandModeEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HUDCommmandModeEvent_dtor(BSTEventSource_HUDCommmandModeEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HUDCommmandModeEvent_dtor

// @f4 0x140ac4770
namespace ns_BSTEventSource_HUDReinitializedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_HUDReinitializedEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HUDReinitializedEvent_dtor(BSTEventSource_HUDReinitializedEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HUDReinitializedEvent_dtor

// @f4 0x140ac4810
namespace ns_BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor(BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor

// @f4 0x140ac48b0
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor(BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor

// @f4 0x140ac4950
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor(BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor

// @f4 0x140ac49f0
namespace ns_BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor(BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor

// @f4 0x140ac4a90
namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor(BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor

// @f4 0x140ac4b30
namespace ns_BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor(BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor

// @f4 0x140ac4bd0
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor(BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor

// @f4 0x140ac4c70
namespace ns_BSTEventSource_dtor_QuickContainerStateRequiresUpdate {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_QuickContainerStateRequiresUpdate(BSTEventSource* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_dtor_QuickContainerStateRequiresUpdate

// @f4 0x140ac4d10
namespace ns_BSTEventSource_InventoryUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_InventoryUpdateEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryUpdateEvent_dtor(BSTEventSource_InventoryUpdateEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryUpdateEvent_dtor

// @f4 0x140ac4db0
namespace ns_BSTEventSource_PipboyLightEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_PipboyLightEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PipboyLightEvent_dtor(BSTEventSource_PipboyLightEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PipboyLightEvent_dtor

// @f4 0x140ac4e50
namespace ns_BSTEventSource_PlayerCommandTypeEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_PlayerCommandTypeEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerCommandTypeEvent_dtor(BSTEventSource_PlayerCommandTypeEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_dtor

// @f4 0x140ac4f50  bscore/BSTOptional.h:178
namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint8_t field_00[8];
    uint8_t flag_08;
    uint8_t field_09[7];
    uint8_t flag_10;
};

void BSTOptional_BSTOptional_BGSLocalizedString_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        if (self->flag_08 != 0) {
            BSFixedStringCS_dtor(self);
            self->flag_08 = 0;
        }
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_dtor

// @f4 0x140ac4f80  bscore/BSTOptional.h:178
namespace ns_BSTOptional_BGSLocalizedString_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedStringCS_dtor(NiAVObject* object);

void BSTOptional_BGSLocalizedString_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedStringCS_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_BGSLocalizedString_dtor

// @f4 0x140ac4fa0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_BGSObjectInstance_dtor {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct BSTOptional_BGSObjectInstance {
    char unk00[8];
    TBO_InstanceData* object;  // 08
    bool hasValue;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTOptional_BGSObjectInstance_dtor(BSTOptional_BGSObjectInstance* optional)
{
    if (optional->hasValue) {
        TBO_InstanceData* object = optional->object;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
        optional->hasValue = false;
    }
}
}   // namespace ns_BSTOptional_BGSObjectInstance_dtor

// @f4 0x140ac5310
namespace ns_BSTValueEvent_ShowRolloverParameters_dtor {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTValueEvent_ShowRolloverParameters_dtor(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEvent_ShowRolloverParameters_dtor

// @f4 0x140ac5360  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_dtor {
extern "C" void* BSTValueEventSink_AutoLoadDoorRolloverEvent_vftable;
extern "C" void* BSTEventSink_AutoLoadDoorRolloverEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
extern "C" void BSTEventSource_AutoLoadDoorRolloverEvent_UnregisterSink(void* self, void* sink);
extern "C" void BSFixedStringCS_dtor(void* self);

struct BSTValueEventSink {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10[8];
    uint8_t EventDataStruct_OptionalValue_hasValue;
};

extern "C" void BSTValueEventSink_AutoLoadDoorRolloverEvent_dtor(BSTValueEventSink* self)
{
    self->vtable = &BSTValueEventSink_AutoLoadDoorRolloverEvent_vftable;
    void* p = BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
    if (p != nullptr) {
        BSTEventSource_AutoLoadDoorRolloverEvent_UnregisterSink(reinterpret_cast<uint8_t*>(p) + 0x10, self);
    }
    if (self->EventDataStruct_OptionalValue_hasValue != 0) {
        BSFixedStringCS_dtor(&self->unk10);
        self->EventDataStruct_OptionalValue_hasValue = 0;
    }
    self->vtable = &BSTEventSink_AutoLoadDoorRolloverEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_dtor

// @f4 0x140ac53b0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDReinitializedEvent_dtor {
// BSTValueEventSink<HUDReinitializedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HUDReinitializedEvent {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<HUDReinitializedEvent> and of its base BSTEventSink<HUDReinitializedEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDReinitializedEvent_vftable[];
extern const void* const BSTEventSink_HUDReinitializedEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
// BSTEventSource<HUDReinitializedEvent>::UnregisterSink
void BSTEventSource_HUDReinitializedEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HUDReinitializedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HUDReinitializedEvent(BSTValueEventSink_HUDReinitializedEvent* sink)
{
    sink->vtable = BSTValueEventSink_HUDReinitializedEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent) {
        BSTEventSource_HUDReinitializedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_HUDReinitializedEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_HUDReinitializedEvent_dtor

// @f4 0x140ac5400  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PickRefStateChangedEvent_dtor {
// BSTValueEventSink<PickRefStateChangedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PickRefStateChangedEvent {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<PickRefStateChangedEvent> and of its base BSTEventSink<PickRefStateChangedEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PickRefStateChangedEvent_vftable[];
extern const void* const BSTEventSink_PickRefStateChangedEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
// BSTEventSource<PickRefStateChangedEvent>::UnregisterSink
void BSTEventSource_PickRefStateChangedEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PickRefStateChangedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PickRefStateChangedEvent(BSTValueEventSink_PickRefStateChangedEvent* sink)
{
    sink->vtable = BSTValueEventSink_PickRefStateChangedEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent) {
        BSTEventSource_PickRefStateChangedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_PickRefStateChangedEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_PickRefStateChangedEvent_dtor

// @f4 0x140ac5450  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_CompanionMenuEnabled_dtor {
// BSTValueEventSink<CompanionMenuEnabled>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CompanionMenuEnabled {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<CompanionMenuEnabled> and of its base BSTEventSink<CompanionMenuEnabled> (src: RTTI)
extern const void* const BSTValueEventSink_CompanionMenuEnabled_vftable[];
extern const void* const BSTEventSink_CompanionMenuEnabled_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
// BSTEventSource<CompanionMenuEnabled>::UnregisterSink
void BSTEventSource_CompanionMenuEnabled_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CompanionMenuEnabled> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CompanionMenuEnabled(BSTValueEventSink_CompanionMenuEnabled* sink)
{
    sink->vtable = BSTValueEventSink_CompanionMenuEnabled_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled) {
        BSTEventSource_CompanionMenuEnabled_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_CompanionMenuEnabled_vftable;
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_dtor

// @f4 0x140ac54a0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_InventoryUpdateEvent_dtor {
// BSTValueEventSink<InventoryUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_InventoryUpdateEvent {
    const void* const* vtable;
    uint32_t EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<InventoryUpdateEvent> and of its base BSTEventSink<InventoryUpdateEvent> (src: RTTI)
extern const void* const BSTValueEventSink_InventoryUpdateEvent_vftable[];
extern const void* const BSTEventSink_InventoryUpdateEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
// BSTEventSource<InventoryUpdateEvent>::UnregisterSink
void BSTEventSource_InventoryUpdateEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<InventoryUpdateEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_InventoryUpdateEvent(BSTValueEventSink_InventoryUpdateEvent* sink)
{
    sink->vtable = BSTValueEventSink_InventoryUpdateEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) {
        BSTEventSource_InventoryUpdateEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_InventoryUpdateEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_InventoryUpdateEvent_dtor

// @f4 0x140ac54f0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_dtor {
// BSTValueEventSink<PlayerCommandTypeEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerCommandTypeEvent {
    const void* const* vtable;
    uint32_t EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerCommandTypeEvent> and of its base BSTEventSink<PlayerCommandTypeEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PlayerCommandTypeEvent_vftable[];
extern const void* const BSTEventSink_PlayerCommandTypeEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
// BSTEventSource<PlayerCommandTypeEvent>::UnregisterSink
void BSTEventSource_PlayerCommandTypeEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerCommandTypeEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerCommandTypeEvent(BSTValueEventSink_PlayerCommandTypeEvent* sink)
{
    sink->vtable = BSTValueEventSink_PlayerCommandTypeEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent) {
        BSTEventSource_PlayerCommandTypeEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_PlayerCommandTypeEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_dtor

// @f4 0x140ac5540  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_dtor {
// BSTValueEventSink<QuickContainerStateRequiresUpdate>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_QuickContainerStateRequiresUpdate {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<QuickContainerStateRequiresUpdate> and of its base BSTEventSink<QuickContainerStateRequiresUpdate> (src: RTTI)
extern const void* const BSTValueEventSink_QuickContainerStateRequiresUpdate_vftable[];
extern const void* const BSTEventSink_QuickContainerStateRequiresUpdate_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
// BSTEventSource<QuickContainerStateRequiresUpdate>::UnregisterSink
void BSTEventSource_QuickContainerStateRequiresUpdate_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<QuickContainerStateRequiresUpdate> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_QuickContainerStateRequiresUpdate(BSTValueEventSink_QuickContainerStateRequiresUpdate* sink)
{
    sink->vtable = BSTValueEventSink_QuickContainerStateRequiresUpdate_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate) {
        BSTEventSource_QuickContainerStateRequiresUpdate_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_QuickContainerStateRequiresUpdate_vftable;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_dtor

// @f4 0x140ac5590  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_dtor {
// BSTValueEventSink<RolloverSuppressedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_RolloverSuppressedEvent {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<RolloverSuppressedEvent> and of its base BSTEventSink<RolloverSuppressedEvent> (src: RTTI)
extern const void* const BSTValueEventSink_RolloverSuppressedEvent_vftable[];
extern const void* const BSTEventSink_RolloverSuppressedEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
// BSTEventSource<RolloverSuppressedEvent>::UnregisterSink
void BSTEventSource_RolloverSuppressedEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<RolloverSuppressedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_RolloverSuppressedEvent(BSTValueEventSink_RolloverSuppressedEvent* sink)
{
    sink->vtable = BSTValueEventSink_RolloverSuppressedEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent) {
        BSTEventSource_RolloverSuppressedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_RolloverSuppressedEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_dtor

// @f4 0x140ac55e0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_dtor {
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


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> OptionalValue;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock DataLock;                   // 0C
};

// src: RTTI (HUDCommmandModeEvent): the event; its value is one byte.
struct HUDCommmandModeEvent {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HUDCommmandModeEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;  // where requests come from

void BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_UnregisterSink(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(BSTValueEventSource<HUDCommmandModeEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HUDCommmandModeEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent) {
        BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&DataLock);
        OptionalValue.Reset();
        BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<HUDCommmandModeEvent>'s destructor, written out as a free function).
void BSTValueEventSource_HUDCommmandModeEvent_dtor(BSTValueEventSource<HUDCommmandModeEvent>* source)
{
    source->BSTValueEventSource<HUDCommmandModeEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_dtor

// @f4 0x140ac5670  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_dtor {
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


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> OptionalValue;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock DataLock;                   // 0C
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HUDRolloverIsCrime>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;  // where requests come from

void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_UnregisterSink(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(BSTValueEventSource<HUDRolloverIsCrime>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HUDRolloverIsCrime>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&DataLock);
        OptionalValue.Reset();
        BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<HUDRolloverIsCrime>'s destructor, written out as a free function).
void BSTValueEventSource_HUDRolloverIsCrime_dtor(BSTValueEventSource<HUDRolloverIsCrime>* source)
{
    source->BSTValueEventSource<HUDRolloverIsCrime>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_dtor

// @f4 0x140ac5780  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_dtor {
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


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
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

// src: RTTI (PlayerActivatePickRefEvent): the event; its value is 4 bytes.
class PlayerActivatePickRefEvent {
public:
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<PlayerActivatePickRefEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent;  // where requests come from

void BSTEventSource_UnregisterSink_PlayerActivatePickRefEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent(BSTValueEventSource<PlayerActivatePickRefEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<PlayerActivatePickRefEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent) {
        BSTEventSource_UnregisterSink_PlayerActivatePickRefEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<PlayerActivatePickRefEvent>'s destructor, written out as a free function).
void BSTValueEventSource_PlayerActivatePickRefEvent_dtor(BSTValueEventSource<PlayerActivatePickRefEvent>* source)
{
    source->BSTValueEventSource<PlayerActivatePickRefEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_dtor

// @f4 0x140ac5810  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_dtor {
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


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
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

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is 4 bytes.
class PlayerCrosshairModeEvent {
public:
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<PlayerCrosshairModeEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;  // where requests come from

void BSTEventSource_UnregisterSink_PlayerCrosshairModeEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent(BSTValueEventSource<PlayerCrosshairModeEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<PlayerCrosshairModeEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTEventSource_UnregisterSink_PlayerCrosshairModeEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<PlayerCrosshairModeEvent>'s destructor, written out as a free function).
void BSTValueEventSource_PlayerCrosshairModeEvent_dtor(BSTValueEventSource<PlayerCrosshairModeEvent>* source)
{
    source->BSTValueEventSource<PlayerCrosshairModeEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_dtor

// @f4 0x140ac58a0
namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDCommmandModeEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDCommmandModeEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDCommmandModeEvent_dtor()
{
    BSTEventSource_HUDCommmandModeEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_dtor

// @f4 0x140ac58d0
namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDReinitializedEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDReinitializedEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDReinitializedEvent_dtor()
{
    BSTEventSource_HUDReinitializedEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_dtor

// @f4 0x140ac5900
namespace ns_BSTGlobalEvent_EventSource_dtor_AutoLoadDoorRolloverEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_AutoLoadDoorRolloverEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_AutoLoadDoorRolloverEvent()
{
    BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_AutoLoadDoorRolloverEvent

// @f4 0x140ac5930
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDCommmandModeEvent {
void BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;

void BSTGlobalEvent_EventSource_dtor_HUDCommmandModeEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDCommmandModeEvent

// @f4 0x140ac5960
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDReinitializedEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_HUDReinitializedEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_HUDReinitializedEvent()
{
    BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDReinitializedEvent

// @f4 0x140ac5990
void BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;

void BSTGlobalEvent_EventSource_dtor_PickRefStateChangedEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = nullptr;
}

// @f4 0x140ac59c0
namespace ns_BSTGlobalEvent_EventSource_dtor_CompanionMenuEnabled {
void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;

void BSTGlobalEvent_EventSource_dtor_CompanionMenuEnabled(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_CompanionMenuEnabled

// @f4 0x140ac59f0
namespace ns_BSTGlobalEvent_EventSource_dtor_InventoryUpdateEvent {
void BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;

void BSTGlobalEvent_EventSource_dtor_InventoryUpdateEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_InventoryUpdateEvent

// @f4 0x140ac5a20
namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerCommandTypeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>  // src: PDB 1.10.155
struct EventSourcePlayerCommand
{
    const void* vftable;         // 0x00  BSTEventSink<KillSDMEvent> vftable
    char singletonPad[8];        // 0x08  BSTSingletonSDM empty base
    char mLock[8];     // 0x10  BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>
};

// BSTGlobalEvent::EventSource<...>::vftable  // src: PDB 1.10.155
extern const unsigned char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// QInstancePtr::pinstanceS  // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;

// BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::~BSTEventSource  // src: PDB 1.10.155
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor(void* aThis);

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>::~EventSource  // src: PDB 1.10.155
void BSTGlobalEvent_EventSource_dtor_PlayerCommandTypeEvent(EventSourcePlayerCommand* this_)
{
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor(&this_->mLock);
    this_->vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_PlayerCommandTypeEvent

// @f4 0x140ac5a50
namespace ns_BSTGlobalEvent_EventSource_dtor_QuickContainerStateRequiresUpdate {
void BSTEventSource_dtor_QuickContainerStateRequiresUpdate(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;

void BSTGlobalEvent_EventSource_dtor_QuickContainerStateRequiresUpdate(RegisteredObject* self)
{
    BSTEventSource_dtor_QuickContainerStateRequiresUpdate(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_QuickContainerStateRequiresUpdate

// @f4 0x140ac5a80
namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_InventoryUpdateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_InventoryUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_InventoryUpdateEvent_dtor()
{
    BSTEventSource_InventoryUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_dtor

// @f4 0x140ac5ab0
void BSTEventSource_PipboyLightEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;

void BSTGlobalEvent_EventSource_PipboyLightEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_PipboyLightEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = nullptr;
}

// @f4 0x140ac5ae0
namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_dtor {
void BSTEventSource_PlayerCommandTypeEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;

void BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_PlayerCommandTypeEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_dtor

// @f4 0x140ac5b10
// src: reasoned name. A resource embedded at +8.
class EmbeddedResource {
public:
    void BSFixedStringCS_dtor();  // releases it
};

// src: reasoned name. Owns a resource at +8 that is released once, tracked by a flag at +0x10.
class ResourceOwner {
public:
    void BSTValueEventSink_BSTEventValueData_dtor_AutoLoadDoorRolloverEvent();

    void* unk00;                // 00
    EmbeddedResource resource;  // 08
    char unk09[7];
    bool OptionalValue_hasValue;  // 10
};

// Releases the resource if it is held and clears the flag.
void ResourceOwner::BSTValueEventSink_BSTEventValueData_dtor_AutoLoadDoorRolloverEvent()
{
    if (OptionalValue_hasValue) {
        resource.BSFixedStringCS_dtor();
        OptionalValue_hasValue = false;
    }
}

// @f4 0x140ac5bd0
namespace ns_HUDRolloverStateEvent_dtor {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct HUDRolloverStateEvent {
    void* OptionalValue_AlignedBuffer__Val;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool OptionalValue_hasValue;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void HUDRolloverStateEvent_dtor(HUDRolloverStateEvent* optional)
{
    if (optional->OptionalValue_hasValue) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->OptionalValue_AlignedBuffer__Val);
        optional->OptionalValue_hasValue = false;
    }
}
}   // namespace ns_HUDRolloverStateEvent_dtor

// @f4 0x140ac5c80  bscore/BSTOptional.h:200
namespace ns_BSTOptional_AutoLoadDoorRolloverData_operator_assign {
uint64_t BSFixedStringCS_dtor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSFixedStringCS_operator_assign(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSTOptional_AutoLoadDoorRolloverData_operator_assign(uint64_t self, uint64_t arRHS, uint64_t arg3, uint64_t arg4)
{
    if (!(arRHS == self)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arRHS + 0x10);
        if (!(value1 == 0)) {
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arRHS);
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(self + 0x10);
            *reinterpret_cast<uint32_t*>(self) = value2;
            if (!(value3 == 0)) {
                const uint64_t callResult1 = BSFixedStringCS_operator_assign((self + 8), (arRHS + 8), arg3, arg4);
                return self;
            }
            const uint64_t callResult1 = BSFixedStringCS_ctor_2((self + 8), (arRHS + 8), arg3, arg4);
            *reinterpret_cast<uint8_t*>(self + 0x10) = 1;
            return self;
        }
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x10);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = BSFixedStringCS_dtor((self + 8), arRHS, arg3, arg4);
            *reinterpret_cast<uint8_t*>(self + 0x10) = 0;
            return self;
        }
        return self;
    }
    return self;
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_operator_assign

// @f4 0x140ac5cf0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_BGSLocalizedString_operator_assign {
// An optional interned string: the string and a "has value" flag.
// src: reasoned name (bnet Optional<BSFixedString>)
struct BSTOptional_BGSLocalizedString {
    void* m_pValue;             // 0x00
    bool hasValue;           // 0x08
};

// Replaces the contents with another string's (both present).  src: traced callee
extern "C" void BSFixedStringCS_operator_assign(void* self, const void* other);

// Builds the string in place from another one.  src: traced callee
extern "C" void BSFixedStringCS_ctor_2(void* self, const void* other);

// Destroys the string.  src: traced callee
extern "C" void BSFixedStringCS_dtor(void* self);

// Assigns another optional string, building, replacing or clearing the value.
// src: reasoned name
BSTOptional_BGSLocalizedString* BSTOptional_BGSLocalizedString_operator_assign(BSTOptional_BGSLocalizedString* self, const BSTOptional_BGSLocalizedString* arRHS)
{
    if (arRHS == self)
        return self;

    if (arRHS->hasValue)
    {
        if (self->hasValue)
            BSFixedStringCS_operator_assign(&self->m_pValue, &arRHS->m_pValue);
        else
        {
            BSFixedStringCS_ctor_2(&self->m_pValue, &arRHS->m_pValue);
            self->hasValue = true;
        }
    }
    else if (self->hasValue)
    {
        BSFixedStringCS_dtor(&self->m_pValue);
        self->hasValue = false;
    }

    return self;
}
}   // namespace ns_BSTOptional_BGSLocalizedString_operator_assign

// @f4 0x140ac5d80
namespace ns_AutoLoadDoorRolloverData_operator_assign {
void BSFixedStringCS_operator_assign(void* apThis, void* apOther);

layout::AutoLoadDoorRolloverData* AutoLoadDoorRolloverData_operator_assign(layout::AutoLoadDoorRolloverData* apThis, layout::AutoLoadDoorRolloverData* apOther)
{
	apThis->hAutoLoadDoor.iBits = apOther->hAutoLoadDoor.iBits;
	BSFixedStringCS_operator_assign(&apThis->DoorRolloverText.StringData, &apOther->DoorRolloverText.StringData);
	return apThis;
}
}   // namespace ns_AutoLoadDoorRolloverData_operator_assign

// @f4 0x140ac5e70
namespace ns_BSTValueEventSink_BSTEventValueData_operator_assign {
extern "C" void BSTOptional_ViewCasterUpdateData_SetValue(void* self);

struct BSTValueEventSink_ViewCasterUpdateEvent_BSTEventValueData {
    uint8_t unk00[0x30];
    uint8_t b30;
    uint8_t unk31[0x7];
    uint8_t OptionalValue_hasValue;
    uint8_t unk39[0x7];
    uint8_t EventReceived;
};

extern "C" BSTValueEventSink_ViewCasterUpdateEvent_BSTEventValueData* BSTValueEventSink_BSTEventValueData_operator_assign(BSTValueEventSink_ViewCasterUpdateEvent_BSTEventValueData* self, BSTValueEventSink_ViewCasterUpdateEvent_BSTEventValueData* other)
{
    if (other != self) {
        if (other->OptionalValue_hasValue != 0) {
            BSTOptional_ViewCasterUpdateData_SetValue(self);
        } else if (self->OptionalValue_hasValue != 0) {
            if (self->b30 != 0) {
                self->b30 = 0;
            }
            self->OptionalValue_hasValue = 0;
        }
    }
    self->EventReceived = other->EventReceived;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_operator_assign

// @f4 0x140ac5ef0  bscore/bsstring.h:560
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_eq_HUDRolloverModel {
// A holder whose first member is the character data.  src: reasoned name
struct BSStringT_char_1 {
    const char* pString;   // +0x00
};


// Tells whether the holder's string equals the given text, ignoring case.
// A null argument only matches a holder with no string.
bool BSStringT_char_1_DynamicMemoryManagementPol_operator_eq(BSStringT_char_1* self, const char* apString)
{
    int diff = 0;
    const char* text = self->pString ? self->pString : "";
    if (apString != NULL)
        diff = _stricmp(text, apString);
    else
        diff = (self->pString != NULL);

    return diff == 0;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_eq_HUDRolloverModel

// @f4 0x140ac63e0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_06ab170b_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_06ab170b_operator_call();
};

uint8_t HUDRolloverModel_lambda_06ab170b_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_06ab170b_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_06ab170b_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_06ab170b_operator_call

// @f4 0x140ac6420  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_074410dc_operator_call {
// addr: 0x140a9e540
// src: reasoned from disassembly; PC_PDB_2019 0x140a9e540 (cached calculation call operator)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct NiPointer {
    TESObjectREFR* m_pObject;
};

struct CachedHandle {
    uint32_t value;
    bool valid;
    void* source;
};

struct CachedCalc {
    NiPointer result;
    bool initialized;
    CachedHandle* cache;
};

uint32_t HUDRolloverModel_lambda_f68d4242_operator_call(void* source, uint32_t* out) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(CachedHandle* handle, NiPointer& out) throw();

CachedCalc* BSTCachedCalculation_lambda_074410dc_operator_call(CachedCalc* self)
{
    if (!self->initialized) {
        CachedHandle* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            HUDRolloverModel_lambda_f68d4242_operator_call(c->source, &v);
            uint8_t* raw = reinterpret_cast<uint8_t*>(c);
            if (!raw[4]) {
                c->value = v;
                raw[4] = 1;
            } else {
                c->value = v;
            }
        }
        NiPointer np;
        np.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(c, np);
        if (self->initialized) {
            TESObjectREFR* old = self->result.m_pObject;
            if (old != np.m_pObject) {
                if (np.m_pObject)
                    _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
                self->result.m_pObject = np.m_pObject;
                if (old) {
                    BSHandleRefObject* r = &old->handleRef;
                    if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
        } else {
            self->result.m_pObject = np.m_pObject;
            if (np.m_pObject)
                _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
            self->result.m_pObject = np.m_pObject;
            self->initialized = true;
        }
        if (np.m_pObject) {
            BSHandleRefObject* r = &np.m_pObject->handleRef;
            if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                r->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_074410dc_operator_call

// @f4 0x140ac6510  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_0ce233d3_operator_call {
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* source);
extern "C" int32_t HUDRolloverModel_lambda_6145f1ed_operator_call(void* global);
extern "C" void* UIUtils_GetHUDTextForCommandOnTarget(uint32_t value, void* source);

struct LazyCache
{
    uint32_t AlignedBuffer;   // 0x00
    uint8_t hasValue;    // 0x04
    uint8_t m_auGap05[3];
    void* Functor;     // 0x08
};

struct SourcePayload
{
    void* m_pField0;  // 0x00
};

struct CachedTarget
{
    void* m_pField0;       // 0x00
    uint8_t m_bReady;      // 0x08
    uint8_t m_auGap09[7];
    LazyCache* m_pCache;   // 0x10
    void* m_pSource;       // 0x18
};

CachedTarget* BSTCachedCalculation_lambda_0ce233d3_operator_call(CachedTarget* self)
{
    CachedTarget* result;
    if (self->m_bReady)
    {
        result = self;
    }
    else
    {
        SourcePayload* payload = (SourcePayload*)BSTCachedCalculation_lambda_074410dc_operator_call(self->m_pSource);
        void* source = payload->m_pField0;
        LazyCache* cache = self->m_pCache;
        if (!cache->hasValue)
        {
            cache->AlignedBuffer = HUDRolloverModel_lambda_6145f1ed_operator_call(&cache->Functor);
            if (!cache->hasValue)
                cache->hasValue = 1;
        }
        self->m_pField0 = UIUtils_GetHUDTextForCommandOnTarget(cache->AlignedBuffer, source);
        if (!self->m_bReady)
            self->m_bReady = 1;
        result = self;
    }
    return result;
}
}   // namespace ns_BSTCachedCalculation_lambda_0ce233d3_operator_call

// @f4 0x140ac6590  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_13823755_operator_call {
// src: RTTI
struct Actor
{
    char pad0[0x43C];
    unsigned int uiFlags;  // +0x43C
};

struct CachedSource
{
    Actor* m_pValue;    // +0x00
    unsigned char m_bReady;  // +0x08
    char pad09[7];           // +0x09
    void* m_pOwner;          // +0x10
};

struct CachedFlag
{
    unsigned char m_bValue;  // +0x00
    unsigned char m_bReady;  // +0x01
    char pad02[6];           // +0x02
    CachedSource* m_pSource; // +0x08
};

void** BSTCachedCalculation_lambda_074410dc_operator_call(void* owner);
Actor* GetAsActor_TESForm(void* item);

CachedFlag* BSTCachedCalculation_lambda_13823755_operator_call(CachedFlag* self)
{
    if (!self->m_bReady)
    {
        CachedSource* source = self->m_pSource;
        if (!source->m_bReady)
        {
            source->m_pValue = GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(source->m_pOwner));
            if (!source->m_bReady)
                source->m_bReady = 1;
        }
        self->m_bValue = (unsigned char)((source->m_pValue->uiFlags >> 1) & 1);
        if (!self->m_bReady)
            self->m_bReady = 1;
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_13823755_operator_call

// @f4 0x140ac6600  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_176625ce_operator_call {
// src: PC_PDB_2019 0x140ac6600
// ---------------------------------------------------------------------------
// Types used by this function (stand-ins at their real sizes and offsets).
// ---------------------------------------------------------------------------

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_Handle;      // 00
};


template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle const& rhs)
    {
        m_Handle = rhs.m_Handle;
        return *this;
    }

    H m_Handle;             // 00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace BuildABot
{
    RefHandle QBuildRobot();
}

// A cached calculation: the value is produced on first use and kept afterwards.
struct CachedRefHandle
{
    RefHandle m_Value;      // 00
    bool m_bValid;          // 04

    RefHandle& BSTCachedCalculation_lambda_176625ce_operator_call();
};

RefHandle& CachedRefHandle::BSTCachedCalculation_lambda_176625ce_operator_call()
{
    if (!m_bValid) {
        RefHandle value = BuildABot::QBuildRobot();
        // Re-check the flag: the call may already have filled the cache.
        if (m_bValid)
            m_Value = value;
        else {
            m_Value = value;
            m_bValid = true;
        }
    }
    return m_Value;
}
}   // namespace ns_BSTCachedCalculation_lambda_176625ce_operator_call

// @f4 0x140ac6740  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_18519540_operator_call {
template <class T>
struct Optional
{
	void Assign(const T& a_value)
	{
		if (hasValue) {
			AlignedBuffer = a_value;
		} else {
			new (&AlignedBuffer) T(a_value);
			hasValue = true;
		}
	}

	T    AlignedBuffer;
	bool hasValue;
};

void* FindEntryInType35Collection(void* a_collection);

struct TESObjectREFR
{
	uint8_t unk000[0x100];
	void*   spExtraList;  // 100
};

struct OwnerSource
{
	TESObjectREFR** BSTCachedCalculation_lambda_074410dc_operator_call();
};

struct LazyHasEntry
{
	const bool& BSTCachedCalculation_lambda_18519540_operator_call();

	Optional<bool> cache;   // 00
	uint8_t        pad02[6];
	OwnerSource*   Functor;  // 08
};

const bool& LazyHasEntry::BSTCachedCalculation_lambda_18519540_operator_call()
{
	if (!cache.hasValue)
		cache.Assign(*Functor->BSTCachedCalculation_lambda_074410dc_operator_call() && FindEntryInType35Collection((*Functor->BSTCachedCalculation_lambda_074410dc_operator_call())->spExtraList));
	return cache.AlignedBuffer;
}
}   // namespace ns_BSTCachedCalculation_lambda_18519540_operator_call

// @f4 0x140ac67a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_18a986fe_operator_call {
struct Object;
struct Object2;
struct ViewCasterData;
struct Object4;
struct Object5;
struct NiRefObject;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct ViewCasterData
{
    int hActivatePickRef;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
ViewCasterData* BSTCachedCalculation_lambda_e27444fe_operator_call(void*);

Object* BSTCachedCalculation_lambda_18a986fe_operator_call(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    ViewCasterData* result;
    void* result2;
    Object5* value7;
    void* value6;
    NiRefObject* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = BSTCachedCalculation_lambda_e27444fe_operator_call(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->hActivatePickRef;
            }
            else
            {
                value->m0 = result->hActivatePickRef;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 != (void*)tmp)
            {
                value7 = apArg1->m0;
                if (tmp != 0)
                {
                    value6 = apArg1->m0;
                    _InterlockedIncrement((long*)&tmp->m28);
                    value7 = (Object5*)value6;
                }
                apArg1->m0 = (Object5*)tmp;
                if (value7 != 0)
                {
                    sub = (NiRefObject*)&value7->m20;
                    result3 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
                    if (((result3) & 0x3ff) == 0)
                    {
                        result4 = sub->DeleteThis();
                    }
                }
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->DeleteThis();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_18a986fe_operator_call

// @f4 0x140ac68b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1bd0bb56_operator_call {
class LazySource;
void* const* BSTCachedCalculation_lambda_eb92ed9c_operator_call(LazySource* source);  // the slot for the source

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* BSTCachedCalculation_lambda_1bd0bb56_operator_call(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_lambda_eb92ed9c_operator_call(cache->source) != 0);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_1bd0bb56_operator_call

// @f4 0x140ac68f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1ee20242_operator_call {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup* BSTCachedCalculation_lambda_1ee20242_operator_call(CachedLookup* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_1ee20242_operator_call

// @f4 0x140ac6930  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_21324943_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct PointerView_300 {
    char unk[0x300];
    void* pointer;  // 300
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_21324943_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, reinterpret_cast<PointerView_300*>(GetCached(cache))->pointer != 0);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_21324943_operator_call

// @f4 0x140ac69a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_22dacf5f_operator_call {
extern "C" uint8_t HUDRolloverModel_lambda_8b438fae_operator_call(void* self);

struct BSTCachedCalculation_lambda_22dacf5f_operator_call_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" BSTCachedCalculation_lambda_22dacf5f_operator_call_Struct* BSTCachedCalculation_lambda_22dacf5f_operator_call(BSTCachedCalculation_lambda_22dacf5f_operator_call_Struct* self)
{
    if (self->unk01 == 0) {
        uint8_t result = HUDRolloverModel_lambda_8b438fae_operator_call(self->unk08);
        self->unk00 = result;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_22dacf5f_operator_call

// @f4 0x140ac69e0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_235c8588_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_235c8588_operator_call();
};

uint8_t HUDRolloverModel_lambda_235c8588_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_235c8588_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_235c8588_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_235c8588_operator_call

// @f4 0x140ac6a20  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_27307e64_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_27307e64_operator_call();
};

uint8_t HUDRolloverModel_lambda_27307e64_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_27307e64_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_27307e64_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_27307e64_operator_call

// @f4 0x140ac6b60  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2a81b530_operator_call {
extern "C" void HUDRolloverModel_lambda_708fe2cb_operator_call(void* source, void* result);
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedStringCS_operator_assign(void* self, void* other);

// The value produced by the resolver.  src: reasoned name
struct ResolvedValue
{
    void* m_pObject;   // 0x00
    bool m_bEngaged;   // 0x08
    uint8_t m_auGap09[7];
};

// The cached optional value.  src: reasoned name
struct Optional
{
    void* m_pObject;      // 0x00
    bool m_bEngaged;      // 0x08
    uint8_t m_auGap09[7];
    bool m_bResolved;     // 0x10
    uint8_t m_auGap11[7];
    void* m_pSource;      // 0x18

    Optional& operator=(const ResolvedValue& other)
    {
        if ((const void*)&other == this)
            return *this;

        if (other.m_bEngaged)
        {
            if (m_bEngaged)
            {
                BSFixedStringCS_operator_assign(this, (void*)&other);
            }
            else
            {
                BSFixedStringCS_ctor_2(this, (void*)&other);
                m_bEngaged = true;
            }
        }
        else if (m_bEngaged)
        {
            BSFixedStringCS_dtor(this);
            m_bEngaged = false;
        }

        return *this;
    }
};

// src: reasoned name — resolves the optional once.
Optional* BSTCachedCalculation_lambda_2a81b530_operator_call(Optional* self)
{
    if (self->m_bResolved)
        return self;

    ResolvedValue value;
    HUDRolloverModel_lambda_708fe2cb_operator_call(self->m_pSource, &value);

    if (self->m_bResolved)
    {
        *self = value;
    }
    else
    {
        self->m_bEngaged = false;
        if (value.m_bEngaged)
        {
            BSFixedStringCS_ctor_2(self, &value);
            self->m_bEngaged = true;
        }
        self->m_bResolved = true;
    }

    if (value.m_bEngaged)
        BSFixedStringCS_dtor(&value);

    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_2a81b530_operator_call

// @f4 0x140ac6dc0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2d8a3232_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_2d8a3232_operator_call();
};

uint8_t HUDRolloverModel_lambda_2d8a3232_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_2d8a3232_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_2d8a3232_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_2d8a3232_operator_call

// @f4 0x140ac6e00  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2f719b88_operator_call {
class LazyWordSource;

uint32_t HUDRolloverModel_lambda_c5c594b1_operator_call(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazySourcedWord* BSTCachedCalculation_lambda_2f719b88_operator_call(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRolloverModel_lambda_c5c594b1_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_2f719b88_operator_call

// @f4 0x140ac6e40  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_33556d3a_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_33556d3a_operator_call();
};

uint8_t HUDRolloverModel_lambda_33556d3a_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_33556d3a_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_33556d3a_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_33556d3a_operator_call

// @f4 0x140ac6e80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_33a57347_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_33a57347_operator_call();
};

uint8_t HUDRolloverModel_lambda_33a57347_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_33a57347_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_33a57347_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_33a57347_operator_call

// @f4 0x140ac6ec0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_34357358_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_34357358_operator_call();
};

uint8_t HUDRolloverModel_lambda_34357358_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_34357358_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_34357358_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_34357358_operator_call

// @f4 0x140ac6f00  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_37e35637_operator_call {
// The lazy-init worker; lives in another unit.
unsigned int HUDRolloverModel_lambda_b5fa5026_operator_call(void* source);

// An entry with a lazily computed value and its initialized flag.
struct TheType {
    unsigned int AlignedBuffer;       // +0x00
    bool hasValue;               // +0x04
    void* Functor;              // +0x08

    TheType* BSTCachedCalculation_lambda_37e35637_operator_call();
};

// Computes the value on first use (the worker may recursively set the flag), stores it,
// marks the entry initialized unless the recursive path already did, and returns the entry.
TheType* TheType::BSTCachedCalculation_lambda_37e35637_operator_call() {
    if (hasValue == 0) {
        AlignedBuffer = HUDRolloverModel_lambda_b5fa5026_operator_call(Functor);
        if (hasValue == 0) {
            hasValue = 1;
        }
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_37e35637_operator_call

// @f4 0x140ac6f40  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_38a82a0e_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_38a82a0e_operator_call();
};

uint8_t HUDRolloverModel_lambda_38a82a0e_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_38a82a0e_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_38a82a0e_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_38a82a0e_operator_call

// @f4 0x140ac6f80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_38c007ce_operator_call {
struct ViewCasterData
{
    uint32_t dummy08;
    uint32_t pad04;
    int hTelekinesisPickRef;
};

struct Source
{
    int cachedValue;            // 0x00
    bool cachedValid;           // 0x04
    char pad05[3];
    void* provider;             // 0x08
    const int& Get();
    void Assign(const int& v) { if (cachedValid) cachedValue = v; else { cachedValue = v; cachedValid = true; } }
};

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    long m_uiRefCount;                      // 0x08
};

struct Resolved
{
    char pad00[0x20];
    NiRefObject owner;     // 0x20
};

struct Cache
{
    Resolved* value;  // 0x00
    bool valid;                 // 0x08
    char pad09[7];
    Source* source;   // 0x10
};

ViewCasterData* BSTCachedCalculation_lambda_e27444fe_operator_call(void* provider);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const int& id, Resolved** result);
inline const int& Source::Get()
{
    if (!cachedValid)
        Assign(BSTCachedCalculation_lambda_e27444fe_operator_call(provider)->hTelekinesisPickRef);
    return cachedValue;
}

static inline void Release(Resolved* p)
{
    NiRefObject* r = &p->owner;
    if (((_InterlockedExchangeAdd((long*)&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
        r->DeleteThis();
}

Cache* BSTCachedCalculation_lambda_38c007ce_operator_call(Cache* self)
{
    if (!self->valid)
    {
        Source* source = self->source;
        const int& id = source->Get();
        Resolved* result = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(id, &result);
        Resolved* newValue = result;
        if (self->valid)
        {
            Resolved* old = self->value;
            if (old != newValue)
            {
                if (newValue)
                {
                    _InterlockedIncrement((long*)&newValue->owner.m_uiRefCount);
                    newValue = result;
                }
                self->value = newValue;
                if (old)
                    Release(old);
            }
        }
        else
        {
            self->value = newValue;
            if (newValue)
            {
                _InterlockedIncrement((long*)&newValue->owner.m_uiRefCount);
                newValue = result;
            }
            self->value = newValue;
            self->valid = true;
        }
        if (result)
            Release(result);
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_38c007ce_operator_call

// @f4 0x140ac7070  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3aaf97cb_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_3aaf97cb_operator_call();
};

uint8_t HUDRolloverModel_lambda_3aaf97cb_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_3aaf97cb_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_3aaf97cb_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_3aaf97cb_operator_call

// @f4 0x140ac70b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3ca64c34_operator_call {
class LazySource;

void* HUDRolloverModel_lambda_3ca64c34_operator_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_ptr_8_addr10 {
    void* value;  // 00
    bool present;  // 8
    char unk9[0x7];
    char key[8];  // 10
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_ptr_8_addr10* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_ptr_8_addr10* BSTCachedCalculation_lambda_3ca64c34_operator_call(LazyValue_ptr_8_addr10* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRolloverModel_lambda_3ca64c34_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_3ca64c34_operator_call

// @f4 0x140ac70f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3e3c1b40_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_3e3c1b40_operator_call();
};

uint8_t HUDRolloverModel_lambda_3e3c1b40_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_3e3c1b40_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_3e3c1b40_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_3e3c1b40_operator_call

// @f4 0x140ac7130  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_40b589f9_operator_call {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_ptr_8 {
    void* value;  // 00
    bool present;  // 8
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_ptr_8* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_ptr_8* BSTCachedCalculation_lambda_40b589f9_operator_call(LazyGlobalValue_ptr_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_40b589f9_operator_call

// @f4 0x140ac7170  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_46d9b811_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_46d9b811_operator_call();
};

uint8_t HUDRolloverModel_lambda_46d9b811_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_46d9b811_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_46d9b811_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_46d9b811_operator_call

// @f4 0x140ac71b0  bscore/bstcachedcalculation.h:54
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);

uint64_t BSTCachedCalculation_lambda_47efb7d6_operator_call(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x8);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint64_t callResult1 = BSTCachedCalculation_lambda_074410dc_operator_call(value2);
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(self + 0x8);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0xe0);
        *reinterpret_cast<uint64_t*>(self) = value6;
        if (!(value4 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x8) = 1;
            return self;
        }
        return self;
    }
    return self;
}

// @f4 0x140ac7200  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_4a847f2b_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct BSTOptional_BGSLocalizedString {
    char unk00[0x8];
    uint8_t hasValue;   // 8
};

class CachedByteKey;

BSTOptional_BGSLocalizedString* BSTCachedCalculation_lambda_2a81b530_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_4a847f2b_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_2a81b530_operator_call(cache->key)->hasValue);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_4a847f2b_operator_call

// @f4 0x140ac7240  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_4fb85a08_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_4fb85a08_operator_call();
};

uint8_t HUDRolloverModel_lambda_4fb85a08_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_4fb85a08_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_4fb85a08_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_4fb85a08_operator_call

// @f4 0x140ac7280  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_504b000d_operator_call {
class LazySource;

uint32_t* BSTCachedCalculation_lambda_17c8e172_operator_call(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_u32_4_ptr8* BSTCachedCalculation_lambda_504b000d_operator_call(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_lambda_17c8e172_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_504b000d_operator_call

// @f4 0x140ac72c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_51191e85_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_51191e85_operator_call();
};

uint8_t HUDRolloverModel_lambda_51191e85_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_51191e85_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_51191e85_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_51191e85_operator_call

// @f4 0x140ac7300  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_54868a8e_operator_call {
// An optional value.
template <class T>
struct Optional {
    Optional& operator=(const T& other) {
        value = other;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct HandleSource;
void* HUDRolloverModel_lambda_3ca64c34_operator_call(HandleSource* source);

struct LazyHandle {
    void* Get() {
        if (!cached.hasValue) {
            cached = HUDRolloverModel_lambda_3ca64c34_operator_call(reinterpret_cast<HandleSource*>(source));
        }
        return cached.value;
    }

    Optional<void*> cached;
    uint8_t source[8];
};

struct OwnerInfo;
struct ActorManager;
void** BSTCachedCalculation_lambda_074410dc_operator_call(OwnerInfo* owner);
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(ActorManager* manager, void* handle);
extern ActorManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

struct LazyActiveCheck {
    LazyActiveCheck& BSTCachedCalculation_lambda_54868a8e_operator_call();

    Optional<bool> result;
    OwnerInfo* owner;
    LazyHandle* handle;
};

// Computes once whether the owner's handle refers to an active actor.
LazyActiveCheck& LazyActiveCheck::BSTCachedCalculation_lambda_54868a8e_operator_call() {
    if (!result.hasValue) {
        bool active;
        if (*BSTCachedCalculation_lambda_074410dc_operator_call(owner) && FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, handle->Get())) {
            active = true;
        } else {
            active = false;
        }
        result = active;
    }
    return *this;
}
}   // namespace ns_BSTCachedCalculation_lambda_54868a8e_operator_call

// @f4 0x140ac7380  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5593aea5_operator_call {
uint8_t BuildABot_QEnabled();  // computes the value

// src: reasoned name. A lazily computed byte: the value and whether it is set.
struct LazyByte {
    uint8_t value;  // 00
    bool isSet;     // 01
};

// src: reasoned name. Computes the value the first time.
LazyByte* BSTCachedCalculation_lambda_5593aea5_operator_call(LazyByte* lazy)
{
    if (!lazy->isSet) {
        uint8_t value = BuildABot_QEnabled();
        lazy->value = value;
        if (!lazy->isSet) {
            lazy->isSet = true;
        }
    }
    return lazy;
}
}   // namespace ns_BSTCachedCalculation_lambda_5593aea5_operator_call

// @f4 0x140ac73c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_59617e42_operator_call {
extern "C" void BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(void* self, void* out);
extern "C" void BSTOptional_SetValue(void* self, void* in);

struct Cls {
    uint8_t unk00[0x48];
    uint8_t flag48;
    uint8_t unk49[0x7];
    void* ptr50;
};

extern "C" Cls* BSTCachedCalculation_lambda_59617e42_operator_call(Cls* self)
{
    if (self->flag48 == 0) {
        uint8_t buf[0x50];
        BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(static_cast<uint8_t*>(self->ptr50) + 0x3B0, buf);
        BSTOptional_SetValue(self, buf);
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_59617e42_operator_call

// @f4 0x140ac7400  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5a1c4b39_operator_call {
struct Source { char pad[8]; };

bool HUDRolloverModel_lambda_5a1c4b39_operator_call(Source* source);

struct Lazy
{
    Lazy* BSTCachedCalculation_lambda_5a1c4b39_operator_call();

    bool AlignedBuffer;             // 0x00
    bool hasValue;       // 0x01
    char pad02[6];
    Source source;    // 0x08
};

Lazy* Lazy::BSTCachedCalculation_lambda_5a1c4b39_operator_call()
{
    if (!hasValue)
    {
        AlignedBuffer = HUDRolloverModel_lambda_5a1c4b39_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a1c4b39_operator_call

// @f4 0x140ac7440  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5a817c84_operator_call {
struct BSTValueEventSink_CompanionMenuEnabled_BSTEventValueData
{
    uint8_t OptionalValue_AlignedBuffer;
    uint8_t OptionalValue_hasValue;
};

struct CalculationCache
{
    bool AlignedBuffer;
    uint8_t hasValue;
    uint8_t pad02[0x6];
    void* Functor;
};

extern "C" BSTValueEventSink_CompanionMenuEnabled_BSTEventValueData* BSTCachedCalculation_lambda_28436c97_operator_call(void* source);

// src: PC_PDB_2019 0x140ac7440
bool& BSTCachedCalculation_lambda_5a817c840c9f9d8a8a0880b297b4e4ed_operator(CalculationCache* obj)
{
    if (obj->hasValue == 0)
    {
        bool result;
        if (BSTCachedCalculation_lambda_28436c97_operator_call(obj->Functor)->OptionalValue_hasValue != 0 && BSTCachedCalculation_lambda_28436c97_operator_call(obj->Functor)->OptionalValue_AlignedBuffer != 0)
            result = true;
        else
            result = false;
        obj->AlignedBuffer = result;
        if (obj->hasValue == 0)
            obj->hasValue = 1;
    }
    return obj->AlignedBuffer;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a817c84_operator_call

// @f4 0x140ac7490  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5adeb368_operator_call {
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);

struct Cls {
    uint32_t value;
    uint8_t valid;
    uint8_t unk_field_1[3];
    void* inner;
};

struct Inner {
    void* ptr;
    uint8_t flag;
    uint8_t unk_field_2[7];
    void* owner;
};

extern "C" Cls* BSTCachedCalculation_lambda_5adeb368_operator_call(Cls* self)
{
    if (self->valid == 0) {
        Inner* inner = static_cast<Inner*>(self->inner);
        if (inner->flag == 0) {
            void* r = BSTCachedCalculation_lambda_074410dc_operator_call(inner->owner);
            void* v = *static_cast<void**>(r);
            inner->ptr = *reinterpret_cast<void**>(static_cast<uint8_t*>(v) + 0xe0);
            if (inner->flag == 0) {
                inner->flag = 1;
            }
        }
        uint8_t* p = static_cast<uint8_t*>(inner->ptr);
        self->value = p[0x1a];
        if (self->valid == 0) {
            self->valid = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_5adeb368_operator_call

// @f4 0x140ac7500  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5b6056a2_operator_call {
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);
extern "C" bool PlayerCharacter_CloseEnoughForPlayerToActivate(void* self, void* key);
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;

struct BSTCachedCalculation_lambda_5b6056a2_operator_call_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" BSTCachedCalculation_lambda_5b6056a2_operator_call_Struct* BSTCachedCalculation_lambda_5b6056a2_operator_call(BSTCachedCalculation_lambda_5b6056a2_operator_call_Struct* self)
{
    if (self->unk01 == 0) {
        void* obj = BSTCachedCalculation_lambda_074410dc_operator_call(self->unk08);
        bool result = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer, *reinterpret_cast<void**>(obj));
        self->unk00 = static_cast<uint8_t>(result);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_5b6056a2_operator_call

// @f4 0x140ac7550  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6145f1ed_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* __this;
};

uint32_t HUDRolloverModel_lambda_6145f1ed_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_lambda_6145f1ed_operator_call(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRolloverModel_lambda_6145f1ed_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_6145f1ed_operator_call

// @f4 0x140ac7590  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6153a362_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_6153a362_operator_call();
};

uint8_t HUDRolloverModel_lambda_6153a362_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_6153a362_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_6153a362_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_6153a362_operator_call

// @f4 0x140ac75d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_61e1e618_operator_call {
uint64_t TESObjectREFR_GetDisplayFullName(uint64_t);
uint64_t PlayerCharacter_GetActorDoingPlayerCommand(uint64_t);

extern uint64_t pPlayer;

uint64_t BSTCachedCalculation_lambda_61e1e618_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x8);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
        if (!(value241 != 0)) {
            const uint64_t value301 = pPlayer;
            const uint64_t callResult371 = PlayerCharacter_GetActorDoingPlayerCommand(value301);
            const uint8_t value421 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
            *reinterpret_cast<uint64_t*>(value201) = callResult371;
            if (!(value421 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x8) = 1;
            }
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value201);
        const uint64_t callResult581 = TESObjectREFR_GetDisplayFullName(value551);
        const uint8_t value631 = *reinterpret_cast<const uint8_t*>(self + 0x8);
        *reinterpret_cast<uint64_t*>(self) = callResult581;
        if (!(value631 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x8) = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_61e1e618_operator_call

// @f4 0x140ac7640  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_634c9550_operator_call {
class LazyGlobalSource;
extern LazyGlobalSource* pPlayer;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* owner);  // computes the value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer));
    }
    return cache->value;
}

// src: reasoned name. The flags word the test reads.
struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_G {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    GlobalLazyCache* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_G* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Tests the global-sourced object's kind bits the first
// time and returns the cache.
LazyTestOver_G* BSTCachedCalculation_lambda_634c9550_operator_call(LazyTestOver_G* test)
{
    if (!test->present) {
        GlobalLazyCache* cache = test->inner;
        AssignCached(test, (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xe0000);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_634c9550_operator_call

// @f4 0x140ac77c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_693ba1a7_operator_call {
// src: reasoned
struct Cached {
    bool AlignedBuffer;
    bool hasValue;
    uint8_t pad[6];
    void* Functor_spPickRef;
    void* Functor_objectRefFormType;
};
void** BSTCachedCalculation_lambda_074410dc_operator_call(void* p);
int32_t* BSTCachedCalculation_lambda_5adeb368_operator_call(void* p);
bool& BSTCachedCalculation_lambda_693ba1a7_operator_call(Cached* self)
{
    if (!self->hasValue) {
        bool result;
        if (*BSTCachedCalculation_lambda_074410dc_operator_call(self->Functor_spPickRef) != 0 && *BSTCachedCalculation_lambda_5adeb368_operator_call(self->Functor_objectRefFormType) == 0x32)
            result = true;
        else
            result = false;
        self->AlignedBuffer = result;
        if (!self->hasValue)
            self->hasValue = true;
    }
    return self->AlignedBuffer;
}
}   // namespace ns_BSTCachedCalculation_lambda_693ba1a7_operator_call

// @f4 0x140ac7810  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6a9bf61a_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_6a9bf61a_operator_call();
};

uint8_t HUDRolloverModel_lambda_6a9bf61a_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_6a9bf61a_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_6a9bf61a_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_6a9bf61a_operator_call

// @f4 0x140ac7850  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6e5246ae_operator_call {
extern "C" void* BSTCachedCalculation_lambda_5adeb368_operator_call(void* self);

struct BSTCachedCalculation_lambda_6e5246ae_operator_call_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" BSTCachedCalculation_lambda_6e5246ae_operator_call_Struct* BSTCachedCalculation_lambda_6e5246ae_operator_call(BSTCachedCalculation_lambda_6e5246ae_operator_call_Struct* self)
{
    if (self->unk01 == 0) {
        void* result = BSTCachedCalculation_lambda_5adeb368_operator_call(self->unk08);
        self->unk00 = (*reinterpret_cast<uint32_t*>(result) == 0x29) ? 1 : 0;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_6e5246ae_operator_call

// @f4 0x140ac78b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_7fab286b_operator_call {
struct BSTCachedCalculation_lambda_7fab286b_operator_call_Form {
    uint8_t base[0x130];
    uint32_t flags;
};

struct BSTCachedCalculation_lambda_7fab286b_operator_call_Source;

struct BSTCachedCalculation_lambda_7fab286b_operator_call_Cache {
    BSTCachedCalculation_lambda_7fab286b_operator_call_Form* form;
    uint8_t hasForm;
    uint8_t pad[7];
    BSTCachedCalculation_lambda_7fab286b_operator_call_Source* source;
};

struct BSTCachedCalculation_lambda_7fab286b_operator_call_Lazy {
    uint8_t value;
    uint8_t hasValue;
    uint8_t pad[6];
    BSTCachedCalculation_lambda_7fab286b_operator_call_Cache* cache;
};

BSTCachedCalculation_lambda_7fab286b_operator_call_Form** BSTCachedCalculation_lambda_074410dc_operator_call(BSTCachedCalculation_lambda_7fab286b_operator_call_Source* source);
BSTCachedCalculation_lambda_7fab286b_operator_call_Form* GetAsActor_TESForm(BSTCachedCalculation_lambda_7fab286b_operator_call_Form* form);

// Evaluates the lazily cached flag test (form flags masked equal to 0xc0000) once and returns the holder.
BSTCachedCalculation_lambda_7fab286b_operator_call_Lazy* BSTCachedCalculation_lambda_7fab286b_operator_call(BSTCachedCalculation_lambda_7fab286b_operator_call_Lazy* lazy)
{
    if (!lazy->hasValue) {
        BSTCachedCalculation_lambda_7fab286b_operator_call_Cache* cache = lazy->cache;
        if (!cache->hasForm) {
            cache->form = GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source));
            if (!cache->hasForm) {
                cache->hasForm = 1;
            }
        }
        lazy->value = (cache->form->flags & 0x1e0000) == 0xc0000;
        if (!lazy->hasValue) {
            lazy->hasValue = 1;
        }
    }
    return lazy;
}
}   // namespace ns_BSTCachedCalculation_lambda_7fab286b_operator_call

// @f4 0x140ac7930  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_803b1499_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t AlignedBuffer;
    bool hasValue;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_803b1499_operator_call();
};

uint8_t HUDRolloverModel_lambda_803b1499_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_803b1499_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRolloverModel_lambda_803b1499_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_803b1499_operator_call

// @f4 0x140ac7970  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_8611c9d5_operator_call {
class LazyWordSource;

uint32_t HUDRolloverModel_lambda_8022aa1e_operator_call(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazySourcedWord* BSTCachedCalculation_lambda_8611c9d5_operator_call(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRolloverModel_lambda_8022aa1e_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_8611c9d5_operator_call

// @f4 0x140ac79b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_8c4b69ea_operator_call {
// src: PC_PDB_2019 (BSTCachedCalculation: computes a value on first use and keeps it)
// src: PC_PDB_2019 (BSTOptional: a value plus a has-value flag)
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& operator*() { return AlignedBuffer; }
    BSTOptional& operator=(const T& arValue)
    {
        if (!hasValue)
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
        else
        {
            AlignedBuffer = arValue;
        }
        return *this;
    }

    T AlignedBuffer;          // 00
    bool hasValue;   // 01
};

template <class F>
class BSTCachedCalculation
{
public:
    bool& operator()()
    {
        if (!Cache.HasValue())
            Cache = Calculation();
        return *Cache;
    }

    BSTOptional<bool> Cache;  // 00
    F Calculation;            // 08
};

struct AlwaysTrueCalculation
{
    bool operator()() const { return true; }
};

struct RolloverData
{
    char unk00[8];
    unsigned short usCount;  // 08
};

// BSTCachedCalculation<lambda>::operator() of the cached rollover data (the original's lambda type can't be named)
class RolloverDataCache
{
public:
    RolloverData& BSTCachedCalculation_lambda_eb2c4bf4_operator_call();
};

// Reasoned: the rollover is shown when the first cached check holds and the cached data has entries.
struct ShowRolloverCalculation
{
    bool operator()() const
    {
        return (*pFirstCheck)() && pData->BSTCachedCalculation_lambda_eb2c4bf4_operator_call().usCount != 0;
    }

    BSTCachedCalculation<AlwaysTrueCalculation>* pFirstCheck;  // 00
    RolloverDataCache* pData;                                  // 08
};

// src: PC_PDB_2019 0x140ac79b0 (BSTCachedCalculation<lambda>::operator(); the lambda is written as a named functor)
template class BSTCachedCalculation<ShowRolloverCalculation>;
}   // namespace ns_BSTCachedCalculation_lambda_8c4b69ea_operator_call
