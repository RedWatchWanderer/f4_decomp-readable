// Functions of game/ai/combat/GrenadeProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>

// @f4 0x140fb86c0
namespace ns_lambda_3917b636_operator_call_GrenadeProjectile {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_GrenadeProjectile(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_GrenadeProjectile

// @f4 0x140fb8710
namespace ns_lambda_4b841932_operator_call_GrenadeProjectile {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_GrenadeProjectile(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_GrenadeProjectile

// @f4 0x140fb8cb0
namespace ns_GrenadeProjectile_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x210];
	unsigned __int64 u270;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* GrenadeProjectile_vftable[];
extern void* GrenadeProjectile_vftable_2[];
extern void* GrenadeProjectile_vftable_3[];
extern void* GrenadeProjectile_vftable_4[];
extern void* GrenadeProjectile_vftable_5[];
extern void* GrenadeProjectile_vftable_6[];
extern void* GrenadeProjectile_vftable_7[];
extern void* GrenadeProjectile_vftable_8[];
void BGSDecalGroup_RemoveAllDecals(unsigned __int64);
void BGSDecalGroup_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void Projectile_dtor(Object*);

void GrenadeProjectile_dtor(Object* apThis)
{
	apThis->pVtable = GrenadeProjectile_vftable;
	apThis->pVtable20 = GrenadeProjectile_vftable_2;
	apThis->pVtable30 = GrenadeProjectile_vftable_3;
	apThis->pVtable38 = GrenadeProjectile_vftable_4;
	apThis->pVtable40 = GrenadeProjectile_vftable_5;
	apThis->pVtable48 = GrenadeProjectile_vftable_6;
	apThis->pVtable50 = GrenadeProjectile_vftable_7;
	apThis->pVtable58 = GrenadeProjectile_vftable_8;
	unsigned __int64 v0 = apThis->u270;
	if (v0)
	{
	BGSDecalGroup_RemoveAllDecals(v0);
	}
	unsigned __int64 v1 = apThis->u270;
	if (v1)
	{
	BGSDecalGroup_dtor(v1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	}
	Projectile_dtor(apThis);
}
}   // namespace ns_GrenadeProjectile_dtor

// @f4 0x140fb8fd0
namespace ns_GrenadeProjectile_IsGrenadeProjectile {
class GrenadeProjectile;

bool GrenadeProjectile_IsGrenadeProjectile(const GrenadeProjectile*)
{
    return true;
}
}   // namespace ns_GrenadeProjectile_IsGrenadeProjectile

// @f4 0x140fb8fe0
namespace ns_GrenadeProjectile_Process3D {
// src: RTTI -- GrenadeProjectile, virtual function slot 205.
// Broadcasts the projectile's "third person" state flag to the global event source.
extern "C" {
extern void* TaskQueueInterface_pInstance;   // event source global (loaded by value)
void TaskQueueInterface_QueueSetLightState(void* source, void* target, bool flag);
}

struct GrenadeStateFlags {
    unsigned __int64 low : 9;
    unsigned __int64 inThirdPerson : 1;   // +0x260, bit 9
    unsigned __int64 rest : 54;
};

void GrenadeProjectile_Process3D(void* self)
{
    GrenadeStateFlags* flags = (GrenadeStateFlags*)((char*)self + 0x260);
    bool flag = ~flags->inThirdPerson & 1;
    TaskQueueInterface_QueueSetLightState(TaskQueueInterface_pInstance, self, flag);
}
}   // namespace ns_GrenadeProjectile_Process3D

// @f4 0x140fba520
namespace ns_lambda_95ae4263_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_95ae4263_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_95ae4263_operator_call

// @f4 0x140fba5a0
namespace ns_lambda_e486b28e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e486b28e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e486b28e_operator_call

// @f4 0x140fba630
namespace ns_lambda_e536666a_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e536666a_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_e536666a_operator_call

// @f4 0x140fba680
namespace ns_lambda_e536666a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e536666a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_e536666a_helper_func_cdecl

// @f4 0x140fba700
namespace ns_lambda_d1590af9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_d1590af9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_d1590af9_operator_call

// @f4 0x140fba720
namespace ns_lambda_d1590af9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_d1590af9_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_d1590af9_helper_func_cdecl

// @f4 0x140fba7dc
namespace ns_GrenadeProjectile_vector_deleting_dtor {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x18];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba7dc
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor

// @f4 0x140fba7e8
namespace ns_GrenadeProjectile_vector_deleting_dtor_2 {
// src: reasoned from the two subobjects preceding the active graph sink in TESObjectREFR
class ProjectileReferencePrefix : public TESForm
{
    BSHandleRefObject handle;
};

// src: RTTI GrenadeProjectile, active graph event sink slot zero
// src: PC_PDB_2019 0x140fba7e8 (the suggested getter conflicts with the deleting destructor)
// Only the prefix and the event sink participate in this destructor adjustment.
class GrenadeProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
};

// Q14: The constructor emits the secondary vtable and its destructor thunk.
GrenadeProjectile::GrenadeProjectile()
{
}
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_2

// @f4 0x140fba7f4
namespace ns_GrenadeProjectile_vector_deleting_dtor_3 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x30];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba7f4
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_3

// @f4 0x140fba800
namespace ns_GrenadeProjectile_vector_deleting_dtor_4 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x38];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba800
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_4

// @f4 0x140fba80c
namespace ns_GrenadeProjectile_vector_deleting_dtor_5 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x40];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba80c
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_5

// @f4 0x140fba818
namespace ns_GrenadeProjectile_vector_deleting_dtor_6 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x48];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba818
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_6

// @f4 0x140fba824
namespace ns_GrenadeProjectile_vector_deleting_dtor_7 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x50];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba824
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_7

// @f4 0x140fba830
namespace ns_GrenadeProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class GrenadeProjectile;

void GrenadeProjectile_dtor(GrenadeProjectile* object);  // GrenadeProjectile's destructor

// src: RTTI (slot 0 of GrenadeProjectile's vtable, .?AVGrenadeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GrenadeProjectile* object, unsigned int flags)
{
    GrenadeProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_GrenadeProjectile_scalar_deleting_dtor

// @f4 0x140fba890
namespace ns_bhkCharacterController_GetBodyId {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
};

unsigned __int64 bhkCharacterController_GetBodyId(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V65();
	return auiArg1;
}
}   // namespace ns_bhkCharacterController_GetBodyId

// @f4 0x140fba8f0
namespace ns_Projectile_IsRune {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual unsigned char V210();
	char pad08[0x1c0];
	unsigned __int64 u1c8;
};

unsigned char Projectile_IsRune(Object* apThis)
{
	unsigned char r0 = apThis->V210();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if (apThis->u1c8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Projectile_IsRune

// @f4 0x142ab51c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile

// @f4 0x142ab51f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile

// @f4 0x142ab5200
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile

// @f4 0x142ab5210
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2();

void init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2

// @f4 0x142ab5220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3();

void init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3

// @f4 0x142ab5230
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4();

void init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4

// @f4 0x142ab5240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5();

void init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5

// @f4 0x142ab5250
namespace ns_init_DEG_15_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float DEG_15_GrenadeProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_GrenadeProjectile()
{
    DEG_15_GrenadeProjectile = DEG_1_GrenadeProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_GrenadeProjectile

// @f4 0x142ab5270
namespace ns_init_DEG_1_GrenadeProjectile {
extern float DEG_TO_RAD_GrenadeProjectile;
extern float DEG_1_GrenadeProjectile;

void init_DEG_1_GrenadeProjectile()
{
    DEG_1_GrenadeProjectile = DEG_TO_RAD_GrenadeProjectile;
}
}   // namespace ns_init_DEG_1_GrenadeProjectile

// @f4 0x142ab5290
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile {
extern unsigned char EmptyIdentifierSC_GrenadeProjectile[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_GrenadeProjectile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile

// @f4 0x142ab52a0
namespace ns_init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile {
extern float fHk2BSScaleSC_GrenadeProjectile;
extern float fBS2HkScaleSC_GrenadeProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile()
{
    fBS2HkScaleSC_GrenadeProjectile = 1.0f / fHk2BSScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile

// @f4 0x142ab52c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile {
extern float DEG_15_GrenadeProjectile;
extern float fMaxAngleToConsiderForwardC_GrenadeProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile()
{
    fMaxAngleToConsiderForwardC_GrenadeProjectile = DEG_15_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile

// @f4 0x142ab52e0
namespace ns_init_Movement_Constants_fSmallAngleS_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float fSmallAngleS_GrenadeProjectile;

void init_Movement_Constants_fSmallAngleS_GrenadeProjectile()
{
    fSmallAngleS_GrenadeProjectile = DEG_1_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GrenadeProjectile

// @f4 0x142ab5300
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float fSmallAngleSpeedS_GrenadeProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile()
{
    fSmallAngleSpeedS_GrenadeProjectile = DEG_1_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile

// @f4 0x142ab5320
namespace ns_init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile {
extern float fBS2HkScaleSC_GrenadeProjectile;
extern float vBS2HkScaleSC_GrenadeProjectile;
extern float vBS2HkScaleSC_m128_f32_1_GrenadeProjectile;
extern float vBS2HkScaleSC_m128_f32_2_GrenadeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile()
{
    vBS2HkScaleSC_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
    vBS2HkScaleSC_m128_f32_1_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
    vBS2HkScaleSC_m128_f32_2_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile

// @f4 0x142ab5350
namespace ns_init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile {
extern float fHk2BSScaleSC_GrenadeProjectile;
extern float vHk2BSScaleSC_GrenadeProjectile;
extern float vHk2BSScaleSC_m128_f32_1_GrenadeProjectile;
extern float vHk2BSScaleSC_m128_f32_2_GrenadeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile()
{
    vHk2BSScaleSC_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
    vHk2BSScaleSC_m128_f32_1_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
    vHk2BSScaleSC_m128_f32_2_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile

// @f4 0x142be87e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile

// @f4 0x142be8840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile

// @f4 0x142be8850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_2

// @f4 0x142be8860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_3

// @f4 0x142be8870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_4

// @f4 0x142be8880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_GrenadeProjectile_5
