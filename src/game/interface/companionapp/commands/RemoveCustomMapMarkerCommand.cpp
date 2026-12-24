// Functions of game/interface/companionapp/commands/RemoveCustomMapMarkerCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9ad0
namespace ns_lambda_3917b636_operator_call_RemoveCustomMapMarkerCommand {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_RemoveCustomMapMarkerCommand(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_RemoveCustomMapMarkerCommand

// @f4 0x1409f9b20
namespace ns_lambda_4b841932_operator_call_RemoveCustomMapMarkerCommand {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_RemoveCustomMapMarkerCommand(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_RemoveCustomMapMarkerCommand

// @f4 0x1409f9b70
namespace ns_RemoveCustomMapMarkerCommand_ctor {
extern char RemoveCustomMapMarkerCommand_vftable;

struct VtableObject {
    void* vtable;
};

void PipboyCommand_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* RemoveCustomMapMarkerCommand_ctor(VtableObject* object)
{
    PipboyCommand_ctor(object);
    object->vtable = &RemoveCustomMapMarkerCommand_vftable;
    return object;
}
}   // namespace ns_RemoveCustomMapMarkerCommand_ctor

// @f4 0x1409f9ba0
namespace ns_RemoveCustomMapMarkerCommand_DoExecute {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned __int64 pPlayer_2;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void PlayerCharacter_RemovePlayerMapMarker(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void RemoveCustomMapMarkerCommand_DoExecute(Object* apThis)
{
	PlayerCharacter_RemovePlayerMapMarker(pPlayer_2);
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
}   // namespace ns_RemoveCustomMapMarkerCommand_DoExecute

// @f4 0x1409f9c20
namespace ns_lambda_ee239789_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ee239789_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_ee239789_operator_call

// @f4 0x1409f9ca0
namespace ns_lambda_988ef5b7_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_988ef5b7_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_988ef5b7_operator_call

// @f4 0x1409f9d30
namespace ns_lambda_c4ddab74_operator_call {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* BSTSingletonSDMBase_pinstanceS_2;
bool BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(ResourceRegistry* registry, const ResourceHandle& handle);

struct ResourceReleaseVisitor
{
    bool lambda_c4ddab74_operator_call(const ResourceHandle& handle);
};

bool ResourceReleaseVisitor::lambda_c4ddab74_operator_call(const ResourceHandle& handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_c4ddab74_operator_call

// @f4 0x1409f9d50
namespace ns_lambda_c4ddab74_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c4ddab74_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_c4ddab74_helper_func_cdecl

// @f4 0x1409f9da0
namespace ns_lambda_fafb79c1_operator_call {
struct Item
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* queue, Item* item);

struct Visitor
{
    bool lambda_fafb79c1_operator_call(Item* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor::lambda_fafb79c1_operator_call(Item* const& item)
{
    Item* current = item;
    Manager* manager = BSTSingletonSDMBase_pinstanceS;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace ns_lambda_fafb79c1_operator_call

// @f4 0x1409f9df0
namespace ns_lambda_fafb79c1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fafb79c1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_fafb79c1_helper_func_cdecl

// @f4 0x1409f9e60
namespace ns_RemoveCustomMapMarkerCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RemoveCustomMapMarkerCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_RemoveCustomMapMarkerCommand_scalar_deleting_dtor

// @f4 0x142a76590
namespace ns_init_DEG_15_RemoveCustomMapMarkerCommand {
extern float DEG_1_RemoveCustomMapMarkerCommand;
extern float real_41700000;
extern float DEG_15_RemoveCustomMapMarkerCommand;

void init_DEG_15_RemoveCustomMapMarkerCommand()
{
	DEG_15_RemoveCustomMapMarkerCommand = real_41700000 * DEG_1_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_DEG_15_RemoveCustomMapMarkerCommand

// @f4 0x142a765b0
namespace ns_init_DEG_1_RemoveCustomMapMarkerCommand {
extern float DEG_TO_RAD_RemoveCustomMapMarkerCommand;
extern float DEG_1_RemoveCustomMapMarkerCommand;

void init_DEG_1_RemoveCustomMapMarkerCommand()
{
    DEG_1_RemoveCustomMapMarkerCommand = DEG_TO_RAD_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_DEG_1_RemoveCustomMapMarkerCommand

// @f4 0x142a765d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RemoveCustomMapMarkerCommand {
extern unsigned char EmptyIdentifierSC_RemoveCustomMapMarkerCommand[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RemoveCustomMapMarkerCommand()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_RemoveCustomMapMarkerCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RemoveCustomMapMarkerCommand

// @f4 0x142a765e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_RemoveCustomMapMarkerCommand {
extern float fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
extern float fBS2HkScaleSC_RemoveCustomMapMarkerCommand;

float init_bhkConvert_fBS2HkScaleSC_RemoveCustomMapMarkerCommand()
{
    fBS2HkScaleSC_RemoveCustomMapMarkerCommand = 1.0f / fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
    return 1.0f / fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RemoveCustomMapMarkerCommand

// @f4 0x142a76600
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RemoveCustomMapMarkerCommand {
extern float DEG_15_RemoveCustomMapMarkerCommand;
extern float fMaxAngleToConsiderForwardC_RemoveCustomMapMarkerCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RemoveCustomMapMarkerCommand()
{
    fMaxAngleToConsiderForwardC_RemoveCustomMapMarkerCommand = DEG_15_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RemoveCustomMapMarkerCommand

// @f4 0x142a76620
namespace ns_init_Movement_Constants_fSmallAngleS_RemoveCustomMapMarkerCommand {
extern float DEG_1_RemoveCustomMapMarkerCommand;
extern float fSmallAngleS_RemoveCustomMapMarkerCommand;

void init_Movement_Constants_fSmallAngleS_RemoveCustomMapMarkerCommand()
{
    fSmallAngleS_RemoveCustomMapMarkerCommand = DEG_1_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_RemoveCustomMapMarkerCommand

// @f4 0x142a76640
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RemoveCustomMapMarkerCommand {
extern float DEG_1_RemoveCustomMapMarkerCommand;
extern float fSmallAngleSpeedS_RemoveCustomMapMarkerCommand;

void init_Movement_Constants_fSmallAngleSpeedS_RemoveCustomMapMarkerCommand()
{
    fSmallAngleSpeedS_RemoveCustomMapMarkerCommand = DEG_1_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RemoveCustomMapMarkerCommand

// @f4 0x142a76660
namespace ns_init_bhkConvert_vBS2HkScaleSC_RemoveCustomMapMarkerCommand {
extern float fBS2HkScaleSC_RemoveCustomMapMarkerCommand;
extern float vBS2HkScaleSC_RemoveCustomMapMarkerCommand;
extern float vBS2HkScaleSC_m128_f32_1_RemoveCustomMapMarkerCommand;
extern float vBS2HkScaleSC_m128_f32_2_RemoveCustomMapMarkerCommand;

void init_bhkConvert_vBS2HkScaleSC_RemoveCustomMapMarkerCommand()
{
	vBS2HkScaleSC_RemoveCustomMapMarkerCommand = fBS2HkScaleSC_RemoveCustomMapMarkerCommand;
	vBS2HkScaleSC_m128_f32_1_RemoveCustomMapMarkerCommand = fBS2HkScaleSC_RemoveCustomMapMarkerCommand;
	vBS2HkScaleSC_m128_f32_2_RemoveCustomMapMarkerCommand = fBS2HkScaleSC_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RemoveCustomMapMarkerCommand

// @f4 0x142a76690
namespace ns_init_bhkConvert_vHk2BSScaleSC_RemoveCustomMapMarkerCommand {
extern float fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
extern float vHk2BSScaleSC_RemoveCustomMapMarkerCommand;
extern float vHk2BSScaleSC_m128_f32_1_RemoveCustomMapMarkerCommand;
extern float vHk2BSScaleSC_m128_f32_2_RemoveCustomMapMarkerCommand;

void init_bhkConvert_vHk2BSScaleSC_RemoveCustomMapMarkerCommand()
{
	vHk2BSScaleSC_RemoveCustomMapMarkerCommand = fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
	vHk2BSScaleSC_m128_f32_1_RemoveCustomMapMarkerCommand = fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
	vHk2BSScaleSC_m128_f32_2_RemoveCustomMapMarkerCommand = fHk2BSScaleSC_RemoveCustomMapMarkerCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RemoveCustomMapMarkerCommand

// @f4 0x142bc7500
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RemoveCustomMapMarkerCommand {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RemoveCustomMapMarkerCommand
