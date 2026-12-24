// Functions of game/magic/CureEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x140c58f60
namespace ns_lambda_3917b636_operator_call_CureEffect {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CureEffect(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CureEffect

// @f4 0x140c58fb0
namespace ns_lambda_4b841932_operator_call_CureEffect {
struct FormTrackingRecord {
    void* dispatch;
    uint32_t unknown08;
    volatile uint32_t flags;
};

class FormTrackingRegistry;
class TrackedFormSet;

extern FormTrackingRegistry* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(TrackedFormSet* set, FormTrackingRecord* record);

// src: reasoned name from filtering two form flag categories before adding the record.
bool TrackSelectedFormCategories(void*, FormTrackingRecord* const& source)
{
    FormTrackingRecord* record = source;
    FormTrackingRegistry* registry = BSTSingletonSDMBase_pinstanceS_4;
    const uint32_t category = record->flags & 0x70000000u;
    if (((category - 0x10000000u) & 0xefffffffu) == 0) {
        TrackedFormSet* tracked = reinterpret_cast<TrackedFormSet*>(
            reinterpret_cast<unsigned char*>(registry) + 0x100);
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(tracked, record);
        (void)record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CureEffect

// @f4 0x140c59000
namespace ns_CureEffect_ctor_Actor_MagicItem_EffectItem_MagicSystem_SpellType {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* CureEffect_vftable[];
void ActiveEffect_ctor();

Object* CureEffect_ctor_Actor_MagicItem_EffectItem_MagicSystem_SpellType(Object* apThis, void*, void*, void*, unsigned int auiArg4)
{
	ActiveEffect_ctor();
	apThis->pVtable = CureEffect_vftable;
	apThis->u9c = 0xffffffff;
	apThis->u98 = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace ns_CureEffect_ctor_Actor_MagicItem_EffectItem_MagicSystem_SpellType

// @f4 0x140c59040
namespace ns_CureEffect_ctor_Actor_MagicItem_EffectItem_EffectArchetypes_ArchetypeID {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* CureEffect_vftable[];
void ActiveEffect_ctor();

Object* CureEffect_ctor_Actor_MagicItem_EffectItem_EffectArchetypes_ArchetypeID(Object* apThis, void*, void*, void*, unsigned int auiArg4)
{
	ActiveEffect_ctor();
	apThis->pVtable = CureEffect_vftable;
	apThis->u98 = 0;
	apThis->u9c = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace ns_CureEffect_ctor_Actor_MagicItem_EffectItem_EffectArchetypes_ArchetypeID

// @f4 0x140c59240
namespace ns_CureEffect_InstantiateCureAddiction {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

class MagicItem;
class ActiveEffectBase_ActiveEffect_ctor {
public:
    ActiveEffectBase_ActiveEffect_ctor(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class CureEffect : public ActiveEffectBase_ActiveEffect_ctor {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    CureEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_ActiveEffect_ctor(caster, target, effect), flags98(10), flags9c(0xffffffff) {}
    virtual ~CureEffect() {}
    uint32_t flags98;
    uint32_t flags9c;
};

CureEffect* CureEffect_InstantiateCureAddiction(void* caster, void* target, void* effect)
{
    ContextSave context(0x5c);
    CureEffect* result = new CureEffect(caster, target, effect);
    context.Restore();
    return result;
}
}   // namespace ns_CureEffect_InstantiateCureAddiction

// @f4 0x140c59400
namespace ns_CureEffect_Start {
// Starts a cure: dispels from the target by the value at +0x98 when the value at +0x9C is -1, otherwise by the value at +0x9C.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    void Dispel(int32_t value);              // dispels by one kind of value
    void Dispel(int32_t value, bool option);   // dispels by another
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (CureEffect)
class CureEffect : public ActiveEffect
{
public:
    void Start();

    unsigned char unknown060[0x38];
    int32_t unknown098;   // 098
    int32_t unknown09C;   // 09C
};

void CureEffect::Start()
{
    if (unknown09C == -1)
        target->Dispel(unknown098);
    else
        target->Dispel(unknown09C, false);
}
}   // namespace ns_CureEffect_Start

// @f4 0x140c59430
namespace ns_lambda_062d597c_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_062d597c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_062d597c_ctor

// @f4 0x140c59440
namespace ns_lambda_062d597c_operator_call {
struct Manager;
struct Object;
struct ObjectQueue;

extern Manager* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(ObjectQueue* queue, Object* object, uint32_t flags);

// Hands a non-null object to the manager's queue at +0x200 together with
// the entry's flags; always returns false.
bool lambda_062d597c_operator_call(const uint32_t* flags, Object* const* object)
{
    Object* current = *object;
    if (current)
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200), current, *flags);
    return false;
}
}   // namespace ns_lambda_062d597c_operator_call

// @f4 0x140c594c0
namespace ns_lambda_cf7d85b7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cf7d85b7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_cf7d85b7_operator_call

// @f4 0x140c59550
namespace ns_lambda_ef5a3b1c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_ef5a3b1c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_ef5a3b1c_operator_call

// @f4 0x140c59570
namespace ns_lambda_ef5a3b1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_ef5a3b1c_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_ef5a3b1c_helper_func_cdecl

// @f4 0x140c595c0
namespace ns_lambda_bcc02ac3_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bcc02ac3_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_bcc02ac3_operator_call

// @f4 0x140c59610
namespace ns_lambda_bcc02ac3_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bcc02ac3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_bcc02ac3_helper_func_cdecl

// @f4 0x140c59680
namespace ns_CureEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CureEffect;

void ActiveEffect_dtor(CureEffect* object);  // CureEffect's destructor

// src: RTTI (slot 0 of CureEffect's vtable, .?AVCureEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CureEffect* object, unsigned int flags)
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
}   // namespace ns_CureEffect_scalar_deleting_dtor

// @f4 0x142a94e90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect

// @f4 0x142a94ec0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CureEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CureEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CureEffect

// @f4 0x142a94ed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CureEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CureEffect

// @f4 0x142a94ee0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2

// @f4 0x142a94ef0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3

// @f4 0x142a94f00
namespace ns_init_DEG_15_CureEffect {
extern float DEG_1_CureEffect;
extern float real_41700000;
extern float DEG_15_CureEffect;

void init_DEG_15_CureEffect()
{
	DEG_15_CureEffect = real_41700000 * DEG_1_CureEffect;
}
}   // namespace ns_init_DEG_15_CureEffect

// @f4 0x142a94f20
namespace ns_init_DEG_1_CureEffect {
extern float DEG_TO_RAD_CureEffect;
extern float DEG_1_CureEffect;

void init_DEG_1_CureEffect()
{
    DEG_1_CureEffect = DEG_TO_RAD_CureEffect;
}
}   // namespace ns_init_DEG_1_CureEffect

// @f4 0x142a94f40
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CureEffect {
extern unsigned char EmptyIdentifierSC_CureEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CureEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CureEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CureEffect

// @f4 0x142a94f50
namespace ns_init_cureAddictionRegistrar {
extern unsigned char cureAddictionRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureAddiction();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureAddictionRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cureAddictionRegistrar, 28, CureEffect_InstantiateCureAddiction, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_cureAddictionRegistrar

// @f4 0x142a94f80
namespace ns_init_cureDiseaseRegistrar {
extern unsigned char cureDiseaseRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureDisease();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureDiseaseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cureDiseaseRegistrar, 3, CureEffect_InstantiateCureDisease, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_cureDiseaseRegistrar

// @f4 0x142a94fb0
namespace ns_init_cureParalysisRegistrar {
extern unsigned char cureParalysisRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureParalysis();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureParalysisRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cureParalysisRegistrar, 27, CureEffect_InstantiateCureParalysis, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_cureParalysisRegistrar

// @f4 0x142a94fe0
namespace ns_init_curePoisonRegistrar {
extern unsigned char curePoisonRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCurePoison();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_curePoisonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(curePoisonRegistrar, 29, CureEffect_InstantiateCurePoison, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_curePoisonRegistrar

// @f4 0x142a95010
namespace ns_init_bhkConvert_fBS2HkScaleSC_CureEffect {
extern float fHk2BSScaleSC_CureEffect;
extern float fBS2HkScaleSC_CureEffect;

float init_bhkConvert_fBS2HkScaleSC_CureEffect()
{
    fBS2HkScaleSC_CureEffect = 1.0f / fHk2BSScaleSC_CureEffect;
    return 1.0f / fHk2BSScaleSC_CureEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CureEffect

// @f4 0x142a95030
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CureEffect {
extern float DEG_15_CureEffect;
extern float fMaxAngleToConsiderForwardC_CureEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CureEffect()
{
    fMaxAngleToConsiderForwardC_CureEffect = DEG_15_CureEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CureEffect

// @f4 0x142a95050
namespace ns_init_Movement_Constants_fSmallAngleS_CureEffect {
extern float DEG_1_CureEffect;
extern float fSmallAngleS_CureEffect;

void init_Movement_Constants_fSmallAngleS_CureEffect()
{
    fSmallAngleS_CureEffect = DEG_1_CureEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CureEffect

// @f4 0x142a95070
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CureEffect {
extern float DEG_1_CureEffect;
extern float fSmallAngleSpeedS_CureEffect;

void init_Movement_Constants_fSmallAngleSpeedS_CureEffect()
{
    fSmallAngleSpeedS_CureEffect = DEG_1_CureEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CureEffect

// @f4 0x142a95090
namespace ns_init_bhkConvert_vBS2HkScaleSC_CureEffect {
extern float fBS2HkScaleSC_CureEffect;
extern float vBS2HkScaleSC_CureEffect;
extern float vBS2HkScaleSC_m128_f32_1_CureEffect;
extern float vBS2HkScaleSC_m128_f32_2_CureEffect;

void init_bhkConvert_vBS2HkScaleSC_CureEffect()
{
	vBS2HkScaleSC_CureEffect = fBS2HkScaleSC_CureEffect;
	vBS2HkScaleSC_m128_f32_1_CureEffect = fBS2HkScaleSC_CureEffect;
	vBS2HkScaleSC_m128_f32_2_CureEffect = fBS2HkScaleSC_CureEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CureEffect

// @f4 0x142a950c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CureEffect {
extern float fHk2BSScaleSC_CureEffect;
extern float vHk2BSScaleSC_CureEffect;
extern float vHk2BSScaleSC_m128_f32_1_CureEffect;
extern float vHk2BSScaleSC_m128_f32_2_CureEffect;

void init_bhkConvert_vHk2BSScaleSC_CureEffect()
{
	vHk2BSScaleSC_CureEffect = fHk2BSScaleSC_CureEffect;
	vHk2BSScaleSC_m128_f32_1_CureEffect = fHk2BSScaleSC_CureEffect;
	vHk2BSScaleSC_m128_f32_2_CureEffect = fHk2BSScaleSC_CureEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CureEffect

// @f4 0x142bd4c00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect

// @f4 0x142bd4c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect

// @f4 0x142bd4c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_2

// @f4 0x142bd4c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CureEffect_3
