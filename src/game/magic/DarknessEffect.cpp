// Functions of game/magic/DarknessEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x140c59fc0
namespace ns_lambda_3917b636_operator_call_DarknessEffect {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_DarknessEffect(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_DarknessEffect

// @f4 0x140c5a010
namespace ns_lambda_4b841932_operator_call_DarknessEffect {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_DarknessEffect(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_DarknessEffect

// @f4 0x140c5a060
namespace ns_DarknessEffect_ctor {
// vftable of DarknessEffect.  src: RTTI
extern const void* const DarknessEffect_vftable[];

struct Effect {
    const void* const* vftable;

    Effect* DarknessEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor_Actor_MagicItem_EffectItem(Effect* effect);

// src: RTTI - DarknessEffect constructor.
Effect* Effect::DarknessEffect_ctor()
{
    ValueModifierEffect_ctor_Actor_MagicItem_EffectItem(this);
    vftable = DarknessEffect_vftable;
    return this;
}
}   // namespace ns_DarknessEffect_ctor

// @f4 0x140c5a090
namespace ns_DarknessEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* DarknessEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor_Actor_MagicItem_EffectItem(void* mem, void* a, void* b, void* c);
}

struct _140c5a090_Tls {
    uint32_t prev;
    _140c5a090_Tls(uint32_t v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
    ~_140c5a090_Tls() { etMemContextS_2 = prev; }
};

struct _140c5a090_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    _140c5a090_Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _140c5a090_Obj* obj = (_140c5a090_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor_Actor_MagicItem_EffectItem(obj, a, b, c);
        obj->vtbl = DarknessEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_DarknessEffect_Instantiate

// @f4 0x140c5a200
namespace ns_DarknessEffect_Finish {
struct Menu;
struct MenuSource;
struct Movie;
struct MovieTarget;
struct MovieProperty;

struct MovieDispatch {
    void* movieMethods[140];
    MovieTarget* (*getTarget)(Movie*);
};

struct PropertyProvider;

struct PropertyDispatch {
    void* destroy;
    float (*readNumber)(PropertyProvider*, const MovieProperty*);
};

struct PropertyProvider {
    const PropertyDispatch* dispatch;
};

struct Movie {
    const MovieDispatch* dispatch;
    std::aligned_storage<0x50, 8>::type movieState;
    PropertyProvider properties;
};

struct Menu {
    std::aligned_storage<0x58, 8>::type menuState;
    MenuSource* source;
    std::aligned_storage<0x38, 8>::type propertyState;
    const MovieProperty* property;
};

void ValueModifierEffect_Finish(Menu*);
Movie* MagicTarget_GetTargetAsActor(MenuSource*);
void BSShaderManager_RecursiveSetForcedDarkness(MovieTarget*, float);

void DarknessEffect_Finish(Menu* menu)
{
    ValueModifierEffect_Finish(menu);
    if (menu->source) {
        Movie* movie = MagicTarget_GetTargetAsActor(menu->source);
        if (movie && movie->dispatch->getTarget(movie)) {
            const float percent = movie->properties.dispatch->readNumber(&movie->properties, menu->property);
            float opacity = 1.0f - percent * 0.01f;
            if (!(opacity >= 0.0f))
                opacity = 0.0f;
            else if (opacity > 1.0f)
                opacity = 1.0f;
            BSShaderManager_RecursiveSetForcedDarkness(movie->dispatch->getTarget(movie), opacity);
        }
    }
}
}   // namespace ns_DarknessEffect_Finish

// @f4 0x140c5a2c0
namespace ns_lambda_de44e442_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_de44e442_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_de44e442_operator_call

// @f4 0x140c5a340
namespace ns_lambda_6f99454c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6f99454c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_6f99454c_operator_call

// @f4 0x140c5a3d0
namespace ns_lambda_59fbdf6a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_59fbdf6a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_59fbdf6a_operator_call

// @f4 0x140c5a3f0
namespace ns_lambda_59fbdf6a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_59fbdf6a_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_59fbdf6a_helper_func_cdecl

// @f4 0x140c5a440
namespace ns_lambda_5cbae24d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5cbae24d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_5cbae24d_operator_call

// @f4 0x140c5a490
namespace ns_lambda_5cbae24d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5cbae24d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_5cbae24d_helper_func_cdecl

// @f4 0x140c5a500
namespace ns_DarknessEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DarknessEffect;

void ActiveEffect_dtor(DarknessEffect* object);  // DarknessEffect's destructor

// src: RTTI (slot 0 of DarknessEffect's vtable, .?AVDarknessEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DarknessEffect* object, unsigned int flags)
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
}   // namespace ns_DarknessEffect_scalar_deleting_dtor

// @f4 0x142a952c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect

// @f4 0x142a952f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DarknessEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DarknessEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DarknessEffect

// @f4 0x142a95300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect

// @f4 0x142a95310
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2

// @f4 0x142a95320
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3

// @f4 0x142a95330
namespace ns_init_DEG_15_DarknessEffect {
extern float DEG_1_DarknessEffect;
extern float real_41700000;
extern float DEG_15_DarknessEffect;

void init_DEG_15_DarknessEffect()
{
	DEG_15_DarknessEffect = real_41700000 * DEG_1_DarknessEffect;
}
}   // namespace ns_init_DEG_15_DarknessEffect

// @f4 0x142a95350
namespace ns_init_DEG_1_DarknessEffect {
extern float DEG_TO_RAD_DarknessEffect;
extern float DEG_1_DarknessEffect;

void init_DEG_1_DarknessEffect()
{
    DEG_1_DarknessEffect = DEG_TO_RAD_DarknessEffect;
}
}   // namespace ns_init_DEG_1_DarknessEffect

// @f4 0x142a95370
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DarknessEffect {
extern unsigned char EmptyIdentifierSC_DarknessEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DarknessEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_DarknessEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DarknessEffect

// @f4 0x142a95380
namespace ns_init_darknessRegistrar {
extern unsigned char darknessRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void DarknessEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_darknessRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(darknessRegistrar, 13, DarknessEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_darknessRegistrar

// @f4 0x142a953b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_DarknessEffect {
extern float fHk2BSScaleSC_DarknessEffect;
extern float fBS2HkScaleSC_DarknessEffect;

float init_bhkConvert_fBS2HkScaleSC_DarknessEffect()
{
    fBS2HkScaleSC_DarknessEffect = 1.0f / fHk2BSScaleSC_DarknessEffect;
    return 1.0f / fHk2BSScaleSC_DarknessEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DarknessEffect

// @f4 0x142a953d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DarknessEffect {
extern float DEG_15_DarknessEffect;
extern float fMaxAngleToConsiderForwardC_DarknessEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DarknessEffect()
{
    fMaxAngleToConsiderForwardC_DarknessEffect = DEG_15_DarknessEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DarknessEffect

// @f4 0x142a953f0
namespace ns_init_Movement_Constants_fSmallAngleS_DarknessEffect {
extern float DEG_1_DarknessEffect;
extern float fSmallAngleS_DarknessEffect;

void init_Movement_Constants_fSmallAngleS_DarknessEffect()
{
    fSmallAngleS_DarknessEffect = DEG_1_DarknessEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DarknessEffect

// @f4 0x142a95410
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DarknessEffect {
extern float DEG_1_DarknessEffect;
extern float fSmallAngleSpeedS_DarknessEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DarknessEffect()
{
    fSmallAngleSpeedS_DarknessEffect = DEG_1_DarknessEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DarknessEffect

// @f4 0x142a95430
namespace ns_init_bhkConvert_vBS2HkScaleSC_DarknessEffect {
extern float fBS2HkScaleSC_DarknessEffect;
extern float vBS2HkScaleSC_DarknessEffect;
extern float vBS2HkScaleSC_m128_f32_1_DarknessEffect;
extern float vBS2HkScaleSC_m128_f32_2_DarknessEffect;

void init_bhkConvert_vBS2HkScaleSC_DarknessEffect()
{
	vBS2HkScaleSC_DarknessEffect = fBS2HkScaleSC_DarknessEffect;
	vBS2HkScaleSC_m128_f32_1_DarknessEffect = fBS2HkScaleSC_DarknessEffect;
	vBS2HkScaleSC_m128_f32_2_DarknessEffect = fBS2HkScaleSC_DarknessEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DarknessEffect

// @f4 0x142a95460
namespace ns_init_bhkConvert_vHk2BSScaleSC_DarknessEffect {
extern float fHk2BSScaleSC_DarknessEffect;
extern float vHk2BSScaleSC_DarknessEffect;
extern float vHk2BSScaleSC_m128_f32_1_DarknessEffect;
extern float vHk2BSScaleSC_m128_f32_2_DarknessEffect;

void init_bhkConvert_vHk2BSScaleSC_DarknessEffect()
{
	vHk2BSScaleSC_DarknessEffect = fHk2BSScaleSC_DarknessEffect;
	vHk2BSScaleSC_m128_f32_1_DarknessEffect = fHk2BSScaleSC_DarknessEffect;
	vHk2BSScaleSC_m128_f32_2_DarknessEffect = fHk2BSScaleSC_DarknessEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DarknessEffect

// @f4 0x142bd4d20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect

// @f4 0x142bd4d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect

// @f4 0x142bd4d90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_2

// @f4 0x142bd4da0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DarknessEffect_3
