// Functions of game/magic/NightEyeEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140c76d90
namespace ns_NightEyeEffect_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* NightEyeEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_NightEyeEffect_lambda_3763db3e_ctor

// @f4 0x140c76db0
namespace ns_NightEyeEffect_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool NightEyeEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::NightEyeEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_NightEyeEffect_lambda_3763db3e_operator_call

// @f4 0x140c76df0
namespace ns_NightEyeEffect_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ValueModifierEffect_ctor(ConstructedObject* object);

extern const char NightEyeEffect_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NightEyeEffect_ctor(ConstructedObject* object)
{
    ValueModifierEffect_ctor(object);
    object->vtable = &NightEyeEffect_vftable;
    return object;
}
}   // namespace ns_NightEyeEffect_ctor

// @f4 0x140c76e20
namespace ns_NightEyeEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* NightEyeEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = NightEyeEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_NightEyeEffect_Instantiate

// @f4 0x140c76ef0
namespace ns_NightEyeEffect_Update {
void ValueModifierEffect_Update();

void NightEyeEffect_Update(void)
{
    ValueModifierEffect_Update();
    return;
}
}   // namespace ns_NightEyeEffect_Update

// @f4 0x140c76f00
namespace ns_NightEyeEffect_Start {
struct Target;

struct Provider
{
    virtual void unk00();
    virtual void unk01();
    virtual Target* GetTarget(); // slot 2
};

struct Object
{
    Target* NightEyeEffect_Start();
    void              ValueModifierEffect_Start(); // refreshes the state

    uint8_t             unk00[0x58];
    Provider* provider; // 0x58
    uint8_t             unk60[0x20];
    float               scale;    // 0x80
};

// Resets the scale, refreshes, and returns the provider's target.
Target* Object::NightEyeEffect_Start()
{
    scale = 1.0f;
    ValueModifierEffect_Start();
    if (provider->GetTarget())
    {
        return provider->GetTarget();
    }
    return NULL;
}
}   // namespace ns_NightEyeEffect_Start

// @f4 0x140c76f50
namespace ns_NightEyeEffect_Finish {
void ValueModifierEffect_Finish();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NightEyeEffect_Finish(char* arg0)
{
    ValueModifierEffect_Finish();
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
    char* value3 = *reinterpret_cast<char**>(value2);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x58));
        char* value6 = *reinterpret_cast<char**>(value5);
        (*reinterpret_cast<void (***)(char*)>(value5))[2](value5);
    }
}
}   // namespace ns_NightEyeEffect_Finish

// @f4 0x140c76fa0
namespace ns_NightEyeEffect_lambda_5717fb0f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool NightEyeEffect_lambda_5717fb0f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NightEyeEffect_lambda_5717fb0f_operator_call

// @f4 0x140c77020
namespace ns_NightEyeEffect_lambda_2ecf57ab_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool NightEyeEffect_lambda_2ecf57ab_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NightEyeEffect_lambda_2ecf57ab_operator_call

// @f4 0x140c770b0
namespace ns_NightEyeEffect_lambda_2f33a1c0_operator_call {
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
bool NightEyeEffect_lambda_2f33a1c0_operator_call(void* context, Entry** item)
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
}   // namespace ns_NightEyeEffect_lambda_2f33a1c0_operator_call

// @f4 0x140c77100
namespace ns_NightEyeEffect_lambda_2f33a1c0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NightEyeEffect_lambda_2f33a1c0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_NightEyeEffect_lambda_2f33a1c0_helper_func_cdecl

// @f4 0x140c77180
namespace ns_NightEyeEffect_lambda_2b6b1e87_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NightEyeEffect_lambda_2b6b1e87_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_NightEyeEffect_lambda_2b6b1e87_operator_call

// @f4 0x140c771a0
namespace ns_NightEyeEffect_lambda_2b6b1e87_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool NightEyeEffect_lambda_2b6b1e87_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_NightEyeEffect_lambda_2b6b1e87_helper_func_cdecl

// @f4 0x140c771e0
namespace ns_NightEyeEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NightEyeEffect;

void ActiveEffect_dtor(NightEyeEffect* object);  // NightEyeEffect's destructor

// src: RTTI (slot 0 of NightEyeEffect's vtable, .?AVNightEyeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NightEyeEffect* object, unsigned int flags)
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
}   // namespace ns_NightEyeEffect_scalar_deleting_dtor

// @f4 0x142a97330
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect

// @f4 0x142a97360
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NightEyeEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NightEyeEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NightEyeEffect

// @f4 0x142a97370
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect

// @f4 0x142a97380
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect

// @f4 0x142a97390
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NightEyeEffect {
extern unsigned char EmptyIdentifierSC_NightEyeEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NightEyeEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NightEyeEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NightEyeEffect

// @f4 0x142a973a0
namespace ns_init_nighteyeRegistrar {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* table, uint32_t id, void* first, void* unused, void* second);
void NightEyeEffect_Instantiate();
void ActiveEffect_CheckTargetActorsOnly();
extern char nighteyeRegistrar[];

// Registers entry 14 of the table at 0x145a6ab08 with its two handlers; runs once at startup.
void init_nighteyeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(nighteyeRegistrar, 14, NightEyeEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_nighteyeRegistrar

// @f4 0x142bd58d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NightEyeEffect

// @f4 0x142bd5930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NightEyeEffect

// @f4 0x142bd5940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NightEyeEffect
