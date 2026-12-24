// Functions of game/magic/AccumulatingValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x140c4cfc0
namespace ns_AccumulatingValueModifierEffect_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* AccumulatingValueModifierEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_3763db3e_ctor

// @f4 0x140c4cfe0
namespace ns_AccumulatingValueModifierEffect_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool AccumulatingValueModifierEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::AccumulatingValueModifierEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_3763db3e_operator_call

// @f4 0x140c4d020
namespace ns_AccumulatingValueModifierEffect_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* AccumulatingValueModifierEffect_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_3917b636_ctor

// @f4 0x140c4d030
namespace ns_AccumulatingValueModifierEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AccumulatingValueModifierEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_3917b636_operator_call

// @f4 0x140c4d080
namespace ns_AccumulatingValueModifierEffect_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AccumulatingValueModifierEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_AccumulatingValueModifierEffect_lambda_4b841932_operator_call

// @f4 0x140c4d240
namespace ns_AccumulatingValueModifierEffect_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct AccumulatingEffectSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(AccumulatingEffectSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void AccumulatingEffectWrite(AccumulatingEffectSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVAccumulatingValueModifierEffect@@, a ValueModifierEffect); fields from this function
struct AccumulatingEffectSaveView {
    uint8_t unk00[0xa8];
    float unkA8;  // A8
    float unkAC;  // AC
    float unkB0;  // B0
};

void ActiveEffect_SaveGame(AccumulatingEffectSaveView* effect, AccumulatingEffectSaveBuffer* buffer);  // ActiveEffect's save

// src: RTTI (slot 11 of AccumulatingValueModifierEffect's vtable); the function's name is not known. Saves the base
// effect, then its three accumulator values.
void AccumulatingValueModifierEffect_SaveGame(AccumulatingEffectSaveView* effect, AccumulatingEffectSaveBuffer* buffer)
{
    ActiveEffect_SaveGame(effect, buffer);
    AccumulatingEffectWrite(buffer, effect->unkA8);
    AccumulatingEffectWrite(buffer, effect->unkAC);
    AccumulatingEffectWrite(buffer, effect->unkB0);
}
}   // namespace ns_AccumulatingValueModifierEffect_SaveGame

// @f4 0x140c4d300
namespace ns_AccumulatingValueModifierEffect_LoadGame {
class AccumulatingSaveBuffer;
void BGSLoadGameBuffer_LoadDataEndian(AccumulatingSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize);  // BGSSaveFormBuffer::WriteData-style write

// src: RTTI (.?AVAccumulatingValueModifierEffect@@, a ValueModifierEffect); fields from this function
struct AccumulatingValueModifierEffectView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    float unkA8;  // A8
    float unkAC;  // AC
    float unkB0;  // B0
};

void ActiveEffect_LoadGame(AccumulatingValueModifierEffectView* effect, AccumulatingSaveBuffer* buffer);  // the base effect's save

// src: RTTI (slot 12 of AccumulatingValueModifierEffect's vtable); the function's name is not known. Saves the base
// effect, then its three accumulator values.
void AccumulatingValueModifierEffect_LoadGame(AccumulatingValueModifierEffectView* effect, AccumulatingSaveBuffer* buffer)
{
    ActiveEffect_LoadGame(effect, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effect->unkA8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effect->unkAC, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effect->unkB0, 4, 4);
}
}   // namespace ns_AccumulatingValueModifierEffect_LoadGame

// @f4 0x140c4d370
namespace ns_AccumulatingValueModifierEffect_BeginHold {
extern float fMagicAccumulatingModifierEffectHoldDuration_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AccumulatingValueModifierEffect_BeginHold(char* arg0)
{
    float value1 = fMagicAccumulatingModifierEffectHoldDuration_uValue_str;
    *reinterpret_cast<float*>((arg0 + 0xB0)) = value1;
}
}   // namespace ns_AccumulatingValueModifierEffect_BeginHold

// @f4 0x140c4d390
namespace ns_AccumulatingValueModifierEffect_Start {
// src: PC_PDB_2019 0x140c4d390

class Actor {
public:
    char pad[0x300];
};

class ActorValue {
public:
    char pad[0x270];
    void* pValue;
};

template <typename T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class EffectSetting {
public:
    char pad[0xd0];
    int eType;
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char pad[0x98];
    void* pActorValue;
    char pad2[0xac - 0xa0];
    float fMagnitude;
};

struct ActiveEffectList {
    ActiveEffect** data;
    char pad[0x10 - 0x8];
    uint32_t count;
    char pad2[0x18 - 0x14];
    volatile unsigned char lockCount;
    ActiveEffect** begin() const { ActiveEffect** p = 0; if (count) p = data; return p; }
    ActiveEffect** end() const { ActiveEffect** p = 0; if (count) p = data + count; return p; }
};

class MagicTarget {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual ActiveEffectList* GetActiveEffects() = 0;
    Actor* GetTargetAsActor();
};

class ValueModifierEffect {
protected:
    virtual void Start();
    char pad0[0x50];
    MagicTarget* pTarget;
    char pad1[0x38];
    void* pActorValue;
};

extern "C" float real_bf800000;
extern "C" void Actor_SetMaxWardPower(Actor* actor, float max);

class AccumulatingValueModifierEffect : public ValueModifierEffect {
public:
    void Start();
};

void AccumulatingValueModifierEffect::Start()
{
    ValueModifierEffect::Start();
    if (this->pTarget) {
        Actor* pActor = this->pTarget->GetTargetAsActor();
        if (pActor) {
            if (this->pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pValue) {
                float fMax = real_bf800000;
                ActiveEffectList* pList = this->pTarget->GetActiveEffects();
                if (pList) {
                    ++pList->lockCount;
                    uint32_t count = pList->count;
                    ActiveEffect** first = pList->begin();
                    ActiveEffect** last = pList->end();
                    if (first != last) {
                        for (; first != last; ++first) {
                            if (*first && (*first)->QEffectSetting()->eType == 0x20) {
                                ActiveEffect* pEffect = *first;
                                if (pEffect->pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pValue) {
                                    float fLast = pEffect->fMagnitude;
                                    if (fLast > fMax) fMax = fLast;
                                }
                            }
                        }
                    }
                    --pList->lockCount;
                }
                Actor_SetMaxWardPower(pActor, fMax);
            }
        }
    }
}
}   // namespace ns_AccumulatingValueModifierEffect_Start

// @f4 0x140c4d6d0
namespace ns_AccumulatingValueModifierEffect_ShouldModifyOnStart {
// Modifies on start when the base test says so, unless bit 30 of the base effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting();   // the effect's base object

    unsigned char unknown008[0x8];
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool ShouldModifyOnStart();   // the value modifier's own test
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    bool ShouldModifyOnStart();
};

bool AccumulatingValueModifierEffect::ShouldModifyOnStart()
{
    return ValueModifierEffect::ShouldModifyOnStart() && !ActiveEffect_QEffectSetting()->data.IsFlagSet(30);
}
}   // namespace ns_AccumulatingValueModifierEffect_ShouldModifyOnStart

// @f4 0x140c4d710
namespace ns_AccumulatingValueModifierEffect_ShouldModifyOnUpdate {
// Modifies on update when the base test says so, or when bit 30 of the base effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting();   // the effect's base object

    unsigned char unknown008[0x8];
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool ShouldModifyOnUpdate();   // the value modifier's own test
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    bool ShouldModifyOnUpdate();
};

bool AccumulatingValueModifierEffect::ShouldModifyOnUpdate()
{
    return ValueModifierEffect::ShouldModifyOnUpdate() || ActiveEffect_QEffectSetting()->data.IsFlagSet(30);
}
}   // namespace ns_AccumulatingValueModifierEffect_ShouldModifyOnUpdate

// @f4 0x140c4d750
namespace ns_AccumulatingValueModifierEffect_ModifyOnUpdate {
class ActorValueInfo;
class PlayerCharacter;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
};

class Actor
{
public:
    uint8_t unk00[0x58];
    ActorValueOwner valueOwner;  // 58

    float GetMaxWardPower();
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct PlayerSingletonData
{
    uint8_t unk000[0x270];
    ActorValueInfo* trackedValue;  // 270
};

PlayerSingletonData* BSTSingletonImplicit_ActorValue_QInstance();

class AccumulatingValueModifierEffect
{
public:
    virtual ~AccumulatingValueModifierEffect();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void ModifyActorValue(Actor* actor, float value, ActorValueInfo* info);

    float ActiveEffect_GetMagnitude();
    void ModifyOnUpdate(float delta);

    uint8_t unk08[0x50];
    MagicTarget* target;  // 58
    uint8_t unk60[0x38];
    ActorValueInfo* actorValue;  // 98
    uint8_t unkA0[0x8];
    float accumulated;   // A8
    float maximum;       // AC
    float delayTimer;    // B0
};

void AccumulatingValueModifierEffect::ModifyOnUpdate(float delta)
{
    if (delayTimer > 0.0f) {
        delayTimer -= delta;
        return;
    }
    if (!target)
        return;
    Actor* actor = target->GetTargetAsActor();
    if (!actor)
        return;
    float amount = ActiveEffect_GetMagnitude() * delta;
    float limit = maximum;
    if (actorValue == BSTSingletonImplicit_ActorValue_QInstance()->trackedValue && actor->GetMaxWardPower() > 0.0f)
        limit = actor->GetMaxWardPower();
    float current = actor->valueOwner.GetActorValue(*actorValue);
    if (current + amount > limit)
        amount = limit - current;
    ModifyActorValue(actor, amount, 0);
    accumulated += amount;
}
}   // namespace ns_AccumulatingValueModifierEffect_ModifyOnUpdate

// @f4 0x140c4d870
namespace ns_AccumulatingValueModifierEffect_ModifyOnFinish {
// Finishes modifying: the value at +0x80 takes the accumulated value at +0xA8, then the value modifier finishes with the effect's magnitude.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class Actor;

// src: RTTI (ActiveEffect); the fields are named by their offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    float ActiveEffect_GetMagnitude() const;   // the effect's magnitude

    unsigned char unknown008[0x78];
    float unknown080;   // 080
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void ModifyOnFinish(Actor* caster, Actor* target, float value);   // the value modifier's own finish
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    void ModifyOnFinish(Actor* caster, Actor* target, float value);

    unsigned char unknown088[0x20];
    float unknown0A8;   // 0A8
};

void AccumulatingValueModifierEffect::ModifyOnFinish(Actor* caster, Actor* target, float value)
{
    unknown080 = unknown0A8;
    ValueModifierEffect::ModifyOnFinish(caster, target, ActiveEffect_GetMagnitude());
}
}   // namespace ns_AccumulatingValueModifierEffect_ModifyOnFinish

// @f4 0x140c4d8d0
namespace ns_AccumulatingValueModifierEffect_lambda_76b6a4f5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AccumulatingValueModifierEffect_lambda_76b6a4f5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_76b6a4f5_operator_call

// @f4 0x140c4d950
namespace ns_AccumulatingValueModifierEffect_lambda_e9d48725_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AccumulatingValueModifierEffect_lambda_e9d48725_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_e9d48725_operator_call

// @f4 0x140c4d9d0
namespace ns_AccumulatingValueModifierEffect_lambda_9c5f314c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AccumulatingValueModifierEffect_lambda_9c5f314c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_9c5f314c_operator_call

// @f4 0x140c4da60
namespace ns_AccumulatingValueModifierEffect_lambda_f7e28341_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AccumulatingValueModifierEffect_lambda_f7e28341_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_f7e28341_operator_call

// @f4 0x140c4da80
namespace ns_AccumulatingValueModifierEffect_lambda_f7e28341_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool AccumulatingValueModifierEffect_lambda_f7e28341_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_f7e28341_helper_func_cdecl

// @f4 0x140c4dad0
namespace ns_AccumulatingValueModifierEffect_lambda_64ec4c27_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AccumulatingValueModifierEffect_lambda_64ec4c27_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_64ec4c27_operator_call

// @f4 0x140c4db20
namespace ns_AccumulatingValueModifierEffect_lambda_64ec4c27_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AccumulatingValueModifierEffect_lambda_64ec4c27_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_AccumulatingValueModifierEffect_lambda_64ec4c27_helper_func_cdecl

// @f4 0x140c4db80
namespace ns_AccumulatingValueModifierEffect_lambda_8bec9e97_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AccumulatingValueModifierEffect_lambda_8bec9e97_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AccumulatingValueModifierEffect_lambda_8bec9e97_operator_call

// @f4 0x140c4dbd0
namespace ns_AccumulatingValueModifierEffect_lambda_8bec9e97_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AccumulatingValueModifierEffect_lambda_8bec9e97_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_AccumulatingValueModifierEffect_lambda_8bec9e97_helper_func_cdecl

// @f4 0x140c4dc60
namespace ns_BSTArray_ForEach_FindMaxMagnitudeVisitor {
// src: PC_PDB_2019 0x140c4dc60
// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<FindMaxMagnitudeVisitor> (Game/Magic/AccumulatingValueModifierEffect.cpp):
// finds the largest magnitude among the other accumulating effects on the same actor value.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class ActorValueInfo;

// src: PC_PDB_2019 (EffectSetting, only what this function uses)
class EffectSetting
{
public:
    char pad000[0xd0];
    unsigned int eArchetype;           // 0d0
};

// src: PC_PDB_2019 (ActiveEffect, only what this function uses)
class ActiveEffect
{
public:
    enum
    {
        kArchetypeAccumulateMagnitude = 0x20
    };

    EffectSetting* QEffectSetting() const;

    char pad000[0x98];
    ActorValueInfo* pModifiedAV;       // 098
    char pad0A0[0xc];
    float fMagnitude;                  // 0ac
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, only what this function uses)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (ActorValue singleton, only what this function uses)
class ActorValue
{
public:
    char pad000[0x270];
    ActorValueInfo* pTargetAV;         // 270
};

// src: PC_PDB_2019
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019
class FindMaxMagnitudeVisitor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& aEffect)
    {
        if (aEffect.get() && aEffect.get() != spIgnoreEffect.get()
            && aEffect->QEffectSetting()->eArchetype == ActiveEffect::kArchetypeAccumulateMagnitude) {
            ActiveEffect* pEffect = aEffect.get();
            if (pEffect->pModifiedAV == BSTSingletonImplicit<ActorValue>::QInstance().pTargetAV
                && pEffect->fMagnitude > fMaxMagnitude)
                fMaxMagnitude = pEffect->fMagnitude;
        }
        return BSContainer::kContinue;
    }

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spIgnoreEffect;  // 00
    float fMaxMagnitude;                                                              // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, only what this function uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data;
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data + this->size;
        return p;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor)
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>,
    BSTArrayHeapAllocator>::ForEach<FindMaxMagnitudeVisitor>(FindMaxMagnitudeVisitor& aFunctor);
}   // namespace ns_BSTArray_ForEach_FindMaxMagnitudeVisitor

// @f4 0x140c4dd00
namespace ns_ActiveEffectList_ForEach_FindMaxMagnitudeVisitor {
class TESObjectREFR;

void BSTArray_ForEach_FindMaxMagnitudeVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_FindMaxMagnitudeVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_FindMaxMagnitudeVisitor()
{
    unk18++;
    BSTArray_ForEach_FindMaxMagnitudeVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_FindMaxMagnitudeVisitor

// @f4 0x140c4dd20
namespace ns_BSTArray_ForEach_FinishActiveEffectVisitor {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID {};}
class EffectSetting {public:EffectArchetypes::ArchetypeID Archetype()const{return *reinterpret_cast<const EffectArchetypes::ArchetypeID*>(reinterpret_cast<const char*>(this)+208);}};
class ActiveEffect {public:EffectSetting* QEffectSetting()const;};
class ActorValueInfo;
class ValueModifierEffect:public ActiveEffect {
public:const ActorValueInfo* WhichActorValue()const{return *reinterpret_cast<const ActorValueInfo*const*>(reinterpret_cast<const char*>(this)+152);}
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(F&);
};
class FinishActiveEffectVisitor {
public:
 BSTSmartPointer<ActiveEffect> spEndingEffect;bool bFound;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry) {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(entry.get()&&spEndingEffect.get()&&entry.get()!=spEndingEffect.get()){
   EffectArchetypes::ArchetypeID currentArchetype=entry.get()->QEffectSetting()->Archetype();
   EffectArchetypes::ArchetypeID endingArchetype=spEndingEffect.get()->QEffectSetting()->Archetype();
   if(currentArchetype==endingArchetype){
    bFound=static_cast<ValueModifierEffect*>(spEndingEffect.get())->WhichActorValue()==static_cast<ValueModifierEffect*>(entry.get())->WhichActorValue();
    if(bFound)result=BSContainer::Stop;
   }
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140c4dd20
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<FinishActiveEffectVisitor>(FinishActiveEffectVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}

}   // namespace ns_BSTArray_ForEach_FinishActiveEffectVisitor

// @f4 0x140c4de00
namespace ns_ActiveEffectList_ForEach_FinishActiveEffectVisitor {
class TESObjectREFR;

void BSTArray_ForEach_FinishActiveEffectVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_FinishActiveEffectVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_FinishActiveEffectVisitor()
{
    unk18++;
    BSTArray_ForEach_FinishActiveEffectVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_FinishActiveEffectVisitor

// @f4 0x140c4de20
namespace ns_MagicTarget_ForEachActiveEffect_FindMaxMagnitudeVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_FindMaxMagnitudeVisitor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_FindMaxMagnitudeVisitor(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_FindMaxMagnitudeVisitor(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_FindMaxMagnitudeVisitor

// @f4 0x140c4de60
namespace ns_MagicTarget_ForEachActiveEffect_FinishActiveEffectVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_FinishActiveEffectVisitor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_FinishActiveEffectVisitor(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_FinishActiveEffectVisitor(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_FinishActiveEffectVisitor

// @f4 0x140c4df30
namespace ns_FindMaxMagnitudeVisitor_operator_call {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint32_t FindMaxMagnitudeVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value1 == value2)) {
            const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(callResult1 + 0xd0);
            if (!(value4 != 0x20)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint64_t callResult2 = BSTSingletonImplicit_ActorValue_QInstance();
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x270);
                const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5 + 0x98);
                if (!(value8 != value7)) {
                    const float value9 = *reinterpret_cast<const float*>(value5 + 0xac);
                    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
                    if (!(!(value9 > value10))) {
                        *reinterpret_cast<float*>(arg1 + 0x8) = value9;
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_FindMaxMagnitudeVisitor_operator_call

// @f4 0x140c4dfb0
namespace ns_FinishActiveEffectVisitor_operator_call {
struct Info
{
    char pad00[0xd0];
    uint32_t kind;
};

struct Node
{
    char pad00[0x98];
    uint64_t value;
};

Info* ActiveEffect_QEffectSetting(Node* node);

struct Ref
{
    Node* node;
    uint8_t matched;

    int FinishActiveEffectVisitor_operator_call(Ref* other);
};

int Ref::FinishActiveEffectVisitor_operator_call(Ref* other)
{
    int result = 1;
    if (other->node && node && other->node != node)
    {
        uint32_t kind = ActiveEffect_QEffectSetting(other->node)->kind;
        if (kind == ActiveEffect_QEffectSetting(node)->kind)
        {
            bool same = node->value == other->node->value;
            matched = same;
            if (same)
                result = 0;
        }
    }
    return result;
}
}   // namespace ns_FinishActiveEffectVisitor_operator_call

// @f4 0x140c4e040
namespace ns_AccumulatingValueModifierEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AccumulatingValueModifierEffect;

void ActiveEffect_dtor(AccumulatingValueModifierEffect* object);  // AccumulatingValueModifierEffect's destructor

// src: RTTI (slot 0 of AccumulatingValueModifierEffect's vtable, .?AVAccumulatingValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AccumulatingValueModifierEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AccumulatingValueModifierEffect_scalar_deleting_dtor

// @f4 0x142a940e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect

// @f4 0x142a94110
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AccumulatingValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AccumulatingValueModifierEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AccumulatingValueModifierEffect

// @f4 0x142a94120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect

// @f4 0x142a94130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect

// @f4 0x142a94140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect

// @f4 0x142a94150
namespace ns_init_DEG_15_AccumulatingValueModifierEffect {
extern float DEG_1_AccumulatingValueModifierEffect;
extern float real_41700000;
extern float DEG_15_AccumulatingValueModifierEffect;

void init_DEG_15_AccumulatingValueModifierEffect()
{
	DEG_15_AccumulatingValueModifierEffect = real_41700000 * DEG_1_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_DEG_15_AccumulatingValueModifierEffect

// @f4 0x142a94170
namespace ns_init_DEG_1_AccumulatingValueModifierEffect {
extern float DEG_TO_RAD_AccumulatingValueModifierEffect;
extern float DEG_1_AccumulatingValueModifierEffect;

void init_DEG_1_AccumulatingValueModifierEffect()
{
    DEG_1_AccumulatingValueModifierEffect = DEG_TO_RAD_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_DEG_1_AccumulatingValueModifierEffect

// @f4 0x142a94190
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AccumulatingValueModifierEffect {
extern unsigned char EmptyIdentifierSC_AccumulatingValueModifierEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AccumulatingValueModifierEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AccumulatingValueModifierEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AccumulatingValueModifierEffect

// @f4 0x142a941a0
namespace ns_init_accumulatorRegistrar {
extern unsigned char accumulatorRegistrar[];

void AccumulatingValueModifierEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ValueModifierEffect_CheckTarget();

void init_accumulatorRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(accumulatorRegistrar, 32, AccumulatingValueModifierEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_accumulatorRegistrar

// @f4 0x142a941d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_AccumulatingValueModifierEffect {
extern float fHk2BSScaleSC_AccumulatingValueModifierEffect;
extern float fBS2HkScaleSC_AccumulatingValueModifierEffect;

float init_bhkConvert_fBS2HkScaleSC_AccumulatingValueModifierEffect()
{
    fBS2HkScaleSC_AccumulatingValueModifierEffect = 1.0f / fHk2BSScaleSC_AccumulatingValueModifierEffect;
    return 1.0f / fHk2BSScaleSC_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AccumulatingValueModifierEffect

// @f4 0x142a941f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AccumulatingValueModifierEffect {
extern float DEG_15_AccumulatingValueModifierEffect;
extern float fMaxAngleToConsiderForwardC_AccumulatingValueModifierEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AccumulatingValueModifierEffect()
{
    fMaxAngleToConsiderForwardC_AccumulatingValueModifierEffect = DEG_15_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AccumulatingValueModifierEffect

// @f4 0x142a94210
namespace ns_init_Movement_Constants_fSmallAngleS_AccumulatingValueModifierEffect {
extern float DEG_1_AccumulatingValueModifierEffect;
extern float fSmallAngleS_AccumulatingValueModifierEffect;

void init_Movement_Constants_fSmallAngleS_AccumulatingValueModifierEffect()
{
    fSmallAngleS_AccumulatingValueModifierEffect = DEG_1_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AccumulatingValueModifierEffect

// @f4 0x142a94230
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AccumulatingValueModifierEffect {
extern float DEG_1_AccumulatingValueModifierEffect;
extern float fSmallAngleSpeedS_AccumulatingValueModifierEffect;

void init_Movement_Constants_fSmallAngleSpeedS_AccumulatingValueModifierEffect()
{
    fSmallAngleSpeedS_AccumulatingValueModifierEffect = DEG_1_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AccumulatingValueModifierEffect

// @f4 0x142a94250
namespace ns_init_bhkConvert_vBS2HkScaleSC_AccumulatingValueModifierEffect {
extern float fBS2HkScaleSC_AccumulatingValueModifierEffect;
extern float vBS2HkScaleSC_AccumulatingValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_1_AccumulatingValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_2_AccumulatingValueModifierEffect;

void init_bhkConvert_vBS2HkScaleSC_AccumulatingValueModifierEffect()
{
	vBS2HkScaleSC_AccumulatingValueModifierEffect = fBS2HkScaleSC_AccumulatingValueModifierEffect;
	vBS2HkScaleSC_m128_f32_1_AccumulatingValueModifierEffect = fBS2HkScaleSC_AccumulatingValueModifierEffect;
	vBS2HkScaleSC_m128_f32_2_AccumulatingValueModifierEffect = fBS2HkScaleSC_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AccumulatingValueModifierEffect

// @f4 0x142a94280
namespace ns_init_bhkConvert_vHk2BSScaleSC_AccumulatingValueModifierEffect {
extern float fHk2BSScaleSC_AccumulatingValueModifierEffect;
extern float vHk2BSScaleSC_AccumulatingValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_1_AccumulatingValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_2_AccumulatingValueModifierEffect;

void init_bhkConvert_vHk2BSScaleSC_AccumulatingValueModifierEffect()
{
	vHk2BSScaleSC_AccumulatingValueModifierEffect = fHk2BSScaleSC_AccumulatingValueModifierEffect;
	vHk2BSScaleSC_m128_f32_1_AccumulatingValueModifierEffect = fHk2BSScaleSC_AccumulatingValueModifierEffect;
	vHk2BSScaleSC_m128_f32_2_AccumulatingValueModifierEffect = fHk2BSScaleSC_AccumulatingValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AccumulatingValueModifierEffect

// @f4 0x142bd4710
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AccumulatingValueModifierEffect

// @f4 0x142bd4770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AccumulatingValueModifierEffect

// @f4 0x142bd4780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AccumulatingValueModifierEffect

// @f4 0x142bd4790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AccumulatingValueModifierEffect
