// Functions of game/interface/companionapp/commands/ToggleComponentFavoriteCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409fb1c0
namespace ns_ToggleComponentFavoriteCommand_lambda_3917b636_operator_call {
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
bool ToggleComponentFavoriteCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_3917b636_operator_call

// @f4 0x1409fb210
namespace ns_ToggleComponentFavoriteCommand_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleComponentFavoriteCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_4b841932_operator_call

// @f4 0x1409fb260
namespace ns_ToggleComponentFavoriteCommand_ctor {
class PipboyCommand
{
public:
    PipboyCommand(unsigned int auiId) throw();
    virtual ~PipboyCommand();
    char pad08[0x20];
};

// src: PC_PDB_2019 0x1409fb260
class ToggleComponentFavoriteCommand : public PipboyCommand
{
public:
    ToggleComponentFavoriteCommand(unsigned int auiId) throw();
    virtual ~ToggleComponentFavoriteCommand();

    unsigned int uiInventoryVersion;    // 0x28
    unsigned int uiComponentID;         // 0x2c
};

ToggleComponentFavoriteCommand::ToggleComponentFavoriteCommand(unsigned int auiId) throw()
    : PipboyCommand(auiId), uiInventoryVersion(0), uiComponentID(0)
{
}
}   // namespace ns_ToggleComponentFavoriteCommand_ctor

// @f4 0x1409fb290
namespace ns_ToggleComponentFavoriteCommand_Init {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	unsigned int u2c;
};

unsigned __int64 Json_Value_operator_index_uint_jsoncpp(unsigned __int64, unsigned int);
unsigned int Json_Value_asUInt(unsigned __int64);

void ToggleComponentFavoriteCommand_Init(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Json_Value_operator_index_uint_jsoncpp(auiArg1, 0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = Json_Value_asUInt(v0);
	apThis->u2c = (unsigned int)r1;
	unsigned __int64 v1 = r1;
	unsigned __int64 r2 = Json_Value_operator_index_uint_jsoncpp(auiArg1, 1);
	unsigned __int64 v2 = r2;
	unsigned int r3 = Json_Value_asUInt(v2);
	unsigned __int64 v3 = r3;
	apThis->u28 = (unsigned int)v3;
}
}   // namespace ns_ToggleComponentFavoriteCommand_Init

// @f4 0x1409fb2e0
namespace ns_ToggleComponentFavoriteCommand_DoValidate {
struct LocalMemoryManager;

struct MemoryManagerCopy;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager*,int32_t*);
void* MemoryManager_Allocate(LocalMemoryManager*,size_t,uint32_t,bool);

struct Request {
    uint8_t unk00[8];
    uint32_t id;
    uint8_t unk0c[0x1c];
    uint32_t expected;
};

extern uint8_t* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

void* ToggleComponentFavoriteCommand_DoValidate(Request* request)
{
    bool satisfied = request->expected == PipboyInventoryData_QInventoryVersion(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((LocalMemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate((LocalMemoryManager*)&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace ns_ToggleComponentFavoriteCommand_DoValidate

// @f4 0x1409fb370
namespace ns_ToggleComponentFavoriteCommand_DoExecute {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x20];
	unsigned int u2c;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void PipboyInventoryMenu_ToggleComponentFavorite(unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ToggleComponentFavoriteCommand_DoExecute(Object* apThis)
{
	PipboyInventoryMenu_ToggleComponentFavorite(apThis->u2c);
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
}   // namespace ns_ToggleComponentFavoriteCommand_DoExecute

// @f4 0x1409fb3f0
namespace ns_ToggleComponentFavoriteCommand_lambda_ae548c16_operator_call {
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
bool ToggleComponentFavoriteCommand_lambda_ae548c16_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_ae548c16_operator_call

// @f4 0x1409fb470
namespace ns_ToggleComponentFavoriteCommand_lambda_9acd2f15_operator_call {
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
bool ToggleComponentFavoriteCommand_lambda_9acd2f15_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_9acd2f15_operator_call

// @f4 0x1409fb500
namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ToggleComponentFavoriteCommand_lambda_ac8b09ed_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_operator_call

// @f4 0x1409fb520
namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ToggleComponentFavoriteCommand_lambda_ac8b09ed_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_ac8b09ed_helper_func_cdecl

// @f4 0x1409fb570
namespace ns_ToggleComponentFavoriteCommand_lambda_349e365c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleComponentFavoriteCommand_lambda_349e365c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_349e365c_operator_call

// @f4 0x1409fb5c0
namespace ns_ToggleComponentFavoriteCommand_lambda_349e365c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ToggleComponentFavoriteCommand_lambda_349e365c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ToggleComponentFavoriteCommand_lambda_349e365c_helper_func_cdecl

// @f4 0x1409fb630
namespace ns_ToggleComponentFavoriteCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ToggleComponentFavoriteCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_ToggleComponentFavoriteCommand_scalar_deleting_dtor

// @f4 0x142a76c60
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand

// @f4 0x142a76c90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ToggleComponentFavoriteCommand {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ToggleComponentFavoriteCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ToggleComponentFavoriteCommand

// @f4 0x142a76ca0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ToggleComponentFavoriteCommand {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ToggleComponentFavoriteCommand

// @f4 0x142a76cf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand

// @f4 0x142a76d00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand

// @f4 0x142a76d10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand

// @f4 0x142a76d20
namespace ns_init_DEG_15_ToggleComponentFavoriteCommand {
extern float DEG_1_ToggleComponentFavoriteCommand;
extern float real_41700000;
extern float DEG_15_ToggleComponentFavoriteCommand;

void init_DEG_15_ToggleComponentFavoriteCommand()
{
	DEG_15_ToggleComponentFavoriteCommand = real_41700000 * DEG_1_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_DEG_15_ToggleComponentFavoriteCommand

// @f4 0x142a76d40
namespace ns_init_DEG_1_ToggleComponentFavoriteCommand {
extern float DEG_TO_RAD_ToggleComponentFavoriteCommand;
extern float DEG_1_ToggleComponentFavoriteCommand;

void init_DEG_1_ToggleComponentFavoriteCommand()
{
    DEG_1_ToggleComponentFavoriteCommand = DEG_TO_RAD_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_DEG_1_ToggleComponentFavoriteCommand

// @f4 0x142a76d60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ToggleComponentFavoriteCommand {
extern unsigned char EmptyIdentifierSC_ToggleComponentFavoriteCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ToggleComponentFavoriteCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ToggleComponentFavoriteCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ToggleComponentFavoriteCommand

// @f4 0x142a76d70
namespace ns_init_bhkConvert_fBS2HkScaleSC_ToggleComponentFavoriteCommand {
extern float fHk2BSScaleSC_ToggleComponentFavoriteCommand;
extern float fBS2HkScaleSC_ToggleComponentFavoriteCommand;

float init_bhkConvert_fBS2HkScaleSC_ToggleComponentFavoriteCommand()
{
    fBS2HkScaleSC_ToggleComponentFavoriteCommand = 1.0f / fHk2BSScaleSC_ToggleComponentFavoriteCommand;
    return 1.0f / fHk2BSScaleSC_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ToggleComponentFavoriteCommand

// @f4 0x142a76d90
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand {
extern float DEG_15_ToggleComponentFavoriteCommand;
extern float fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand()
{
    fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand = DEG_15_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ToggleComponentFavoriteCommand

// @f4 0x142a76db0
namespace ns_init_Movement_Constants_fSmallAngleS_ToggleComponentFavoriteCommand {
extern float DEG_1_ToggleComponentFavoriteCommand;
extern float fSmallAngleS_ToggleComponentFavoriteCommand;

void init_Movement_Constants_fSmallAngleS_ToggleComponentFavoriteCommand()
{
    fSmallAngleS_ToggleComponentFavoriteCommand = DEG_1_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ToggleComponentFavoriteCommand

// @f4 0x142a76dd0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ToggleComponentFavoriteCommand {
extern float DEG_1_ToggleComponentFavoriteCommand;
extern float fSmallAngleSpeedS_ToggleComponentFavoriteCommand;

void init_Movement_Constants_fSmallAngleSpeedS_ToggleComponentFavoriteCommand()
{
    fSmallAngleSpeedS_ToggleComponentFavoriteCommand = DEG_1_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ToggleComponentFavoriteCommand

// @f4 0x142a76df0
namespace ns_init_bhkConvert_vBS2HkScaleSC_ToggleComponentFavoriteCommand {
extern float fBS2HkScaleSC_ToggleComponentFavoriteCommand;
extern float vBS2HkScaleSC_ToggleComponentFavoriteCommand;
extern float vBS2HkScaleSC_m128_f32_1_ToggleComponentFavoriteCommand;
extern float vBS2HkScaleSC_m128_f32_2_ToggleComponentFavoriteCommand;

void init_bhkConvert_vBS2HkScaleSC_ToggleComponentFavoriteCommand()
{
	vBS2HkScaleSC_ToggleComponentFavoriteCommand = fBS2HkScaleSC_ToggleComponentFavoriteCommand;
	vBS2HkScaleSC_m128_f32_1_ToggleComponentFavoriteCommand = fBS2HkScaleSC_ToggleComponentFavoriteCommand;
	vBS2HkScaleSC_m128_f32_2_ToggleComponentFavoriteCommand = fBS2HkScaleSC_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ToggleComponentFavoriteCommand

// @f4 0x142a76e20
namespace ns_init_bhkConvert_vHk2BSScaleSC_ToggleComponentFavoriteCommand {
extern float fHk2BSScaleSC_ToggleComponentFavoriteCommand;
extern float vHk2BSScaleSC_ToggleComponentFavoriteCommand;
extern float vHk2BSScaleSC_m128_f32_1_ToggleComponentFavoriteCommand;
extern float vHk2BSScaleSC_m128_f32_2_ToggleComponentFavoriteCommand;

void init_bhkConvert_vHk2BSScaleSC_ToggleComponentFavoriteCommand()
{
	vHk2BSScaleSC_ToggleComponentFavoriteCommand = fHk2BSScaleSC_ToggleComponentFavoriteCommand;
	vHk2BSScaleSC_m128_f32_1_ToggleComponentFavoriteCommand = fHk2BSScaleSC_ToggleComponentFavoriteCommand;
	vHk2BSScaleSC_m128_f32_2_ToggleComponentFavoriteCommand = fHk2BSScaleSC_ToggleComponentFavoriteCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ToggleComponentFavoriteCommand

// @f4 0x142bc7760
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ToggleComponentFavoriteCommand

// @f4 0x142bc77c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ToggleComponentFavoriteCommand

// @f4 0x142bc77d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ToggleComponentFavoriteCommand

// @f4 0x142bc77e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ToggleComponentFavoriteCommand
