// Functions of game/ai/ActorPackageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x140e228d0
namespace ns_ActorPackageData_dtor {
// The destructor of ActorPackageData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

ActorPackageData::~ActorPackageData()
{
}
}   // namespace ns_ActorPackageData_dtor

// @f4 0x140e229c0
namespace ns_ActorPackageData_CreateActorPackageDataFromType {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct Object;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

Object* CustomActorPackageData_ctor(void* memory, void* package);
Object* UseWeaponActorPackageData_ctor(void* memory);
Object* GuardActorPackageData_ctor(void* memory);
Object* PatrolActorPackageData_ctor(void* memory);
Object* EscortActorPackageData_ctor(void* memory);

Object* ActorPackageData_CreateActorPackageDataFromType(int type)
{
    Object* result = 0;

    switch (type)
    {
    case 2:
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        if (void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false))
            result = EscortActorPackageData_ctor(memory);
        break;

    case 13:
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        if (void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false))
            result = PatrolActorPackageData_ctor(memory);
        break;

    case 14:
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        if (void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, false))
            result = GuardActorPackageData_ctor(memory);
        break;

    case 16:
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        if (void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false))
            result = UseWeaponActorPackageData_ctor(memory);
        break;

    case 18:
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        if (void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false))
            result = CustomActorPackageData_ctor(memory, 0);
        break;
    }

    return result;
}
}   // namespace ns_ActorPackageData_CreateActorPackageDataFromType

// @f4 0x140e22b70
namespace ns_ActorPackageLoadFormBuffer_ctor_ActorPackageData {
struct Link
{
    void* target;           // 0x00
    void* next;             // 0x08
};

Link* ActorPackageLoadFormBuffer_ctor_ActorPackageData(Link* self, void* target)
{
    self->target = target;
    self->next = 0;
    return self;
}
}   // namespace ns_ActorPackageLoadFormBuffer_ctor_ActorPackageData

// @f4 0x140e22b90
namespace ns_ActorPackageLoadFormBuffer_ctor_TESPackage {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ActorPackageLoadFormBuffer_ctor_TESPackage(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_ActorPackageLoadFormBuffer_ctor_TESPackage

// @f4 0x140e22bb0
namespace ns_ActorPackageData_lambda_7a6b16ce_ctor {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* ActorPackageData_lambda_7a6b16ce_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace ns_ActorPackageData_lambda_7a6b16ce_ctor

// @f4 0x140e22bc0
namespace ns_ActorPackageData_lambda_7a6b16ce_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorPackageData_lambda_7a6b16ce_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorPackageData_lambda_7a6b16ce_operator_call

// @f4 0x140e22c40
namespace ns_ActorPackageData_lambda_e6d13d00_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorPackageData_lambda_e6d13d00_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorPackageData_lambda_e6d13d00_operator_call

// @f4 0x140e22cd0
namespace ns_ActorPackageData_lambda_d90f4651_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorPackageData_lambda_d90f4651_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ActorPackageData_lambda_d90f4651_operator_call

// @f4 0x140e22d20
namespace ns_ActorPackageData_lambda_d90f4651_helper_func_cdecl {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool ActorPackageData_lambda_d90f4651_helper_func_cdecl(Asset* const& entry)
{
    NotifyChangedAsset(entry, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_ActorPackageData_lambda_d90f4651_helper_func_cdecl

// @f4 0x140e22da0
namespace ns_ActorPackageData_lambda_52b5ca24_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorPackageData_lambda_52b5ca24_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ActorPackageData_lambda_52b5ca24_operator_call

// @f4 0x140e22dc0
namespace ns_ActorPackageData_lambda_52b5ca24_helper_func_cdecl {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

bool BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(ResourceRegistry* registry, const ResourceHandle& handle);

bool ActorPackageData_lambda_52b5ca24_helper_func_cdecl(const ResourceHandle& handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ActorPackageData_lambda_52b5ca24_helper_func_cdecl

// @f4 0x142aa7890
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData

// @f4 0x142aa78c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorPackageData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorPackageData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorPackageData

// @f4 0x142aa78d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData

// @f4 0x142aa78e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData

// @f4 0x142aa78f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorPackageData {
extern unsigned char EmptyIdentifierSC_ActorPackageData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorPackageData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorPackageData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorPackageData

// @f4 0x142bdf1e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackageData

// @f4 0x142bdf240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackageData

// @f4 0x142bdf250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackageData
