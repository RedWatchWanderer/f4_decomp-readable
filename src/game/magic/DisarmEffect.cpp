// Functions of game/magic/DisarmEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x140c5aa80
namespace ns_DisarmEffect_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* DisarmEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_DisarmEffect_lambda_3763db3e_ctor

// @f4 0x140c5aaa0
namespace ns_DisarmEffect_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DisarmEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::DisarmEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_DisarmEffect_lambda_3763db3e_operator_call

// @f4 0x140c5aae0
namespace ns_DisarmEffect_lambda_3917b636_ctor {
// Copies the 32-bit value at src into dst and returns dst.
void * DisarmEffect_lambda_3917b636_ctor(void * dst, const void * src)
{
    *(int *)dst = *(int *)src;
    return dst;
}
}   // namespace ns_DisarmEffect_lambda_3917b636_ctor

// @f4 0x140c5aaf0
namespace ns_DisarmEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DisarmEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisarmEffect_lambda_3917b636_operator_call

// @f4 0x140c5ab40
namespace ns_DisarmEffect_lambda_4b841932_operator_call {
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
bool DisarmEffect_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_DisarmEffect_lambda_4b841932_operator_call

// @f4 0x140c5aba0
namespace ns_DisarmEffect_lambda_e23d0554_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DisarmEffect_lambda_e23d0554_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisarmEffect_lambda_e23d0554_operator_call

// @f4 0x140c5ac20
namespace ns_DisarmEffect_lambda_4ac49538_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DisarmEffect_lambda_4ac49538_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisarmEffect_lambda_4ac49538_operator_call

// @f4 0x140c5aca0
namespace ns_DisarmEffect_lambda_c3c34c19_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DisarmEffect_lambda_c3c34c19_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DisarmEffect_lambda_c3c34c19_operator_call

// @f4 0x140c5ad30
namespace ns_DisarmEffect_lambda_7621a491_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DisarmEffect_lambda_7621a491_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_DisarmEffect_lambda_7621a491_operator_call

// @f4 0x140c5ad50
namespace ns_DisarmEffect_lambda_7621a491_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DisarmEffect_lambda_7621a491_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_DisarmEffect_lambda_7621a491_helper_func_cdecl

// @f4 0x140c5ada0
namespace ns_DisarmEffect_lambda_06899bda_operator_call {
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
bool DisarmEffect_lambda_06899bda_operator_call(void* context, Entry** item)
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
}   // namespace ns_DisarmEffect_lambda_06899bda_operator_call

// @f4 0x140c5adf0
namespace ns_DisarmEffect_lambda_06899bda_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisarmEffect_lambda_06899bda_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DisarmEffect_lambda_06899bda_helper_func_cdecl

// @f4 0x140c5ae50
namespace ns_DisarmEffect_lambda_c01de567_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisarmEffect_lambda_c01de567_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DisarmEffect_lambda_c01de567_operator_call

// @f4 0x140c5aea0
namespace ns_DisarmEffect_lambda_c01de567_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DisarmEffect_lambda_c01de567_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DisarmEffect_lambda_c01de567_helper_func_cdecl

// @f4 0x140c5af00
namespace ns_DisarmEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DisarmEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* DisarmEffect_ctor();
};
// Base class constructor.
void StaggerEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::DisarmEffect_ctor()
{
    StaggerEffect_ctor(this);
    vftable = DisarmEffect_vftable;
    return this;
}
}   // namespace ns_DisarmEffect_ctor

// @f4 0x140c5af50
namespace ns_DisarmEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DisarmEffect;

void ActiveEffect_dtor(DisarmEffect* object);  // DisarmEffect's destructor

// src: RTTI (slot 0 of DisarmEffect's vtable, .?AVDisarmEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisarmEffect* object, unsigned int flags)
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
}   // namespace ns_DisarmEffect_scalar_deleting_dtor

// @f4 0x140c5afb0
namespace ns_DisarmEffect_CheckTarget {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
unsigned char Actor_CanBeDisarmed(unsigned __int64);
unsigned short Actor_GetLevel(unsigned __int64);
unsigned char ActiveEffectFactory_CheckTargetLevelMagnitude(unsigned int, Object*);

unsigned char DisarmEffect_CheckTarget(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	if (r0)
	{
	unsigned char r1 = Actor_CanBeDisarmed(r0);
	if ((unsigned char)r1)
	{
	unsigned short r2 = Actor_GetLevel(r0);
	unsigned char r3 = ActiveEffectFactory_CheckTargetLevelMagnitude((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_DisarmEffect_CheckTarget

// @f4 0x140c5b010
namespace ns_DisarmEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* DisarmEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* StaggerEffect_ctor(void* mem, void* a, void* b, void* c);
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
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        StaggerEffect_ctor(obj, a, b, c);
        obj->vtbl = DisarmEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_DisarmEffect_Instantiate

// @f4 0x140c5b0d0
namespace ns_DisarmEffect_Start {
// Starts the effect: sets flag 0x40, and when the target is an actor that can be disarmed, sets the value at
// +0x80 to 1, runs the base class's start and sets the value at +0x7C to 10.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (Actor)
class Actor
{
public:
    bool CanBeDisarmed();   // whether the actor can be disarmed
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    Actor* MagicTarget_GetTargetAsActor();   // the target as an actor, or null
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;      // 058
    unsigned char unknown060[0x1C];
    float unknown07C;         // 07C
    float unknown080;         // 080
    uint32_t flags;           // 084
};

// src: RTTI (StaggerEffect)
class StaggerEffect : public ActiveEffect
{
public:
    void Start();   // the base class's start
};

// src: RTTI (DisarmEffect)
class DisarmEffect : public StaggerEffect
{
public:
    void Start();
};

void DisarmEffect::Start()
{
    flags |= 0x40;
    Actor* actor = target->MagicTarget_GetTargetAsActor();
    if (actor && actor->CanBeDisarmed())
    {
        unknown080 = 1.0f;
        StaggerEffect::Start();
        unknown07C = 10.0f;
    }
}
}   // namespace ns_DisarmEffect_Start

// @f4 0x140c5b120
namespace ns_DisarmEffect_Update {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    uint32_t m38;
    uint8_t pad3c[0x1c];
    void* m58;
};

struct Object2
{
    uint8_t pad0[0x134];
    uint32_t m134;
};

extern void* TaskQueueInterface_pInstance;
void ActiveEffect_Dispel(void*, int);
Object2* MagicTarget_GetTargetAsActor(void*);
void TaskQueueInterface_QueueActorDisarm(void*, void*, void*) throw();
void* Actor_GetActorHandle(Object2*, void*);

void DisarmEffect_Update(Object* apArg1, float apArg2)
{
    auto t1 = apArg1->m58;
    Object2* target = (Object2*)MagicTarget_GetTargetAsActor(t1);
    uint32_t local;
    if (target)
    {
        uint64_t flags;
        flags = target->m134;
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            uint64_t actorHandle;
            local = apArg1->m38;
            void* taskQueue = TaskQueueInterface_pInstance;
            void* handle;
            handle = Actor_GetActorHandle(target, &actorHandle);
            TaskQueueInterface_QueueActorDisarm(taskQueue, handle, &local);
            ActiveEffect_Dispel(apArg1, 0);
        }
    }
}
}   // namespace ns_DisarmEffect_Update

// @f4 0x142a95660
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect

// @f4 0x142a95690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisarmEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisarmEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DisarmEffect

// @f4 0x142a956a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect

// @f4 0x142a956b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect

// @f4 0x142a956c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect

// @f4 0x142a956d0
namespace ns_init_DEG_15_DisarmEffect {
extern float DEG_1_DisarmEffect;
extern float real_41700000;
extern float DEG_15_DisarmEffect;

void init_DEG_15_DisarmEffect()
{
	DEG_15_DisarmEffect = real_41700000 * DEG_1_DisarmEffect;
}
}   // namespace ns_init_DEG_15_DisarmEffect

// @f4 0x142a956f0
namespace ns_init_DEG_1_DisarmEffect {
extern float DEG_TO_RAD_DisarmEffect;
extern float DEG_1_DisarmEffect;

void init_DEG_1_DisarmEffect()
{
    DEG_1_DisarmEffect = DEG_TO_RAD_DisarmEffect;
}
}   // namespace ns_init_DEG_1_DisarmEffect

// @f4 0x142a95710
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DisarmEffect {
extern unsigned char EmptyIdentifierSC_DisarmEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DisarmEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DisarmEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DisarmEffect

// @f4 0x142a95720
namespace ns_init_disarmRegistrar {
extern unsigned char disarmRegistrar[];

void DisarmEffect_CheckTarget();
void DisarmEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_disarmRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(disarmRegistrar, 9, DisarmEffect_Instantiate, 0, DisarmEffect_CheckTarget);
}
}   // namespace ns_init_disarmRegistrar

// @f4 0x142a95750
namespace ns_init_bhkConvert_fBS2HkScaleSC_DisarmEffect {
extern float fHk2BSScaleSC_DisarmEffect;
extern float fBS2HkScaleSC_DisarmEffect;

float init_bhkConvert_fBS2HkScaleSC_DisarmEffect()
{
    fBS2HkScaleSC_DisarmEffect = 1.0f / fHk2BSScaleSC_DisarmEffect;
    return 1.0f / fHk2BSScaleSC_DisarmEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DisarmEffect

// @f4 0x142a95770
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DisarmEffect {
extern float DEG_15_DisarmEffect;
extern float fMaxAngleToConsiderForwardC_DisarmEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DisarmEffect()
{
    fMaxAngleToConsiderForwardC_DisarmEffect = DEG_15_DisarmEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DisarmEffect

// @f4 0x142a95790
namespace ns_init_Movement_Constants_fSmallAngleS_DisarmEffect {
extern float DEG_1_DisarmEffect;
extern float fSmallAngleS_DisarmEffect;

void init_Movement_Constants_fSmallAngleS_DisarmEffect()
{
    fSmallAngleS_DisarmEffect = DEG_1_DisarmEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DisarmEffect

// @f4 0x142a957b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DisarmEffect {
extern float DEG_1_DisarmEffect;
extern float fSmallAngleSpeedS_DisarmEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DisarmEffect()
{
    fSmallAngleSpeedS_DisarmEffect = DEG_1_DisarmEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DisarmEffect

// @f4 0x142a957d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_DisarmEffect {
extern float fBS2HkScaleSC_DisarmEffect;
extern float vBS2HkScaleSC_DisarmEffect;
extern float vBS2HkScaleSC_m128_f32_1_DisarmEffect;
extern float vBS2HkScaleSC_m128_f32_2_DisarmEffect;

void init_bhkConvert_vBS2HkScaleSC_DisarmEffect()
{
	vBS2HkScaleSC_DisarmEffect = fBS2HkScaleSC_DisarmEffect;
	vBS2HkScaleSC_m128_f32_1_DisarmEffect = fBS2HkScaleSC_DisarmEffect;
	vBS2HkScaleSC_m128_f32_2_DisarmEffect = fBS2HkScaleSC_DisarmEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DisarmEffect

// @f4 0x142a95800
namespace ns_init_bhkConvert_vHk2BSScaleSC_DisarmEffect {
extern float fHk2BSScaleSC_DisarmEffect;
extern float vHk2BSScaleSC_DisarmEffect;
extern float vHk2BSScaleSC_m128_f32_1_DisarmEffect;
extern float vHk2BSScaleSC_m128_f32_2_DisarmEffect;

void init_bhkConvert_vHk2BSScaleSC_DisarmEffect()
{
	vHk2BSScaleSC_DisarmEffect = fHk2BSScaleSC_DisarmEffect;
	vHk2BSScaleSC_m128_f32_1_DisarmEffect = fHk2BSScaleSC_DisarmEffect;
	vHk2BSScaleSC_m128_f32_2_DisarmEffect = fHk2BSScaleSC_DisarmEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DisarmEffect

// @f4 0x142bd4e40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DisarmEffect

// @f4 0x142bd4ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DisarmEffect

// @f4 0x142bd4eb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DisarmEffect

// @f4 0x142bd4ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DisarmEffect
