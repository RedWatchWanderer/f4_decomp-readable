// Functions of game/interface/companionapp/commands/CheckFastTravelCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1409f7840
namespace ns_CheckFastTravelCommand_lambda_3917b636_operator_call {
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
bool CheckFastTravelCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CheckFastTravelCommand_lambda_3917b636_operator_call

// @f4 0x1409f7890
namespace ns_CheckFastTravelCommand_lambda_4b841932_operator_call {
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
bool CheckFastTravelCommand_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_CheckFastTravelCommand_lambda_4b841932_operator_call

// @f4 0x1409f78e0
namespace ns_CheckFastTravelCommand_ctor {
extern char CheckFastTravelCommand_vftable;

struct VtableObject {
    void* vtable;
};

void PipboyCommand_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CheckFastTravelCommand_ctor(VtableObject* object)
{
    PipboyCommand_ctor(object);
    object->vtable = &CheckFastTravelCommand_vftable;
    return object;
}
}   // namespace ns_CheckFastTravelCommand_ctor

// @f4 0x1409f7910
namespace ns_CheckFastTravelCommand_DoExecute {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* p, bool aligned) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct ScopedBlock
{
    ScopedBlock() throw() : data(0), size(0) {}
    ~ScopedBlock() throw()
    {
        void* p = data;
        if (p)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(p, false);
        }
    }

    void* data;
    uint32_t size;
};

struct Created
{
    char data[0x28];
};

bool PlayerCharacter_CanFastTravel(void* owner, int id, ScopedBlock* block) throw();
Created* FastTravelCommandResult_ctor(Created* self, uint32_t id, bool a, bool b, ScopedBlock* block) throw();
extern void* pPlayer_2;

struct CheckFastTravelCommand
{
    char pad00[8];
    uint32_t id;

    Created* DoExecute();
};

Created* CheckFastTravelCommand::DoExecute()
{
    Created* result = 0;
    ScopedBlock block;
    bool flag = PlayerCharacter_CanFastTravel(pPlayer_2, -1, &block);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Instance_cbuffer.Allocate(sizeof(Created), 0, false);
    if (mem)
        result = FastTravelCommandResult_ctor((Created*)mem, id, true, flag, &block);
    return result;
}
}   // namespace ns_CheckFastTravelCommand_DoExecute

// @f4 0x1409f7a00
namespace ns_CheckFastTravelCommand_lambda_00953b5f_operator_call {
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
bool CheckFastTravelCommand_lambda_00953b5f_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CheckFastTravelCommand_lambda_00953b5f_operator_call

// @f4 0x1409f7a80
namespace ns_CheckFastTravelCommand_lambda_884a78fa_operator_call {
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
bool CheckFastTravelCommand_lambda_884a78fa_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CheckFastTravelCommand_lambda_884a78fa_operator_call

// @f4 0x1409f7b10
namespace ns_CheckFastTravelCommand_lambda_07714d0a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CheckFastTravelCommand_lambda_07714d0a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CheckFastTravelCommand_lambda_07714d0a_operator_call

// @f4 0x1409f7b30
namespace ns_CheckFastTravelCommand_lambda_07714d0a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CheckFastTravelCommand_lambda_07714d0a_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_CheckFastTravelCommand_lambda_07714d0a_helper_func_cdecl

// @f4 0x1409f7b80
namespace ns_CheckFastTravelCommand_lambda_fe732aaa_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CheckFastTravelCommand_lambda_fe732aaa_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CheckFastTravelCommand_lambda_fe732aaa_operator_call

// @f4 0x1409f7bd0
namespace ns_CheckFastTravelCommand_lambda_fe732aaa_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CheckFastTravelCommand_lambda_fe732aaa_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CheckFastTravelCommand_lambda_fe732aaa_helper_func_cdecl

// @f4 0x1409f7c40
namespace ns_CheckFastTravelCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CheckFastTravelCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_CheckFastTravelCommand_scalar_deleting_dtor

// @f4 0x1409f7ca0
namespace ns_PipboyCommand_Init {
// Does nothing (an empty override or callback).
void PipboyCommand_Init()
{
}
}   // namespace ns_PipboyCommand_Init

// @f4 0x142a75bf0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand

// @f4 0x142a75c20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CheckFastTravelCommand {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CheckFastTravelCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CheckFastTravelCommand

// @f4 0x142a75c30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand

// @f4 0x142a75c40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand

// @f4 0x142a75c50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand

// @f4 0x142a75c60
namespace ns_init_DEG_15_CheckFastTravelCommand {
extern float DEG_1_CheckFastTravelCommand;
extern float real_41700000;
extern float DEG_15_CheckFastTravelCommand;

void init_DEG_15_CheckFastTravelCommand()
{
	DEG_15_CheckFastTravelCommand = real_41700000 * DEG_1_CheckFastTravelCommand;
}
}   // namespace ns_init_DEG_15_CheckFastTravelCommand

// @f4 0x142a75c80
namespace ns_init_DEG_1_CheckFastTravelCommand {
extern float DEG_TO_RAD_CheckFastTravelCommand;
extern float DEG_1_CheckFastTravelCommand;

void init_DEG_1_CheckFastTravelCommand()
{
    DEG_1_CheckFastTravelCommand = DEG_TO_RAD_CheckFastTravelCommand;
}
}   // namespace ns_init_DEG_1_CheckFastTravelCommand

// @f4 0x142a75ca0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CheckFastTravelCommand {
extern unsigned char EmptyIdentifierSC_CheckFastTravelCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CheckFastTravelCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CheckFastTravelCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CheckFastTravelCommand

// @f4 0x142a75cb0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CheckFastTravelCommand {
extern float fHk2BSScaleSC_CheckFastTravelCommand;
extern float fBS2HkScaleSC_CheckFastTravelCommand;

float init_bhkConvert_fBS2HkScaleSC_CheckFastTravelCommand()
{
    fBS2HkScaleSC_CheckFastTravelCommand = 1.0f / fHk2BSScaleSC_CheckFastTravelCommand;
    return 1.0f / fHk2BSScaleSC_CheckFastTravelCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CheckFastTravelCommand

// @f4 0x142a75cd0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CheckFastTravelCommand {
extern float DEG_15_CheckFastTravelCommand;
extern float fMaxAngleToConsiderForwardC_CheckFastTravelCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CheckFastTravelCommand()
{
    fMaxAngleToConsiderForwardC_CheckFastTravelCommand = DEG_15_CheckFastTravelCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CheckFastTravelCommand

// @f4 0x142a75cf0
namespace ns_init_Movement_Constants_fSmallAngleS_CheckFastTravelCommand {
extern float DEG_1_CheckFastTravelCommand;
extern float fSmallAngleS_CheckFastTravelCommand;

void init_Movement_Constants_fSmallAngleS_CheckFastTravelCommand()
{
    fSmallAngleS_CheckFastTravelCommand = DEG_1_CheckFastTravelCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CheckFastTravelCommand

// @f4 0x142a75d10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CheckFastTravelCommand {
extern float DEG_1_CheckFastTravelCommand;
extern float fSmallAngleSpeedS_CheckFastTravelCommand;

void init_Movement_Constants_fSmallAngleSpeedS_CheckFastTravelCommand()
{
    fSmallAngleSpeedS_CheckFastTravelCommand = DEG_1_CheckFastTravelCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CheckFastTravelCommand

// @f4 0x142a75d30
namespace ns_init_bhkConvert_vBS2HkScaleSC_CheckFastTravelCommand {
extern float fBS2HkScaleSC_CheckFastTravelCommand;
extern float vBS2HkScaleSC_CheckFastTravelCommand;
extern float vBS2HkScaleSC_m128_f32_1_CheckFastTravelCommand;
extern float vBS2HkScaleSC_m128_f32_2_CheckFastTravelCommand;

void init_bhkConvert_vBS2HkScaleSC_CheckFastTravelCommand()
{
	vBS2HkScaleSC_CheckFastTravelCommand = fBS2HkScaleSC_CheckFastTravelCommand;
	vBS2HkScaleSC_m128_f32_1_CheckFastTravelCommand = fBS2HkScaleSC_CheckFastTravelCommand;
	vBS2HkScaleSC_m128_f32_2_CheckFastTravelCommand = fBS2HkScaleSC_CheckFastTravelCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CheckFastTravelCommand

// @f4 0x142a75d60
namespace ns_init_bhkConvert_vHk2BSScaleSC_CheckFastTravelCommand {
extern float fHk2BSScaleSC_CheckFastTravelCommand;
extern float vHk2BSScaleSC_CheckFastTravelCommand;
extern float vHk2BSScaleSC_m128_f32_1_CheckFastTravelCommand;
extern float vHk2BSScaleSC_m128_f32_2_CheckFastTravelCommand;

void init_bhkConvert_vHk2BSScaleSC_CheckFastTravelCommand()
{
	vHk2BSScaleSC_CheckFastTravelCommand = fHk2BSScaleSC_CheckFastTravelCommand;
	vHk2BSScaleSC_m128_f32_1_CheckFastTravelCommand = fHk2BSScaleSC_CheckFastTravelCommand;
	vHk2BSScaleSC_m128_f32_2_CheckFastTravelCommand = fHk2BSScaleSC_CheckFastTravelCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CheckFastTravelCommand

// @f4 0x142bc71f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CheckFastTravelCommand

// @f4 0x142bc7250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CheckFastTravelCommand

// @f4 0x142bc7260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CheckFastTravelCommand

// @f4 0x142bc7270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CheckFastTravelCommand
