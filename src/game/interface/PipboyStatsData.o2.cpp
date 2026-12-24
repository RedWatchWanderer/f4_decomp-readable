// Functions of game/interface/PipboyStatsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <atomic>

// @f4 0x140c40510
namespace ns_lambda_3917b636_operator_call_PipboyStatsData {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PipboyStatsData(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyStatsData

// @f4 0x140c40560
namespace ns_lambda_4b841932_operator_call_PipboyStatsData {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PipboyStatsData(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyStatsData

// @f4 0x140c405b0
namespace ns_PipboyStatsData_ctor {
// addr: 0x140c405b0
// src: reasoned name PipboyStatsData constructor (PC_PDB_2019 0x140c405b0, class layout from the same build)

class PipboyArray;
class PipboyThrottleManager;
class PipboyValue;

extern char PipboyStatsData_vftable[];   // PipboyStatsData vtable, PipboyDataGroup part
extern char PipboyStatsData_vftable_2[];   // BSTEventSink<ActorValueEvents::ActorValueChangedEvent> part
extern char PipboyStatsData_vftable_3[];   // BSTEventSink<BGSInventoryListEvent::Event> part
extern char PipboyStatsData_vftable_4[];   // BSTEventSink<PlayerActiveEffectChanged::Event> part
extern char PipboyStatsData_vftable_5[];   // BSTEventSink<ConditionBoyEvent> part
extern char PipboyStatsData_vftable_6[];   // BSTEventSink<ActorItemEquipped::Event> part
extern char PipboyStatsData_vftable_7[];   // BSTEventSink<BGSInventoryItemEvent::Event> part
extern char BSTScatterTableKernel_deadbeef_199[];
extern char BSTScatterTableKernel_deadbeef_200[];

struct PipboyStatsData_140c405b0;

// PipboyDataGroup constructor
PipboyStatsData_140c405b0* PipboyDataGroup_ctor(PipboyStatsData_140c405b0* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct ScatterTable
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;      // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct PipboyStatsData_140c405b0
{
    void* vtbl00;                                  // 00
    uint8_t pad08[0x90];
    void* vtbl98;                                  // 98
    void* vtblA0;                                  // A0
    void* vtblA8;                                  // A8
    void* vtblB0;                                  // B0
    void* vtblB8;                                  // B8
    void* vtblC0;                                  // C0
    PipboyValue* rPlayerStatsObject;               // C8
    PipboyArray* pActiveEffectsArray;              // D0
    ScatterTable ActiveEffectsMap;        // D8
    ScatterTable ActiveEffectEntriesMap;  // 108
};

PipboyStatsData_140c405b0* PipboyStatsData_ctor(PipboyStatsData_140c405b0* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arStatsObject)
{
    PipboyDataGroup_ctor(apThis, arThrottleManager, arStatsObject);
    apThis->vtbl00 = PipboyStatsData_vftable;
    apThis->vtbl98 = PipboyStatsData_vftable_2;
    apThis->vtblA0 = PipboyStatsData_vftable_3;
    apThis->vtblA8 = PipboyStatsData_vftable_4;
    apThis->vtblB0 = PipboyStatsData_vftable_5;
    apThis->vtblB8 = PipboyStatsData_vftable_6;
    apThis->vtblC0 = PipboyStatsData_vftable_7;
    apThis->rPlayerStatsObject = &arStatsObject;
    apThis->pActiveEffectsArray = 0;
    ScatterTable* pA = &apThis->ActiveEffectsMap;
    pA->unk0C = 0;
    pA->unk10 = 0;
    pA->unk14 = 0;
    pA->unk18 = BSTScatterTableKernel_deadbeef_199;
    pA->unk28 = 0;
    ScatterTable* pB = &apThis->ActiveEffectEntriesMap;
    pB->unk0C = 0;
    pB->unk10 = 0;
    pB->unk14 = 0;
    pB->unk18 = BSTScatterTableKernel_deadbeef_200;
    pB->unk28 = 0;
    return apThis;
}
}   // namespace ns_PipboyStatsData_ctor

// @f4 0x140c40a40
namespace ns_PipboyStatsData_DoClearData {
struct Object2;
struct Object4;

struct PipboyStatsData
{
    uint8_t pad0[0xc8];
    void* mc8;
    Object2* pActiveEffectsArray;
    uint8_t padd8[0xc];
    int me4;
    int me8;
    int mec;
    uint8_t padf0[0x10];
    Object2* m100;
    uint8_t pad108[0xc];
    int m114;
    int m118;
    int m11c;
    uint8_t pad120[0x10];
    Object2* m130;
};

struct Object2
{
    Object4* m0;
    void* m8;
    void* m10;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject(void*, void*);
extern "C" void BSTScatterTableKernel_NoOpFunctor_PipboyDataManager_3(void*, void*);
extern "C" void PipboyObject_Clear(void*);

void PipboyStatsData_DoClearData(PipboyStatsData* a)
{
    Object2* entry;
    int count;
    a->pActiveEffectsArray = nullptr;
    entry = (&a->m100)[0];
    if (entry != nullptr)
    {
        count = a->me4;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject(entry, &entry->m8);
                    entry->m10 = nullptr;
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->me4 = 0;
    }
    a->me8 = a->me4;
    (&a->mec)[0] = a->me4;
    entry = a->m130;
    if (entry != nullptr)
    {
        count = a->m114;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_PipboyDataManager_3(entry, &entry->m8);
                    Object4* sp = entry->m0;
                    entry->m10 = nullptr;
                    if (sp != nullptr)
                    {
                        if (_InterlockedDecrement((long*)&sp->m8) == 0)
                        {
                            sp->vf0(1);
                        }
                    }
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->m114 = 0;
    }
    a->m118 = a->m114;
    (&a->m11c)[0] = a->m114;
    return PipboyObject_Clear(a->mc8);
}
}   // namespace ns_PipboyStatsData_DoClearData

// @f4 0x140c40b40
namespace ns_PipboyStatsData_DoClearSink {
class PlayerCharacter;

// src: reasoned (the data object seen as one of its event-sink bases: null stays null)
inline void* PipboyStatsSink(void* data, size_t offset) throw()
{
    return data ? static_cast<char*>(data) + offset : 0;
}

extern uint8_t* BSTSingletonSDMBase_pinstanceS_190;            // an event source (its dispatcher at +0x10)
extern PlayerCharacter* pPlayer_2;    // the player character (modding community: PlayerCharacter singleton)
void BSTEventSource_ConditionBoyEvent_UnregisterSink(void* dispatcher, void* sink);           // removes the sink
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(void* dispatcher, void* sink);           // removes the sink from the player's +0x60 dispatcher
void TESObjectREFR_UnregisterInventoryEventSink(PlayerCharacter* player, void* sink);    // removes the sink from the player
void PlayerActiveEffectChanged_UnregisterSink(void* sink);                             // removes the sink from its global source
void ActorItemEquipped_UnregisterSink(void* sink);                             // removes the sink from its global source
void BGSInventoryItemEvent_UnregisterSink(void* sink);                             // removes the sink from its global source

// src: RTTI (slot 3 of PipboyStatsData's vtable); the function's name is not known. Unregisters the data's event
// sinks (its bases at +0x98 to +0xC0) from their sources.
void PipboyStatsData_DoClearSink(void* data)
{
    void* sinkB0 = PipboyStatsSink(data, 0xb0);
    if (BSTSingletonSDMBase_pinstanceS_190) {
        BSTEventSource_ConditionBoyEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_190 + 0x10, sinkB0);
    }
    if (pPlayer_2) {
        BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(reinterpret_cast<char*>(pPlayer_2) + 0x60, PipboyStatsSink(data, 0x98));
        TESObjectREFR_UnregisterInventoryEventSink(pPlayer_2, PipboyStatsSink(data, 0xa0));
    }
    PlayerActiveEffectChanged_UnregisterSink(PipboyStatsSink(data, 0xa8));
    ActorItemEquipped_UnregisterSink(PipboyStatsSink(data, 0xb8));
    BGSInventoryItemEvent_UnregisterSink(PipboyStatsSink(data, 0xc0));
}
}   // namespace ns_PipboyStatsData_DoClearSink

// @f4 0x140c40c00
namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyStatsData_UpdateEntry(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatsData_ProcessEvent_PipboyStatsData(char* arg0, char* arg1)
{
    PipboyDataGroup_LockDataGroup((arg0 - 0x98));
    char* value2 = *reinterpret_cast<char**>(arg1);
    PipboyStatsData_UpdateEntry((arg0 - 0x98), value2);
    PipboyDataGroup_UnlockDataGroup((arg0 - 0x98));
    return 0;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData

// @f4 0x140c40c50
namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_2 {
struct FormRef {
    uint8_t unk00[0x14];
    uint32_t formId;      // 0x14
};

struct Event {
    uint16_t kind;        // 0x00
    uint16_t unk02;
    uint32_t signature;   // 0x04
    FormRef* form;   // 0x08
};

struct StatValue {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    uint8_t fields08[0x10];
    uint32_t current;     // 0x18
};

struct Sink {
    uint8_t unk00[0x28];
    void* values;         // 0x28
};

struct StatsData;
void PipboyDataGroup_LockDataGroup(StatsData* data);
void PipboyDataGroup_UnlockDataGroup(StatsData* data);

struct StatsData {
    uint8_t unk00[0xa0];
    Sink sink;  // 0xa0

    void Lock() { PipboyDataGroup_LockDataGroup(this); }
    void Unlock() { PipboyDataGroup_UnlockDataGroup(this); }
};

struct Player;

extern uint32_t hPlayer_2;
extern FormRef* StimpakObject_pForm;
extern FormRef* RadAwayObject_pForm;
extern Player* pPlayer_2;
extern uint8_t PipboyStatsData_StimpakCountKeySC;
extern uint8_t PipboyStatsData_RadawayCountKeySC;

StatValue* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(void* values, void* key);
uint32_t TESObjectREFR_GetInventoryObjectCount(Player* player, FormRef* form);

// Stores a new amount in the stat for KEY and notifies it when it changed.
static inline void SetStat(Sink* sink, void* key, uint32_t amount)
{
    StatValue* value = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(sink->values, key);
    if (value->current != amount) {
        value->current = amount;
        value->unk28();
    }
}

int PipboyStatsData_ProcessEvent_PipboyStatsData_2(Sink* sink, Event* event)
{
    if (event->signature == hPlayer_2 && event->kind != 4 && event->form) {
        StatsData* data = (StatsData*)((uint8_t*)sink - offsetof(StatsData, sink));
        data->Lock();
        uint32_t formId = event->form->formId;
        if (formId == StimpakObject_pForm->formId)
            SetStat(sink, &PipboyStatsData_StimpakCountKeySC, TESObjectREFR_GetInventoryObjectCount(pPlayer_2, StimpakObject_pForm));
        else if (formId == RadAwayObject_pForm->formId)
            SetStat(sink, &PipboyStatsData_RadawayCountKeySC, TESObjectREFR_GetInventoryObjectCount(pPlayer_2, RadAwayObject_pForm));
        data->Unlock();
    }
    return 0;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_2

// @f4 0x140c40d20
namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_3 {
// addr: 0x140c40d20
// src: reasoned from PC_PDB_2019 0x140c40d20

struct EffectSetting {
    char pad[0x70];
    uint32_t flags;
};

struct ActiveEffect {
    char pad[0x48];
    uint64_t effectId;
};

struct EffectPtr {
    ActiveEffect* ptr;
};

struct EffectEvent {
    EffectPtr spEffect;
    int eStatus;
};

struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct Sink {
    char pad0[0x3c];
    uint32_t mapCapacity;
    char pad1[0x48 - 0x40];
    void* mapSentinel;
    char pad2[0x58 - 0x50];
    HashEntry* mapBuckets;
};

extern "C" int nsPipboyStatsData_GetEffectIconID(EffectPtr const& effect);
extern "C" EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect const* effect);
extern "C" void PipboyDataGroup_LockDataGroup(void* obj);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* obj);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, uint64_t key, uint32_t flags);
extern "C" void PipboyStatsData_AddEffect(void* obj, EffectPtr const& effect);
extern "C" void PipboyStatsData_UpdateEffect(void* obj, EffectPtr const& effect);
extern "C" void PipboyStatsData_RemoveEffect(void* obj, EffectPtr const& effect);

int PipboyStatsData_ProcessEvent_PipboyStatsData_3(Sink* sink, EffectEvent const& arEvent, void*)
{
    int icon = nsPipboyStatsData_GetEffectIconID(arEvent.spEffect);

    if (arEvent.spEffect.ptr) {
        EffectSetting* setting = ActiveEffect_QEffectSetting(arEvent.spEffect.ptr);
        uint8_t shifted = static_cast<uint8_t>(setting->flags >> 15);
        if (!(shifted & 1) && icon != 0x3b) {
            char* obj = reinterpret_cast<char*>(sink) - 0xa8;
            PipboyDataGroup_LockDataGroup(obj);

            switch (arEvent.eStatus) {
            case 0:
                PipboyStatsData_AddEffect(obj, arEvent.spEffect);
                break;
            case 1:
                PipboyStatsData_RemoveEffect(obj, arEvent.spEffect);
                break;
            case 2: {
                uint64_t key = arEvent.spEffect.ptr->effectId;
                uint32_t crc;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);

                HashEntry* buckets = sink->mapBuckets;
                HashEntry* found = 0;
                if (buckets) {
                    uint32_t index = crc & (sink->mapCapacity - 1);
                    HashEntry* bucket = &buckets[index];
                    if (bucket && bucket->next) {
                        for (;;) {
                            if (bucket->key == key) {
                                found = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != sink->mapSentinel)
                                continue;
                            break;
                        }
                    }
                }
                if (!found)
                    PipboyStatsData_AddEffect(obj, arEvent.spEffect);
                else
                    PipboyStatsData_UpdateEffect(obj, arEvent.spEffect);
                break;
            }
            }

            PipboyDataGroup_UnlockDataGroup(obj);
        }
    }
    return 0;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_3

// @f4 0x140c40e30
namespace ns_PipboyStatsData_ProcessEvent_ConditionBoyEvent_BSTEventSource_ConditionBoyEvent {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* crc, const void* value, uint32_t seed);

// A map key: the address of a pooled string.
struct Unknown_Key {
    const char* data;
};

extern Unknown_Key PipboyStatsData_BodyFlagKeySC;
extern Unknown_Key PipboyStatsData_HeadFlagKeySC;

// A value the map holds; the class is not identified yet.
class Unknown_Value {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    void SetState(uint32_t value)
    {
        if (state != value) {
            state = value;
            Unk28();
        }
    }

    uint64_t unk08;
    uint64_t unk10;
    uint32_t state;
};

// A key and its value.
struct Unknown_Pair {
    const char* key;
    Unknown_Value* value;
};

// Points at a pair of the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Pair* pair) : pair(pair) {}

    Unknown_Pair* pair;
};

// One slot of the map.
struct Unknown_Entry {
    Unknown_Pair pair;
    Unknown_Entry* next;
};

// A hash map from pooled strings to values.  src: modding community (BSTScatterTable layout)
struct Unknown_Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;

    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool Find(const Unknown_Key& key, Unknown_Value*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key.data, 0);
        Unknown_Pair* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->pair.key == key.data) {
                        found = &entry->pair;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.pair != nullptr;
        if (result) {
            value = it.pair->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
struct Unknown_Holder {
    void* unk00;
    void* unk08;
    void* unk10;
    Unknown_Map values;
};

// The event: two optional values sharing one flag; the type is not identified yet.
struct Unknown_Event {
    uint32_t first;
    uint32_t second;
    bool valid;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const T& event, void* source);
};

// The primary part of the receiver; the class is not identified yet.
class Unknown_Base {
public:
    virtual ~Unknown_Base();

    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

// The receiver; the class is not identified yet.
class Unknown : public Unknown_Base, public BSTEventSink<Unknown_Event> {
public:
    virtual int ProcessEvent(const Unknown_Event& event, void* source);

    uint64_t unkb8;
    uint64_t unkc0;
    Unknown_Holder* holder;
};

// Copies the two values of the event into the two named entries, notifying each one that changes.
int Unknown::ProcessEvent(const Unknown_Event& event, void* source)
{
    PipboyDataGroup_LockDataGroup();
    uint32_t first = event.valid ? event.first : 0;
    Unknown_Value* firstValue = nullptr;
    holder->values.Find(PipboyStatsData_BodyFlagKeySC, firstValue);
    firstValue->SetState(first);
    uint32_t second = event.valid ? event.second : 0;
    Unknown_Value* secondValue = nullptr;
    holder->values.Find(PipboyStatsData_HeadFlagKeySC, secondValue);
    secondValue->SetState(second);
    PipboyDataGroup_UnlockDataGroup();
    return 0;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_ConditionBoyEvent_BSTEventSource_ConditionBoyEvent

// @f4 0x140c40fa0
namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_4 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};

extern unsigned char StimpakObject_pForm[];
extern unsigned char RadAwayObject_pForm[];
extern unsigned char PipboyStatsData_StimpakCountKeySC[];
extern unsigned char PipboyStatsData_RadawayCountKeySC[];
extern unsigned char pPlayer_2[];
__int64 TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
__int64 PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(__int64, __int64);

int PipboyStatsData_ProcessEvent_PipboyStatsData_4(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1012;
    __int64 v1015;
    __int64 v1029;
    __int64 v1030;
    __int64 v1035;
    __int64 v1044;
    __int64 v1045;
    __int64 v1058;
    unsigned int v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    __int64 v1088;
    unsigned int v1104;
    unsigned int v1106;
    v1004 = (__int64)((__int64)(*(__int64*)pPlayer_2));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 8) == v1004) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)((__int64)(*(__int64*)StimpakObject_pForm));
            if (v1007 != (__int64)0) {
                v1008 = (unsigned int)(*(int*)((char*)(v1007) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)(v1008)) {
                    v1009 = (unsigned char)((unsigned char)1);
                    v1010 = (unsigned int)((unsigned int)0);
                    goto L140c40fee;
                }
            }
            v1010 = (__int64)((__int64)(*(__int64*)RadAwayObject_pForm));
            v1009 = (unsigned char)((unsigned char)0);
            L140c40fee:;
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1010 != (__int64)0) {
                v1010 = (unsigned int)(*(int*)((char*)(v1010) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)((unsigned int)(v1010))) {
                    v1011 = (unsigned char)((unsigned char)1);
                    goto L140c41001;
                }
            }
            v1011 = (unsigned char)((unsigned char)0);
            L140c41001:;
            if (v1009 == (unsigned char)0) {
                if (v1011 == (unsigned char)0) {
                    v1012 = (unsigned int)((unsigned int)0);
                    return (int)((int)(v1012));
                }
            }
            v1015 = (__int64)((__int64)(a0) + (__int64)(-184));
            PipboyDataGroup_LockDataGroup((__int64)(v1015));
            v1029 = (__int64)((__int64)(*(__int64*)pPlayer_2));
            if (v1009 != (unsigned char)0) {
                v1030 = (__int64)((__int64)(*(__int64*)StimpakObject_pForm));
                v1035 = (__int64)TESObjectREFR_GetInventoryObjectCount((__int64)(v1029), (__int64)(v1030));
                v1044 = (__int64)((__int64)PipboyStatsData_StimpakCountKeySC);
            } else {
                v1045 = (__int64)((__int64)(*(__int64*)RadAwayObject_pForm));
                v1035 = (__int64)TESObjectREFR_GetInventoryObjectCount((__int64)(v1029), (__int64)(v1045));
                v1044 = (__int64)((__int64)PipboyStatsData_RadawayCountKeySC);
            }
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 16));
            v1059 = (unsigned int)((unsigned int)(v1035) + (unsigned int)(-1));
            v1064 = (__int64)PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData((__int64)(v1058), (__int64)(v1044));
            if ((int)*(int*)((char*)(v1064) + 24) != (int)(v1059)) {
                v1073 = (__int64)(*(__int64*)((char*)(v1064)));
                v1074 = (__int64)(v1064);
                *(int*)((char*)(v1064) + 24) = (int)(v1059);
                ((vc0*)(v1074))->s5();
            }
            v1088 = (__int64)(v1005 + (__int64)(-184));
            PipboyDataGroup_UnlockDataGroup((__int64)(v1088));
            v1104 = (unsigned int)((unsigned int)0);
            return (int)((int)(v1104));
        }
    }
    v1106 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1106));
}
}   // namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_4
