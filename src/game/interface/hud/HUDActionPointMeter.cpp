// Functions of game/interface/hud/HUDActionPointMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"

// @f4 0x140a03350
namespace ns_HUDActionPointMeter_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActionPointMeter_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActionPointMeter_lambda_3917b636_operator_call

// @f4 0x140a033a0
namespace ns_HUDActionPointMeter_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActionPointMeter_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDActionPointMeter_lambda_4b841932_operator_call

// @f4 0x140a03580
namespace ns_HUDActionPointMeter_dtor {
extern uint8_t BSTEventSink_MeleeAttackJustReleasedEvent_vftable[];
extern uint8_t BSTEventSink_ShowingWideSubtitleEvent_vftable[];
extern uint8_t BSTValueEventSink_ShowingWideSubtitleEvent_vftable[];
extern uint8_t HUDActionPointMeter_vftable_BSGFxDisplayObject[];
extern uint8_t HUDActionPointMeter_vftable_BSTEventSink[];
extern uint8_t HUDActionPointMeter_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
extern uint64_t BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern void HUDMeterBase_dtor(uint64_t);
extern void BSTEventSource_MeleeAttackJustReleasedEvent_UnregisterSink(uint64_t, uint64_t);
extern void BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern void BSGFxShaderFXTarget_dtor(uint64_t);

void HUDActionPointMeter_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(HUDActionPointMeter_vftable_BSGFxDisplayObject);
  argument1[10] = reinterpret_cast<uint64_t>(HUDActionPointMeter_vftable_BSTEventSink);
  argument1[0x81] = reinterpret_cast<uint64_t>(HUDActionPointMeter_vftable);
  if (BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent != 0) {
    BSTEventSource_MeleeAttackJustReleasedEvent_UnregisterSink((uint64_t)(BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent + 0x10), (uint64_t)(argument1 + 0x81));
  }
  BSGFxShaderFXTarget_dtor((uint64_t)(argument1 + 0x85));
  argument1[0x82] = reinterpret_cast<uint64_t>(BSTValueEventSink_ShowingWideSubtitleEvent_vftable);
  if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent != 0) {
    BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink((uint64_t)(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent + 0x10), (uint64_t)(argument1 + 0x82));
  }
  if (*(char *)((int64_t)argument1 + 0x419) != '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x419) = 0;
  }
  argument1[0x82] = reinterpret_cast<uint64_t>(BSTEventSink_ShowingWideSubtitleEvent_vftable);
  argument1[0x81] = reinterpret_cast<uint64_t>(BSTEventSink_MeleeAttackJustReleasedEvent_vftable);
  BSFixedString_dtor((uint64_t)(argument1 + 0x7e));
  BSFixedString_dtor((uint64_t)(argument1 + 0x7d));
  BSFixedString_dtor((uint64_t)(argument1 + 0x7c));
  BSGFxShaderFXTarget_dtor((uint64_t)(argument1 + 0x66));
  HUDMeterBase_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_HUDActionPointMeter_dtor

// @f4 0x140a03680
namespace ns_HUDActionPointMeter_UpdateDisplayObject {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class PlayerCharacter
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t uiEarlierValues[0x1E0];
    ActorValueInfo* pActionPoints;
};

extern PlayerCharacter* pPlayer_2;
extern float fLethalFatigue_uValue_str;

class HUDMeterBase
{
public:
    virtual ~HUDMeterBase();

protected:
    void SetBackgroundPercent(float afPercent);
};

class HUDMeter : public HUDMeterBase
{
protected:
    virtual void UpdateDisplayObject();
};

class HUDActorValueMeterBase : public HUDMeter
{
};

class HUDActionPointMeter : public HUDActorValueMeterBase
{
private:
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140a03680
// Shows the player's current action points as a percentage of the maximum.
void HUDActionPointMeter::UpdateDisplayObject()
{
    PlayerCharacter* pPlayer = pPlayer_2;
    const float fMaxActionPoints = fLethalFatigue_uValue_str;
    const ActorValueInfo& rActionPoints = *ActorValue::QInstance().pActionPoints;
    const float fFraction = pPlayer->kActorValueOwner.GetActorValue(rActionPoints) / fMaxActionPoints;
    const float fClamped = fFraction > 1.0f ? 1.0f : (fFraction >= 0.0f ? fFraction : 0.0f);
    SetBackgroundPercent(fClamped * 100.0f);
    HUDMeter::UpdateDisplayObject();
}
}   // namespace ns_HUDActionPointMeter_UpdateDisplayObject

// @f4 0x140a03710
namespace ns_HUDActionPointMeter_CanBeVisible {
// addr: 0x140a03710
// src: public symbol name, PC_PDB_2019 0x140a03710
// HUDActionPointMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class LocalHUDActionPointMeter
{
public:
    bool HUDActionPointMeter_CanBeVisible();

    char base[0x418];
    bool showingWideSubtitles;
    bool subtitlesActive;
    char pad[2];
    BSSpinLock dataLock;
};

bool HUDComponentBase_CanBeVisible(LocalHUDActionPointMeter* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(LocalHUDActionPointMeter* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->subtitlesActive)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool LocalHUDActionPointMeter::HUDActionPointMeter_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace ns_HUDActionPointMeter_CanBeVisible

// @f4 0x140a03900
namespace ns_HUDActionPointMeter_SetColor {
extern float real_3f800000;

class AnimationGraph;
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* channel, int32_t channels, float value);

struct FaceAnimation {
    void HUDActionPointMeter_SetColor();

    uint8_t unk00[0xf8];
    uint8_t eyes[0xb0];
    uint8_t brows[0xb0];
    uint8_t mouth[0xb0];
    void* jaw;
    uint8_t unk310[0x118];
    uint8_t phonemes[8];
};

// Resets every face channel to the default value.
void FaceAnimation::HUDActionPointMeter_SetColor() {
    float value = real_3f800000;
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(eyes, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(brows, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(mouth, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(phonemes, 5, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(jaw, 5, value);
}
}   // namespace ns_HUDActionPointMeter_SetColor

// @f4 0x140a03990
namespace ns_HUDActionPointMeter_GetValueInfo {
extern void* pPlayer_2;
void Actor_GetActionCostActorValue(void*);

void HUDActionPointMeter_GetValueInfo()
{
    Actor_GetActionCostActorValue(pPlayer_2);
}
}   // namespace ns_HUDActionPointMeter_GetValueInfo

// @f4 0x140a039b0
namespace ns_HUDActionPointMeter_CanPlaySoundEffects {
struct ActionPointMeter {
    char base[0x4d8];
    bool disabled;
};

struct HudMode;
extern HudMode* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern bool HUDComponentBase_CanBeVisible(ActionPointMeter*);
extern bool PowerArmorGeometry_GetPowerArmorShouldBeVisible(HudMode*);

bool HUDActionPointMeter_CanPlaySoundEffects(ActionPointMeter* meter)
{
    if (!meter->disabled && (HUDComponentBase_CanBeVisible(meter) || PowerArmorGeometry_GetPowerArmorShouldBeVisible(BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry)))
        return true;
    return false;
}
}   // namespace ns_HUDActionPointMeter_CanPlaySoundEffects

// @f4 0x140a039f0
namespace ns_HUDActionPointMeter_OnBeginFlashingMeter {
struct HUDActionPointMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool ShouldRefresh();

    char unknown[0x4d0];
    bool needsRefresh;

    void OnBeginFlashingMeter();
};

void HUDActorValueMeterBase_OnBeginFlashingMeter(HUDActionPointMeter* meter);

void HUDActionPointMeter::OnBeginFlashingMeter()
{
    HUDActorValueMeterBase_OnBeginFlashingMeter(this);
    if (ShouldRefresh()) {
        needsRefresh = true;
    }
}
}   // namespace ns_HUDActionPointMeter_OnBeginFlashingMeter

// @f4 0x140a03a20
namespace ns_HUDActionPointMeter_SetPercent {
struct ActionPointMeter;
struct ActionPointSource {
    void* owner;
    void* values;
};

extern ActionPointSource* BSTSingletonImplicit_ActorValue_QInstance(ActionPointMeter*);
extern float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* values);
extern void HUDMeter_SetPercent(ActionPointMeter*, bool);
extern const float real_42c80000;

void HUDActionPointMeter_SetPercent(ActionPointMeter* meter, bool forceVisible)
{
    bool visible = forceVisible || !(HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_ActorValue_QInstance(meter)->values) >= real_42c80000);
    HUDMeter_SetPercent(meter, visible);
}
}   // namespace ns_HUDActionPointMeter_SetPercent

// @f4 0x140a03a70
namespace ns_HUDActionPointMeter_ProcessEvent {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0xd0];
    bool flag;  // d0
};

// src: reasoned name. Clears the flag at +0xd0 and returns 0.
uint32_t HUDActionPointMeter_ProcessEvent(Record* record)
{
    record->flag = false;
    return 0;
}
}   // namespace ns_HUDActionPointMeter_ProcessEvent

// @f4 0x140a03a80
namespace ns_HUDActionPointMeter_lambda_19ec1712_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& HUDActionPointMeter_lambda_19ec1712_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::HUDActionPointMeter_lambda_19ec1712_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_HUDActionPointMeter_lambda_19ec1712_ctor

// @f4 0x140a03a90
namespace ns_HUDActionPointMeter_lambda_19ec1712_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActionPointMeter_lambda_19ec1712_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActionPointMeter_lambda_19ec1712_operator_call

// @f4 0x140a03b10
namespace ns_HUDActionPointMeter_lambda_6bd266e7_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActionPointMeter_lambda_6bd266e7_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActionPointMeter_lambda_6bd266e7_operator_call

// @f4 0x140a03ba0
namespace ns_HUDActionPointMeter_lambda_ed686e09_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActionPointMeter_lambda_ed686e09_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDActionPointMeter_lambda_ed686e09_operator_call

// @f4 0x140a03bf0
namespace ns_HUDActionPointMeter_lambda_ed686e09_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActionPointMeter_lambda_ed686e09_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDActionPointMeter_lambda_ed686e09_helper_func_cdecl

// @f4 0x140a03c70
namespace ns_HUDActionPointMeter_lambda_7fc5fe64_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDActionPointMeter_lambda_7fc5fe64_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDActionPointMeter_lambda_7fc5fe64_operator_call

// @f4 0x140a03c90
namespace ns_HUDActionPointMeter_lambda_7fc5fe64_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDActionPointMeter_lambda_7fc5fe64_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_HUDActionPointMeter_lambda_7fc5fe64_helper_func_cdecl

// @f4 0x140a03d80
namespace ns_Find_MeleeAttackJustReleasedEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_MeleeAttackJustReleasedEvent_ArrayEqualFunctor(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MeleeAttackJustReleasedEvent_ArrayEqualFunctor

// @f4 0x140a03dd0
namespace ns_Find_BSTEventSink_MeleeAttackJustReleasedEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_MeleeAttackJustReleasedEvent(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MeleeAttackJustReleasedEvent

// @f4 0x140a03e20
namespace ns_Find_BSTValueRequestEvent_ShowingWideSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_ShowingWideSubtitleEvent_ArrayEqualFunctor(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingWideSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a03e70
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a03ec0
namespace ns_Find_ShowingWideSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_ShowingWideSubtitleEvent_ArrayEqualFunctor(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingWideSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a03f10
namespace ns_Find_BSTEventSink_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_ShowingWideSubtitleEvent(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a03f60
namespace ns_BSTSingletonSDM_InitSDM_MeleeAttackJustReleasedEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_MeleeAttackJustReleasedEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent) {
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent, argument);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MeleeAttackJustReleasedEvent

// @f4 0x140a03f90
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent, argument);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a03fc0
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingWideSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingWideSubtitleEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent, argument);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingWideSubtitleEvent

// @f4 0x140a03ff0
namespace ns_BSTSingletonSDMBase_InitSDM_MeleeAttackJustReleasedEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_MeleeAttackJustReleasedEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent) {
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent, argument);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MeleeAttackJustReleasedEvent

// @f4 0x140a04020
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent, argument);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a04050
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingWideSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_ShowingWideSubtitleEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent, argument);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingWideSubtitleEvent

// @f4 0x140a04080
namespace ns_IsInArray_MeleeAttackJustReleasedEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_MeleeAttackJustReleasedEvent_ArrayEqualFunctor(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_MeleeAttackJustReleasedEvent_ArrayEqualFunctor

// @f4 0x140a040e0
namespace ns_IsInArray_BSTEventSink_MeleeAttackJustReleasedEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_MeleeAttackJustReleasedEvent(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_MeleeAttackJustReleasedEvent

// @f4 0x140a04140
namespace ns_IsInArray_BSTValueRequestEvent_ShowingWideSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_ShowingWideSubtitleEvent_ArrayEqualFunctor(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingWideSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a041a0
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a04200
namespace ns_IsInArray_ShowingWideSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ShowingWideSubtitleEvent_ArrayEqualFunctor(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ShowingWideSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a04260
namespace ns_IsInArray_BSTEventSink_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_ShowingWideSubtitleEvent(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a042c0
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// 0x140a042c0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingWideSubtitleEvent(void* self) {
    void* p = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = p;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify((char*)p + 0x10, self);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a04400
namespace ns_BSTArray_ctor_MeleeAttackJustReleasedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_MeleeAttackJustReleasedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_MeleeAttackJustReleasedEvent

// @f4 0x140a04420
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingWideSubtitleEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ShowingWideSubtitleEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a04440
namespace ns_BSTArray_ctor_BSTEventSink_ShowingWideSubtitleEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ShowingWideSubtitleEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a044a0
namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_ctor {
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
struct LockedLists140A044A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A044A0();
};

// Starts unlocked with empty lists.
LockedLists140A044A0::LockedLists140A044A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_ctor

// @f4 0x140a04510
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_ctor {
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
struct LockedLists140A04510 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A04510();
};

// Starts unlocked with empty lists.
LockedLists140A04510::LockedLists140A04510() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_ctor

// @f4 0x140a04580
namespace ns_BSTEventSource_ShowingWideSubtitleEvent_ctor {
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
struct LockedLists140A04580 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A04580();
};

// Starts unlocked with empty lists.
LockedLists140A04580::LockedLists140A04580() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingWideSubtitleEvent_ctor

// @f4 0x140a04740
namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_ctor {
// Value event for the wide subtitle display.  src: RTTI
class ShowingWideSubtitleEvent {
public:
    bool showing;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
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

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(void* buffer, void* manager);
void BSTEventSource_ShowingWideSubtitleEvent_RegisterSink(void* source, BSTEventSink<ShowingWideSubtitleEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify(void* source, BSTValueRequestEvent<ShowingWideSubtitleEvent>* event);

template <>
BSTValueEventSink<ShowingWideSubtitleEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = holder;
    }
    BSTEventSource_ShowingWideSubtitleEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingWideSubtitleEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_ctor

// @f4 0x140a04a40
namespace ns_BSTArray_dtor_MeleeAttackJustReleasedEvent {
struct BSTEventSinkMeleeAttackJustReleasedEvent;  // BSTEventSink<MeleeAttackJustReleasedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMeleeAttackJustReleasedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MeleeAttackJustReleasedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMeleeAttackJustReleasedEventPtrArray::BSTArray_dtor_MeleeAttackJustReleasedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MeleeAttackJustReleasedEvent

// @f4 0x140a04a80
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingWideSubtitleEvent {
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ShowingWideSubtitleEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_ShowingWideSubtitleEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a04ac0
namespace ns_BSTArray_dtor_BSTEventSink_ShowingWideSubtitleEvent {
struct BSTEventSinkShowingWideSubtitleEvent;  // BSTEventSink<ShowingWideSubtitleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ShowingWideSubtitleEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingWideSubtitleEventPtrArray::BSTArray_dtor_BSTEventSink_ShowingWideSubtitleEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a04b00
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_HUDModeType_BSTArrayHeapAllocator_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 8;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_dtor

// @f4 0x140a04bb0
namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_MeleeAttackJustReleasedEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_MeleeAttackJustReleasedEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_dtor

// @f4 0x140a04c50
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor

// @f4 0x140a04cf0
namespace ns_BSTEventSource_ShowingWideSubtitleEvent_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayCount* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount size;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            size.count = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayGroup
{
    void* vtable;
    OwnedArray first;
    OwnedArray second;
    OwnedArray third;
};

void BSTEventSource_ShowingWideSubtitleEvent_dtor(ArrayGroup* group)
{
    group->third.Destroy();
    group->second.Destroy();
    group->first.Destroy();
}
}   // namespace ns_BSTEventSource_ShowingWideSubtitleEvent_dtor

// @f4 0x140a04d90
namespace ns_BSTOptional_BSFixedStringCS_dtor {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void BSFixedStringCS_dtor(Object* object);

void BSTOptional_BSFixedStringCS_dtor(Object* object)
{
    if (object->unknown008 != 0)
    {
        BSFixedStringCS_dtor(object);
        object->unknown008 = 0;
    }
}
}   // namespace ns_BSTOptional_BSFixedStringCS_dtor

// @f4 0x140a04e40
namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_dtor {
// BSTValueEventSink<ShowingWideSubtitleEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingWideSubtitleEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingWideSubtitleEvent> and of its base BSTEventSink<ShowingWideSubtitleEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingWideSubtitleEvent_vftable[];
extern const void* const BSTEventSink_ShowingWideSubtitleEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
// BSTEventSource<ShowingWideSubtitleEvent>::UnregisterSink
void BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingWideSubtitleEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingWideSubtitleEvent(BSTValueEventSink_ShowingWideSubtitleEvent* sink)
{
    sink->vtable = BSTValueEventSink_ShowingWideSubtitleEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent) {
        BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingWideSubtitleEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_dtor

// @f4 0x140a04e90
namespace ns_BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_MeleeAttackJustReleasedEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_dtor()
{
    BSTEventSource_MeleeAttackJustReleasedEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_dtor

// @f4 0x140a04ec0
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingWideSubtitleEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_ShowingWideSubtitleEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_ShowingWideSubtitleEvent()
{
    BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingWideSubtitleEvent

// @f4 0x140a04ef0
namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ShowingWideSubtitleEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_dtor()
{
    BSTEventSource_ShowingWideSubtitleEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_dtor

// @f4 0x140a04f50
namespace ns_HUDActorValueMeterBase_dtor {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain {
    char unk0[0x330];  // 0
    char part330[8];    // 330
    char unk338[0xa8];  // 338
    char part3e0[8];    // 3e0
    char part3e8[8];    // 3e8
    char part3f0[8];    // 3f0
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void HUDMeterBase_dtor(MemberChain* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void HUDActorValueMeterBase_dtor(MemberChain* object)
{
    BSFixedString_dtor(object->part3f0);
    BSFixedString_dtor(object->part3e8);
    BSFixedString_dtor(object->part3e0);
    BSGFxShaderFXTarget_dtor(object->part330);
    HUDMeterBase_dtor(object);
}
}   // namespace ns_HUDActorValueMeterBase_dtor

// @f4 0x140a04fa0
namespace ns_HUDComponentBase_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);
void BSTArrayHeapAllocator_dtor(Object2*);
void BSFixedString_dtor(void*);
void BSGFxShaderFXTarget_dtor(Object*);

void HUDComponentBase_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->mc8;
    void* value7 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value6 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSGFxShaderFXTarget_dtor(apArg1);
}
}   // namespace ns_HUDComponentBase_dtor

// @f4 0x140a05030
namespace ns_HUDMeterBase_dtor {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

template <class T>
class BSTOptional {
public:
    ~BSTOptional()
    {
        if (engaged) {
            Get().~T();
            engaged = false;
        }
    }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    uint64_t storage;
    bool engaged;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint64_t unk08[21];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint64_t unk08[30];
};

class HUDMeterBase : public HUDComponentBase {
public:
    virtual ~HUDMeterBase();
    void HUDMeterBase_dtor();

    BSGFxShaderFXTarget DisplayText;
    BSGFxShaderFXTarget BarMC;
    BSGFxShaderFXTarget BracketMC;
    std::unique_ptr<BSGFxShaderFXTarget> OptionalBarMC;
    BSTOptional<BSFixedStringCS> CurrentLabelText;
};

// The body of HUDMeterBase::~HUDMeterBase(): members in reverse order, then the base.
void HUDMeterBase::HUDMeterBase_dtor()
{
    CurrentLabelText.~BSTOptional();
    OptionalBarMC.~unique_ptr();
    BracketMC.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    BarMC.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    DisplayText.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    HUDComponentBase::~HUDComponentBase();
}
}   // namespace ns_HUDMeterBase_dtor

// @f4 0x140a050c0
namespace ns_HUDModes_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void HUDModes_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 8;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_HUDModes_dtor

// @f4 0x140a05240
namespace ns_BSTEventSink_MeleeAttackJustReleasedEvent_scalar_deleting_dtor {
struct MeleeAttackJustReleasedEvent;
template <class Event> struct BSTEventSink { virtual ~BSTEventSink() {} };
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
BSTEventSink<MeleeAttackJustReleasedEvent>* BSTEventSink_MeleeAttackJustReleasedEvent_scalar_deleting_dtor(BSTEventSink<MeleeAttackJustReleasedEvent>* sink, unsigned int flags)
{
    sink->BSTEventSink<MeleeAttackJustReleasedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_MeleeAttackJustReleasedEvent_scalar_deleting_dtor

// @f4 0x140a05290
namespace ns_BSTEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingWideSubtitleEvent;

// src: RTTI (BSTEventSink<ShowingWideSubtitleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingWideSubtitleEvent>::BSTEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor

// @f4 0x140a052e0
namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingWideSubtitleEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;  // the event's value source

void BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent) {
        BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingWideSubtitleEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingWideSubtitleEvent>* BSTValueEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor(BSTValueEventSink<ShowingWideSubtitleEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_scalar_deleting_dtor

// @f4 0x140a05370
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_MeleeAttackJustReleasedEvent {
extern void* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_MeleeAttackJustReleasedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfMeleeAttackJustReleasedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfMeleeAttackJustReleasedEvent(void* object, uint32_t flags) {
    BSTEventSource_MeleeAttackJustReleasedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_MeleeAttackJustReleasedEvent

// @f4 0x140a053e0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingWideSubtitleEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingWideSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingWideSubtitleEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingWideSubtitleEvent

// @f4 0x140a05450
namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ShowingWideSubtitleEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingWideSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingWideSubtitleEvent(void* object, uint32_t flags) {
    BSTEventSource_ShowingWideSubtitleEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_scalar_deleting_dtor

// @f4 0x140a054c0
namespace ns_HUDActionPointMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDActionPointMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActionPointMeter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDActionPointMeter_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDActionPointMeter_scalar_deleting_dtor

// @f4 0x140a05520
namespace ns_HUDModeType_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* HUDModeType_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDModeType_scalar_deleting_dtor

// @f4 0x140a05580
namespace ns_BSTArray_Add_MeleeAttackJustReleasedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_MeleeAttackJustReleasedEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MeleeAttackJustReleasedEvent

// @f4 0x140a055e0
namespace ns_BSTArray_Add_ShowingWideSubtitleEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ShowingWideSubtitleEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ShowingWideSubtitleEvent

// @f4 0x140a05640
namespace ns_BSTArray_BSTEventSink_ShowingWideSubtitleEvent_BSTArrayHeapAllocator_Add {
// Vtable of the heap-allocator functor.  src: RTTI
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

namespace {

// Event shown when a wide subtitle appears.  src: PDB 1.10.155
struct ShowingWideSubtitleEvent;

// A sink for game events.  src: PDB 1.10.155
template <class Event>
struct BSTEventSink;

// Array of wide-subtitle event sinks with a heap allocator.  src: PDB 1.10.155
struct ShowingWideSubtitleSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Stored vtable pointer and owner of an allocator functor.
struct AllocatorFunctorStorage {
    const void* vftable;
    ShowingWideSubtitleSinkArray* allocator;
};

}  // namespace

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
uint32_t BSTArray_BSTEventSink_ShowingWideSubtitleEvent_BSTArrayHeapAllocator_Add(ShowingWideSubtitleSinkArray* this_, BSTEventSink<ShowingWideSubtitleEvent>** apValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (index != 0xFFFFFFFFu) {
        BSTEventSink<ShowingWideSubtitleEvent>** slot =
            reinterpret_cast<BSTEventSink<ShowingWideSubtitleEvent>**>(this_->data) + index;
        if (slot != nullptr)
            *slot = *apValue;
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingWideSubtitleEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a056a0
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add

// @f4 0x140a05700
namespace ns_BSTArray_AddUninitialized_MeleeAttackJustReleasedEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_MeleeAttackJustReleasedEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_MeleeAttackJustReleasedEvent

// @f4 0x140a05740
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingWideSubtitleEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a05780
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_ShowingWideSubtitleEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a057c0
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140a05800
namespace ns_BSTArray_Clear_MeleeAttackJustReleasedEvent {
struct BSTEventSinkMeleeAttackJustReleasedEvent;  // BSTEventSink<MeleeAttackJustReleasedEvent>

// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMeleeAttackJustReleasedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMeleeAttackJustReleasedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MeleeAttackJustReleasedEvent

// @f4 0x140a05830
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingWideSubtitleEvent {
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a05860
namespace ns_BSTArray_Clear_BSTEventSink_ShowingWideSubtitleEvent {
struct BSTEventSinkShowingWideSubtitleEvent;  // BSTEventSink<ShowingWideSubtitleEvent>

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingWideSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a05890
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_Clear {
struct FixedString
{
    const void* entry;
};

struct StringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSFixedString_dtor(FixedString* value);
void BSTArrayHeapAllocator_Deallocate(StringArray* array);

void BSTArray_HUDModeType_BSTArrayHeapAllocator_Clear(StringArray* array, bool releaseStorage)
{
    FixedString* current = array->entries;
    if (current)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(current);
                ++current;
            } while (--remaining);
        }

        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_Clear

// @f4 0x140a05900
namespace ns_BSTOptional_BSFixedStringCS_ClearValue {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedStringCS_dtor(NiAVObject* object);

void BSTOptional_BSFixedStringCS_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedStringCS_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_BSFixedStringCS_ClearValue

// @f4 0x140a05980
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_DestructItems {
void BSFixedString_dtor(void* element);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. One 0x8-byte element.
struct StringElement {
    char unk[0x8];
};

// src: reasoned name. An array of elements.
struct StringElementArray {
    StringElement* data;  // 00
};

// src: reasoned name (one instance of an array template). Destroys count elements from the index.
void BSTArray_HUDModeType_BSTArrayHeapAllocator_DestructItems(StringElementArray* array, uint32_t index, uint32_t count)
{
    StringElement* element = array->data + index;
    if (count) {
        uint64_t left = count;
        do {
            BSFixedString_dtor(element);
            ++element;
        } while (--left);
    }
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_DestructItems

// @f4 0x140a059c0
namespace ns_BSTOptional_BSFixedStringCS_DestructValue {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

void BSTOptional_BSFixedStringCS_DestructValue(void* param) {
    BSFixedStringCS_dtor(param);
    ((uint8_t*)param)[8] = 0;
}
}   // namespace ns_BSTOptional_BSFixedStringCS_DestructValue

// @f4 0x140a059e0
namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_HasValueAndValueIs {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingWideSubtitleEvent_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_HasValueAndValueIs

// @f4 0x140a05a60
namespace ns_BSTSingletonSDM_KillSDM_MeleeAttackJustReleasedEvent {
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
};

extern BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global) {
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global->~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MeleeAttackJustReleasedEvent

// @f4 0x140a05a90
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a05ac0
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingWideSubtitleEvent {
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingWideSubtitleEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingWideSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingWideSubtitleEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global->~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingWideSubtitleEvent

// @f4 0x140a05af0
namespace ns_BSTSingletonSDMBase_KillSDM_MeleeAttackJustReleasedEvent {
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
};

extern BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>
struct BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global) {
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global->~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MeleeAttackJustReleasedEvent

// @f4 0x140a05b20
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a05b50
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingWideSubtitleEvent {
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingWideSubtitleEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>
struct BSTGlobalEvent_EventSourceShowingWideSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingWideSubtitleEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global->~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingWideSubtitleEvent

// @f4 0x140a05b80
namespace ns_BSTArray_MoveItems_MeleeAttackJustReleasedEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_MeleeAttackJustReleasedEvent(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_MeleeAttackJustReleasedEvent

// @f4 0x140a05bb0
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_ShowingWideSubtitleEvent(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a05be0
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingWideSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_ShowingWideSubtitleEvent(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a05c10
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify {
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

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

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

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingWideSubtitleEvent_Notify

// @f4 0x140a05f20
namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_OnEventReceived {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingWideSubtitleEvent>, called from its ProcessEvent at 0x140a05fc0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingWideSubtitleEvent_OnEventReceived(ValueEventSinkFields<ShowingWideSubtitleEvent>* sink, const OptionalEventValue<ShowingWideSubtitleEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_OnEventReceived

// @f4 0x140a05fc0
namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_ProcessEvent {
void BSTValueEventSink_ShowingWideSubtitleEvent_OnEventReceived();

int BSTValueEventSink_ShowingWideSubtitleEvent_ProcessEvent()
{
    BSTValueEventSink_ShowingWideSubtitleEvent_OnEventReceived();
    return 0;
}
}   // namespace ns_BSTValueEventSink_ShowingWideSubtitleEvent_ProcessEvent

// @f4 0x140a05fd0
namespace ns_BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(target, source);
    if (BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent) {
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = nullptr;
    }
    return 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ProcessEvent

// @f4 0x140a06010
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingWideSubtitleEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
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
struct BSTValueRequestEvent;
struct ShowingWideSubtitleEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingWideSubtitleEvent

// @f4 0x140a06050
namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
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

struct ShowingWideSubtitleEvent;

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

extern BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ProcessEvent

// @f4 0x140a06220
namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_RegisterSink {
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

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_MeleeAttackJustReleasedEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_RegisterSink

// @f4 0x140a063d0
namespace ns_BSTEventSource_ShowingWideSubtitleEvent_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ShowingWideSubtitleEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowingWideSubtitleEvent_RegisterSink

// @f4 0x140a06580
namespace ns_HUDComponentBase_Reinitialize {
// Does nothing (an empty override or callback).
void HUDComponentBase_Reinitialize()
{
}
}   // namespace ns_HUDComponentBase_Reinitialize

// @f4 0x140a06590
namespace ns_BSTArray_RemoveFast_MeleeAttackJustReleasedEvent {
void BSTArray_RemoveFast_MeleeAttackJustReleasedEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_MeleeAttackJustReleasedEvent

// @f4 0x140a065f0
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ShowingWideSubtitleEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingWideSubtitleEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ShowingWideSubtitleEvent

// @f4 0x140a06650
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingWideSubtitleEvent {
void BSTArray_RemoveFast_BSTEventSink_ShowingWideSubtitleEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingWideSubtitleEvent

// @f4 0x140a066b0
namespace ns_HUDMeter_SetForceVisible {
// src: reasoned name. An object with a uint8_t field at +0x32c.
struct FieldHolder_u8_32c {
    char unk00[0x32c];
    uint8_t field;  // 32c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void HUDMeter_SetForceVisible(FieldHolder_u8_32c* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace ns_HUDMeter_SetForceVisible

// @f4 0x140a066c0
namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_MeleeAttackJustReleasedEvent(void* array, uint32_t index, uint32_t count);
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_MeleeAttackJustReleasedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_UnregisterSink

// @f4 0x140a06860
namespace ns_BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingWideSubtitleEvent(void* array, uint32_t index, uint32_t count);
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_ShowingWideSubtitleEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink

// @f4 0x142a77d40
namespace ns_init_DEG_15_HUDActionPointMeter {
extern float DEG_1_HUDActionPointMeter;
extern float real_41700000;
extern float DEG_15_HUDActionPointMeter;

void init_DEG_15_HUDActionPointMeter()
{
	DEG_15_HUDActionPointMeter = real_41700000 * DEG_1_HUDActionPointMeter;
}
}   // namespace ns_init_DEG_15_HUDActionPointMeter

// @f4 0x142a77d60
namespace ns_init_DEG_1_HUDActionPointMeter {
extern float DEG_TO_RAD_HUDActionPointMeter;
extern float DEG_1_HUDActionPointMeter;

void init_DEG_1_HUDActionPointMeter()
{
    DEG_1_HUDActionPointMeter = DEG_TO_RAD_HUDActionPointMeter;
}
}   // namespace ns_init_DEG_1_HUDActionPointMeter

// @f4 0x142a77d80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDActionPointMeter {
extern unsigned char EmptyIdentifierSC_HUDActionPointMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDActionPointMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDActionPointMeter, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDActionPointMeter

// @f4 0x142a77d90
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActionPointMeter {
extern float fHk2BSScaleSC_HUDActionPointMeter;
extern float fBS2HkScaleSC_HUDActionPointMeter;

float init_bhkConvert_fBS2HkScaleSC_HUDActionPointMeter()
{
    fBS2HkScaleSC_HUDActionPointMeter = 1.0f / fHk2BSScaleSC_HUDActionPointMeter;
    return 1.0f / fHk2BSScaleSC_HUDActionPointMeter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActionPointMeter

// @f4 0x142a77db0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActionPointMeter {
extern float DEG_15_HUDActionPointMeter;
extern float fMaxAngleToConsiderForwardC_HUDActionPointMeter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActionPointMeter()
{
    fMaxAngleToConsiderForwardC_HUDActionPointMeter = DEG_15_HUDActionPointMeter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActionPointMeter

// @f4 0x142a77dd0
namespace ns_init_Movement_Constants_fSmallAngleS_HUDActionPointMeter {
extern float DEG_1_HUDActionPointMeter;
extern float fSmallAngleS_HUDActionPointMeter;

void init_Movement_Constants_fSmallAngleS_HUDActionPointMeter()
{
    fSmallAngleS_HUDActionPointMeter = DEG_1_HUDActionPointMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDActionPointMeter

// @f4 0x142a77df0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActionPointMeter {
extern float DEG_1_HUDActionPointMeter;
extern float fSmallAngleSpeedS_HUDActionPointMeter;

void init_Movement_Constants_fSmallAngleSpeedS_HUDActionPointMeter()
{
    fSmallAngleSpeedS_HUDActionPointMeter = DEG_1_HUDActionPointMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActionPointMeter

// @f4 0x142a77e10
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActionPointMeter {
extern float fBS2HkScaleSC_HUDActionPointMeter;
extern float vBS2HkScaleSC_HUDActionPointMeter;
extern float vBS2HkScaleSC_m128_f32_1_HUDActionPointMeter;
extern float vBS2HkScaleSC_m128_f32_2_HUDActionPointMeter;

void init_bhkConvert_vBS2HkScaleSC_HUDActionPointMeter()
{
	vBS2HkScaleSC_HUDActionPointMeter = fBS2HkScaleSC_HUDActionPointMeter;
	vBS2HkScaleSC_m128_f32_1_HUDActionPointMeter = fBS2HkScaleSC_HUDActionPointMeter;
	vBS2HkScaleSC_m128_f32_2_HUDActionPointMeter = fBS2HkScaleSC_HUDActionPointMeter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActionPointMeter

// @f4 0x142a77e40
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDActionPointMeter {
// src: PDB 1.10.155 -- bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''
extern float fHk2BSScaleSC_HUDActionPointMeter;   // fHk2BSScaleSC
extern float vHk2BSScaleSC_HUDActionPointMeter;   // vHk2BSScaleSC[0]
extern float vHk2BSScaleSC_m128_f32_1_HUDActionPointMeter;   // vHk2BSScaleSC[1]
extern float vHk2BSScaleSC_m128_f32_2_HUDActionPointMeter;   // vHk2BSScaleSC[2]

void init_bhkConvert_vHk2BSScaleSC_HUDActionPointMeter()
{
    float scale = fHk2BSScaleSC_HUDActionPointMeter;
    vHk2BSScaleSC_HUDActionPointMeter = scale;
    vHk2BSScaleSC_m128_f32_1_HUDActionPointMeter = scale;
    vHk2BSScaleSC_m128_f32_2_HUDActionPointMeter = scale;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDActionPointMeter

// @f4 0x142bc7db0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActionPointMeter {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActionPointMeter
