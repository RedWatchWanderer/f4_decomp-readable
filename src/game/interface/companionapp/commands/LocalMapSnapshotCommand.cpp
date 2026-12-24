// Functions of game/interface/companionapp/commands/LocalMapSnapshotCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9010
namespace ns_LocalMapSnapshotCommand_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool LocalMapSnapshotCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_LocalMapSnapshotCommand_lambda_3917b636_operator_call

// @f4 0x1409f9060
namespace ns_LocalMapSnapshotCommand_lambda_4b841932_operator_call {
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
bool LocalMapSnapshotCommand_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_LocalMapSnapshotCommand_lambda_4b841932_operator_call

// @f4 0x1409f90b0
namespace ns_LocalMapSnapshotCommand_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned char uiValue;
};
extern void* LocalMapSnapshotCommand_vftable[];
void PipboyCommand_ctor(Object* apThis);

Object* LocalMapSnapshotCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = LocalMapSnapshotCommand_vftable;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace ns_LocalMapSnapshotCommand_ctor

// @f4 0x1409f90e0
namespace ns_LocalMapSnapshotCommand_DoExecute {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void nsPipboy_LocalMap_CreateCompanionMapRenderer();
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void LocalMapSnapshotCommand_DoExecute(Object* apThis)
{
	nsPipboy_LocalMap_CreateCompanionMapRenderer();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace ns_LocalMapSnapshotCommand_DoExecute

// @f4 0x1409f9160
namespace ns_LocalMapSnapshotCommand_lambda_a84921cc_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool LocalMapSnapshotCommand_lambda_a84921cc_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_LocalMapSnapshotCommand_lambda_a84921cc_operator_call

// @f4 0x1409f91e0
namespace ns_LocalMapSnapshotCommand_lambda_f86ccded_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool LocalMapSnapshotCommand_lambda_f86ccded_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_LocalMapSnapshotCommand_lambda_f86ccded_operator_call

// @f4 0x1409f9270
namespace ns_LocalMapSnapshotCommand_lambda_2e3619c7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LocalMapSnapshotCommand_lambda_2e3619c7_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_LocalMapSnapshotCommand_lambda_2e3619c7_operator_call

// @f4 0x1409f9290
namespace ns_LocalMapSnapshotCommand_lambda_2e3619c7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool LocalMapSnapshotCommand_lambda_2e3619c7_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_LocalMapSnapshotCommand_lambda_2e3619c7_helper_func_cdecl

// @f4 0x1409f92e0
namespace ns_LocalMapSnapshotCommand_lambda_8363fd31_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LocalMapSnapshotCommand_lambda_8363fd31_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_LocalMapSnapshotCommand_lambda_8363fd31_operator_call

// @f4 0x1409f9330
namespace ns_LocalMapSnapshotCommand_lambda_8363fd31_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LocalMapSnapshotCommand_lambda_8363fd31_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_LocalMapSnapshotCommand_lambda_8363fd31_helper_func_cdecl

// @f4 0x1409f93a0
namespace ns_LocalMapSnapshotCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LocalMapSnapshotCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_LocalMapSnapshotCommand_scalar_deleting_dtor

// @f4 0x142a761f0
namespace ns_init_DEG_15_LocalMapSnapshotCommand {
extern float DEG_1_LocalMapSnapshotCommand;
extern float real_41700000;
extern float DEG_15_LocalMapSnapshotCommand;

void init_DEG_15_LocalMapSnapshotCommand()
{
	DEG_15_LocalMapSnapshotCommand = real_41700000 * DEG_1_LocalMapSnapshotCommand;
}
}   // namespace ns_init_DEG_15_LocalMapSnapshotCommand

// @f4 0x142a76210
namespace ns_init_DEG_1_LocalMapSnapshotCommand {
extern float DEG_TO_RAD_LocalMapSnapshotCommand;
extern float DEG_1_LocalMapSnapshotCommand;

void init_DEG_1_LocalMapSnapshotCommand()
{
    DEG_1_LocalMapSnapshotCommand = DEG_TO_RAD_LocalMapSnapshotCommand;
}
}   // namespace ns_init_DEG_1_LocalMapSnapshotCommand

// @f4 0x142a76230
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LocalMapSnapshotCommand {
extern unsigned char EmptyIdentifierSC_LocalMapSnapshotCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LocalMapSnapshotCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LocalMapSnapshotCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LocalMapSnapshotCommand

// @f4 0x142a76240
namespace ns_init_bhkConvert_fBS2HkScaleSC_LocalMapSnapshotCommand {
extern float fHk2BSScaleSC_LocalMapSnapshotCommand;
extern float fBS2HkScaleSC_LocalMapSnapshotCommand;

float init_bhkConvert_fBS2HkScaleSC_LocalMapSnapshotCommand()
{
    fBS2HkScaleSC_LocalMapSnapshotCommand = 1.0f / fHk2BSScaleSC_LocalMapSnapshotCommand;
    return 1.0f / fHk2BSScaleSC_LocalMapSnapshotCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LocalMapSnapshotCommand

// @f4 0x142a76260
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LocalMapSnapshotCommand {
extern float DEG_15_LocalMapSnapshotCommand;
extern float fMaxAngleToConsiderForwardC_LocalMapSnapshotCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LocalMapSnapshotCommand()
{
    fMaxAngleToConsiderForwardC_LocalMapSnapshotCommand = DEG_15_LocalMapSnapshotCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LocalMapSnapshotCommand

// @f4 0x142a76280
namespace ns_init_Movement_Constants_fSmallAngleS_LocalMapSnapshotCommand {
extern float DEG_1_LocalMapSnapshotCommand;
extern float fSmallAngleS_LocalMapSnapshotCommand;

void init_Movement_Constants_fSmallAngleS_LocalMapSnapshotCommand()
{
    fSmallAngleS_LocalMapSnapshotCommand = DEG_1_LocalMapSnapshotCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LocalMapSnapshotCommand

// @f4 0x142a762a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LocalMapSnapshotCommand {
extern float DEG_1_LocalMapSnapshotCommand;
extern float fSmallAngleSpeedS_LocalMapSnapshotCommand;

void init_Movement_Constants_fSmallAngleSpeedS_LocalMapSnapshotCommand()
{
    fSmallAngleSpeedS_LocalMapSnapshotCommand = DEG_1_LocalMapSnapshotCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LocalMapSnapshotCommand

// @f4 0x142a762c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_LocalMapSnapshotCommand {
extern float fBS2HkScaleSC_LocalMapSnapshotCommand;
extern float vBS2HkScaleSC_LocalMapSnapshotCommand;
extern float vBS2HkScaleSC_m128_f32_1_LocalMapSnapshotCommand;
extern float vBS2HkScaleSC_m128_f32_2_LocalMapSnapshotCommand;

void init_bhkConvert_vBS2HkScaleSC_LocalMapSnapshotCommand()
{
	vBS2HkScaleSC_LocalMapSnapshotCommand = fBS2HkScaleSC_LocalMapSnapshotCommand;
	vBS2HkScaleSC_m128_f32_1_LocalMapSnapshotCommand = fBS2HkScaleSC_LocalMapSnapshotCommand;
	vBS2HkScaleSC_m128_f32_2_LocalMapSnapshotCommand = fBS2HkScaleSC_LocalMapSnapshotCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LocalMapSnapshotCommand

// @f4 0x142a762f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_LocalMapSnapshotCommand {
extern float fHk2BSScaleSC_LocalMapSnapshotCommand;
extern float vHk2BSScaleSC_LocalMapSnapshotCommand;
extern float vHk2BSScaleSC_m128_f32_1_LocalMapSnapshotCommand;
extern float vHk2BSScaleSC_m128_f32_2_LocalMapSnapshotCommand;

void init_bhkConvert_vHk2BSScaleSC_LocalMapSnapshotCommand()
{
	vHk2BSScaleSC_LocalMapSnapshotCommand = fHk2BSScaleSC_LocalMapSnapshotCommand;
	vHk2BSScaleSC_m128_f32_1_LocalMapSnapshotCommand = fHk2BSScaleSC_LocalMapSnapshotCommand;
	vHk2BSScaleSC_m128_f32_2_LocalMapSnapshotCommand = fHk2BSScaleSC_LocalMapSnapshotCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LocalMapSnapshotCommand

// @f4 0x142bc73c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LocalMapSnapshotCommand {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LocalMapSnapshotCommand
