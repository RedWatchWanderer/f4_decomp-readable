// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/Resource.h"
#include "shared/ResourceSlot.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSTSingletonImplicit.h"
#include "TESObjectREFR.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/RefObj.h"
#include "shared/SmartPtr.h"
#include "BSSoundHandle.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BSAudioManager.h"
#include "types/PlayerRadiationDamageData.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/SetValueCondition.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSTSmartPointer_ActiveEffect.h"
#include "layout/PlayerRadiationDamageData.h"

template <class L, class R> struct ArrayEqualFunctor;
struct CurrentRadiationSourceCount;

// @f4 0x140aa9e70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationModel_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationModel_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_3917b636_operator_call

// @f4 0x140aa9ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRadiationModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDRadiationModel_lambda_4b841932_operator_call

// @f4 0x140aa9f70  game/interface/hud/HUDRadiationModel.cpp:85
namespace ns_PlayerRadiationDamageData_IsRadsEffect {
struct PlayerRadiationDamageData;
struct EffectSetting;
struct ActorValue;

class ActiveEffect;
struct PlayerRadiationDamageData
{
    ActiveEffect* spEffect; // +0x0
    bool IsRadsEffect();
};

struct EffectSetting
{
    uint8_t pad0[0xd8];
    void* data_pPrimaryAV; // +0xd8
    uint8_t pade0[0x18];
    void* data_pSecondaryAV; // +0xf8
};

struct ActorValue
{
    uint8_t pad0[0x1d0];
    void* pRADS; // +0x1d0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
EffectSetting* ActiveEffect_QEffectSetting(void*);

bool PlayerRadiationDamageData::IsRadsEffect()
{
    if (spEffect != 0)
    {
        EffectSetting* reffectSetting = ActiveEffect_QEffectSetting(spEffect);
        void* value2 = reffectSetting->data_pPrimaryAV;
        ActorValue* result2 = BSTSingletonImplicit_ActorValue_QInstance();
        void* value6 = value2;
        if (result2->pRADS != value2)
        {
            void* value4 = reffectSetting->data_pSecondaryAV;
            ActorValue* result3 = BSTSingletonImplicit_ActorValue_QInstance();
            if (result3->pRADS != value4)
            {
                return false;
            }
            value6 = value4;
        }
        return true;
    }
    return false;
}
}   // namespace ns_PlayerRadiationDamageData_IsRadsEffect

// @f4 0x140aa9ff0  game/interface/hud/HUDRadiationModel.cpp:99
namespace ns_PlayerRadiationDamageData_IsIngestionDamage {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void* EffectSetting_GetResistanceVariable(void* self);

extern "C" bool PlayerRadiationDamageData_IsIngestionDamage(layout::PlayerRadiationDamageData* self)
{
    void* p = self->spEffect.pPtr;
    if (p != nullptr) {
        void* a = ActiveEffect_QEffectSetting(p);
        void* b = BSTSingletonImplicit_ActorValue_QInstance();
        void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x300);
        void* d = EffectSetting_GetResistanceVariable(a);
        return c == d;
    }
    return false;
}
}   // namespace ns_PlayerRadiationDamageData_IsIngestionDamage

// @f4 0x140aaa050  game/interface/hud/HUDRadiationModel.cpp:114
namespace ns_PlayerRadiationDamageData_GetDamageAmount {
// src: PC_PDB_2019 0x140aaa050
// PlayerRadiationDamageData::GetDamageAmount (Game/Interface/HUD/HUDRadiationModel.cpp): how much radiation the
// effect deals, from its magnitude on the primary value and its weighted magnitude on the secondary value.

class ActorValueInfo;

class EffectSetting
{
public:
    char pad000[0xcc];
    float fSecondaryAVWeight;           // cc
    char pad0d0[0xd8 - 0xd0];
    ActorValueInfo* pPrimaryAV;         // d8
    char pad0e0[0xf8 - 0xe0];
    ActorValueInfo* pSecondaryAV;       // f8

    float GetSecondaryAVWeight() const { return pSecondaryAV ? fSecondaryAVWeight : 0.0f; }
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

class ActorValue
{
public:
    char pad000[0x1d0];
    ActorValueInfo* pRads;              // 1d0
};


// True if the value is the player's radiation.
static bool IsRadiationValue(const ActorValueInfo* apInfo)
{
    return BSTSingletonImplicit<ActorValue>::QInstance().pRads == apInfo;
}

struct PlayerRadiationDamageData
{
    ActiveEffect* spEffect;             // 00 BSTSmartPointer<ActiveEffect>

    float GetDamageAmount() const;
};

float PlayerRadiationDamageData::GetDamageAmount() const
{
    float damageAmount = 0.0f;
    if (spEffect) {
        EffectSetting* reffectSetting = spEffect->QEffectSetting();
        float fMagnitude = spEffect->GetMagnitude();
        if (IsRadiationValue(reffectSetting->pPrimaryAV)) {
            damageAmount = fMagnitude;
        }
        if (IsRadiationValue(reffectSetting->pSecondaryAV)) {
            damageAmount += reffectSetting->GetSecondaryAVWeight() * fMagnitude;
        }
    }
    return damageAmount;
}
}   // namespace ns_PlayerRadiationDamageData_GetDamageAmount

// @f4 0x140aaa120  game/interface/hud/HUDRadiationModel.cpp:142
namespace ns_HUDRadiationModel_ctor {
// src: PC_PDB_2019 0x141b10d00
void BSTArrayBase_ctor(BSTArrayBase* array);

// src: RTTI
enum BSEventNotifyControl { Continue, Stop };
struct EndLoadGameEvent;
struct PlayerActiveEffectChanged {
    struct Event;
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned names for the live and deferred sink arrays
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);

private:
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 0x140a0ba50
class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    typedef BSTEventSource<KillSDMEvent> KillSDMEventSource;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(void* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent& event, KillSDMEventSource* source);

    private:
        KillSDMEventSource* shutdownSource;

    public:
        BSTEventSource<Event> source;
    };

private:
    BSSpinLock eventSourceLock;
    void* eventSources;

public:
    KillSDMEventSource shutdownSource;
};

BSTGlobalEvent::EventSource<EndLoadGameEvent>* BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(
    void* storage, BSTGlobalEvent::KillSDMEventSource* shutdownSource);
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent[];

// src: PC_PDB_2019 0x140e96ec0
void PlayerActiveEffectChanged_RegisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* sink);

// src: RTTI and reasoned member names
struct CurrentRadsDisplayMagnitude { float magnitude; };
struct CurrentRadsPercentOfLethal { float percent; };
struct CurrentRadiationSourceCount { uint32_t count; };


template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    BSTValueEventSource();
    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event,
                                     BSTEventSource<BSTValueRequestEvent<Event>>* source);

private:
    BSTEventSource<Event>* broadcastSource;
    Event value;
    bool hasValue;
};

// src: PC_PDB_2019 0x140aaa120 for the member types
template <int Capacity>
class BSStaticStringT {
public:
    BSStaticStringT() : heapString(0), length(0) {}

private:
    char buffer[Capacity];
    char* heapString;
    uint32_t length;
};

template <class T, int Capacity>
class BSTSmallArray {
public:
    BSTSmallArray() : capacity(kInlineStorage) { BSTArrayBase_ctor(&count); }

private:
    static const uint32_t kInlineStorage = 0x80000000u;
    uint32_t capacity;
    union {
        T* heap;
        T elements[Capacity];
    };
    BSTArrayBase count;
};


struct PlayerRadiationDamageData {
    uint32_t effectID;
    float damage;
};

class CountdownTimer {
public:
    CountdownTimer() : start(0), duration(0), running(false) {}

private:
    uint64_t start;
    uint64_t duration;
    bool running;
};

// src: modding community
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffffu), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

namespace nsUIDebug {
class UIDebugLogger_NoOp {
protected:
    // src: reasoned name for observing state when UI diagnostics are disabled
    template <class State>
    void LogState(const char*, State) {}
};
}

// src: PC_PDB_2019 0x140aaa120
class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>,
                          public BSTEventSink<EndLoadGameEvent>,
                          public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDRadiationModel();

private:
    BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& event,
                                     BSTEventSource<PlayerActiveEffectChanged::Event>* source);
    BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& event, BSTEventSource<EndLoadGameEvent>* source);
    void AcquireActiveRadiationEffects();
    void InitializeRadSoundTierThreshholds();

    BSStaticStringT<22> CurrentRadiationSoundString;
    BSTSmallArray<float, 26> RadSoundTierThresholds;
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;
    CountdownTimer RadsSoundTimer;
    CountdownTimer RadWarningDisplayTimer;
    CountdownTimer IngestionRadiationTimer;
    BSSoundHandle RadsSoundHndl;
    uint32_t CurrSoundTier;
    BSSpinLock RadiationDamageArrayLock;
};

// src: PC_PDB_2019 0x140aaa120
HUDRadiationModel::HUDRadiationModel() : CurrSoundTier(0) {
    RadiationDamageArrayLock.owningThread = 0;
    RadiationDamageArrayLock.lockCount = 0;
    LogState("RadiationDamageArrayLock", RadiationDamageArrayLock);
    PlayerActiveEffectChanged_RegisterSink(this);
    if (!BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent) {
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent =
            BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent->source.RegisterSink(this);
    AcquireActiveRadiationEffects();
    InitializeRadSoundTierThreshholds();
}
}   // namespace ns_HUDRadiationModel_ctor

// @f4 0x140aaa7e0  game/interface/hud/HUDRadiationModel.cpp:378
namespace ns_HUDRadiationModel_ProcessEvent_EndLoadGameEvent {
// HUDRadiationModel_ProcessEvent: 20 bytes.
// Adjustor forwarder on HUDRadiationModel (src: RTTI): the incoming pointer
// addresses a subobject 8 bytes into the object, so it is stepped back to
// the object start before the call. Always returns 0.

struct HUDRadiationModel;

void HUDRadiationModel_AcquireActiveRadiationEffects(HUDRadiationModel* object);

int HUDRadiationModel_ProcessEvent(HUDRadiationModel* object)
{
    HUDRadiationModel_AcquireActiveRadiationEffects(reinterpret_cast<HUDRadiationModel*>(reinterpret_cast<char*>(object) - 8));
    return Continue;
}
}   // namespace ns_HUDRadiationModel_ProcessEvent_EndLoadGameEvent

// @f4 0x140aaaac0  game/interface/hud/HUDRadiationModel.cpp:411
namespace ns_HUDRadiationModel_RemoveActiveEffect {

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

// Holds a BSSpinLock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

// A BSTSmallArray<TESObjectREFR*, 16>: capacity word (top bit = items stored inline), the items or a heap
// pointer, then the size.
struct ReferenceSmallArray {
    uint32_t capacity;
    union {
        TESObjectREFR** heapItems;
        TESObjectREFR* localItems[16];
    };
    uint32_t iSize;

};

void BSTArray_RemoveFast_PlayerRadiationDamageData(ReferenceSmallArray* array, uint32_t index, uint32_t count) throw();

// Reasoned names: the caller handles reference add/remove events and calls this one for removals (its sibling
// 0x140aaa960 for additions), keyed by an NiPointer to the reference.
class HUDRadiationModel {
public:
    void RemoveReference(TESObjectREFR* const& ref);

    uint8_t unk00[0xf8];
    ReferenceSmallArray EnvironmentalDamageA;  // 0xf8
    uint8_t unk188[0x26c - 0x188];
    BSSpinLock RadiationDamageArrayLock;                 // 0x26c
};

void HUDRadiationModel::RemoveReference(TESObjectREFR* const& arDamageData)
{
    BSAutoLock locker(&RadiationDamageArrayLock);
    ReferenceSmallArray& refs = EnvironmentalDamageA;
    unsigned int index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < refs.iSize; ++i) {
        if (index != 0xFFFFFFFF)
            break;
        TESObjectREFR** items = (refs.capacity & 0x80000000) ? refs.localItems : refs.heapItems;
        if (items[i] == arDamageData)
            index = i;
    }
    if (index != 0xFFFFFFFF)
        BSTArray_RemoveFast_PlayerRadiationDamageData(&refs, index, 1);
}
}   // namespace ns_HUDRadiationModel_RemoveActiveEffect

// @f4 0x140aaab90  game/interface/hud/HUDRadiationModel.cpp:475
namespace ns_HUDRadiationModel_InitializeRadSoundTierThreshholds {
extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // base IAllocatorFunctor vtable
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_vftable[];  // BSTArrayAllocatorFunctor vtable
extern "C" unsigned __int64 sRadSoundTierThresholds_uValue_str;       // setting string pointer

extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(void* buffer, size_t byteCount, size_t alignment);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(void* buffer);
extern "C" void QuickSort_float_BSTSmallArrayHeapAllocator_104(void* array);

// Scratch buffer handed out by the memory manager.
struct AutoScrapBuffer {
    void* pPtr;
};

// HUDRadiationModel  // src: PDB 1.10.155
struct HUDRadiationModel {
    char pad0[0x38];
    struct Thresholds {
        unsigned int uiAllocSize : 31;
        unsigned int uiUsingInternalBuffer : 1;
        union {
            unsigned char InternalA[8];
            float* pExternal;
        } Buffer;
        unsigned char InternalTail[0x60];
        BSTArrayBase base;
    } RadSoundTierThresholds;
};

typedef HUDRadiationModel::Thresholds Thresholds;

// Stand-in for the allocator functor built on the stack for one insertion.
struct ThresholdFunctor {
    const unsigned char* vtable;
    HUDRadiationModel::Thresholds* allocator;
};

// Initializes the rad-sound tier thresholds from the comma-separated setting.
// HUDRadiationModel::InitializeRadSoundTierThreshholds  // src: PDB 1.10.155
void InitializeRadSoundTierThreshholds(HUDRadiationModel* self)
{
    const char* ptoParse = (const char*)sRadSoundTierThresholds_uValue_str;
    if (ptoParse == nullptr)
        return;

    size_t bufSize = strlen(ptoParse) + 1;
    if (bufSize <= 1u)
        return;

    AutoScrapBuffer buf;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buf, bufSize, 8);
    char* ptokenizedLine = (char*)buf.pPtr;
    strcpy_s(ptokenizedLine, bufSize, ptoParse);

    char* ptokContext = nullptr;
    char* pcurToken = strtok_s(ptokenizedLine, ",", &ptokContext);
    if (pcurToken != nullptr) {
        while (pcurToken != nullptr) {
            if (self->RadSoundTierThresholds.base.size >= 0x1Au)
                break;

            char* pstopChar = nullptr;
            float value = (float)strtod(pcurToken, &pstopChar);
            if (value > 0.0f || pcurToken != pstopChar) {
                unsigned int capacity = self->RadSoundTierThresholds.uiAllocSize;
                Thresholds* array = &self->RadSoundTierThresholds;
                ThresholdFunctor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_vftable;
                functor.allocator = array;
                unsigned int index = array->base.AddUninitialized(
                    *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, 4u);
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;

                if (index != 0xFFFFFFFFu) {
                    float* values;
                    if (array->uiUsingInternalBuffer)
                        values = (float*)array->Buffer.InternalA;
                    else
                        values = array->Buffer.pExternal;
                    float* slot = values + index;
                    if (slot != nullptr)
                        *slot = value;
                }
            } else {
                break;
            }

            pcurToken = strtok_s(nullptr, ",", &ptokContext);
        }
    }

    QuickSort_float_BSTSmallArrayHeapAllocator_104(&self->RadSoundTierThresholds);
    MemoryManager_AutoScrapBuffer_dtor(&buf);
}
}   // namespace ns_HUDRadiationModel_InitializeRadSoundTierThreshholds

// @f4 0x140aaad50  game/interface/hud/HUDRadiationModel.cpp:446
namespace ns_HUDRadiationModel_UpdateRadsSound {
extern const char str_empty[];
extern uint64_t appTimer_uiLastTime;
extern uint16_t uRadRadiationSoundFadeMS_uValue_str;
extern uint32_t uRadiationSoundDurationMS_uValue_str;






extern "C" BSAudioManager* BSAudioManager_QInstance();

class HUDRadiationModel {
    unsigned int GetTierForRads() const;
    void UpdateRadsSound();

    char modelPrefix[0x10];
    BSStringT<char, 22, FixedLengthMemoryManagementPol> CurrentRadiationSoundString;
    char modelData[0x218 - 0x38];
    uint64_t RadsSoundTimer_StartTime;
    uint64_t RadsSoundTimer_EndTime;
    bool RadsSoundTimer_IsActive;
    char soundData[0x260 - 0x229];
    BSSoundHandle RadsSoundHndl;
    unsigned int CurrSoundTier;
};

// src: PC_PDB_2019 0x140aaad50
void HUDRadiationModel::UpdateRadsSound()
{
    const unsigned int soundTier = GetTierForRads();
    if (soundTier != CurrSoundTier) {
        RadsSoundHndl.FadeOutAndRelease(uRadRadiationSoundFadeMS_uValue_str);
        if (!soundTier)
            RadsSoundTimer_IsActive = false;
    }

    if (soundTier != CurrSoundTier || (RadsSoundTimer_IsActive && appTimer_uiLastTime >= RadsSoundTimer_EndTime)) {
        CurrSoundTier = soundTier;
        if (soundTier && !RadsSoundHndl.IsPaused()) {
            CurrentRadiationSoundString.SPrintF("UIPipboyRadiation%cSD", static_cast<char>('A' + CurrSoundTier - 1));
            const char* name = CurrentRadiationSoundString.c_str();
            BSAudioManager_QInstance()->GetSoundHandleByName(RadsSoundHndl, name, 0.0f, 0x10, nullptr);
            RadsSoundHndl.Play();
            const uint32_t duration = uRadiationSoundDurationMS_uValue_str;
            RadsSoundTimer_StartTime = appTimer_uiLastTime;
            RadsSoundTimer_EndTime = appTimer_uiLastTime + duration;
            RadsSoundTimer_IsActive = true;
        }
    }
}
}   // namespace ns_HUDRadiationModel_UpdateRadsSound

// @f4 0x140aaae80  game/interface/hud/HUDRadiationModel.cpp:424
namespace ns_HUDRadiationModel_GetTierForRads {
template <class T, unsigned int N> class BSTSmallArray;

// BSTSmallArray<float,26>: 26 local slots; the top bit of the capacity word marks local storage.
template <> class BSTSmallArray<float, 26>
{
public:
    unsigned int uiCapacityFlags;  // 0x00
    unsigned int uiPad;            // 0x04
    union
    {
        float* pHeap;
        float afLocal[26];
    };                             // 0x08
    unsigned int uiSize;           // 0x70

    const float* QBuffer() const { return (uiCapacityFlags & 0x80000000) ? afLocal : pHeap; }
    const float& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }
};

struct CurrentRadsDisplayMagnitude;
template <class T> class BSTValueEventSource;

// BSTValueEventSource<CurrentRadsDisplayMagnitude>: the published value, a flag saying whether it was ever set.
template <> class BSTValueEventSource<CurrentRadsDisplayMagnitude>
{
public:
    void* pVtbl;        // 0x00
    float fValue;       // 0x08
    bool bHasValue;     // 0x0C
    BSSpinLock kLock;   // 0x10

    bool HasValue()
    {
        BSAutoLock<BSSpinLock> kAutoLock(kLock);
        return bHasValue;
    }
};

class HUDRadiationModel
{
public:
    unsigned int GetTierForRads() const;

    unsigned char ucPad[0x38];                        // 0x00
    BSTSmallArray<float, 26> RadSoundTierThresholds;   // 0x38
    mutable BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;  // 0xB0
};

inline void FindTierIndex(const BSTSmallArray<float, 26>& arThresholds, float afValue, int& iFound)
{
    iFound = -1;
    if (arThresholds.uiSize == 0)
    {
        iFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = (int)arThresholds.uiSize - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const float fThreshold = arThresholds[iMid];
            if (!(afValue > fThreshold))
            {
                if (fThreshold > afValue)
                    iHigh = iMid - 1;
                else
                    iFound = iMid;
            }
            else
                iLow = iMid + 1;
        }
        if (iFound == -1)
            iFound = iLow;
    }
}

// src: PC_PDB_2019 0x140aaae80
unsigned int HUDRadiationModel::GetTierForRads() const
{
    unsigned int tier = 0;
    if (PerFrameRadsDosage.HasValue())
    {
        int iFound;
        FindTierIndex(RadSoundTierThresholds, PerFrameRadsDosage.fValue, iFound);
        if (iFound == -1)
            tier = RadSoundTierThresholds.uiSize + 1;
        else
            tier = iFound + 1;
    }
    return tier;
}
}   // namespace ns_HUDRadiationModel_GetTierForRads

// @f4 0x140aab3d0  game/interface/hud/HUDRadiationModel.cpp:187
namespace ns_HUDRadiationModel_lambda_30cf0868_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;

extern bool PipboyManager_QPipboyActive(void* pointer);
extern bool PowerArmor_QActorInPowerArmor(void* pointer);

bool HUDRadiationModel_lambda_30cf0868_operator_call()
{
    if (PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager))
    {
        if (!PowerArmor_QActorInPowerArmor(pPlayer))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_30cf0868_operator_call

// @f4 0x140aab410  game/interface/hud/HUDRadiationModel.cpp:187
namespace ns_HUDRadiationModel_lambda_30cf0868_helper_func_cdecl {
// src: reasoned name. The first system the check asks: whether it is in the needed state.
class CheckedSystem {
public:
    bool PipboyManager_QPipboyActive();
};

// src: reasoned name. The second system: whether it blocks the action.
class BlockingSystem {
public:
    bool PowerArmor_QActorInPowerArmor();
};

extern CheckedSystem* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern BlockingSystem* pPlayer;

// src: reasoned name. True when the first system is ready and the second does not block.
bool HUDRadiationModel_lambda_30cf0868_helper_func_cdecl()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager->PipboyManager_QPipboyActive() && !pPlayer->PowerArmor_QActorInPowerArmor();
}
}   // namespace ns_HUDRadiationModel_lambda_30cf0868_helper_func_cdecl

// @f4 0x140aab4b0  game/interface/hud/HUDRadiationModel.cpp:189
namespace ns_HUDRadiationModel_lambda_96e7210c_operator_call {
struct Object;
struct Object2;
struct HUDRadiationModel;
struct Object4;

struct Object
{
    Object2* hasEnvironmentalRadiation; // +0x0
    Object4* suppressShowingEnvironmentalDamage; // +0x8
};

struct Object2
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    HUDRadiationModel* Functor; // +0x8
};

struct HUDRadiationModel
{
    uint8_t pad0[0x180];
    int EnvironmentalDamageA_iSize; // +0x180
};

struct Object4
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
};

extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
unsigned char PowerArmor_QActorInPowerArmor(void*);
unsigned char PipboyManager_QPipboyActive(void*, void*);

bool HUDRadiationModel_lambda_96e7210c_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->hasEnvironmentalRadiation;
    if (apArg1->hasEnvironmentalRadiation->hasValue == 0)
    {
        Object2* value = apArg1->hasEnvironmentalRadiation;
        apArg1->hasEnvironmentalRadiation->AlignedBuffer = (apArg1->hasEnvironmentalRadiation->Functor->EnvironmentalDamageA_iSize != 0);
        value->hasValue = 1;
        value3 = value;
    }
    if (value3->AlignedBuffer != 0)
    {
        Object4* value6 = apArg1->suppressShowingEnvironmentalDamage;
        if (apArg1->suppressShowingEnvironmentalDamage->hasValue == 0)
        {
            Object4* value4 = apArg1->suppressShowingEnvironmentalDamage;
            unsigned char value5;
            if ((PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager, value3)) != 0 && PowerArmor_QActorInPowerArmor(pPlayer) == 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            value4->AlignedBuffer = value5;
            if (value4->hasValue == 0)
            {
                value4->hasValue = 1;
            }
            value6 = value4;
        }
        if (value6->AlignedBuffer == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_96e7210c_operator_call

// @f4 0x140aab560  game/interface/hud/HUDRadiationModel.cpp:190
namespace ns_HUDRadiationModel_lambda_1d8ce31a_operator_call {
extern "C" bool HUDRadiationModel_lambda_96e7210c_operator_call(void* self);

struct Cls {
    uint8_t unk00;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[0x178];
    uint32_t field180;
};

extern "C" uint32_t HUDRadiationModel_lambda_1d8ce31a_operator_call(void* self)
{
    Cls* obj = *reinterpret_cast<Cls**>(self);
    if (obj->flag1 == 0) {
        obj->unk00 = HUDRadiationModel_lambda_96e7210c_operator_call(&obj->unk08);
        if (obj->flag1 == 0) {
            obj->flag1 = 1;
        }
    }
    if (obj->unk00 != 0) {
        Cls* other = *reinterpret_cast<Cls**>(reinterpret_cast<uint8_t*>(self) + 8);
        return other->field180;
    }
    return 0;
}
}   // namespace ns_HUDRadiationModel_lambda_1d8ce31a_operator_call

// @f4 0x140aab600  game/interface/hud/HUDRadiationModel.cpp:200
namespace ns_HUDRadiationModel_lambda_39c2a02e_operator_call {
struct Object;
struct Object2;
struct HUDRadiationModel;
struct Object4;

struct Object
{
    Object2* hasInstantDamage; // +0x0
    Object4* showEnvironmentalDamage; // +0x8
};

struct Object2
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    HUDRadiationModel* Functor; // +0x8
};

struct HUDRadiationModel
{
    uint8_t pad0[0x210];
    int IngestionDamageA_iSize; // +0x210
};

struct Object4
{
    unsigned char AlignedBuffer; // +0x0
    unsigned char hasValue; // +0x1
    uint8_t pad2[0x6];
    unsigned char Functor[0x10]; // +0x8
};

unsigned char HUDRadiationModel_lambda_96e7210c_operator_call(void*, void*);

bool HUDRadiationModel_lambda_39c2a02e_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->hasInstantDamage;
    if (apArg1->hasInstantDamage->hasValue == 0)
    {
        Object2* value = apArg1->hasInstantDamage;
        apArg1->hasInstantDamage->AlignedBuffer = (apArg1->hasInstantDamage->Functor->IngestionDamageA_iSize != 0);
        value->hasValue = 1;
        value3 = value;
    }
    if (value3->AlignedBuffer == 0)
    {
        Object4* value5 = apArg1->showEnvironmentalDamage;
        if (apArg1->showEnvironmentalDamage->hasValue == 0)
        {
            Object4* value4 = apArg1->showEnvironmentalDamage;
            value4->AlignedBuffer = HUDRadiationModel_lambda_96e7210c_operator_call(apArg1->showEnvironmentalDamage->Functor, value3);
            if (value4->hasValue == 0)
            {
                value4->hasValue = 1;
            }
            value5 = value4;
        }
        if (value5->AlignedBuffer == 0)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_39c2a02e_operator_call

// @f4 0x140aab690  game/interface/hud/HUDRadiationModel.cpp:204
namespace ns_HUDRadiationModel_lambda_caf07508_operator_call {
struct Object;
struct Object2;
struct HUDRadiationModel;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* hasInstantDamage;
    Object4* instantDamageValue;
    Object5* showEnvironmentalDamage;
    Object6* environmentalDamage;
};

struct Object2
{
    unsigned char AlignedBuffer;
    unsigned char hasValue;
    uint8_t pad2[0x6];
    HUDRadiationModel* Functor;
};

struct HUDRadiationModel
{
    uint8_t pad0[0x210];
    int IngestionDamageA_iSize;
};

struct Object4
{
    float m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object5
{
    unsigned char AlignedBuffer;
    unsigned char hasValue;
    uint8_t pad2[0x6];
    unsigned char Functor[0x10];
};

struct Object6
{
    float m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

float HUDRadiationModel_CalculateIngestionDamage(void*, void*);
float HUDRadiationModel_CalculateEnvironmentalDamage(void*);
unsigned char HUDRadiationModel_lambda_96e7210c_operator_call(void*);

float HUDRadiationModel_lambda_caf07508_operator_call(Object* apArg1)
{
    float value6 = 0.0f;
    Object2* value3 = apArg1->hasInstantDamage;
    if (apArg1->hasInstantDamage->hasValue == 0)
    {
        Object2* value = apArg1->hasInstantDamage;
        apArg1->hasInstantDamage->AlignedBuffer = (apArg1->hasInstantDamage->Functor->IngestionDamageA_iSize != 0);
        value->hasValue = 1;
        value3 = value;
    }
    if (value3->AlignedBuffer != 0)
    {
        Object4* value5 = apArg1->instantDamageValue;
        if (apArg1->instantDamageValue->m4 == 0)
        {
            Object4* value4 = apArg1->instantDamageValue;
            value4->m0 = HUDRadiationModel_CalculateIngestionDamage(apArg1->instantDamageValue->m8, value3);
            if (value4->m4 == 0)
            {
                value4->m4 = 1;
            }
            value5 = value4;
        }
        value6 = value5->m0;
    }
    Object5* value8 = apArg1->showEnvironmentalDamage;
    if (apArg1->showEnvironmentalDamage->hasValue == 0)
    {
        Object5* value7 = apArg1->showEnvironmentalDamage;
        value7->AlignedBuffer = HUDRadiationModel_lambda_96e7210c_operator_call(apArg1->showEnvironmentalDamage->Functor);
        if (value7->hasValue == 0)
        {
            value7->hasValue = 1;
        }
        value8 = value7;
    }
    float value11 = value6;
    void* value12 = value8;
    if (value8->AlignedBuffer != 0)
    {
        Object6* value10 = apArg1->environmentalDamage;
        if (apArg1->environmentalDamage->m4 == 0)
        {
            Object6* value9 = apArg1->environmentalDamage;
            value9->m0 = HUDRadiationModel_CalculateEnvironmentalDamage(apArg1->environmentalDamage->m8);
            if (value9->m4 == 0)
            {
                value9->m4 = 1;
            }
            value10 = value9;
        }
        value11 = value6 + value10->m0;
        value12 = value10;
    }
    return value11;
}
}   // namespace ns_HUDRadiationModel_lambda_caf07508_operator_call

// @f4 0x140aab7c0  game/interface/hud/HUDRadiationModel.cpp:263
namespace ns_HUDRadiationModel_lambda_dccd9040_operator_call {
extern "C" float PlayerRadiationDamageData_GetDamageAmount(void* self);

struct Cls {
    void* environmentalDamage;
};

struct PlayerRadiationDamageData {
    void* spEffect;
};

struct Cls_arg2_inner {
    uint8_t unk00[0x84];
    uint32_t flags;
};

extern "C" int HUDRadiationModel_lambda_dccd9040_operator_call(Cls* self, PlayerRadiationDamageData* arData, uint8_t* abRemove)
{
    float xmm0 = PlayerRadiationDamageData_GetDamageAmount(arData);
    Cls_arg2_inner* inner = static_cast<Cls_arg2_inner*>(arData->spEffect);
    uint32_t edx = inner->flags;
    edx >>= 0xf;
    uint8_t dl = static_cast<uint8_t>(~edx);
    int eax;
    if ((dl & 1) != 0 && xmm0 > 0.0f) {
        eax = 0;
    } else {
        eax = 1;
    }
    *abRemove = static_cast<uint8_t>(eax);
    if (static_cast<uint8_t>(eax) == 0) {
        float* rcx = static_cast<float*>(self->environmentalDamage);
        *rcx = *rcx + xmm0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDRadiationModel_lambda_dccd9040_operator_call

// @f4 0x140aab840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationModel_lambda_780b43f6_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationModel_lambda_780b43f6_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_780b43f6_operator_call

// @f4 0x140aab8c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationModel_lambda_e24a9382_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationModel_lambda_e24a9382_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_e24a9382_operator_call

// @f4 0x140aab940  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationModel_lambda_ed003c11_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x140aab9c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationModel_lambda_c45697cc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, layout::BSResource_Entry_NiTexture* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationModel_lambda_c45697cc_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiTexture* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_c45697cc_operator_call

// @f4 0x140aaba40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationModel_lambda_34350a85_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, layout::BSResource_Entry_BSShaderData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationModel_lambda_34350a85_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRadiationModel_lambda_34350a85_operator_call

// @f4 0x140aabad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_9407f8ff_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDRadiationModel_lambda_9407f8ff_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_9407f8ff_operator_call

// @f4 0x140aabb20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_9407f8ff_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRadiationModel_lambda_9407f8ff_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDRadiationModel_lambda_9407f8ff_helper_func_cdecl

// @f4 0x140aabba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_1ebc7521_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDRadiationModel_lambda_1ebc7521_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_1ebc7521_operator_call

// @f4 0x140aabbc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_1ebc7521_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRadiationModel_lambda_1ebc7521_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_1ebc7521_helper_func_cdecl

// @f4 0x140aabbf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_82d5110b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRadiationModel_lambda_82d5110b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDRadiationModel_lambda_82d5110b_operator_call

// @f4 0x140aabc40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_82d5110b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRadiationModel_lambda_82d5110b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDRadiationModel_lambda_82d5110b_helper_func_cdecl

// @f4 0x140aabca0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool HUDRadiationModel_lambda_845e3efa_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x140aabcc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_845e3efa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRadiationModel_lambda_845e3efa_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_845e3efa_helper_func_cdecl

// @f4 0x140aabcf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_a2ad89c6_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool HUDRadiationModel_lambda_a2ad89c6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_a2ad89c6_operator_call

// @f4 0x140aabd10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationModel_lambda_a2ad89c6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRadiationModel_lambda_a2ad89c6_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationModel_lambda_a2ad89c6_helper_func_cdecl

// @f4 0x140aabd60  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104 {
// src: PC_PDB_2019 0x140aabd60

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

template <class T>
struct ArrayQuickSortFunctor {
	int operator()(const T& arLeft, const T& arRight) const
	{
		if (arRight >= arLeft)
			return 0;
		return 1;
	}
};

namespace BSTArrayInternal {
	inline void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize)
	{
		memcpy(apTemp, apFirst, aiSize);
		memcpy(apFirst, apSecond, aiSize);
		memcpy(apSecond, apTemp, aiSize);
	}
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int iright = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < iright) {
		while (uiLow < iright && arFunctor(arArray[iright], kPivot) > 0)
			--iright;
		while (uiLow < iright && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < iright) {
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[iright], &kTemp, sizeof(T));
		}
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[iright], &kTemp, sizeof(T));
	return iright;
}

template unsigned int ArrayPartitionRecursive<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104> >(BSTArray<float, BSTSmallArrayHeapAllocator<104> >&, const ArrayQuickSortFunctor<float>&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104

// @f4 0x140aabf00  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104 {
class SortCompareA;

// src: reasoned name. A sorted array whose 32-bit count is at +0x70.
struct BSTArray_float_BSTSmallArrayHeapAllocator_104 {
    char unk00[0x70];
    uint32_t iSize;  // 70
};

uint32_t ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104(BSTArray_float_BSTSmallArrayHeapAllocator_104* array, SortCompareA* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(BSTArray_float_BSTSmallArrayHeapAllocator_104* arArray, SortCompareA* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivotPosition = ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivotPosition > 0) {
            ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
        }
        if (pivotPosition >= arArray->iSize - 1) {
            break;
        }
        aiLowIndex = pivotPosition + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104

// @f4 0x140aabf90  bscore/BSTOptional.h:106
namespace ns_ConditionalClearValue_BSTValueEventSource_CurrentRadsDisplayMagnitude {
struct BSTValueEventSource_CurrentRadsDisplayMagnitude {
    char pad0[0xc];
    bool OptionalValue_hasValue;              // 0xc
    BSSpinLock DataLock;        // 0x10
};

extern "C" {
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void BSTValueEventSource_CurrentRadsDisplayMagnitude_ClearValue(BSTValueEventSource_CurrentRadsDisplayMagnitude* owner);
}

// ConditionalClearValue_BSTValueEventSource_CurrentRadsDisplayMagnitude: real name unknown.
bool ConditionalClearValue_BSTValueEventSource_CurrentRadsDisplayMagnitude(BSTValueEventSource_CurrentRadsDisplayMagnitude* arContainer, uint32_t aeCondition)
{
    bool release;
    if (!aeCondition) {
        release = true;
    } else {
        BSSpinLock* lock = &arContainer->DataLock;
        BSSpinLock_Lock(lock, 0);
        release = arContainer->OptionalValue_hasValue;
        if (lock) {
            lock->Unlock();
        }
    }
    if (release) {
        BSTValueEventSource_CurrentRadsDisplayMagnitude_ClearValue(arContainer);
        return true;
    }
    return false;
}
}   // namespace ns_ConditionalClearValue_BSTValueEventSource_CurrentRadsDisplayMagnitude

// @f4 0x140aac160  bscore/BSTOptional.h:48
namespace ns_ConditionalSetValue_BSTValueEventSource_CurrentRadiationSourceCount {
void BSTValueEventSource_CurrentRadiationSourceCount_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_CurrentRadiationSourceCount_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab0930 and succeeds; other modes go to 0x140ab0b00.
bool ConditionalSetValue_BSTValueEventSource_CurrentRadiationSourceCount(void* arContainer, void* arValue, uint32_t aeCondition)
{
    if (aeCondition == SET_VALUE) {
        BSTValueEventSource_CurrentRadiationSourceCount_SetValue(arContainer, arValue, aeCondition);
        return true;
    }
    return BSTValueEventSource_CurrentRadiationSourceCount_SetValueIfDifferent(arContainer, arValue, aeCondition);
}
}   // namespace ns_ConditionalSetValue_BSTValueEventSource_CurrentRadiationSourceCount

// @f4 0x140aac180  bscore/BSTOptional.h:48
namespace ns_ConditionalSetValue_BSTValueEventSource_CurrentRadsDisplayMagnitude {
void BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab09b0 and succeeds; other modes go to 0x140ab0bb0.
bool ConditionalSetValue_BSTValueEventSource_CurrentRadsDisplayMagnitude(void* arContainer, void* arValue, uint32_t aeCondition)
{
    if (aeCondition == SET_VALUE) {
        BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValue(arContainer, arValue, aeCondition);
        return true;
    }
    return BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValueIfDifferent(arContainer, arValue, aeCondition);
}
}   // namespace ns_ConditionalSetValue_BSTValueEventSource_CurrentRadsDisplayMagnitude

// @f4 0x140aac1a0  bscore/BSTOptional.h:48
namespace ns_ConditionalSetValue_BSTValueEventSource_CurrentRadsPercentOfLethal {
void BSTValueEventSource_CurrentRadsPercentOfLethal_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_CurrentRadsPercentOfLethal_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab0a30 and succeeds; other modes go to 0x140ab0c60.
bool ConditionalSetValue_BSTValueEventSource_CurrentRadsPercentOfLethal(void* arContainer, void* arValue, uint32_t aeCondition)
{
    if (aeCondition == SET_VALUE) {
        BSTValueEventSource_CurrentRadsPercentOfLethal_SetValue(arContainer, arValue, aeCondition);
        return true;
    }
    return BSTValueEventSource_CurrentRadsPercentOfLethal_SetValueIfDifferent(arContainer, arValue, aeCondition);
}
}   // namespace ns_ConditionalSetValue_BSTValueEventSource_CurrentRadsPercentOfLethal

// @f4 0x140aac400  bscore/bstarrayalg.h:197
namespace ns_Find_CurrentRadiationSourceCount_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CurrentRadiationSourceCount_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount>*,BSTEventSink<CurrentRadiationSourceCount>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CurrentRadiationSourceCount_ArrayEqualFunctor

// @f4 0x140aac450  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CurrentRadiationSourceCount {
struct BSTArray_BSTEventSink_CurrentRadiationSourceCount__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_CurrentRadiationSourceCount(BSTArray_BSTEventSink_CurrentRadiationSourceCount__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aac4a0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_CurrentRadiationSourceCount_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_CurrentRadiationSourceCount_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> >*,BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_CurrentRadiationSourceCount_ArrayEqualFunctor

// @f4 0x140aac4f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aac540  bscore/bstarrayalg.h:197
uint32_t Find_PlayerRadiationDamageData_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_128(uint8_t* arr, const uint64_t* key, uint32_t start,
    const ArrayEqualFunctor<PlayerRadiationDamageData,PlayerRadiationDamageData>& arFunctor)
{
    uint32_t isize = *reinterpret_cast<uint32_t*>(arr + 136);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < isize && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x140aac5a0  bscore/bstarrayalg.h:220
namespace ns_Find_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_BSTArray {
struct BSTArray {
    uint32_t unk00;
    uint32_t unk04;
    void** unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t iSize;
};

uint32_t Find_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_BSTArray(BSTArray* arArray, layout::PlayerRadiationDamageData* arValue)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = arArray->iSize;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i) {
        void** storage = (arArray->unk00 & 0x80000000) ? (void**)&arArray->unk08 : arArray->unk08;
        if (storage[i] == arValue->spEffect.pPtr)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_BSTArray

// @f4 0x140aac600  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTSmallArrayHeapAllocator_104 {
// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x140aac600
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>, float>(const BSTArray<float, BSTSmallArrayHeapAllocator<104>>& arArray, const float& arKey, const ArrayQuickSortFunctor<float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTSmallArrayHeapAllocator_104

// @f4 0x140aac720  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_5cc831d3 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int HUDRadiationModel_lambda_5cc831d3_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_5cc831d3(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = HUDRadiationModel_lambda_5cc831d3_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5cc831d3

// @f4 0x140aac790  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_lambda_5cc831d3 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_5cc831d3(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_5cc831d3();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_5cc831d3()
{
    unk18++;
    BSTArray_ForEach_lambda_5cc831d3(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_5cc831d3

// @f4 0x140aac7b0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_lambda_5cc831d3 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct ActiveEffectList {
    char unknown000[0x18];
    uint8_t ucIterating;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_5cc831d3(ActiveEffectList* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (ActiveEffectList* plist = Get()) {
        ++plist->ucIterating;
        BSTArray_ForEach_lambda_5cc831d3(plist, arFunc);
        --plist->ucIterating;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_5cc831d3

// @f4 0x140aac7f0  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
void* BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_CurrentRadiationSourceCount(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount, apArg1);
    }
}

// @f4 0x140aac820  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadiationSourceCount {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
void* BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadiationSourceCount(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aac850  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadiationSourceCount {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
void* BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadiationSourceCount(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadiationSourceCount

// @f4 0x140aac880  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadiationSourceCount {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
void* BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadiationSourceCount(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aac8b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CurrentRadiationSourceCount_ArrayEqualFunctor {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount>*, BSTEventSink<CurrentRadiationSourceCount>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadiationSourceCountEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadiationSourceCount* a, const BSTEventSinkCurrentRadiationSourceCount* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadiationSourceCountPtrArray& arArray, BSTEventSinkCurrentRadiationSourceCount*& arValue, BSTEventSinkCurrentRadiationSourceCountEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCurrentRadiationSourceCount**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CurrentRadiationSourceCount_ArrayEqualFunctor

// @f4 0x140aac910  bscore/bstarrayalg.h:310
// IsInArray<BSTEventSink<CurrentRadiationSourceCount>*>  // src: PDB 1.10.155
struct LocalA {
    void** pBuffer;
    unsigned long long pad;
    unsigned int iSize;
};

bool IsInArray_CurrentRadiationSourceCount(LocalA* arArray, void** arValue)
{
    unsigned int n = arArray->iSize;
    int idx = -1;
    unsigned int i = 0;
    for (; i < n && idx == -1; ++i) {
        if (arArray->pBuffer[i] == *arValue)
            idx = (int)i;
    }
    return idx != -1;
}

// @f4 0x140aac970  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_CurrentRadiationSourceCount_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount* a, const BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray& arArray, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*& arValue, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_CurrentRadiationSourceCount_ArrayEqualFunctor

// @f4 0x140aac9d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray& arArray, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aaca30  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_CurrentRadiationSourceCount {
// Creates the shared registry on first use, then forwards the item to its +0x10 member.
// src: reasoned name unknown; kept as the placeholder.

struct Registry {
    uint8_t unk00[0x10];
    uint8_t member10[8];
};

extern Registry* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;   // the registry
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount[];            // its storage
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

Registry* BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(void* storage, void* source);
void BSTEventSource_CurrentRadiationSourceCount_Notify(void* member, void* item);

void BSTGlobalEvent_Notify_CurrentRadiationSourceCount(void* arEvent)
{
    Registry* registry = BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
    if (!registry) {
        registry = BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = registry;
    }
    BSTEventSource_CurrentRadiationSourceCount_Notify(registry->member10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_CurrentRadiationSourceCount

// @f4 0x140aaca80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_CurrentRadsDisplayMagnitude {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude;
Owner* BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(Pool* pool, Part* part);
void BSTEventSource_CurrentRadsDisplayMagnitude_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_CurrentRadsDisplayMagnitude(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude)
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_CurrentRadsDisplayMagnitude_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_CurrentRadsDisplayMagnitude

// @f4 0x140aacad0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_CurrentRadsPercentOfLethal {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal;
Owner* BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(Pool* pool, Part* part);
void BSTEventSource_CurrentRadsPercentOfLethal_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_CurrentRadsPercentOfLethal(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal)
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_CurrentRadsPercentOfLethal_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_CurrentRadsPercentOfLethal

// @f4 0x140aacb20  bscore/bstarrayalg.inl:99
// Sorts the whole array with a_compare: partitions it once, then sorts the parts on either side of the pivot.

struct SortableArray
{
	uint32_t ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104(void* a_compare, uint32_t a_low, uint32_t a_high);
	void ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(void* a_compare, uint32_t a_low, uint32_t a_high);
	void QuickSort_BSTSmallArrayHeapAllocator_104(void* arFunctor);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint32_t iSize;   // 70
};

void SortableArray::QuickSort_BSTSmallArrayHeapAllocator_104(void* arFunctor)
{
	if (iSize > 1) {
		uint32_t high = iSize - 1;
		if (high) {
			uint32_t pivot = ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104(arFunctor, 0, high);
			if (pivot)
				ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(arFunctor, 0, pivot - 1);
			if (pivot < iSize - 1)
				ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(arFunctor, pivot + 1, high);
		}
	}
}

// @f4 0x140aacba0  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_float_BSTSmallArrayHeapAllocator_104 {
struct Tag {};
struct Functor
{
  uint8_t value; // +0x0
};

uint32_t ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104(uint32_t *array, uint64_t functor, uint32_t start, uint32_t end);
void ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(int64_t array, uint64_t functor, uint32_t start, uint32_t end);

void QuickSort_float_BSTSmallArrayHeapAllocator_104(int64_t arArray, Tag)
{
  Functor functor = {};
  uint32_t pivot;
  int last;

  if ((1 < *(uint32_t *)(arArray + 0x70)) && (last = *(uint32_t *)(arArray + 0x70) - 1, last != 0)) {
    pivot = ArrayPartitionRecursive_BSTSmallArrayHeapAllocator_104((uint32_t *)(arArray), (uint64_t)&functor, 0, (uint32_t)last);
    if (pivot != 0) {
      ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(arArray, (uint64_t)&functor, 0, pivot - 1);
    }
    if (pivot < *(int *)(arArray + 0x70) - 1U) {
      ArrayQuickSortRecursive_BSTSmallArrayHeapAllocator_104(arArray, (uint64_t)&functor, pivot + 1, (uint32_t)last);
    }
  }
  return;
}
}   // namespace ns_QuickSort_float_BSTSmallArrayHeapAllocator_104

// @f4 0x140aacd90  bscore/BSTArray.inl:43
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* BSTArray_float_BSTSmallArrayHeapAllocator_104_ctor(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_ctor

// @f4 0x140aacdc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_CurrentRadiationSourceCount {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_CurrentRadiationSourceCount(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aacde0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_CurrentRadiationSourceCount {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_CurrentRadiationSourceCount(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aace00  bscore/BSTArray.inl:43
namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_ctor(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_ctor

// @f4 0x140aad010  bscore/bstevent.h:126
namespace ns_BSTEventSource_CurrentRadiationSourceCount_ctor {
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
struct BSTEventSource_CurrentRadiationSourceCount {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_CurrentRadiationSourceCount();
};

// Starts unlocked with empty lists.
BSTEventSource_CurrentRadiationSourceCount::BSTEventSource_CurrentRadiationSourceCount() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_CurrentRadiationSourceCount_ctor

// @f4 0x140aad080  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_ctor {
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
struct BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount::BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_ctor

// @f4 0x140aad1f0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_float_26_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* BSTSmallArray_float_26_ctor(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTSmallArray_float_26_ctor

// @f4 0x140aad220  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_PlayerRadiationDamageData_16_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* BSTSmallArray_PlayerRadiationDamageData_16_ctor(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTSmallArray_PlayerRadiationDamageData_16_ctor

// @f4 0x140aad2a0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_ctor {
extern const void* const BSTValueEventSource_CurrentRadiationSourceCount_vftable[];

struct BSTValueEventSource_CurrentRadiationSourceCount
{
    const void* const* dispatch;
    uint32_t OptionalValue_AlignedBuffer;
    volatile bool hasValue;
    struct Counts { uint32_t OwningThread; uint32_t uiLockCount; };
    union { volatile Counts counts; volatile uint64_t countState; };

    BSTValueEventSource_CurrentRadiationSourceCount* BSTValueEventSource_CurrentRadiationSourceCount_ctor();
    void Initialize()
    {
        dispatch = BSTValueEventSource_CurrentRadiationSourceCount_vftable;
        hasValue = false;
        counts.OwningThread = 0;
        counts.uiLockCount = 0;
        // Read back the shared counters after resetting both halves.
        countState;
    }
};

struct EventSinks;
struct RadiationSourceRegistry { void* dispatch; void* owner; EventSinks* sinkStorage; };
struct RegistryStorage;
struct RegistryOwner { void* dispatch; void* state; void* sinkContext; };
extern RadiationSourceRegistry* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
extern RegistryStorage BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount;
extern RegistryOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

RadiationSourceRegistry* BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(RegistryStorage*, void*);
void BSTEventSource_RegisterSink_CurrentRadiationSourceCount(void*, BSTValueEventSource_CurrentRadiationSourceCount*);
void BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(BSTValueEventSource_CurrentRadiationSourceCount*);

BSTValueEventSource_CurrentRadiationSourceCount* BSTValueEventSource_CurrentRadiationSourceCount::BSTValueEventSource_CurrentRadiationSourceCount_ctor()
{
    Initialize();
    RadiationSourceRegistry* registry = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount,
            &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->sinkContext);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = registry;
    }
    BSTEventSource_RegisterSink_CurrentRadiationSourceCount(&registry->sinkStorage, this);
    BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(this);
    return this;
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_ctor

// @f4 0x140aad310  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_ctor {
// BSTValueEventSource<CurrentRadsDisplayMagnitude> constructor: registers the new source with its event manager.

// Value event for the displayed rads magnitude.  src: RTTI
struct CurrentRadsDisplayMagnitude {
    float magnitude;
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

// Source of a value event; listens for requests to resend its value.  src: RTTI
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    BSTValueState<T> OptionalValue;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(void* buffer, void* manager);
void BSTEventSource_RegisterSink_CurrentRadsDisplayMagnitude(void* source, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >* sink);
void BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(BSTValueEventSource<CurrentRadsDisplayMagnitude>* source);

template <>
BSTValueEventSource<CurrentRadsDisplayMagnitude>::BSTValueEventSource()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = holder;
    }
    BSTEventSource_RegisterSink_CurrentRadsDisplayMagnitude(holder->source, this);
    BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_ctor

// @f4 0x140aad620  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArrayNoDtor68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_float_BSTSmallArrayHeapAllocator_104_dtor(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_dtor

// @f4 0x140aad660  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_CurrentRadiationSourceCount {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_CurrentRadiationSourceCount();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::BSTArray_dtor_BSTEventSink_CurrentRadiationSourceCount()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aad6a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_CurrentRadiationSourceCount();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::BSTArray_dtor_BSTValueRequestEvent_CurrentRadiationSourceCount()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aad6e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_dtor {
struct ActiveEffect
{
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct BSTArrayBase
{
    uint32_t iSize;
};

struct Owner
{
    uint32_t flags;
    ActiveEffect** items;
    uint8_t unk10[0x78];
    BSTArrayBase subArray;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Owner* owner);
void BSTArrayBase_dtor(BSTArrayBase* array);

void BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_dtor(Owner* owner)
{
    const uint32_t flags = owner->flags;
    const uint32_t inlineStorage = flags >> 31;

    ActiveEffect** data = inlineStorage ? (ActiveEffect**)&owner->items : owner->items;
    if (data != 0)
    {
        uint32_t count = owner->subArray.iSize;
        ActiveEffect** slot = inlineStorage ? (ActiveEffect**)&owner->items : owner->items;
        for (uint32_t i = 0; i < count; ++i)
        {
            ActiveEffect* element = *slot;
            if (element != 0 && _InterlockedDecrement(&element->uiRefCount) == 0)
                element->unk00(1);
            ++slot;
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(owner);
        owner->subArray.iSize = 0;
    }
    BSTArrayBase_dtor(&owner->subArray);
}
}   // namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_dtor

// @f4 0x140aad8e0
namespace ns_BSTEventSource_CurrentRadiationSourceCount_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_CurrentRadiationSourceCount {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CurrentRadiationSourceCount_dtor(BSTEventSource_CurrentRadiationSourceCount* object) {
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
}   // namespace ns_BSTEventSource_CurrentRadiationSourceCount_dtor

// @f4 0x140aad980
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor(BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor

// @f4 0x140aada80
namespace ns_BSTSmallArray_float_26_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArrayNoDtor68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_float_26_dtor(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_float_26_dtor

// @f4 0x140aadaf0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_dtor {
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

// src: RTTI (CurrentRadiationSourceCount): the event; its value is 4 bytes.
struct CurrentRadiationSourceCount {
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CurrentRadiationSourceCount>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;  // where requests come from

void BSTEventSource_UnregisterSink_CurrentRadiationSourceCount(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(BSTValueEventSource<CurrentRadiationSourceCount>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount) {
        BSTEventSource_UnregisterSink_CurrentRadiationSourceCount(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CurrentRadiationSourceCount>'s destructor, written out as a free function).
void BSTValueEventSource_CurrentRadiationSourceCount_dtor(BSTValueEventSource<CurrentRadiationSourceCount>* source)
{
    source->BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_dtor

// @f4 0x140aadb80  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_dtor {
extern "C" void* BSTValueEventSource_CurrentRadsDisplayMagnitude_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
extern "C" void BSTEventSource_UnregisterSink_CurrentRadsDisplayMagnitude(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_vftable;
    }
};

struct BSTValueEventSource_CurrentRadsDisplayMagnitude : EventSink {
    uint8_t pad08[0x4];
    FlagWrap OptionalValue_hasValue;
    uint8_t padMid[0x3];
    BSSpinLock DataLock;

    ~BSTValueEventSource_CurrentRadsDisplayMagnitude();
};

// Unregisters and clears the UCurrentRadsDisplayMagnitude value event source under spin-lock.
// src: reasoned name
BSTValueEventSource_CurrentRadsDisplayMagnitude::~BSTValueEventSource_CurrentRadsDisplayMagnitude()
{
    vtbl = BSTValueEventSource_CurrentRadsDisplayMagnitude_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude) {
        BSTEventSource_UnregisterSink_CurrentRadsDisplayMagnitude(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude + 0x10, this);
    }
    {
        AutoSpinLock guard(&DataLock);
        if (OptionalValue_hasValue.val) OptionalValue_hasValue.val = 0;
        BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_dtor

// @f4 0x140aadc10  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_dtor {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is 4 bytes.
struct CurrentRadsPercentOfLethal {
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;  // where requests come from

void BSTEventSource_UnregisterSink_CurrentRadsPercentOfLethal(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent(BSTValueEventSource<CurrentRadsPercentOfLethal>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal) {
        BSTEventSource_UnregisterSink_CurrentRadsPercentOfLethal(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CurrentRadsPercentOfLethal>'s destructor, written out as a free function).
void BSTValueEventSource_CurrentRadsPercentOfLethal_dtor(BSTValueEventSource<CurrentRadsPercentOfLethal>* source)
{
    source->BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_dtor

// @f4 0x140aadca0
namespace ns_BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_dtor {
void BSTEventSource_CurrentRadiationSourceCount_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;

void BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_dtor(RegisteredObject* self)
{
    BSTEventSource_CurrentRadiationSourceCount_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_dtor

// @f4 0x140aadcd0
namespace ns_BSTGlobalEvent_EventSource_dtor_CurrentRadiationSourceCount {
void BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;

void BSTGlobalEvent_EventSource_dtor_CurrentRadiationSourceCount(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_CurrentRadiationSourceCount

// @f4 0x140aadef0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1b5d5656_operator_call {
class LazySource;

float HUDRadiationModel_CalculateIngestionDamage(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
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
LazyValue_f32_4_ptr8* BSTCachedCalculation_lambda_1b5d5656_operator_call(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRadiationModel_CalculateIngestionDamage(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_1b5d5656_operator_call

// @f4 0x140aadf30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1d8ce31a_operator_call {
template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& aValue)
    {
        if (bHasValue)
            Value = aValue;
        else
        {
            new (&Value) T(aValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct Lambda
{
    bool HUDRadiationModel_lambda_96e7210c_operator_call() const;
    char pad00[8];
};

template <class F>
struct BSTCachedCalculation_Bool
{
    BSTOptional<bool> Cache;    // 0x00
    char pad02[6];
    F Calculation;              // 0x08

    bool& operator()()
    {
        if (!Cache.bHasValue)
        {
            bool value = Calculation.HUDRadiationModel_lambda_96e7210c_operator_call();
            Cache = value;
        }
        return Cache.Value;
    }
};

struct HUDRadiationModel
{
    char pad000[0x180];
    unsigned int EnvironmentalDamageA_iSize;      // 0x180
};

struct LocalLambda
{
    BSTCachedCalculation_Bool<Lambda>* showEnvironmentalDamage;   // 0x08
    HUDRadiationModel* __this;                              // 0x10

    unsigned int operator()() const { return (*showEnvironmentalDamage)() ? __this->EnvironmentalDamageA_iSize : 0; }
};

struct LocalBSTCachedCalculation
{
    BSTOptional<unsigned int> Cache;    // 0x00
    LocalLambda Functor;       // 0x08

    unsigned int& BSTCachedCalculation_lambda_1d8ce31a_operator_call();
};

// src: PC_PDB_2019 0x140aadf30 (BSTCachedCalculation<lambda>::operator())
unsigned int& LocalBSTCachedCalculation::BSTCachedCalculation_lambda_1d8ce31a_operator_call()
{
    if (!Cache.bHasValue)
    {
        unsigned int value = Functor();
        Cache = value;
    }
    return Cache.Value;
}
}   // namespace ns_BSTCachedCalculation_lambda_1d8ce31a_operator_call

// @f4 0x140aadfa0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_30cf0868_operator_call {
// src: reasoned
struct PipboyManager { bool QPipboyActive() const; };
class Actor;
namespace PowerArmor { bool QActorInPowerArmor(const Actor& a); }
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern Actor* pPlayer;
struct Cached {
    bool AlignedBuffer;
    bool hasValue;
};
bool& BSTCachedCalculation_lambda_30cf0868_operator_call(Cached* self)
{
    if (!self->hasValue) {
        bool result;
        if (BSTSingletonSDMBase_pinstanceS_PipboyManager->QPipboyActive() && !PowerArmor::QActorInPowerArmor(*pPlayer))
            result = true;
        else
            result = false;
        self->AlignedBuffer = result;
        if (!self->hasValue)
            self->hasValue = true;
    }
    return self->AlignedBuffer;
}
}   // namespace ns_BSTCachedCalculation_lambda_30cf0868_operator_call

// @f4 0x140aae000  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_39c2a02e_operator_call {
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

    CachedByte* BSTCachedCalculation_lambda_39c2a02e_operator_call();
};

uint8_t HUDRadiationModel_lambda_39c2a02e_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_39c2a02e_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = HUDRadiationModel_lambda_39c2a02e_operator_call(&source);
        if (!hasValue)
            hasValue = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_39c2a02e_operator_call

// @f4 0x140aae040  bscore/bstcachedcalculation.h:54
struct CachedFloat
{
    float value;        // 0x00
    bool valid;         // 0x04
};

float nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal(CachedFloat* self);

CachedFloat* BSTCachedCalculation_lambda_521f8196_operator_call(CachedFloat* self)
{
    if (!self->valid)
    {
        self->value = nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal(self);
        if (!self->valid)
            self->valid = true;
    }
    return self;
}

// @f4 0x140aae080  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_67d953aa_operator_call {
class LazySource;

float HUDRadiationModel_CalculateEnvironmentalDamage(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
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
LazyValue_f32_4_ptr8* BSTCachedCalculation_lambda_67d953aa_operator_call(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRadiationModel_CalculateEnvironmentalDamage(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_67d953aa_operator_call

// @f4 0x140aae0c0  bscore/bstcachedcalculation.h:54
// _lambda_96e7210c7f41e1c5837e7c8a343bafaa_: computes the value (its type has no name in C++).
struct Calculation96e7210c7f41e1c5837e7c8a343bafaa {
    void* owner;  // the captured object

    // _lambda_96e7210c7f41e1c5837e7c8a343bafaa_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDRadiationModel_lambda_96e7210c_operator_call();
};

// BSTCachedCalculation<_lambda_96e7210c7f41e1c5837e7c8a343bafaa_>: a value computed on first use.
struct CachedCalculation96e7210c7f41e1c5837e7c8a343bafaa {
    bool AlignedBuffer;
    bool hasValue;
    Calculation96e7210c7f41e1c5837e7c8a343bafaa Functor_hasEnvironmentalRadiation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_96e7210c_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculation96e7210c7f41e1c5837e7c8a343bafaa::BSTCachedCalculation_lambda_96e7210c_operator_call()
{
    if (!hasValue) {
        AlignedBuffer = Functor_hasEnvironmentalRadiation.HUDRadiationModel_lambda_96e7210c_operator_call();
        if (!hasValue) {
            hasValue = true;
        }
    }
    return AlignedBuffer;
}

// @f4 0x140aae120  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a6bc90c3_operator_call {
class LazySource;

float HUDRadiationModel_lambda_caf07508_operator_call(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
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
LazyValue_f32_4_ptr8* BSTCachedCalculation_lambda_a6bc90c3_operator_call(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRadiationModel_lambda_caf07508_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_a6bc90c3_operator_call

// @f4 0x140aae190
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_104 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_104(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_104

// @f4 0x140aae1e0
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_128 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_128(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_128(uint32_t flags)
{
    vftable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_128

// @f4 0x140aae230
namespace ns_BSTEventSink_scalar_deleting_dtor_CurrentRadiationSourceCount {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_CurrentRadiationSourceCount(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_CurrentRadiationSourceCount_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_CurrentRadiationSourceCount

// @f4 0x140aae280
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_CurrentRadsDisplayMagnitude(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140aae2d0
namespace ns_BSTEventSink_scalar_deleting_dtor_CurrentRadsPercentOfLethal {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_CurrentRadsPercentOfLethal(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_CurrentRadsPercentOfLethal

// @f4 0x140aae320
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_CurrentRadiationSourceCount_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_CurrentRadiationSourceCount_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_CurrentRadiationSourceCount_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_scalar_deleting_dtor

// @f4 0x140aae380
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_CurrentRadsDisplayMagnitude_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_CurrentRadsDisplayMagnitude_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_CurrentRadsDisplayMagnitude_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_scalar_deleting_dtor

// @f4 0x140aae3e0
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_CurrentRadsPercentOfLethal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_CurrentRadsPercentOfLethal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_CurrentRadsPercentOfLethal_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_scalar_deleting_dtor

// @f4 0x140aae440
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadiationSourceCount {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_CurrentRadiationSourceCount_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCurrentRadiationSourceCount; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCurrentRadiationSourceCount(void* object, uint32_t flags) {
    BSTEventSource_CurrentRadiationSourceCount_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadiationSourceCount

// @f4 0x140aae4b0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_CurrentRadiationSourceCount {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadiationSourceCount; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadiationSourceCount(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aae520
namespace ns_HUDRadiationModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDRadiationModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRadiationModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDRadiationModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDRadiationModel_scalar_deleting_dtor

// @f4 0x140aae580
namespace ns_PlayerRadiationDamageData_scalar_deleting_dtor {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    long uiRefCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct PlayerRadiationDamageData {
    ActiveEffect* spEffect;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
PlayerRadiationDamageData* PlayerRadiationDamageData_scalar_deleting_dtor(PlayerRadiationDamageData* holder, uint32_t flags)
{
    ActiveEffect* object = holder->spEffect;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_PlayerRadiationDamageData_scalar_deleting_dtor

// @f4 0x140aae5f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<0x68> allocator;  // 00
    BSTArrayBase base;                        // 70

    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_104_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_104_Add(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(&allocator);
    uint32_t iindex = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (iindex != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + iindex) uint32_t(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_Add

// @f4 0x140aae670  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_CurrentRadiationSourceCount {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_CurrentRadiationSourceCount(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aae6d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_CurrentRadiationSourceCount {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_CurrentRadiationSourceCount(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aae730  bscore/BSTArray.inl:584
namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Add(void* pThis, layout::PlayerRadiationDamageData* aValue) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t iindex = BSTArrayBase_AddUninitialized((char*)pThis + 0x88, &functor, cap, 8);
    if (iindex != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[iindex];
        if (slot) {
            *slot = aValue->spEffect.pPtr;
            void* obj = aValue->spEffect.pPtr;
            if (obj) {
                _InterlockedIncrement((long*)((char*)obj + 8));
            }
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Add

// @f4 0x140aae7c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_AddUninitialized {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x4-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_104_AddUninitialized(SmallArray68* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x4);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_AddUninitialized

// @f4 0x140aae800  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_CurrentRadiationSourceCount {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadiationSourceCountPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadiationSourceCount*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aae840  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aae880  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerRadiationDamageData {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_PlayerRadiationDamageData(SmallArray80* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerRadiationDamageData

// @f4 0x140aae8c0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Allocate {
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104 {
    char m_pad_0x0[0x8];
    void* pAllocator;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Allocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->pAllocator, auiSize, auiElemSize, 104); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Allocate

// @f4 0x140aae8d0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Allocate {
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128 {
    char m_pad_0x0[0x8];
    void* pAllocator;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Allocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->pAllocator, auiSize, auiElemSize, 128); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Allocate

// @f4 0x140aae8e0  bscore/BSTSmallArray.inl:36
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_104_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x68);
}

// @f4 0x140aae8f0  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_128_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_128_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x80);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_128_Allocate

// @f4 0x140aae900  bscore/bsstring.h:933
namespace ns_FixedLengthMemoryManagementPol_char_22_Allocate {
// src: reasoned name. Hands the value back and returns 0x16.
uint32_t FixedLengthMemoryManagementPol_char_22_Allocate(void* value, void* unused, void** arpArray)
{
    *arpArray = value;
    return 0x16;
}
}   // namespace ns_FixedLengthMemoryManagementPol_char_22_Allocate

// @f4 0x140aae910  bscore/bsstring.h:344
namespace ns_BSstrtod {
extern void (*imp_strtod)(void);

void BSstrtod(void)
{
    imp_strtod();
    return;
}
}   // namespace ns_BSstrtod

// @f4 0x140aaeac0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Optional
{
    Optional() : has(false) {}
    explicit Optional(float v) : value(v), has(true) {}
    float value;
    bool has;
};

struct Manager
{
    char pad0[0x10];
    char sub[1];   // 0x10
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

Manager* BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(void* a, void* b) throw();
void BSTEventSource_CurrentRadsPercentOfLethal_Notify(void* sub, Optional* opt) throw();

struct Owner
{
    void BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent() throw();

    char pad0[8];
    float value;                // 0x08
    bool hasValue;              // 0x0c
    char pad0d[3];
    BSSpinLock lock;            // 0x10
};

void Owner::BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent() throw()
{
    BSAutoLock guard(&lock);
    if (hasValue)
    {
        Optional opt(value);
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal)
            BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_CurrentRadsPercentOfLethal_Notify(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal->sub, &opt);
    }
    else
    {
        Optional opt;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal)
            BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_CurrentRadsPercentOfLethal_Notify(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal->sub, &opt);
    }
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent

// @f4 0x140aaeb90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_Clear {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_float_BSTSmallArrayHeapAllocator_104_Clear(SmallArray68* array, bool abFreeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_104_Clear

// @f4 0x140aaebd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_CurrentRadiationSourceCount {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aaec00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aaec30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Clear {
// src: PC_PDB_2019 0x140aaec30
// void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDRadiationModel.cpp): destroys the entries and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// The damage source an entry holds (reduced: reference count at +8).
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerRadiationDamageData, reduced)
struct PlayerRadiationDamageData
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spSource;   // 00
};

template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Clear

// @f4 0x140aaecd0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct BSTValueEventSource_CurrentRadiationSourceCount {
    void* vtable;            // 00
    char OptionalValue_AlignedBuffer[0x4];        // 08
    bool OptionalValue_hasValue;            // c
    char padd[0x3];     // d
    BSSpinLock DataLock;         // 10
};

void BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(BSTValueEventSource_CurrentRadiationSourceCount* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_CurrentRadiationSourceCount_ClearValue(BSTValueEventSource_CurrentRadiationSourceCount* source)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_hasValue = false;
    }
    BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_ClearValue

// @f4 0x140aaed30  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct BSTValueEventSource_CurrentRadsDisplayMagnitude {
    void* vtable;            // 00
    char OptionalValue_AlignedBuffer[0x4];        // 08
    bool OptionalValue_hasValue;            // c
    char padd[0x3];     // d
    BSSpinLock DataLock;         // 10
};

void BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(BSTValueEventSource_CurrentRadsDisplayMagnitude* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_CurrentRadsDisplayMagnitude_ClearValue(BSTValueEventSource_CurrentRadsDisplayMagnitude* source)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_hasValue = false;
    }
    BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_ClearValue

// @f4 0x140aaed90  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct BSTValueEventSource_CurrentRadsPercentOfLethal {
    void* vtable;            // 00
    char OptionalValue_AlignedBuffer[0x4];        // 08
    bool OptionalValue_hasValue;            // c
    char padd[0x3];     // d
    BSSpinLock DataLock;         // 10
};

void BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent(BSTValueEventSource_CurrentRadsPercentOfLethal* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_CurrentRadsPercentOfLethal_ClearValue(BSTValueEventSource_CurrentRadsPercentOfLethal* source)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_hasValue = false;
    }
    BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_ClearValue

// @f4 0x140aaee30  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104 {
    char unk00[0x8];
    ForwardTarget* pAllocator;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Deallocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104* owner)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(owner->pAllocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Deallocate

// @f4 0x140aaee40  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128 {
    char unk00[0x8];
    ForwardTarget* pAllocator;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Deallocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128* owner)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(owner->pAllocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Deallocate

// @f4 0x140aaee50  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_104_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_104_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_104_Deallocate

// @f4 0x140aaee60  bscore/bsstring.h:939
// mov qword ptr [rdx], 0. // src: reasoned name

void FixedLengthMemoryManagementPol_char_22_Deallocate(void* self, void* arpArray, void* a3, void* a4)
{
    *(unsigned long long*)((char*)arpArray + 0) = 0;
}

// @f4 0x140aaee70  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_CurrentRadiationSourceCount {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_CurrentRadiationSourceCount: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_CurrentRadiationSourceCount();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_CurrentRadiationSourceCount()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_CurrentRadiationSourceCount

// @f4 0x140aaee80  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_CurrentRadiationSourceCount {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_CurrentRadiationSourceCount: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_CurrentRadiationSourceCount();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_CurrentRadiationSourceCount()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aaee90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_float_BSTSmallArrayHeapAllocator_104_DestructItems()
{
}

// @f4 0x140aaeea0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTEventSink_CurrentRadiationSourceCount {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTEventSink_CurrentRadiationSourceCount()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aaeeb0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTValueRequestEvent_CurrentRadiationSourceCount()
{
}

// @f4 0x140aaeec0  bscore/BSTArray.inl:1452


struct InlineArr {
    uint32_t flags;
    uint32_t unk04;
    union {
        SmartPtr* ptr;
        uint8_t inlineBuf[8];
    };
};

void BSTArray_DestructItems_PlayerRadiationDamageData(InlineArr* self, uint32_t startIdx, uint32_t count) {
    SmartPtr* base = (self->flags & 0x80000000u) ? (SmartPtr*)self->inlineBuf : self->ptr;
    SmartPtr* ploc = base + startIdx;
    if (count) {
        uint64_t n = count;
        do {
            ploc->~SmartPtr();
            ++ploc;
        } while (--n);
    }
}

// @f4 0x140aaefb0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CurrentRadiationSourceCount {
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceCurrentRadiationSourceCount* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount_global->~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CurrentRadiationSourceCount

// @f4 0x140aaefe0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CurrentRadiationSourceCount {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aaf010  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CurrentRadiationSourceCount {
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceCurrentRadiationSourceCount* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>
struct BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount->~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CurrentRadiationSourceCount

// @f4 0x140aaf040  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CurrentRadiationSourceCount {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aaf070  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_CurrentRadiationSourceCount {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCurrentRadiationSourceCount*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140aaf0a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140aaf0d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerRadiationDamageData {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x8-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems_PlayerRadiationDamageData(SmallArray80* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    array->MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 0x8);
}
}   // namespace ns_BSTArray_MoveItems_PlayerRadiationDamageData

// @f4 0x140aaf110  bscore/bstevent.h:207
namespace ns_BSTEventSource_CurrentRadiationSourceCount_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class CurrentRadiationSourceCount;
class BSTEventSource_CurrentRadiationSourceCount;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const CurrentRadiationSourceCount* event, BSTEventSource_CurrentRadiationSourceCount* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_CurrentRadiationSourceCount {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_CurrentRadiationSourceCount_Notify(const CurrentRadiationSourceCount* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_CurrentRadiationSourceCount::BSTEventSource_CurrentRadiationSourceCount_Notify(const CurrentRadiationSourceCount* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CurrentRadiationSourceCount_Notify

// @f4 0x140aaf410  bscore/bstevent.h:207
namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class CurrentRadsDisplayMagnitude;
class BSTEventSource_CurrentRadsDisplayMagnitude;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const CurrentRadsDisplayMagnitude* event, BSTEventSource_CurrentRadsDisplayMagnitude* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_CurrentRadsDisplayMagnitude {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_CurrentRadsDisplayMagnitude_Notify(const CurrentRadsDisplayMagnitude* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_CurrentRadsDisplayMagnitude::BSTEventSource_CurrentRadsDisplayMagnitude_Notify(const CurrentRadsDisplayMagnitude* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_Notify

// @f4 0x140aaf710  bscore/bstevent.h:207
namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class CurrentRadsPercentOfLethal;
class BSTEventSource_CurrentRadsPercentOfLethal;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const CurrentRadsPercentOfLethal* event, BSTEventSource_CurrentRadsPercentOfLethal* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_CurrentRadsPercentOfLethal {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_CurrentRadsPercentOfLethal_Notify(const CurrentRadsPercentOfLethal* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_CurrentRadsPercentOfLethal::BSTEventSource_CurrentRadsPercentOfLethal_Notify(const CurrentRadsPercentOfLethal* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_Notify

// @f4 0x140aafab0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_ProcessEvent {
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

// (This handler belongs to BSTValueEventSource<CurrentRadsDisplayMagnitude>, whose value is one float; it is written on float itself
// because the RTTI event type is declared elsewhere in this unit with a word-sized stand-in.)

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

// src: RTTI (slot 1 of BSTValueEventSource<CurrentRadsDisplayMagnitude>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_CurrentRadsDisplayMagnitude_ProcessEvent(PackedValueSourceFields<float>* source, const BSTValueRequestEvent<float>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<float>* requester = static_cast<ValueEventReceiver<float>*>(arEvent->requester);
    if (source->present) {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(source->value), 0);
    } else {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_ProcessEvent

// @f4 0x140aafb50  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_ProcessEvent {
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

// (This handler belongs to BSTValueEventSource<CurrentRadsPercentOfLethal>, whose value is one float; it is written on float itself
// because the RTTI event type is declared elsewhere in this unit with a word-sized stand-in.)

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

// src: RTTI (slot 1 of BSTValueEventSource<CurrentRadsPercentOfLethal>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_CurrentRadsPercentOfLethal_ProcessEvent(PackedValueSourceFields<float>* source, const BSTValueRequestEvent<float>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<float>* requester = static_cast<ValueEventReceiver<float>*>(arEvent->requester);
    if (source->present) {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(source->value), 0);
    } else {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_ProcessEvent

// @f4 0x140aafbf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ProcessEvent {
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

struct CurrentRadiationSourceCount;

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

extern BSTGlobalEvent::EventSource<CurrentRadiationSourceCount >* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CurrentRadiationSourceCount >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ProcessEvent

// @f4 0x140aafc30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CurrentRadiationSourceCount {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct CurrentRadiationSourceCount;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CurrentRadiationSourceCount

// @f4 0x140aafcf0  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_QHasValue {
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

// src: reasoned name. An object with a flag at +0xc guarded by the lock at +0x10.
struct BSTValueEventSource_CurrentRadsDisplayMagnitude {
    char unk00[0xc];
    bool OptionalValue_hasValue;            // c
    char pad[0x3];
    BSSpinLock DataLock;      // 10
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_CurrentRadsDisplayMagnitude_QHasValue(BSTValueEventSource_CurrentRadsDisplayMagnitude* object)
{
    BSAutoSpinLock locker(&object->DataLock);
    return object->OptionalValue_hasValue;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_QHasValue

// @f4 0x140aafe10  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104 {
    void* unk00;        // 00
    BlockStore* pAllocator;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x68-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Reallocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->pAllocator, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x68);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_Reallocate

// @f4 0x140aafe40  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128 {
    void* unk00;        // 00
    BlockStore* pAllocator;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x80-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Reallocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->pAllocator, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x80);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_Reallocate

// @f4 0x140aafe70  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_104_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x68-byte elements.
void BSTSmallArrayHeapAllocator_104_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x68);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_104_Reallocate

// @f4 0x140aafea0  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_128_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x80-byte elements.
void BSTSmallArrayHeapAllocator_128_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x80);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_128_Reallocate

// @f4 0x140aafed0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_CurrentRadiationSourceCount {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_RegisterSink_CurrentRadiationSourceCount

// @f4 0x140ab0080  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_CurrentRadsDisplayMagnitude {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_CurrentRadsDisplayMagnitude(BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	uint32_t count = lists->mLock.lockCount;
	if (count - 1 == 0)
	{
		lists->mLock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->mLock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_RegisterSink_CurrentRadsDisplayMagnitude

// @f4 0x140ab0230  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_CurrentRadsPercentOfLethal {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_CurrentRadsPercentOfLethal(BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	uint32_t count = lists->mLock.lockCount;
	if (count - 1 == 0)
	{
		lists->mLock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->mLock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_RegisterSink_CurrentRadsPercentOfLethal

// @f4 0x140ab03e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Remove {
struct ActiveEffect {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct Arr {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        ActiveEffect** ptr;
        ActiveEffect* inlineBuf[16];
    } data;
    BSTArrayBase base;

    ActiveEffect** GetData() {
        return (capacityAndFlags >> 31) ? data.inlineBuf : data.ptr;
    }
};

// src: PC_PDB_2019 0x140ab03e0
void BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Remove(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        if (arr->GetData()) {
            ActiveEffect** it = arr->GetData();
            if (size) {
                size_t i = size;
                do {
                    ActiveEffect* p = *it;
                    if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                        p->Destroy(1);
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    ActiveEffect** it = arr->GetData() + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            ActiveEffect* p = *it;
            if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->GetData(), aiIndex, aiIndex + aiHowMany, moveCount, sizeof(ActiveEffect*));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Remove

// @f4 0x140ab0510  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_PlayerRadiationDamageData {
struct Listener;
struct BSTArrayIterator_PlayerRadiationDamageData
{
    Listener** pCurrent;

    BSTArrayIterator_PlayerRadiationDamageData(Listener** value) : pCurrent(value) {}
    BSTArrayIterator_PlayerRadiationDamageData(const BSTArrayIterator_PlayerRadiationDamageData& other) : pCurrent(other.pCurrent) {}
};

struct ListenerArray
{
    uint32_t capacityAndFlags;
    union
    {
        Listener** allocated;
        Listener* inlineEntries[16];
    } storage;
    uint32_t count;

    Listener** Entries()
    {
        return (capacityAndFlags & 0x80000000) ? storage.inlineEntries : storage.allocated;
    }

    uint32_t IndexOf(BSTArrayIterator_PlayerRadiationDamageData position)
    {
        return static_cast<uint32_t>(position.pCurrent - Entries());
    }

    BSTArrayIterator_PlayerRadiationDamageData BSTArray_RemoveAt_PlayerRadiationDamageData(const BSTArrayIterator_PlayerRadiationDamageData& position);
};

void BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Remove(ListenerArray* array, uint32_t index, uint32_t count);

BSTArrayIterator_PlayerRadiationDamageData ListenerArray::BSTArray_RemoveAt_PlayerRadiationDamageData(const BSTArrayIterator_PlayerRadiationDamageData& aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_Remove(this, index, 1);
    if (!count)
        return BSTArrayIterator_PlayerRadiationDamageData(0);
    return BSTArrayIterator_PlayerRadiationDamageData(Entries() + index);
}
}   // namespace ns_BSTArray_RemoveAt_PlayerRadiationDamageData

// @f4 0x140ab05a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_CurrentRadiationSourceCount {
void BSTArray_RemoveFast_BSTEventSink_CurrentRadiationSourceCount(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_CurrentRadiationSourceCount

// @f4 0x140ab0600  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadiationSourceCount {
void BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadiationSourceCount(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x140ab0660  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_BSTArrayIterator {
// Removes the element an iterator points at from a small array without keeping the order, and answers the iterator to
// the same place (an empty iterator when the array became empty). The removal itself is the index overload.
// Names from the PDB (src: PDB 1.10.155): BSTArray::RemoveFast and GetIndex, BSTArrayIterator and its base with pCurrent,
// BSTSmallArrayHeapAllocator with its core fields and QBuffer, PlayerRadiationDamageData. The array, iterator and
// allocator are private stand-ins over include/ BSTArray.h until the BSTArray template arrives.


// src: PDB 1.10.155 (the iterator types declare their own copy constructors)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
};

// src: PDB 1.10.155 (members and QBuffer)
struct BSTSmallArrayHeapAllocatorCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void*         pExternal;
    };
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return Core.uiUsingInternalBuffer ? Core.InternalA : Core.pExternal; }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char                  BufferSpaceExtension[BufferSize + 8];
    };
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    uint32_t GetIndex(BSTArrayIterator<T> where) { return static_cast<uint32_t>(where.pCurrent - QBuffer()); }

    void BSTArray_RemoveFast_PlayerRadiationDamageData(uint32_t index, uint32_t count);   // RemoveFast (src: PDB 1.10.155)
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> where);
};

template <>
BSTArrayIterator<PlayerRadiationDamageData>
BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::RemoveFast(
    BSTArrayIterator<PlayerRadiationDamageData> aWhere)
{
    uint32_t index = GetIndex(aWhere);
    BSTArray_RemoveFast_PlayerRadiationDamageData(index, 1);
    if (size == 0)
        return BSTArrayIterator<PlayerRadiationDamageData>(0);
    return BSTArrayIterator<PlayerRadiationDamageData>(QBuffer() + index);
}
}   // namespace ns_BSTArray_RemoveFast_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_BSTArrayIterator

// @f4 0x140ab06f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_uint {
struct ActiveEffect {
    virtual ~ActiveEffect();
    volatile long refCount;
};

struct SmallArr {
    uint32_t capacity;
    uint32_t unk04;
    union {
        ActiveEffect** heap;
        ActiveEffect* local[16];
    };
    BSTArrayBase base;
};

void BSTArray_RemoveFast_PlayerRadiationDamageData(SmallArr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t rem = arr->base.size - aiIndex - aiHowMany;
    uint32_t moveCount = aiHowMany;
    if (rem < aiHowMany) {
        moveCount = rem;
    }
    ActiveEffect** d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
    ActiveEffect** it = d + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            ActiveEffect* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    delete p;
                }
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t src = arr->base.size - moveCount;
    ActiveEffect** d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
    arr->base.MoveItems(d2, aiIndex, src, moveCount, sizeof(ActiveEffect*));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerRadiationDamageData_BSTSmallArrayHeapAllocator_128_uint

// @f4 0x140ab07c0  bscore/bsstring.h:813
namespace ns_BSStringT_char_22_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_22_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140ab1220.
void BSStringT_char_22_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list arguments;
    va_start(arguments, apFormat);
    BSStringT_char_22_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, arguments);
}
}   // namespace ns_BSStringT_char_22_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x140ab07f0  bscore/bsstring.h:717
struct StaticString {
    char pMemberString[0x16];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x16;
        if (maxLen > 0x16) {
            maxLen = 0x16;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (pString) {
        if (src) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (src + slen > pString && pString + copyCap > src) {
                    memmove_s(pString, copyCap, src, slen);
                } else {
                    memcpy_s(pString, copyCap, src, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (maxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return slen != 0;
}

// @f4 0x140ab0930  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_SetValue {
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

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct BSTValueEventSource_CurrentRadiationSourceCount {
    char unk000[0x8];
    uint32_t OptionalValue_AlignedBuffer;  // 8
    bool OptionalValue_hasValue;  // C
    char unk00D[0x3];
    BSSpinLock DataLock;  // 10
};

void BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(BSTValueEventSource_CurrentRadiationSourceCount* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_CurrentRadiationSourceCount_SetValue(BSTValueEventSource_CurrentRadiationSourceCount* source, const uint32_t* arValue)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_AlignedBuffer = *arValue;
    } else {
        source->OptionalValue_AlignedBuffer = *arValue;
        source->OptionalValue_hasValue = true;
    }
    BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_SetValue

// @f4 0x140ab09b0  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValue {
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

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct BSTValueEventSource_CurrentRadsDisplayMagnitude {
    char unk000[0x8];
    uint32_t OptionalValue_AlignedBuffer;  // 8
    bool OptionalValue_hasValue;  // C
    char unk00D[0x3];
    BSSpinLock DataLock;  // 10
};

void BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(BSTValueEventSource_CurrentRadsDisplayMagnitude* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValue(BSTValueEventSource_CurrentRadsDisplayMagnitude* source, const uint32_t* arValue)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_AlignedBuffer = *arValue;
    } else {
        source->OptionalValue_AlignedBuffer = *arValue;
        source->OptionalValue_hasValue = true;
    }
    BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValue

// @f4 0x140ab0a30  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_SetValue {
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

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct BSTValueEventSource_CurrentRadsPercentOfLethal {
    char unk000[0x8];
    uint32_t OptionalValue_AlignedBuffer;  // 8
    bool OptionalValue_hasValue;  // C
    char unk00D[0x3];
    BSSpinLock DataLock;  // 10
};

void BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent(BSTValueEventSource_CurrentRadsPercentOfLethal* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_CurrentRadsPercentOfLethal_SetValue(BSTValueEventSource_CurrentRadsPercentOfLethal* source, const uint32_t* arValue)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_AlignedBuffer = *arValue;
    } else {
        source->OptionalValue_AlignedBuffer = *arValue;
        source->OptionalValue_hasValue = true;
    }
    BSTValueEventSource_CurrentRadsPercentOfLethal_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_SetValue

// @f4 0x140ab0d40  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_CurrentRadiationSourceCount {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadiationSourceCount(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_CurrentRadiationSourceCount(BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadiationSourceCount(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    uint32_t count = source->mLock.lockCount;
    if (count - 1 == 0)
    {
        source->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->mLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_CurrentRadiationSourceCount

// @f4 0x140ab0ee0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_CurrentRadsDisplayMagnitude {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_CurrentRadsDisplayMagnitude(BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    uint32_t count = source->mLock.lockCount;
    if (count - 1 == 0)
    {
        source->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->mLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_CurrentRadsDisplayMagnitude

// @f4 0x140ab1080  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_CurrentRadsPercentOfLethal {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadsPercentOfLethal(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_CurrentRadsPercentOfLethal(BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadsPercentOfLethal(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_UnregisterSink_CurrentRadsPercentOfLethal

// @f4 0x140ab1220  bscore/bsstring.h:779
namespace ns_BSStringT_char_22_FixedLengthMemoryManagementPol_VSPrintF {
struct BSStringT_char_22_FixedLengthMemoryManagementPol {
    uint64_t b000;
    uint64_t b008;
    uint32_t b010;
    uint8_t b014;
    uint8_t b015;
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    int BSStringT_char_22_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int BSStringT_char_22_FixedLengthMemoryManagementPol::BSStringT_char_22_FixedLengthMemoryManagementPol_VSPrintF(char* apFormat, va_list aList) {
    char pstring[4096];
    if (strlen(apFormat) > 4096) {
        apFormat[4095] = '\0';
    }
    int res = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    size_t len = strlen(pstring);
    size_t needed = len + 1;
    size_t curCap = sMaxLen;
    if (needed > curCap) {
        pString = reinterpret_cast<char*>(this);
        sMaxLen = 22;
        if (needed > 22) {
            needed = 22;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (pString) {
        uint16_t cap16 = sMaxLen;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (pstring + len > pString && pString + copyLen > pstring) {
                memmove_s(pString, copyLen, pstring, len);
            } else {
                memcpy_s(pString, copyLen, pstring, len);
            }
            pString[len] = '\0';
            sLen = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            sLen = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_22_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142a81090  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDRadiationModel {
extern float DEG_1_HUDRadiationModel;
extern float DEG_15_HUDRadiationModel;

// Derives one global setting from another at startup.
void init_DEG_15_HUDRadiationModel()
{
    DEG_15_HUDRadiationModel = DEG_1_HUDRadiationModel * 15.0f;
}
}   // namespace ns_init_DEG_15_HUDRadiationModel

// @f4 0x142a810b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDRadiationModel {
extern float DEG_TO_RAD_HUDRadiationModel;
extern float DEG_1_HUDRadiationModel;

void init_DEG_1_HUDRadiationModel()
{
    DEG_1_HUDRadiationModel = DEG_TO_RAD_HUDRadiationModel;
}
}   // namespace ns_init_DEG_1_HUDRadiationModel

// @f4 0x142a810d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDRadiationModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDRadiationModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDRadiationModel, 0);
}

// @f4 0x142a81140  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDRadiationModel {
extern float fHk2BSScaleSC_HUDRadiationModel;
extern float fBS2HkScaleSC_HUDRadiationModel;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HUDRadiationModel()
{
    fBS2HkScaleSC_HUDRadiationModel = 1.0f / fHk2BSScaleSC_HUDRadiationModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDRadiationModel

// @f4 0x142a81160  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDRadiationModel {
extern float DEG_15_HUDRadiationModel;
extern float fMaxAngleToConsiderForwardC_HUDRadiationModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDRadiationModel()
{
    fMaxAngleToConsiderForwardC_HUDRadiationModel = DEG_15_HUDRadiationModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDRadiationModel

// @f4 0x142a811f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDRadiationModel {
extern float DEG_1_HUDRadiationModel;
extern float fSmallAngleS_HUDRadiationModel;

void init_Movement_Constants_fSmallAngleS_HUDRadiationModel()
{
    fSmallAngleS_HUDRadiationModel = DEG_1_HUDRadiationModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDRadiationModel

// @f4 0x142a81210  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDRadiationModel {
extern float DEG_1_HUDRadiationModel;
extern float fSmallAngleSpeedS_HUDRadiationModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDRadiationModel()
{
    fSmallAngleSpeedS_HUDRadiationModel = DEG_1_HUDRadiationModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDRadiationModel

// @f4 0x142a813b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDRadiationModel {
extern float fBS2HkScaleSC_HUDRadiationModel;
extern float vBS2HkScaleSC_HUDRadiationModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDRadiationModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDRadiationModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HUDRadiationModel()
{
    vBS2HkScaleSC_HUDRadiationModel = fBS2HkScaleSC_HUDRadiationModel;
    vBS2HkScaleSC_m128_f32_1_HUDRadiationModel = fBS2HkScaleSC_HUDRadiationModel;
    vBS2HkScaleSC_m128_f32_2_HUDRadiationModel = fBS2HkScaleSC_HUDRadiationModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDRadiationModel

// @f4 0x142a813e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDRadiationModel {
extern float fHk2BSScaleSC_HUDRadiationModel;
extern float vHk2BSScaleSC_HUDRadiationModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDRadiationModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDRadiationModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HUDRadiationModel()
{
    vHk2BSScaleSC_HUDRadiationModel = fHk2BSScaleSC_HUDRadiationModel;
    vHk2BSScaleSC_m128_f32_1_HUDRadiationModel = fHk2BSScaleSC_HUDRadiationModel;
    vHk2BSScaleSC_m128_f32_2_HUDRadiationModel = fHk2BSScaleSC_HUDRadiationModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDRadiationModel

// @f4 0x142bcad40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRadiationModel {
extern ResourceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRadiationModel()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRadiationModel
