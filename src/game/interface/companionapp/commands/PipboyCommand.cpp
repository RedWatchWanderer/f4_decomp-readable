// Functions of game/interface/companionapp/commands/PipboyCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9470
namespace ns_PipboyCommand_lambda_3917b636_operator_call {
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
bool PipboyCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCommand_lambda_3917b636_operator_call

// @f4 0x1409f94c0
namespace ns_PipboyCommand_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_PipboyCommand_lambda_4b841932_operator_call

// @f4 0x1409f9510
namespace ns_PipboyCommand_ctor {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};

extern void* PipboyCommand_vftable[];

Object* PipboyCommand_ctor(Object* apThis, unsigned int auiArg1)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->pVtable = PipboyCommand_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_PipboyCommand_ctor

// @f4 0x1409f9540
namespace ns_PipboyCommand_dtor {
extern "C" void* PipboyCommand_vftable;

struct PipboyCommand {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

extern "C" void PipboyCommand_dtor(PipboyCommand* self)
{
    self->vtable = &PipboyCommand_vftable;
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p10);
        reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p10, 1);
    }
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p18);
        reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p18, 1);
    }
}
}   // namespace ns_PipboyCommand_dtor

// @f4 0x1409f9590
namespace ns_PipboyCommand_Validate {
// src: reasoned name unknown; kept as the placeholder.

extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

bool PipboyDataManager_IsReadOnly(void* obj);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
void* PipboyCommandResult_ctor(void* mem, uint32_t count, uint64_t a, uint64_t b);

struct Owner {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    uint32_t unk08val;
    uint32_t pad0c;
    void* unk10ptr;
    uint64_t unk18;
    uint8_t unk20;

    void PipboyCommand_Validate();
};

// Creates the backing object: a fresh heap object when allowed, otherwise the virtual default.
void Owner::PipboyCommand_Validate()
{
    if (!unk20 && PipboyDataManager_IsReadOnly(BSTSingletonSDMBase_pinstanceS_PipboyDataManager)) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
        unk10ptr = mem ? PipboyCommandResult_ctor(mem, unk08val, 0, 0) : mem;
    } else {
        unk10ptr = unk10();
    }
}
}   // namespace ns_PipboyCommand_Validate

// @f4 0x1409f9630
namespace ns_PipboyCommand_Execute {
// src: reasoned name. An object that caches the answer of its virtual slot 3 at +0x18.
class CachesSlot3 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* Compute();  // 03 (reasoned name)

    char unk08[0x10];  // 08
    void* cached;      // 18
};

// src: reasoned name. Asks virtual slot 3 and keeps the answer.
void PipboyCommand_Execute(CachesSlot3* object)
{
    object->cached = object->Compute();
}
}   // namespace ns_PipboyCommand_Execute

// @f4 0x1409f9650
namespace ns_PipboyCommand_DoValidate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void PipboyCommandResult_ctor(void* self, uint32_t a, bool b, uint32_t c);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    uint32_t f08;
};

extern "C" void PipboyCommand_DoValidate(Cls* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10U, 0U, 0U);
    if (result != nullptr) {
        PipboyCommandResult_ctor(result, self->f08, true, 0U);
    }
}
}   // namespace ns_PipboyCommand_DoValidate

// @f4 0x1409f96d0
namespace ns_PipboyCommand_lambda_c231b5c0_operator_call {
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
bool PipboyCommand_lambda_c231b5c0_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCommand_lambda_c231b5c0_operator_call

// @f4 0x1409f9750
namespace ns_PipboyCommand_lambda_eea52224_operator_call {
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
bool PipboyCommand_lambda_eea52224_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCommand_lambda_eea52224_operator_call

// @f4 0x1409f97e0
namespace ns_PipboyCommand_lambda_4b6a5454_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyCommand_lambda_4b6a5454_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PipboyCommand_lambda_4b6a5454_operator_call

// @f4 0x1409f9800
namespace ns_PipboyCommand_lambda_4b6a5454_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyCommand_lambda_4b6a5454_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PipboyCommand_lambda_4b6a5454_helper_func_cdecl

// @f4 0x1409f9850
namespace ns_PipboyCommand_lambda_58035552_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCommand_lambda_58035552_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_PipboyCommand_lambda_58035552_operator_call

// @f4 0x1409f98a0
namespace ns_PipboyCommand_lambda_58035552_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCommand_lambda_58035552_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_PipboyCommand_lambda_58035552_helper_func_cdecl

// @f4 0x1409f9900
namespace ns_PipboyCommand_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyCommand_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyCommand_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = PipboyCommand_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
    }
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
}   // namespace ns_PipboyCommand_scalar_deleting_dtor

// @f4 0x142a76320
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand

// @f4 0x142a76350
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyCommand {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyCommand

// @f4 0x142a76360
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand

// @f4 0x142a76370
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand

// @f4 0x142a76380
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand

// @f4 0x142a76390
namespace ns_init_DEG_15_PipboyCommand {
extern float DEG_1_PipboyCommand;
extern float real_41700000;
extern float DEG_15_PipboyCommand;

void init_DEG_15_PipboyCommand()
{
	DEG_15_PipboyCommand = real_41700000 * DEG_1_PipboyCommand;
}
}   // namespace ns_init_DEG_15_PipboyCommand

// @f4 0x142a763b0
namespace ns_init_DEG_1_PipboyCommand {
extern float DEG_TO_RAD_PipboyCommand;
extern float DEG_1_PipboyCommand;

void init_DEG_1_PipboyCommand()
{
    DEG_1_PipboyCommand = DEG_TO_RAD_PipboyCommand;
}
}   // namespace ns_init_DEG_1_PipboyCommand

// @f4 0x142a763d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCommand {
extern unsigned char EmptyIdentifierSC_PipboyCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCommand

// @f4 0x142a763e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCommand {
extern float fHk2BSScaleSC_PipboyCommand;
extern float fBS2HkScaleSC_PipboyCommand;

float init_bhkConvert_fBS2HkScaleSC_PipboyCommand()
{
    fBS2HkScaleSC_PipboyCommand = 1.0f / fHk2BSScaleSC_PipboyCommand;
    return 1.0f / fHk2BSScaleSC_PipboyCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCommand

// @f4 0x142a76400
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCommand {
extern float DEG_15_PipboyCommand;
extern float fMaxAngleToConsiderForwardC_PipboyCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCommand()
{
    fMaxAngleToConsiderForwardC_PipboyCommand = DEG_15_PipboyCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCommand

// @f4 0x142a76420
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyCommand {
extern float DEG_1_PipboyCommand;
extern float fSmallAngleS_PipboyCommand;

void init_Movement_Constants_fSmallAngleS_PipboyCommand()
{
    fSmallAngleS_PipboyCommand = DEG_1_PipboyCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyCommand

// @f4 0x142a76440
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCommand {
extern float DEG_1_PipboyCommand;
extern float fSmallAngleSpeedS_PipboyCommand;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyCommand()
{
    fSmallAngleSpeedS_PipboyCommand = DEG_1_PipboyCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCommand

// @f4 0x142a76460
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCommand {
extern float fBS2HkScaleSC_PipboyCommand;
extern float vBS2HkScaleSC_PipboyCommand;
extern float vBS2HkScaleSC_m128_f32_1_PipboyCommand;
extern float vBS2HkScaleSC_m128_f32_2_PipboyCommand;

void init_bhkConvert_vBS2HkScaleSC_PipboyCommand()
{
	vBS2HkScaleSC_PipboyCommand = fBS2HkScaleSC_PipboyCommand;
	vBS2HkScaleSC_m128_f32_1_PipboyCommand = fBS2HkScaleSC_PipboyCommand;
	vBS2HkScaleSC_m128_f32_2_PipboyCommand = fBS2HkScaleSC_PipboyCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCommand

// @f4 0x142a76490
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCommand {
extern float fHk2BSScaleSC_PipboyCommand;
extern float vHk2BSScaleSC_PipboyCommand;
extern float vHk2BSScaleSC_m128_f32_1_PipboyCommand;
extern float vHk2BSScaleSC_m128_f32_2_PipboyCommand;

void init_bhkConvert_vHk2BSScaleSC_PipboyCommand()
{
	vHk2BSScaleSC_PipboyCommand = fHk2BSScaleSC_PipboyCommand;
	vHk2BSScaleSC_m128_f32_1_PipboyCommand = fHk2BSScaleSC_PipboyCommand;
	vHk2BSScaleSC_m128_f32_2_PipboyCommand = fHk2BSScaleSC_PipboyCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCommand

// @f4 0x142bc7450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCommand

// @f4 0x142bc74b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyCommand

// @f4 0x142bc74c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyCommand

// @f4 0x142bc74d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyCommand
