// Functions of game/interface/companionapp/commands/SetCustomMapMarkerCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f9f30
namespace ns_lambda_3917b636_operator_call_SetCustomMapMarkerCommand {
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
bool lambda_3917b636_operator_call_SetCustomMapMarkerCommand(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_SetCustomMapMarkerCommand

// @f4 0x1409f9f80
namespace ns_lambda_4b841932_operator_call_SetCustomMapMarkerCommand {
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
bool lambda_4b841932_operator_call_SetCustomMapMarkerCommand(void* context, Entry** item)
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
}   // namespace ns_lambda_4b841932_operator_call_SetCustomMapMarkerCommand

// @f4 0x1409f9fd0
namespace ns_SetCustomMapMarkerCommand_ctor {
// src: PC_PDB_2019 0x1409f9fd0
extern "C" void PipboyCommand_ctor(void* self, unsigned int auiId);
extern void* SetCustomMapMarkerCommand_vftable;
class SetCustomMapMarkerCommand
{
public:
    SetCustomMapMarkerCommand(unsigned int auiId);
        char pad00[0x28]; float fPositionX; float fPositionY; bool isLocalMap;

};
SetCustomMapMarkerCommand::SetCustomMapMarkerCommand(unsigned int auiId)
{
    PipboyCommand_ctor(this, auiId);
    *(void**)this = &SetCustomMapMarkerCommand_vftable;
    fPositionX = 0.0f;
    fPositionY = 0.0f;
    isLocalMap = false;
}
}   // namespace ns_SetCustomMapMarkerCommand_ctor

// @f4 0x1409fa000
namespace ns_SetCustomMapMarkerCommand_Init {
namespace Json {

// A JSON value: array element access and conversions.
class Value {
public:
    Value& Json_Value_operator_index_jsoncpp(uint32_t index);
    bool asBool() const;
    float asFloat() const;
    uint32_t Json_Value_size() const;
};

}  // namespace Json

// Places a custom map marker: two coordinates and an optional flag.  src: RTTI (class name)
struct SetCustomMapMarkerCommand {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float x;
    float y;
    bool unk30;

    void Init(Json::Value& arguments);
};

// Reads the command's arguments from a JSON array.
void SetCustomMapMarkerCommand::Init(Json::Value& arguments)
{
    x = arguments.Json_Value_operator_index_jsoncpp(0).asFloat();
    y = arguments.Json_Value_operator_index_jsoncpp(1).asFloat();
    if (arguments.Json_Value_size() >= 3) {
        unk30 = arguments.Json_Value_operator_index_jsoncpp(2).asBool();
    }
}
}   // namespace ns_SetCustomMapMarkerCommand_Init

// @f4 0x1409fa1a0
namespace ns_lambda_a4363942_operator_call {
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
bool lambda_a4363942_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_a4363942_operator_call

// @f4 0x1409fa220
namespace ns_lambda_cfa7ac12_operator_call {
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
bool lambda_cfa7ac12_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_cfa7ac12_operator_call

// @f4 0x1409fa2b0
namespace ns_lambda_b967d141_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_b967d141_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_b967d141_operator_call

// @f4 0x1409fa2d0
namespace ns_lambda_b967d141_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_b967d141_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_b967d141_helper_func_cdecl

// @f4 0x1409fa320
namespace ns_lambda_0a994bb0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a994bb0_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_0a994bb0_operator_call

// @f4 0x1409fa370
namespace ns_lambda_0a994bb0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a994bb0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_0a994bb0_helper_func_cdecl

// @f4 0x1409fa420
namespace ns_SetCustomMapMarkerCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SetCustomMapMarkerCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_SetCustomMapMarkerCommand_scalar_deleting_dtor

// @f4 0x142a766c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand

// @f4 0x142a766f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SetCustomMapMarkerCommand {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SetCustomMapMarkerCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SetCustomMapMarkerCommand

// @f4 0x142a76700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand

// @f4 0x142a76710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2;

void init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2

// @f4 0x142a76720
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3;

void init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3

// @f4 0x142a76730
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4;

void init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4

// @f4 0x142a76740
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5;

void init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5

// @f4 0x142a76750
namespace ns_init_DEG_15_SetCustomMapMarkerCommand {
extern float DEG_1_SetCustomMapMarkerCommand;
extern float real_41700000;
extern float DEG_15_SetCustomMapMarkerCommand;

void init_DEG_15_SetCustomMapMarkerCommand()
{
	DEG_15_SetCustomMapMarkerCommand = real_41700000 * DEG_1_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_DEG_15_SetCustomMapMarkerCommand

// @f4 0x142a76770
namespace ns_init_DEG_1_SetCustomMapMarkerCommand {
extern float DEG_TO_RAD_SetCustomMapMarkerCommand;
extern float DEG_1_SetCustomMapMarkerCommand;

void init_DEG_1_SetCustomMapMarkerCommand()
{
    DEG_1_SetCustomMapMarkerCommand = DEG_TO_RAD_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_DEG_1_SetCustomMapMarkerCommand

// @f4 0x142a76790
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SetCustomMapMarkerCommand {
extern unsigned char EmptyIdentifierSC_SetCustomMapMarkerCommand[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SetCustomMapMarkerCommand()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_SetCustomMapMarkerCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SetCustomMapMarkerCommand

// @f4 0x142a767a0
namespace ns_init_bhkConvert_fBS2HkScaleSC_SetCustomMapMarkerCommand {
extern float fHk2BSScaleSC_SetCustomMapMarkerCommand;
extern float fBS2HkScaleSC_SetCustomMapMarkerCommand;

float init_bhkConvert_fBS2HkScaleSC_SetCustomMapMarkerCommand()
{
    fBS2HkScaleSC_SetCustomMapMarkerCommand = 1.0f / fHk2BSScaleSC_SetCustomMapMarkerCommand;
    return 1.0f / fHk2BSScaleSC_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SetCustomMapMarkerCommand

// @f4 0x142a767c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SetCustomMapMarkerCommand {
extern float DEG_15_SetCustomMapMarkerCommand;
extern float fMaxAngleToConsiderForwardC_SetCustomMapMarkerCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SetCustomMapMarkerCommand()
{
    fMaxAngleToConsiderForwardC_SetCustomMapMarkerCommand = DEG_15_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SetCustomMapMarkerCommand

// @f4 0x142a767e0
namespace ns_init_Movement_Constants_fSmallAngleS_SetCustomMapMarkerCommand {
extern float DEG_1_SetCustomMapMarkerCommand;
extern float fSmallAngleS_SetCustomMapMarkerCommand;

void init_Movement_Constants_fSmallAngleS_SetCustomMapMarkerCommand()
{
    fSmallAngleS_SetCustomMapMarkerCommand = DEG_1_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SetCustomMapMarkerCommand

// @f4 0x142a76800
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SetCustomMapMarkerCommand {
extern float DEG_1_SetCustomMapMarkerCommand;
extern float fSmallAngleSpeedS_SetCustomMapMarkerCommand;

void init_Movement_Constants_fSmallAngleSpeedS_SetCustomMapMarkerCommand()
{
    fSmallAngleSpeedS_SetCustomMapMarkerCommand = DEG_1_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SetCustomMapMarkerCommand

// @f4 0x142a76820
namespace ns_init_bhkConvert_vBS2HkScaleSC_SetCustomMapMarkerCommand {
extern float fBS2HkScaleSC_SetCustomMapMarkerCommand;
extern float vBS2HkScaleSC_SetCustomMapMarkerCommand;
extern float vBS2HkScaleSC_m128_f32_1_SetCustomMapMarkerCommand;
extern float vBS2HkScaleSC_m128_f32_2_SetCustomMapMarkerCommand;

void init_bhkConvert_vBS2HkScaleSC_SetCustomMapMarkerCommand()
{
	vBS2HkScaleSC_SetCustomMapMarkerCommand = fBS2HkScaleSC_SetCustomMapMarkerCommand;
	vBS2HkScaleSC_m128_f32_1_SetCustomMapMarkerCommand = fBS2HkScaleSC_SetCustomMapMarkerCommand;
	vBS2HkScaleSC_m128_f32_2_SetCustomMapMarkerCommand = fBS2HkScaleSC_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SetCustomMapMarkerCommand

// @f4 0x142a76850
namespace ns_init_bhkConvert_vHk2BSScaleSC_SetCustomMapMarkerCommand {
extern float fHk2BSScaleSC_SetCustomMapMarkerCommand;
extern float vHk2BSScaleSC_SetCustomMapMarkerCommand;
extern float vHk2BSScaleSC_m128_f32_1_SetCustomMapMarkerCommand;
extern float vHk2BSScaleSC_m128_f32_2_SetCustomMapMarkerCommand;

void init_bhkConvert_vHk2BSScaleSC_SetCustomMapMarkerCommand()
{
	vHk2BSScaleSC_SetCustomMapMarkerCommand = fHk2BSScaleSC_SetCustomMapMarkerCommand;
	vHk2BSScaleSC_m128_f32_1_SetCustomMapMarkerCommand = fHk2BSScaleSC_SetCustomMapMarkerCommand;
	vHk2BSScaleSC_m128_f32_2_SetCustomMapMarkerCommand = fHk2BSScaleSC_SetCustomMapMarkerCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SetCustomMapMarkerCommand

// @f4 0x142bc7590
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SetCustomMapMarkerCommand

// @f4 0x142bc75f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand

// @f4 0x142bc7600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_2

// @f4 0x142bc7610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_3

// @f4 0x142bc7620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_4

// @f4 0x142bc7630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SetCustomMapMarkerCommand_5
