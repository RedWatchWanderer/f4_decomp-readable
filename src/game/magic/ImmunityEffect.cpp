// Functions of game/magic/ImmunityEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140c5f790
namespace ns_lambda_3763db3e_ctor_ImmunityEffect {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_ImmunityEffect(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_ImmunityEffect

// @f4 0x140c5f7b0
namespace ns_lambda_3763db3e_operator_call_ImmunityEffect {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_ImmunityEffect(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_ImmunityEffect(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_ImmunityEffect

// @f4 0x140c5f7f0
namespace ns_lambda_3917b636_ctor_ImmunityEffect {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_ImmunityEffect(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_ImmunityEffect

// @f4 0x140c5f800
namespace ns_lambda_3917b636_operator_call_ImmunityEffect {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_ImmunityEffect(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ImmunityEffect

// @f4 0x140c5f850
namespace ns_lambda_4b841932_operator_call_ImmunityEffect {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_4;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char lambda_4b841932_operator_call_ImmunityEffect(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace ns_lambda_4b841932_operator_call_ImmunityEffect

// @f4 0x140c5f8b0
namespace ns_lambda_6063a572_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_2;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140c5f8b0 {
    uint32_t id;

    bool lambda_6063a572_operator_call(void* const* object);
};

bool Visitor140c5f8b0::lambda_6063a572_operator_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->handles, *object, id);
    }
    return false;
}
}   // namespace ns_lambda_6063a572_operator_call

// @f4 0x140c5f930
namespace ns_lambda_0e4356ef_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0e4356ef_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_0e4356ef_operator_call

// @f4 0x140c5f9b0
namespace ns_lambda_a18914ab_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a18914ab_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a18914ab_operator_call

// @f4 0x140c5fa40
namespace ns_lambda_baaff5bf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_baaff5bf_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_baaff5bf_operator_call

// @f4 0x140c5fa60
namespace ns_lambda_baaff5bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_baaff5bf_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_baaff5bf_helper_func_cdecl

// @f4 0x140c5fab0
namespace ns_lambda_5a00c5f8_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5a00c5f8_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_5a00c5f8_operator_call

// @f4 0x140c5fb00
namespace ns_lambda_5a00c5f8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5a00c5f8_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_5a00c5f8_helper_func_cdecl

// @f4 0x140c5fb60
namespace ns_lambda_aeed3b54_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aeed3b54_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_aeed3b54_operator_call

// @f4 0x140c5fbb0
namespace ns_lambda_aeed3b54_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aeed3b54_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_aeed3b54_helper_func_cdecl

// @f4 0x140c5fc10
namespace ns_ImmunityEffect_ctor {
void ValueModifierEffect_ctor_Actor_MagicItem_EffectItem();
char* ActiveEffect_QEffectSetting(char*);
extern char ImmunityEffect_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ImmunityEffect_ctor(char* arg0)
{
    ValueModifierEffect_ctor_Actor_MagicItem_EffectItem();
    *reinterpret_cast<char**>(arg0) = ImmunityEffect_vftable;
    char* result2 = ActiveEffect_QEffectSetting(arg0);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x78));
    if (value3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((value3 + 0x1A));
        if (value4 == 0xC) {
            char* value5 = *reinterpret_cast<char**>((value3 + 0x20));
            *reinterpret_cast<char**>((arg0 + 0x98)) = value5;
        }
    }
    return arg0;
}
}   // namespace ns_ImmunityEffect_ctor

// @f4 0x140c5fc70
namespace ns_ImmunityEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ImmunityEffect;

void ActiveEffect_dtor(ImmunityEffect* object);  // ImmunityEffect's destructor

// src: RTTI (slot 0 of ImmunityEffect's vtable, .?AVImmunityEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ImmunityEffect* object, unsigned int flags)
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
}   // namespace ns_ImmunityEffect_scalar_deleting_dtor

// @f4 0x140c5fcd0
namespace ns_ImmunityEffect_Instantiate {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* ImmunityEffect_vftable[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall ValueModifierEffect_ctor_Actor_MagicItem_EffectItem(void* mem, void* a, void* b, void* c);
struct Setting* __fastcall ActiveEffect_QEffectSetting(void* obj);
}

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[5];
    uint64_t f20;
};

struct Setting {
    uint8_t pad00[0x78];
    Form* form;
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct Effect {
    void* vtbl;
    uint8_t pad08[0x90];
    uint64_t f98;
};

// Allocates and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5fcd0
void* CreateEffect(void* a, void* b, void* c) {
    AutoTag guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Effect* obj = reinterpret_cast<Effect*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false));
    if (obj) {
        ValueModifierEffect_ctor_Actor_MagicItem_EffectItem(obj, a, b, c);
        obj->vtbl = ImmunityEffect_vftable;
        Form* form = ActiveEffect_QEffectSetting(obj)->form;
        if (form && form->formType == 0xc) {
            obj->f98 = form->f20;
        }
        return obj;
    }
    return 0;
}
}   // namespace ns_ImmunityEffect_Instantiate

// @f4 0x142a96140
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect

// @f4 0x142a96170
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ImmunityEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ImmunityEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ImmunityEffect

// @f4 0x142a96180
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect

// @f4 0x142a96190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2

// @f4 0x142a961a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3

// @f4 0x142a961b0
namespace ns_init_DEG_15_ImmunityEffect {
extern float DEG_1_ImmunityEffect;
extern float real_41700000;
extern float DEG_15_ImmunityEffect;

void init_DEG_15_ImmunityEffect()
{
	DEG_15_ImmunityEffect = real_41700000 * DEG_1_ImmunityEffect;
}
}   // namespace ns_init_DEG_15_ImmunityEffect

// @f4 0x142a961d0
namespace ns_init_DEG_1_ImmunityEffect {
extern float DEG_TO_RAD_ImmunityEffect;
extern float DEG_1_ImmunityEffect;

void init_DEG_1_ImmunityEffect()
{
    DEG_1_ImmunityEffect = DEG_TO_RAD_ImmunityEffect;
}
}   // namespace ns_init_DEG_1_ImmunityEffect

// @f4 0x142a961f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ImmunityEffect {
extern unsigned char EmptyIdentifierSC_ImmunityEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ImmunityEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ImmunityEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ImmunityEffect

// @f4 0x142a96200
namespace ns_init_bhkConvert_fBS2HkScaleSC_ImmunityEffect {
extern float fHk2BSScaleSC_ImmunityEffect;
extern float fBS2HkScaleSC_ImmunityEffect;

float init_bhkConvert_fBS2HkScaleSC_ImmunityEffect()
{
    fBS2HkScaleSC_ImmunityEffect = 1.0f / fHk2BSScaleSC_ImmunityEffect;
    return 1.0f / fHk2BSScaleSC_ImmunityEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ImmunityEffect

// @f4 0x142a96220
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ImmunityEffect {
extern float DEG_15_ImmunityEffect;
extern float fMaxAngleToConsiderForwardC_ImmunityEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ImmunityEffect()
{
    fMaxAngleToConsiderForwardC_ImmunityEffect = DEG_15_ImmunityEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ImmunityEffect

// @f4 0x142a96240
namespace ns_init_Movement_Constants_fSmallAngleS_ImmunityEffect {
extern float DEG_1_ImmunityEffect;
extern float fSmallAngleS_ImmunityEffect;

void init_Movement_Constants_fSmallAngleS_ImmunityEffect()
{
    fSmallAngleS_ImmunityEffect = DEG_1_ImmunityEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ImmunityEffect

// @f4 0x142a96260
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ImmunityEffect {
extern float DEG_1_ImmunityEffect;
extern float fSmallAngleSpeedS_ImmunityEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ImmunityEffect()
{
    fSmallAngleSpeedS_ImmunityEffect = DEG_1_ImmunityEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ImmunityEffect

// @f4 0x142a96280
namespace ns_init_immunityRegistrar {
extern unsigned char immunityRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void ImmunityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_immunityRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(immunityRegistrar, 46, ImmunityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_immunityRegistrar

// @f4 0x142a962b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_ImmunityEffect {
extern float fBS2HkScaleSC_ImmunityEffect;
extern float vBS2HkScaleSC_ImmunityEffect;
extern float vBS2HkScaleSC_m128_f32_1_ImmunityEffect;
extern float vBS2HkScaleSC_m128_f32_2_ImmunityEffect;

void init_bhkConvert_vBS2HkScaleSC_ImmunityEffect()
{
	vBS2HkScaleSC_ImmunityEffect = fBS2HkScaleSC_ImmunityEffect;
	vBS2HkScaleSC_m128_f32_1_ImmunityEffect = fBS2HkScaleSC_ImmunityEffect;
	vBS2HkScaleSC_m128_f32_2_ImmunityEffect = fBS2HkScaleSC_ImmunityEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ImmunityEffect

// @f4 0x142a962e0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ImmunityEffect {
extern float fHk2BSScaleSC_ImmunityEffect;
extern float vHk2BSScaleSC_ImmunityEffect;
extern float vHk2BSScaleSC_m128_f32_1_ImmunityEffect;
extern float vHk2BSScaleSC_m128_f32_2_ImmunityEffect;

void init_bhkConvert_vHk2BSScaleSC_ImmunityEffect()
{
	vHk2BSScaleSC_ImmunityEffect = fHk2BSScaleSC_ImmunityEffect;
	vHk2BSScaleSC_m128_f32_1_ImmunityEffect = fHk2BSScaleSC_ImmunityEffect;
	vHk2BSScaleSC_m128_f32_2_ImmunityEffect = fHk2BSScaleSC_ImmunityEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ImmunityEffect

// @f4 0x142bd51a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ImmunityEffect

// @f4 0x142bd5200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect

// @f4 0x142bd5210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_2

// @f4 0x142bd5220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImmunityEffect_3
