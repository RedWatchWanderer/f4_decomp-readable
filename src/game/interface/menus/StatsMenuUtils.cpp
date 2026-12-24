// Functions of game/interface/menus/StatsMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>

// @f4 0x140bc47e0
namespace ns_StatsMenuUtils_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_3917b636_operator_call

// @f4 0x140bc4830
namespace ns_StatsMenuUtils_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_StatsMenuUtils_lambda_4b841932_operator_call

// @f4 0x140bc4b40
namespace ns_nsStatsMenuUtils_ConditionBoyFunctor_operator_eq {
struct Value
{
    uint32_t component1;
    uint32_t component2;
};

bool nsStatsMenuUtils_ConditionBoyFunctor_operator_eq(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace ns_nsStatsMenuUtils_ConditionBoyFunctor_operator_eq

// @f4 0x140bc4ba0
namespace ns_nsStatsMenuUtils_ShowConditionBoyIrradiated {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class PlayerCharacter {
public:
    const ActorValueOwner& GetActorValueOwner() const
    {
        return *reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class ActorValue {
public:
    const ActorValueInfo& GetRads() const
    {
        return **reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const char*>(this) + 0x1D0);
    }
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern PlayerCharacter* pPlayer_2;
extern SettingT<GameSettingCollection> fLethalRads;

namespace nsStatsMenuUtils {
    // src: PC_PDB_2019 0x140bc4ba0
    bool ShowConditionBoyIrradiated()
    {
        const PlayerCharacter* player = pPlayer_2;
        const float lethalRads = fLethalRads.uValue.f;
        const float currentRads = player->GetActorValueOwner().GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetRads());
        return currentRads >= lethalRads * 0.6f;
    }
}
}   // namespace ns_nsStatsMenuUtils_ShowConditionBoyIrradiated

// @f4 0x140bc4f60
namespace ns_StatsMenuUtils_lambda_c70783ff_operator_call {
// <lambda_c70783ff1bf9097540d4719b1f9a7c76>::operator()
// src: PC_PDB_2019 0x140bc4f60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class EffectSetting
{
public:
    char pad00[0x70];
    unsigned int uiFlagsLo : 15;
    unsigned int bFlag15 : 1; // +0x70 bit 15
    unsigned int uiFlagsHi : 16;
};

struct Target
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual int GetType(); // slot 103 (+0x338)
    char pad08[0x1a8];
    void* p1b0; // +0x1b0
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    char pad00[0x48];
    struct Target* pTarget; // +0x48
    char pad50[0x34];
    unsigned int uiFlagsLo : 15;
    unsigned int bInactive : 1;       // +0x84 bit 15
    unsigned int uiFlagsHi : 16;
};

struct Lambda
{
    bool* pbFirst;
    bool* pbSecond;
    BSContainer::ForEachResult StatsMenuUtils_lambda_c70783ff_operator_call(ActiveEffect* const& arpEffect) const;
};

BSContainer::ForEachResult Lambda::StatsMenuUtils_lambda_c70783ff_operator_call(ActiveEffect* const& arpEffect) const
{
    if (arpEffect && (unsigned char)(arpEffect->bInactive ^ 1) & 1 && !(unsigned char)arpEffect->QEffectSetting()->bFlag15)
    {
        Target* pTarget = arpEffect->pTarget;
        *pbFirst = *pbFirst || (pTarget->GetType() == 7 && pTarget->p1b0 != 0);
        *pbSecond = *pbSecond || pTarget->GetType() == 10;
    }
    return (*pbFirst && *pbSecond) ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_StatsMenuUtils_lambda_c70783ff_operator_call

// @f4 0x140bc5040
namespace ns_StatsMenuUtils_lambda_d6f0c278_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_d6f0c278_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_d6f0c278_operator_call

// @f4 0x140bc50c0
namespace ns_StatsMenuUtils_lambda_a4944182_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_a4944182_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_a4944182_operator_call

// @f4 0x140bc5140
namespace ns_StatsMenuUtils_lambda_ff0014fd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_ff0014fd_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_ff0014fd_operator_call

// @f4 0x140bc51d0
namespace ns_StatsMenuUtils_lambda_cbd1e327_operator_call {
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
bool StatsMenuUtils_lambda_cbd1e327_operator_call(void* context, Entry** item)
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
}   // namespace ns_StatsMenuUtils_lambda_cbd1e327_operator_call

// @f4 0x140bc5220
namespace ns_StatsMenuUtils_lambda_cbd1e327_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_cbd1e327_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_StatsMenuUtils_lambda_cbd1e327_helper_func_cdecl

// @f4 0x140bc52a0
namespace ns_StatsMenuUtils_lambda_22e71a94_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StatsMenuUtils_lambda_22e71a94_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_StatsMenuUtils_lambda_22e71a94_operator_call

// @f4 0x140bc52c0
namespace ns_StatsMenuUtils_lambda_22e71a94_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StatsMenuUtils_lambda_22e71a94_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_StatsMenuUtils_lambda_22e71a94_helper_func_cdecl

// @f4 0x140bc5310
namespace ns_StatsMenuUtils_lambda_94b3dadf_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_94b3dadf_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_StatsMenuUtils_lambda_94b3dadf_operator_call

// @f4 0x140bc5360
namespace ns_StatsMenuUtils_lambda_94b3dadf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_94b3dadf_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_StatsMenuUtils_lambda_94b3dadf_helper_func_cdecl

// @f4 0x140bc53c0
namespace ns_BSTArray_ForEach_lambda_c70783ff {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int StatsMenuUtils_lambda_c70783ff_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_c70783ff(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = StatsMenuUtils_lambda_c70783ff_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c70783ff

// @f4 0x140bc5430
namespace ns_ActiveEffectList_ForEach_lambda_c70783ff {
class TESObjectREFR;

void BSTArray_ForEach_lambda_c70783ff(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_c70783ff();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_c70783ff()
{
    unk18++;
    BSTArray_ForEach_lambda_c70783ff(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_c70783ff

// @f4 0x140bc5450
namespace ns_MagicTarget_ForEachActiveEffect_lambda_c70783ff {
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

void BSTArray_ForEach_lambda_c70783ff(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_lambda_c70783ff(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_c70783ff(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_c70783ff

// @f4 0x140bc5490
namespace ns_ActorValue_QLEFT_MOBILITY_CONDITION {
// Record whose pointer at 0x128 is read here.
struct LookupRecord
{
    uint8_t header[0x128];
    void* value;  // 0x128
};

LookupRecord* BSTSingletonImplicit_ActorValue_QInstance(void* key);

// Looks the record up and returns its value at 0x128.
void* ActorValue_QLEFT_MOBILITY_CONDITION(void* key)
{
    return BSTSingletonImplicit_ActorValue_QInstance(key)->value;
}
}   // namespace ns_ActorValue_QLEFT_MOBILITY_CONDITION

// @f4 0x140bc54b0
namespace ns_ActorValue_QRIGHT_MOBILITY_CONDITION {
// ActorValue_QRIGHT_MOBILITY_CONDITION: the pointer at +0x208 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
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
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    void*    value;  // 208
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRIGHT_MOBILITY_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRIGHT_MOBILITY_CONDITION

// @f4 0x142a8bc00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils

// @f4 0x142a8bc30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StatsMenuUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StatsMenuUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StatsMenuUtils

// @f4 0x142a8bc40
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_StatsMenuUtils {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_StatsMenuUtils

// @f4 0x142a8bc90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils

// @f4 0x142a8bca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils

// @f4 0x142a8bcb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils

// @f4 0x142a8bcc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils

// @f4 0x142a8bcd0
namespace ns_init_DEG_15_StatsMenuUtils {
extern float DEG_1_StatsMenuUtils;
extern float DEG_15_StatsMenuUtils;

// Derives one global setting from another at startup.
void init_DEG_15_StatsMenuUtils()
{
    DEG_15_StatsMenuUtils = DEG_1_StatsMenuUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_StatsMenuUtils

// @f4 0x142a8bcf0
namespace ns_init_DEG_1_StatsMenuUtils {
extern float DEG_TO_RAD_StatsMenuUtils;
extern float DEG_1_StatsMenuUtils;

void init_DEG_1_StatsMenuUtils()
{
    DEG_1_StatsMenuUtils = DEG_TO_RAD_StatsMenuUtils;
}
}   // namespace ns_init_DEG_1_StatsMenuUtils

// @f4 0x142a8bd10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_StatsMenuUtils {
extern unsigned char EmptyIdentifierSC_StatsMenuUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StatsMenuUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StatsMenuUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_StatsMenuUtils

// @f4 0x142a8bd20
namespace ns_init_bhkConvert_fBS2HkScaleSC_StatsMenuUtils {
extern float fHk2BSScaleSC_StatsMenuUtils;
extern float fBS2HkScaleSC_StatsMenuUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_StatsMenuUtils()
{
    fBS2HkScaleSC_StatsMenuUtils = 1.0f / fHk2BSScaleSC_StatsMenuUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StatsMenuUtils

// @f4 0x142a8bd40
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StatsMenuUtils {
extern float DEG_15_StatsMenuUtils;
extern float fMaxAngleToConsiderForwardC_StatsMenuUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StatsMenuUtils()
{
    fMaxAngleToConsiderForwardC_StatsMenuUtils = DEG_15_StatsMenuUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StatsMenuUtils

// @f4 0x142a8bd60
namespace ns_init_Movement_Constants_fSmallAngleS_StatsMenuUtils {
extern float DEG_1_StatsMenuUtils;
extern float fSmallAngleS_StatsMenuUtils;

void init_Movement_Constants_fSmallAngleS_StatsMenuUtils()
{
    fSmallAngleS_StatsMenuUtils = DEG_1_StatsMenuUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StatsMenuUtils

// @f4 0x142a8bd80
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StatsMenuUtils {
extern float DEG_1_StatsMenuUtils;
extern float fSmallAngleSpeedS_StatsMenuUtils;

void init_Movement_Constants_fSmallAngleSpeedS_StatsMenuUtils()
{
    fSmallAngleSpeedS_StatsMenuUtils = DEG_1_StatsMenuUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StatsMenuUtils

// @f4 0x142a8bda0
namespace ns_init_bhkConvert_vBS2HkScaleSC_StatsMenuUtils {
extern float fBS2HkScaleSC_StatsMenuUtils;
extern float vBS2HkScaleSC_StatsMenuUtils;
extern float vBS2HkScaleSC_m128_f32_1_StatsMenuUtils;
extern float vBS2HkScaleSC_m128_f32_2_StatsMenuUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_StatsMenuUtils()
{
    vBS2HkScaleSC_StatsMenuUtils = fBS2HkScaleSC_StatsMenuUtils;
    vBS2HkScaleSC_m128_f32_1_StatsMenuUtils = fBS2HkScaleSC_StatsMenuUtils;
    vBS2HkScaleSC_m128_f32_2_StatsMenuUtils = fBS2HkScaleSC_StatsMenuUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StatsMenuUtils

// @f4 0x142a8bdd0
namespace ns_init_bhkConvert_vHk2BSScaleSC_StatsMenuUtils {
extern float fHk2BSScaleSC_StatsMenuUtils;
extern float vHk2BSScaleSC_StatsMenuUtils;
extern float vHk2BSScaleSC_m128_f32_1_StatsMenuUtils;
extern float vHk2BSScaleSC_m128_f32_2_StatsMenuUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_StatsMenuUtils()
{
    vHk2BSScaleSC_StatsMenuUtils = fHk2BSScaleSC_StatsMenuUtils;
    vHk2BSScaleSC_m128_f32_1_StatsMenuUtils = fHk2BSScaleSC_StatsMenuUtils;
    vHk2BSScaleSC_m128_f32_2_StatsMenuUtils = fHk2BSScaleSC_StatsMenuUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_StatsMenuUtils

// @f4 0x142bd0ab0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils

// @f4 0x142bd0b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils

// @f4 0x142bd0b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils

// @f4 0x142bd0b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils

// @f4 0x142bd0b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils
