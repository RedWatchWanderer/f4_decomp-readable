// Functions of shared/magic/EffectItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <string.h>
#include <ctype.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14006ca00
namespace ns_EffectItem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_3917b636_operator_call

// @f4 0x14006ca50
namespace ns_EffectItem_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_EffectItem_lambda_4b841932_operator_call

// @f4 0x14006cac0
namespace ns_EffectItem_lambda_b4f61d57_operator_call {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessFirst(object);
    return 1;
}
}   // namespace ns_EffectItem_lambda_b4f61d57_operator_call

// @f4 0x14006cb20
namespace ns_EffectItem_lambda_8070c6ed_operator_call {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessSecond(object);
    return 1;
}
}   // namespace ns_EffectItem_lambda_8070c6ed_operator_call

// @f4 0x14006cb60
namespace ns_EffectItemData_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    float f00;
    uint32_t u04;
    uint32_t u08;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void EffectItemData_SaveGame(Src* src, Dst* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f00;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v1 = src->u08;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v1;
    dst->size = idx;

    uint32_t v2 = src->u04;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v2;
    dst->size = idx;
}
}   // namespace ns_EffectItemData_SaveGame

// @f4 0x14006cc10
namespace ns_EffectItemData_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* field, uint32_t size, uint32_t elementSize);

// src: reasoned name; serializes three 32-bit fields in first, third, second order.
void SerializeThreeFields(uint32_t* fields, void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &fields[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &fields[2], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &fields[1], 4, 4);
}
}   // namespace ns_EffectItemData_LoadGame

// @f4 0x14006cc70
namespace ns_EffectItem_ctor {
struct BlendDefinition;
struct BlendController;

struct BlendState
{
    float blend;
    int32_t firstIndex;
    int32_t secondIndex;
    BlendDefinition* definition;
    float cachedWeight;
    BlendController* controller;
};

void TESCondition_ctor(BlendController** controller);
void EffectItem_RecalculateRawCost(BlendState* state);
void EffectItem_Copy(BlendState* state, const BlendState* source);

BlendState* EffectItem_ctor(BlendState* state, const BlendState* source)
{
    state->blend = 0.0f;
    state->firstIndex = 0;
    state->secondIndex = 0;
    state->definition = 0;
    state->cachedWeight = 0.0f;
    TESCondition_ctor(&state->controller);

    state->definition = source->definition;
    EffectItem_RecalculateRawCost(state);

    state->firstIndex = 0;
    state->secondIndex = 0;
    state->blend = 0.0f;
    EffectItem_RecalculateRawCost(state);

    EffectItem_Copy(state, source);
    return state;
}
}   // namespace ns_EffectItem_ctor

// @f4 0x14006cce0
namespace ns_EffectItem_ctor_EffectSetting {
extern "C" {
void TESCondition_ctor(void* state);
void EffectItem_RecalculateRawCost(void* object);
}

// src: reasoned name
void* InitializeStateWithParameters(void* object, void* owner, float value,
                                    uint32_t flags, uint32_t parameter)
{
    uint8_t* state = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint64_t*>(state) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x08) = 0;
    *reinterpret_cast<void**>(state + 0x10) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x18) = 0;
    TESCondition_ctor(state + 0x20);

    *reinterpret_cast<void**>(state + 0x10) = owner;
    EffectItem_RecalculateRawCost(object);

    *reinterpret_cast<float*>(state) = value;
    *reinterpret_cast<uint32_t*>(state + 0x04) = parameter;
    *reinterpret_cast<uint32_t*>(state + 0x08) = flags;
    EffectItem_RecalculateRawCost(object);
    return object;
}
}   // namespace ns_EffectItem_ctor_EffectSetting

// @f4 0x14006cd60
namespace ns_EffectItem_ctor_2 {
class EffectSetting;
class TESConditionItem;

class TESCondition {
    TESConditionItem* head;

public:
    TESCondition();
};

struct EffectItem {
    struct Data {
        float magnitude;
        int area;
        int duration;
    };

    Data effectData;
    EffectSetting* baseEffect;
    float cost;
    TESCondition conditions;

    EffectItem();
};

// src: PC_PDB_2019 0x14006cd60
EffectItem::EffectItem()
    : effectData(), baseEffect(nullptr), cost(0.0f), conditions()
{
    std::memset(&effectData, 0, sizeof(effectData));
}
}   // namespace ns_EffectItem_ctor_2

// @f4 0x14006cda0
namespace ns_EffectItem_dtor {
struct ObjectBufferRange {
    void* data;
    uint32_t size;
};
struct OwnedObjectNodes {
    void* head;
};
struct DualBufferContext {
    ObjectBufferRange primary;
    ObjectBufferRange secondary;
    OwnedObjectNodes nodes;
};

extern void TESCondition_ClearAllConditionItems(OwnedObjectNodes* nodes);
extern void TESCondition_dtor(OwnedObjectNodes* nodes);

// src: reasoned name; clears the owned nodes before destroying their list storage.
void DestroyDualBufferContext(DualBufferContext* context)
{
    OwnedObjectNodes* nodes = &context->nodes;
    TESCondition_ClearAllConditionItems(nodes);
    TESCondition_dtor(nodes);
}
}   // namespace ns_EffectItem_dtor

// @f4 0x14006cdd0
namespace ns_EffectItem_Load {
struct PluginFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct EffectSetting;
struct Condition;
struct EffectParameters
{
    float magnitude;
    uint32_t area;
    uint32_t duration;
};

struct LegacyEffectParameters
{
    int32_t magnitude;
    uint32_t area;
    uint32_t duration;
};

struct EffectItem
{
    EffectParameters parameters;
    EffectSetting* setting;
    float cost;
    Condition* conditions;

    bool Load(PluginFile* file);
};

uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_GetChunkData_uint(PluginFile* file, void* data, uint32_t size);
void TESCondition_Load(Condition** conditions, PluginFile* file);
void EffectItem_RecalculateRawCost(EffectItem* effect);

bool EffectItem::Load(PluginFile* file)
{
    const uint32_t tag = TESFile_GetTESChunk(file);
    switch (tag)
    {
    case 0x54494645: // EFIT
    {
        parameters.magnitude = 0.0f;
        parameters.area = 0;
        parameters.duration = 0;
        if (file->FormatVersion() < 22)
        {
            LegacyEffectParameters legacy = {};
            TESFile_GetChunkData_uint(file, &legacy, sizeof(legacy));
            parameters.area = legacy.area;
            parameters.magnitude = static_cast<float>(legacy.magnitude);
            parameters.duration = legacy.duration;
            EffectItem_RecalculateRawCost(this);
            return true;
        }
        TESFile_GetChunkData_uint(file, &parameters, sizeof(parameters));
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    case 0x41445443: // CTDA
        TESCondition_Load(&conditions, file);
        return true;
    default:
        return false;
    }
}
}   // namespace ns_EffectItem_Load

// @f4 0x14006cfc0
namespace ns_EffectItem_InitItem {
extern "C" void TESCondition_InitItem(void* a, void* b);

struct B {
    char pad[0x10];
    unsigned int flags;
};

void EffectItem_InitItem(char* a1, B* a2)
{
    unsigned int f = a2->flags;
    unsigned char bit = (unsigned char)(f >> 3);
    if (bit & 1)
        return;
    char* p = a1 + 0x20;
    if (p)
        TESCondition_InitItem(p, a2);
}
}   // namespace ns_EffectItem_InitItem

// @f4 0x14006d0a0
namespace ns_EffectItem_SaveGame {
struct SavedReference;
struct SaveBuffer;

void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t size);

// Growable byte buffer the record is written into.
struct SaveBuffer
{
    void* vtable;
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t position;  // 0x14

    void WriteFloat(float value)
    {
        uint32_t end = position + 4;
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<float*>(data + position) = value;
        position = end;
    }
};

// Record saved as its reference, its base data and one float.
struct FloatRecord
{
    void* vtable;
    uint8_t baseData[0x8];
    SavedReference* reference;  // 0x10
    float value;                // 0x18
};

void BGSSaveGameBuffer_SaveFormID_TESForm(SaveBuffer* buffer, SavedReference* reference, int flags);
void EffectItemData_SaveGame(FloatRecord* record, SaveBuffer* buffer);

// Writes the record: its reference, the shared part, then its value.
void EffectItem_SaveGame(FloatRecord* record, SaveBuffer* buffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, record->reference, 0);
    EffectItemData_SaveGame(record, buffer);
    buffer->WriteFloat(record->value);
}
}   // namespace ns_EffectItem_SaveGame

// @f4 0x14006d110
namespace ns_EffectItem_LoadGame {
class EffectSetting : public TESForm
{
public:
    virtual ~EffectSetting();
};

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct EffectData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    EffectSetting* effect;
    uint32_t unk18;
};

void EffectItem_LoadGame(EffectData* data, Reader* reader)
{
    data->effect = dynamic_cast<EffectSetting*>(ReadForm(reader));
    BGSLoadGameBuffer_LoadDataEndian(reader, data, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk08, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk04, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk18, 4, 4);
}
}   // namespace ns_EffectItem_LoadGame

// @f4 0x14006d1d0
namespace ns_EffectItem_GetMagnitude {
struct Flags70 {
    char pad[0x70];
    unsigned int bits;
};

struct Self {
    float value;
    char pad0[0xc];
    Flags70* flags;
};

float EffectItem_GetMagnitude(Self* self)
{
    unsigned int bits = self->flags->bits;
    unsigned char bit = (unsigned char)(bits >> 10);
    if (bit & 1)
        return 0.0f;
    return self->value;
}
}   // namespace ns_EffectItem_GetMagnitude

// @f4 0x14006d1f0
namespace ns_EffectItem_SetMagnitude {
class EffectSetting {
public:
    bool HasNoMagnitude() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 10) & 1;
    }
};
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(Effect* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool Effect::SetMagnitude(float magnitude)
{
    if (!baseEffect->HasNoMagnitude() && magnitude >= 0.0f) {
        data.magnitude = magnitude;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace ns_EffectItem_SetMagnitude

// @f4 0x14006d230
namespace ns_EffectItem_GetArea {
struct Flags70 {
    char pad[0x70];
    unsigned int bits;
};

struct Self {
    char pad0[4];
    int value;
    char pad1[8];
    Flags70* flags;
};

int EffectItem_GetArea(Self* self)
{
    unsigned int bits = self->flags->bits;
    unsigned char bit = (unsigned char)(bits >> 11);
    if (bit & 1)
        return 0;
    return self->value;
}
}   // namespace ns_EffectItem_GetArea

// @f4 0x14006d250
namespace ns_EffectItem_SetArea {
class EffectSetting {
public:
    bool HasNoArea() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 11) & 1;
    }
};
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(Effect* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool Effect::SetArea(int32_t area)
{
    if (!baseEffect->HasNoArea() && area >= 0) {
        data.area = area;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace ns_EffectItem_SetArea

// @f4 0x14006d290
namespace ns_EffectItem_GetDuration {
struct Flags70 {
    char pad[0x70];
    unsigned int bits;
};

struct Self {
    char pad0[8];
    int value;
    char pad1[4];
    Flags70* flags;
};

int EffectItem_GetDuration(Self* self)
{
    unsigned int bits = self->flags->bits;
    unsigned char bit = (unsigned char)(bits >> 9);
    if (bit & 1)
        return 0;
    return self->value;
}
}   // namespace ns_EffectItem_GetDuration

// @f4 0x14006d2b0
namespace ns_EffectItem_SetDuration {
class EffectSetting {
public:
    bool HasNoDuration() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 9) & 1;
    }
};
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(Effect* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool Effect::SetDuration(int32_t duration)
{
    if (!baseEffect->HasNoDuration() && duration >= 0) {
        data.duration = duration;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace ns_EffectItem_SetDuration

// @f4 0x14006d2f0
namespace ns_EffectItem_IsHostile {
class EffectSetting;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

// src: reasoned name; returns the hostile bit from the base effect flags.
uint32_t Effect::GetHostileFlag() const
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(baseEffect) + 0x70);
    return flags & 1;
}
}   // namespace ns_EffectItem_IsHostile

// @f4 0x14006d310
namespace ns_EffectItem_IsUsageMonitorEffect {
class EffectSetting;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

extern EffectSetting* EffectSettingCollection_GetUsageMonitorEffectSetting();

// src: reasoned name; compares the stored base effect with the shared reference effect.
bool Effect::MatchesReferenceEffectSetting() const
{
    EffectSetting* effect = baseEffect;
    return effect == EffectSettingCollection_GetUsageMonitorEffectSetting();
}
}   // namespace ns_EffectItem_IsUsageMonitorEffect

// @f4 0x14006d340
namespace ns_EffectItem_GetEffectName {
class EffectSetting;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

// src: reasoned name; returns the address of the base effect's embedded name storage.
const void* Effect::GetBaseEffectNameStorage() const
{
    return reinterpret_cast<const uint8_t*>(baseEffect) + 0x28;
}
}   // namespace ns_EffectItem_GetEffectName

// @f4 0x14006d350
namespace ns_EffectItem_GetScript {
extern "C" uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t type);

// src: reasoned name
void* GetLightBaseForm(const void* reference)
{
    const uint8_t* data =
        *reinterpret_cast<const uint8_t* const*>(
            static_cast<const uint8_t*>(reference) + 0x10);

    if (EffectArchetypes_GetAssociatedFormType(*reinterpret_cast<const uint32_t*>(data + 0xd0)) == 0x16) {
        const uint8_t* form =
            *reinterpret_cast<const uint8_t* const*>(data + 0x78);
        if (form && form[0x1a] == 0x16) {
            const uint8_t* currentData =
                *reinterpret_cast<const uint8_t* const*>(
                    static_cast<const uint8_t*>(reference) + 0x10);
            return *reinterpret_cast<void* const*>(currentData + 0x78);
        }
    }

    return 0;
}
}   // namespace ns_EffectItem_GetScript

// @f4 0x14006d3b0
namespace ns_EffectItem_GetCost {
extern "C" {
float ActorValueOwner_GetClampedActorValue(void* values, void* source);
float MagicFormulas_AdjustMagicSpellCost(void* values, float amount, int32_t index);
}

// src: reasoned name; adjusts the amount for a type-2 source and clamps it to zero.
float GetAdjustedNonnegativeAmount(const void* context, void* target)
{
    const uint8_t* contextBytes = static_cast<const uint8_t*>(context);
    const uint8_t* owner = *reinterpret_cast<const uint8_t* const*>(contextBytes + 0x10);
    uint8_t* source = *reinterpret_cast<uint8_t* const*>(owner + 0x80);
    float amount = *reinterpret_cast<const float*>(contextBytes + 0x18);

    if (target && source && *reinterpret_cast<const uint32_t*>(source + 0x170) == 2) {
        const float index = ActorValueOwner_GetClampedActorValue(static_cast<uint8_t*>(target) + 0x58, source);
        amount = MagicFormulas_AdjustMagicSpellCost(static_cast<uint8_t*>(target) + 0x58, amount, static_cast<int32_t>(index));
    }

    return amount > 0.0f ? amount : 0.0f;
}
}   // namespace ns_EffectItem_GetCost

// @f4 0x14006d420
namespace ns_EffectItem_SetConditions {
extern "C" {
void TESCondition_ctor(void** handle);
void TESCondition_dtor(void** handle);
void TESCondition_Copy(void* member, void* handle, uint32_t flags);
}

// src: reasoned name
void SetMemberHandle(void* self, void* handle)
{
    if (handle) {
        TESCondition_Copy(static_cast<char*>(self) + 0x20, handle, 0);
    } else {
        void* defaultHandle;
        TESCondition_ctor(&defaultHandle);
        TESCondition_Copy(static_cast<char*>(self) + 0x20, &defaultHandle, 0);
        TESCondition_dtor(&defaultHandle);
    }
}
}   // namespace ns_EffectItem_SetConditions

// @f4 0x14006d480
namespace ns_EffectItem_GetDescription {
struct MemoryManager;
struct LocalizedString;
struct FormatArgument;
struct FormatVariable;

struct GameString
{
    char* text;
    uint16_t length;
    uint16_t capacity;
};

struct MessageData
{
    void* vtable;
    uint32_t formFlags;
    uint32_t formId;
    uint8_t formType;
    uint8_t formVersion;
    uint16_t formState;
    void* owner;
    uint8_t messageFields[0x178];
    LocalizedString* description;
};

struct Message
{
    void* vtable;
    void* form;
    MessageData* data;
};

struct MessageFormatContext
{
    void* scratch;
    uint32_t scratchCount;
    Message* message;
    const FormatArgument* arguments;
    const FormatVariable* variables;
    float firstValue;
    float secondValue;

    MessageFormatContext(Message* source, const FormatArgument* args, const FormatVariable* vars,
                         float first, float second)
        : scratch(0), scratchCount(0), message(source), arguments(args), variables(vars),
          firstValue(first), secondValue(second)
    {
    }
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

const char* BGSLocalizedString_QString(LocalizedString** description);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(GameString* result, const char* text, size_t length);
void ReplaceTagsWithText_EffectItemReplaceTagsFunc(GameString* result, MessageFormatContext* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void EffectItem_GetDescription(Message* message, GameString* result, const FormatArgument* arguments,
                   const FormatVariable* variables, float firstValue, float secondValue)
{

    AllocationContextScope scope;
    scope.Enter(0x5c);
    MessageFormatContext context(message, arguments, variables, firstValue, secondValue);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(result, BGSLocalizedString_QString(&message->data->description), 0);
    ReplaceTagsWithText_EffectItemReplaceTagsFunc(result, &context);
    if (void* scratch = context.scratch)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, scratch, false);
    }
    scope.Leave();
}
}   // namespace ns_EffectItem_GetDescription

// @f4 0x14006d570
namespace ns_EffectItem_RecalculateRawCost {
struct Settings {
    char pad00[0x70];
    uint32_t flags;             // 0x70
    float value;                // 0x74
    char pad78[0xf0 - 0x78];
    int modeA;                  // 0xf0
    int modeB;                  // 0xf4

    bool Bit(int n) const { return (flags >> n) & 1; }
    static int GetModeA(const Settings* p) { return p ? p->modeA : 3; }
    static int GetModeB(const Settings* p) { return p ? p->modeB : 5; }
};

struct Params {
    float x;                    // 0x00
    int y;                      // 0x04
    int z;                      // 0x08
    char pad0c[4];
    Settings* settings;   // 0x10
    float result;               // 0x18

    void EffectItem_RecalculateRawCost();
    int ModeA() const { Settings* s = settings; return s ? s->modeA : 3; }
    int ModeB() const { Settings* s = settings; return s ? s->modeB : 5; }
};

float MagicFormulas_GetMagicEffectCost(float value, int y, int z, float x, bool modeB, bool modeA);

void Params::EffectItem_RecalculateRawCost()
{
    int a = ModeA();
    Settings* p = settings;
    int b = ModeB();
    float fx = p->Bit(10) ? 0.0f : x;
    int fz = p->Bit(9) ? 0 : z;
    int fy = p->Bit(11) ? 0 : y;
    result = MagicFormulas_GetMagicEffectCost(p->value, fy, fz, fx, b == 2, a == 2);
}
}   // namespace ns_EffectItem_RecalculateRawCost

// @f4 0x14006d610
namespace ns_EffectItem_Initialize {
struct EffectSetting;

struct EffectValues
{
    float magnitude;
    uint32_t area;
    uint32_t duration;
    EffectSetting* setting;
    float cost;

    void EffectItem_RecalculateRawCost();
    void EffectItem_Initialize(EffectSetting* effect, float newMagnitude,
                       uint32_t newDuration, uint32_t newArea);
};

void EffectValues::EffectItem_Initialize(EffectSetting* effect, float newMagnitude,
                                 uint32_t newDuration, uint32_t newArea)
{
    setting = effect;
    EffectItem_RecalculateRawCost();
    magnitude = newMagnitude;
    area = newArea;
    duration = newDuration;
    EffectItem_RecalculateRawCost();
}
}   // namespace ns_EffectItem_Initialize

// @f4 0x14006d670
namespace ns_EffectItem_lambda_916c2b9f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_916c2b9f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_916c2b9f_operator_call

// @f4 0x14006d6f0
namespace ns_EffectItem_lambda_3e75b246_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_3e75b246_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_3e75b246_operator_call

// @f4 0x14006d770
namespace ns_EffectItem_lambda_20116068_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_20116068_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_20116068_operator_call

// @f4 0x14006d800
namespace ns_EffectItem_lambda_832ad1c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool EffectItem_lambda_832ad1c3_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_EffectItem_lambda_832ad1c3_operator_call

// @f4 0x14006d820
namespace ns_EffectItem_lambda_832ad1c3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EffectItem_lambda_832ad1c3_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_EffectItem_lambda_832ad1c3_helper_func_cdecl

// @f4 0x14006d850
namespace ns_EffectItem_lambda_79e4706a_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_79e4706a_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_EffectItem_lambda_79e4706a_operator_call

// @f4 0x14006d8a0
namespace ns_EffectItem_lambda_79e4706a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_79e4706a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_EffectItem_lambda_79e4706a_helper_func_cdecl

// @f4 0x14006d920
namespace ns_EffectItem_lambda_04fde7f1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_04fde7f1_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_EffectItem_lambda_04fde7f1_operator_call

// @f4 0x14006d970
namespace ns_EffectItem_lambda_04fde7f1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_04fde7f1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_EffectItem_lambda_04fde7f1_helper_func_cdecl

// @f4 0x14006d9f0
namespace ns_BGSLoadGameBuffer_LoadFormID_EffectSetting {
// src: RTTI
class EffectSetting : public TESForm
{
public:
    virtual ~EffectSetting();
};

struct Stream
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* value) throw();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId) throw();

bool BGSLoadGameBuffer_LoadFormID_EffectSetting(Stream* stream, EffectSetting** result)
{
    uint32_t formId = 0;
    bool ok = stream->BGSLoadGameBuffer_LoadFormID(&formId);
    *result = dynamic_cast<EffectSetting*>(TESForm_GetFormByNumericID(formId));
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_EffectSetting

// @f4 0x14006da50
namespace ns_ReplaceTagsWithText_EffectItemReplaceTagsFunc {
// ReplaceTagsWithText<EffectItemReplaceTagsFunc> (src: PDB 1.10.155, function name): copies the text into a scrap
// buffer, then rebuilds it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member
// capitalizes the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as
// it is. The functor is a class in an anonymous namespace of the game's source, so the target keeps its placeholder.
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=)
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      EffectItemReplaceTagsFunc and its operator(), the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class EffectItemReplaceTagsFunc
{
public:
    // EffectItemReplaceTagsFunc::operator() (src: PDB 1.10.155), local to the game's EffectItem.cpp
    const char* EffectItemReplaceTagsFunc_operator_call(const char* apTag, const char* apMember, const char* apLabel);
};

void ReplaceTagsWithText_EffectItemReplaceTagsFunc(BSString& aInOutText, EffectItemReplaceTagsFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc.EffectItemReplaceTagsFunc_operator_call(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace ns_ReplaceTagsWithText_EffectItemReplaceTagsFunc

// @f4 0x14006dda0
namespace ns_SettingT_GameSettingCollection_ctor_EffectItem {
extern "C" {
    extern void* SettingT_GameSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_GameSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_GameSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, void* a3);
};

Setting::Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(SettingT_GameSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace ns_SettingT_GameSettingCollection_ctor_EffectItem

// @f4 0x14006de70
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_dtor {
struct Object
{
    void* resource;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* resource, void* context);

void BSStringT_char_1_DynamicMemoryManagementPol_dtor(Object* object)
{
    void* resource = object->resource;
    if (resource != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, resource, NULL);
        object->resource = NULL;
    }
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_dtor

// @f4 0x14006dee0
namespace ns_EffectItemReplaceTagsFunc_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Pointer to a block on the game heap.
struct HeapBlockPointer
{
    void* block;

    void EffectItemReplaceTagsFunc_dtor();
};

// Frees the block, if any, and clears the pointer.
void HeapBlockPointer::EffectItemReplaceTagsFunc_dtor()
{
    void* memory = block;
    if (memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
        block = 0;
    }
}
}   // namespace ns_EffectItemReplaceTagsFunc_dtor

// @f4 0x14006e150
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign {
extern "C" {
bool __fastcall BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct LocalBSStringT {
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    LocalBSStringT& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x14006e150
LocalBSStringT& LocalBSStringT::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign

// @f4 0x14006e420
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QLength {
// A string with its length cached in 16 bits; 0xFFFF means it must be measured.
struct CachedString {
    const char* text;
    uint16_t length;
};

// The length of the string.
size_t BSStringT_char_1_DynamicMemoryManagementPol_QLength(CachedString* string)
{
    if (string->length == 0xFFFF)
        return (uint32_t)strlen(string->text);
    return string->length;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QLength

// @f4 0x14006e450
namespace ns_EffectSetting_QMagicItemDescription {
struct Object;

struct Object
{
    uint8_t pad0[0x198];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void EffectSetting_QMagicItemDescription(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace ns_EffectSetting_QMagicItemDescription

// @f4 0x14006e460
namespace ns_EffectSetting_QPrimaryAV {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* EffectSetting_QPrimaryAV(Object* obj)
{
    return obj->field;
}
}   // namespace ns_EffectSetting_QPrimaryAV

// @f4 0x14006e470
namespace ns_EffectItem_QRawCost {
// EffectItem_QRawCost: float getter at offset 0x18.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    float value;
};
float EffectItem_QRawCost(Self* self) { return self->value; }
}   // namespace ns_EffectItem_QRawCost

// @f4 0x14006e480
namespace ns_ActorValueInfo_QType {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    unsigned int unk170;
};

unsigned int ActorValueInfo_QType(C* self)
{
    return self->unk170;
}
}   // namespace ns_ActorValueInfo_QType

// @f4 0x14006e490
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_SPrintF {
class BSString;
int BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(BSString* output, const char* format, va_list args);

// src: the callee formats the argument list and assigns the result to the output string.
int FormatBSString(BSString* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(output, format, args);
    va_end(args);
    return length;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_SPrintF

// @f4 0x14006e520
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* output, const char* text, bool flag);

// src: reasoned name
int PrintFormattedV(void* output, char* format, va_list args)
{
    char buffer[0x1000];

    if (strlen(format) > sizeof(buffer))
        format[sizeof(buffer) - 1] = '\0';

    int result = vsprintf_s(buffer, sizeof(buffer), format, args);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(output, buffer, false);
    return result;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF

// @f4 0x14006e5a0
namespace ns_ourMemset {
extern "C" void* memset(void*, int, size_t);
void* ourMemset(void* p, int v, size_t n) { void* q = memset(p, v, n); return p; }
}   // namespace ns_ourMemset

// @f4 0x1429a3910
namespace ns_init_DEG_15_EffectItem {
extern float DEG_1_EffectItem;
extern float DEG_15_EffectItem;

// Derives one global setting from another at startup.
void init_DEG_15_EffectItem()
{
    DEG_15_EffectItem = DEG_1_EffectItem * 15.0f;
}
}   // namespace ns_init_DEG_15_EffectItem

// @f4 0x1429a3930
namespace ns_init_DEG_1_EffectItem {
extern float DEG_TO_RAD_EffectItem;
extern float DEG_1_EffectItem;

void init_DEG_1_EffectItem()
{
    DEG_1_EffectItem = DEG_TO_RAD_EffectItem;
}
}   // namespace ns_init_DEG_1_EffectItem

// @f4 0x1429a3950
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_EffectItem {
extern unsigned char EmptyIdentifierSC_EffectItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_EffectItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_EffectItem, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_EffectItem

// @f4 0x1429a3960
namespace ns_init_bhkConvert_fBS2HkScaleSC_EffectItem {
extern float fHk2BSScaleSC_EffectItem;
extern float fBS2HkScaleSC_EffectItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_EffectItem()
{
    fBS2HkScaleSC_EffectItem = 1.0f / fHk2BSScaleSC_EffectItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_EffectItem

// @f4 0x1429a3980
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EffectItem {
extern float DEG_15_EffectItem;
extern float fMaxAngleToConsiderForwardC_EffectItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_EffectItem()
{
    fMaxAngleToConsiderForwardC_EffectItem = DEG_15_EffectItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EffectItem

// @f4 0x1429a39a0
namespace ns_init_Movement_Constants_fSmallAngleS_EffectItem {
extern float DEG_1_EffectItem;
extern float fSmallAngleS_EffectItem;

void init_Movement_Constants_fSmallAngleS_EffectItem()
{
    fSmallAngleS_EffectItem = DEG_1_EffectItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_EffectItem

// @f4 0x1429a39c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EffectItem {
extern float DEG_1_EffectItem;
extern float fSmallAngleSpeedS_EffectItem;

void init_Movement_Constants_fSmallAngleSpeedS_EffectItem()
{
    fSmallAngleSpeedS_EffectItem = DEG_1_EffectItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EffectItem

// @f4 0x1429a40a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_EffectItem {
extern float fBS2HkScaleSC_EffectItem;
extern float vBS2HkScaleSC_EffectItem;
extern float vBS2HkScaleSC_m128_f32_1_EffectItem;
extern float vBS2HkScaleSC_m128_f32_2_EffectItem;

void init_bhkConvert_vBS2HkScaleSC_EffectItem()
{
    const float defaultComponent = fBS2HkScaleSC_EffectItem;
    vBS2HkScaleSC_EffectItem = defaultComponent;
    vBS2HkScaleSC_m128_f32_1_EffectItem = defaultComponent;
    vBS2HkScaleSC_m128_f32_2_EffectItem = defaultComponent;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_EffectItem

// @f4 0x1429a40d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_EffectItem {
extern "C" float fHk2BSScaleSC_EffectItem;
extern "C" float vHk2BSScaleSC_EffectItem;
extern "C" float vHk2BSScaleSC_m128_f32_1_EffectItem;
extern "C" float vHk2BSScaleSC_m128_f32_2_EffectItem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_EffectItem()
{
    float v = fHk2BSScaleSC_EffectItem;
    vHk2BSScaleSC_EffectItem = v;
    vHk2BSScaleSC_m128_f32_1_EffectItem = v;
    vHk2BSScaleSC_m128_f32_2_EffectItem = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_EffectItem

// @f4 0x142b52b70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EffectItem {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EffectItem
