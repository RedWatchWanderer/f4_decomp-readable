// Functions of game/interface/companionapp/commands/DropItemCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f7e40
namespace ns_DropItemCommand_lambda_3917b636_operator_call {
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
bool DropItemCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DropItemCommand_lambda_3917b636_operator_call

// @f4 0x1409f7e90
namespace ns_DropItemCommand_lambda_4b841932_operator_call {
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
bool DropItemCommand_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_DropItemCommand_lambda_4b841932_operator_call

// @f4 0x1409f7ee0
namespace ns_DropItemCommand_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class CommandBase_PipboyCommand_ctor
{
public:
    CommandBase_PipboyCommand_ctor();
    virtual void Dummy0();
    char pad[0x20];
};

class DropItemCommand : public CommandBase_PipboyCommand_ctor
{
public:
    DropItemCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    LocalBSTArray<void*> a;    // 0x38
};

DropItemCommand::DropItemCommand() : target(0), slot(0)
{
}
}   // namespace ns_DropItemCommand_ctor

// @f4 0x1409f7f30
namespace ns_DropItemCommand_Init {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// src: f4decomp_symbols.json (Json::Value)
class Value {
public:
    Value& operator[](uint32_t index);
    uint32_t asUInt() const;
    uint32_t size() const;
};
}

class PipboyCommandResult;

// A BSTArray of 32-bit values on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        uint32_t* slot = static_cast<uint32_t*>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// src: PC_PDB_2019 PipboyCommand
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arParams) = 0;

    uint32_t uiId;
    const PipboyCommandResult* pValidationResult;
    const PipboyCommandResult* pExecutionResult;
    bool IsReadOnly;
};

// src: PC_PDB_2019 DropItemCommand
class DropItemCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t uiCount;
    Unknown_Array StackIds;
};

// src: PC_PDB_2019 0x1409f7f30
void DropItemCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    uiCount = arParams[1u].asUInt();
    uiInventoryVersion = arParams[2u].asUInt();
    uint32_t i = 0;
    for (; i < arParams[3u].size(); ++i) {
        Json::Value& item = arParams[3u][i];
        StackIds.Add(item.asUInt());
    }
}
}   // namespace ns_DropItemCommand_Init

// @f4 0x1409f8070
namespace ns_DropItemCommand_DoValidate {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(LocalMemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable;
struct Registry;
struct Entry;

struct Request {
    uint8_t unk00[8];
    uint32_t id;               // 08
    uint8_t unk0c[0x1c];
    uint32_t formId;           // 28
    uint32_t expected;         // 2c
    uint8_t unk30[0x18];
    uint32_t required;         // 48
};

extern uint8_t* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern CountTable* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
bool BGSInventoryInterface_IsValidHandle(uint32_t* formId);
Entry* BGSInventoryInterface_RequestInventoryItem(CountTable* table, uint32_t* formId);
uint32_t BGSInventoryItem_GetStackCount(Entry* entry);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied(Request* request)
{
    if (request->expected == PipboyInventoryData_QInventoryVersion(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358) && BGSInventoryInterface_IsValidHandle(&request->formId)) {
        uint32_t required = request->required;
        Entry* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &request->formId);
        if (BGSInventoryItem_GetStackCount(entry) >= required)
            return true;
    }
    return false;
}

void* DropItemCommand_DoValidate(Request* request)
{
    bool satisfied = IsSatisfied(request);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace ns_DropItemCommand_DoValidate

// @f4 0x1409f8140
namespace ns_DropItemCommand_DoExecute {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x1c];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void PipboyInventoryMenu_DropItem(unsigned int, void*, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void DropItemCommand_DoExecute(Object* apThis)
{
	PipboyInventoryMenu_DropItem(apThis->u28, &apThis->k38, apThis->u30);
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
}   // namespace ns_DropItemCommand_DoExecute

// @f4 0x1409f81d0
namespace ns_DropItemCommand_lambda_8ab60873_operator_call {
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
bool DropItemCommand_lambda_8ab60873_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DropItemCommand_lambda_8ab60873_operator_call

// @f4 0x1409f8250
namespace ns_DropItemCommand_lambda_fc25a7d9_operator_call {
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
bool DropItemCommand_lambda_fc25a7d9_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DropItemCommand_lambda_fc25a7d9_operator_call

// @f4 0x1409f82e0
namespace ns_DropItemCommand_lambda_2a03b3ae_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DropItemCommand_lambda_2a03b3ae_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_DropItemCommand_lambda_2a03b3ae_operator_call

// @f4 0x1409f8300
namespace ns_DropItemCommand_lambda_2a03b3ae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool DropItemCommand_lambda_2a03b3ae_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_DropItemCommand_lambda_2a03b3ae_helper_func_cdecl

// @f4 0x1409f8350
namespace ns_DropItemCommand_lambda_686f5cde_operator_call {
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
bool DropItemCommand_lambda_686f5cde_operator_call(void* context, Entry** item)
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
}   // namespace ns_DropItemCommand_lambda_686f5cde_operator_call

// @f4 0x1409f83a0
namespace ns_DropItemCommand_lambda_686f5cde_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DropItemCommand_lambda_686f5cde_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DropItemCommand_lambda_686f5cde_helper_func_cdecl

// @f4 0x1409f8400
namespace ns_DropItemCommand_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x38.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x38];
    HeapArray array;

    void DropItemCommand_dtor();
};

void PipboyCommand_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::DropItemCommand_dtor()
{
    array.Destroy();
    PipboyCommand_dtor(this);
}
}   // namespace ns_DropItemCommand_dtor

// @f4 0x1409f8450
namespace ns_DropItemCommand_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PipboyCommand_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* DropItemCommand_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m38, apArg2);
        apArg1->m48 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m48);
    BSTArrayHeapAllocator_dtor(&apArg1->m38);
    PipboyCommand_dtor(apArg1);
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
}   // namespace ns_DropItemCommand_scalar_deleting_dtor

// @f4 0x142a75d90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand

// @f4 0x142a75dc0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DropItemCommand {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DropItemCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DropItemCommand

// @f4 0x142a75dd0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_DropItemCommand {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_DropItemCommand

// @f4 0x142a75e20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand

// @f4 0x142a75e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand

// @f4 0x142a75e40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand

// @f4 0x142a75e50
namespace ns_init_DEG_15_DropItemCommand {
extern float DEG_1_DropItemCommand;
extern float real_41700000;
extern float DEG_15_DropItemCommand;

void init_DEG_15_DropItemCommand()
{
	DEG_15_DropItemCommand = real_41700000 * DEG_1_DropItemCommand;
}
}   // namespace ns_init_DEG_15_DropItemCommand

// @f4 0x142a75e70
namespace ns_init_DEG_1_DropItemCommand {
extern float DEG_TO_RAD_DropItemCommand;
extern float DEG_1_DropItemCommand;

void init_DEG_1_DropItemCommand()
{
    DEG_1_DropItemCommand = DEG_TO_RAD_DropItemCommand;
}
}   // namespace ns_init_DEG_1_DropItemCommand

// @f4 0x142a75e90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DropItemCommand {
extern unsigned char EmptyIdentifierSC_DropItemCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DropItemCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DropItemCommand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DropItemCommand

// @f4 0x142a75ea0
namespace ns_init_bhkConvert_fBS2HkScaleSC_DropItemCommand {
extern float fHk2BSScaleSC_DropItemCommand;
extern float fBS2HkScaleSC_DropItemCommand;

float init_bhkConvert_fBS2HkScaleSC_DropItemCommand()
{
    fBS2HkScaleSC_DropItemCommand = 1.0f / fHk2BSScaleSC_DropItemCommand;
    return 1.0f / fHk2BSScaleSC_DropItemCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DropItemCommand

// @f4 0x142a75ec0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DropItemCommand {
extern float DEG_15_DropItemCommand;
extern float fMaxAngleToConsiderForwardC_DropItemCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DropItemCommand()
{
    fMaxAngleToConsiderForwardC_DropItemCommand = DEG_15_DropItemCommand;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DropItemCommand

// @f4 0x142a75ee0
namespace ns_init_Movement_Constants_fSmallAngleS_DropItemCommand {
extern float DEG_1_DropItemCommand;
extern float fSmallAngleS_DropItemCommand;

void init_Movement_Constants_fSmallAngleS_DropItemCommand()
{
    fSmallAngleS_DropItemCommand = DEG_1_DropItemCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DropItemCommand

// @f4 0x142a75f00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DropItemCommand {
extern float DEG_1_DropItemCommand;
extern float fSmallAngleSpeedS_DropItemCommand;

void init_Movement_Constants_fSmallAngleSpeedS_DropItemCommand()
{
    fSmallAngleSpeedS_DropItemCommand = DEG_1_DropItemCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DropItemCommand

// @f4 0x142a75f20
namespace ns_init_bhkConvert_vBS2HkScaleSC_DropItemCommand {
extern float fBS2HkScaleSC_DropItemCommand;
extern float vBS2HkScaleSC_DropItemCommand;
extern float vBS2HkScaleSC_m128_f32_1_DropItemCommand;
extern float vBS2HkScaleSC_m128_f32_2_DropItemCommand;

void init_bhkConvert_vBS2HkScaleSC_DropItemCommand()
{
	vBS2HkScaleSC_DropItemCommand = fBS2HkScaleSC_DropItemCommand;
	vBS2HkScaleSC_m128_f32_1_DropItemCommand = fBS2HkScaleSC_DropItemCommand;
	vBS2HkScaleSC_m128_f32_2_DropItemCommand = fBS2HkScaleSC_DropItemCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DropItemCommand

// @f4 0x142a75f50
namespace ns_init_bhkConvert_vHk2BSScaleSC_DropItemCommand {
extern float fHk2BSScaleSC_DropItemCommand;
extern float vHk2BSScaleSC_DropItemCommand;
extern float vHk2BSScaleSC_m128_f32_1_DropItemCommand;
extern float vHk2BSScaleSC_m128_f32_2_DropItemCommand;

void init_bhkConvert_vHk2BSScaleSC_DropItemCommand()
{
	vHk2BSScaleSC_DropItemCommand = fHk2BSScaleSC_DropItemCommand;
	vHk2BSScaleSC_m128_f32_1_DropItemCommand = fHk2BSScaleSC_DropItemCommand;
	vHk2BSScaleSC_m128_f32_2_DropItemCommand = fHk2BSScaleSC_DropItemCommand;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DropItemCommand

// @f4 0x142bc7280
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DropItemCommand

// @f4 0x142bc72e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DropItemCommand

// @f4 0x142bc72f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DropItemCommand

// @f4 0x142bc7300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DropItemCommand
