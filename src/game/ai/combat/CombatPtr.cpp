// Functions of game/ai/combat/CombatPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409b3b40
namespace ns_CombatPtr_lambda_3917b636_operator_call {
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
bool CombatPtr_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatPtr_lambda_3917b636_operator_call

// @f4 0x1409b3b90
namespace ns_CombatPtr_lambda_4b841932_operator_call {
// CombatPtr_lambda_4b841932_operator_call: no real name for this routine is known from the available
// symbols. Its second argument is a handle to an object whose 32-bit state
// word begins at offset 0x0c.

static const size_t kManagerChildOffset = 0x100;

struct FlagsObject {
    uint32_t reserved0, reserved1, reserved2;
    volatile uint32_t flags;
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* manager, FlagsObject* object);
}

bool CombatPtr_lambda_4b841932_operator_call(void* self, FlagsObject** objectHandle)
{
    FlagsObject* object = *objectHandle;
    void* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t group = object->flags & 0x70000000u;
    if (group == 0x10000000u || group == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((uint8_t*)manager + kManagerChildOffset, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace ns_CombatPtr_lambda_4b841932_operator_call

// @f4 0x1409b3be0
namespace ns_CombatPtr_ctor {
// src: reasoned name. The fields this function touches.
struct Record {
    void* pointer;  // 0
    uint32_t index;  // 8
};

// src: reasoned name. Takes the pointer with no index (-1) and returns the record (a constructor, written out).
Record* CombatPtr_ctor(Record* record, void* pointer)
{
    record->pointer = pointer;
    record->index = 0xFFFFFFFF;
    return record;
}
}   // namespace ns_CombatPtr_ctor

// @f4 0x1409b3c00
namespace ns_CombatPtr_ctor_CombatBehaviorThread {
// src: reasoned name. The fields this function touches.
struct Record {
    const uint32_t* base;  // 0
    uint32_t offset;  // 8
};

// src: reasoned name. Keeps the base and the value relative to it; returns the record (a constructor, written out).
Record* CombatPtr_ctor_CombatBehaviorThread(Record* record, const uint32_t* base, uint32_t value)
{
    record->base = base;
    record->offset = value - *base;
    return record;
}
}   // namespace ns_CombatPtr_ctor_CombatBehaviorThread

// @f4 0x1409b3c20
namespace ns_CombatPtr_GetObjectA {
// src: reasoned name. A position: a pointer to a base and an offset from it (-1 when the base itself is meant).
struct BasedPosition {
    char* const* base;  // 00
    uint32_t offset;    // 08
};

// src: reasoned name. Resolves the position to an address.
char* CombatPtr_GetObjectA(const BasedPosition* position)
{
    uint32_t offset = position->offset;
    if (offset == 0xFFFFFFFF) {
        return reinterpret_cast<char*>(const_cast<char**>(position->base));
    }
    return *position->base + offset;
}
}   // namespace ns_CombatPtr_GetObjectA

// @f4 0x1409b3c40
namespace ns_AutoSetCurrentCombatBehaviorThread_ctor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's constructor, written out as a free function). Saves the current state object,
// installs the given one and returns the guard.
ThreadStateGuard* AutoSetCurrentCombatBehaviorThread_ctor(ThreadStateGuard* guard, ThreadState* state)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = state;
    guard->saved = saved;
    return guard;
}
}   // namespace ns_AutoSetCurrentCombatBehaviorThread_ctor

// @f4 0x1409b3c70
namespace ns_AutoSetCurrentCombatBehaviorThread_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. A guard that swaps the thread's state object for its lifetime.
struct ThreadStateGuard {
    ThreadState* saved;  // 00
};

// src: reasoned name (the guard's destructor, written out as a free function). Puts the saved state object back.
void AutoSetCurrentCombatBehaviorThread_dtor(ThreadStateGuard* guard)
{
    CombatBehaviorController_pCurrentThread = guard->saved;
}
}   // namespace ns_AutoSetCurrentCombatBehaviorThread_dtor

// @f4 0x1409b3ca0
namespace ns_CombatPtr_lambda_13c8b9a4_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatPtr_lambda_13c8b9a4_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatPtr_lambda_13c8b9a4_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_CombatPtr_lambda_13c8b9a4_ctor

// @f4 0x1409b3cb0
namespace ns_CombatPtr_lambda_13c8b9a4_operator_call {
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
bool CombatPtr_lambda_13c8b9a4_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatPtr_lambda_13c8b9a4_operator_call

// @f4 0x1409b3d30
namespace ns_CombatPtr_lambda_759e7201_operator_call {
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
bool CombatPtr_lambda_759e7201_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatPtr_lambda_759e7201_operator_call

// @f4 0x1409b3dc0
namespace ns_CombatPtr_lambda_27900660_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatPtr_lambda_27900660_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatPtr_lambda_27900660_operator_call

// @f4 0x1409b3de0
namespace ns_CombatPtr_lambda_27900660_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatPtr_lambda_27900660_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_CombatPtr_lambda_27900660_helper_func_cdecl

// @f4 0x1409b3e30
namespace ns_CombatPtr_lambda_d395b7c4_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPtr_lambda_d395b7c4_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatPtr_lambda_d395b7c4_operator_call

// @f4 0x1409b3e80
namespace ns_CombatPtr_lambda_d395b7c4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPtr_lambda_d395b7c4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatPtr_lambda_d395b7c4_helper_func_cdecl

// @f4 0x142a72f10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr

// @f4 0x142a72f40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPtr {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPtr()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPtr

// @f4 0x142a72f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr

// @f4 0x142a72f60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr

// @f4 0x142a72f70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr

// @f4 0x142a72f80
namespace ns_init_DEG_15_CombatPtr {
extern float DEG_1_CombatPtr;
extern float real_41700000;
extern float DEG_15_CombatPtr;

void init_DEG_15_CombatPtr()
{
	DEG_15_CombatPtr = real_41700000 * DEG_1_CombatPtr;
}
}   // namespace ns_init_DEG_15_CombatPtr

// @f4 0x142a72fa0
namespace ns_init_DEG_1_CombatPtr {
extern float DEG_TO_RAD_CombatPtr;
extern float DEG_1_CombatPtr;

void init_DEG_1_CombatPtr()
{
    DEG_1_CombatPtr = DEG_TO_RAD_CombatPtr;
}
}   // namespace ns_init_DEG_1_CombatPtr

// @f4 0x142a72fc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPtr {
extern unsigned char EmptyIdentifierSC_CombatPtr[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPtr()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPtr, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPtr

// @f4 0x142a72fd0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPtr {
extern float fHk2BSScaleSC_CombatPtr;
extern float fBS2HkScaleSC_CombatPtr;

float init_bhkConvert_fBS2HkScaleSC_CombatPtr()
{
    fBS2HkScaleSC_CombatPtr = 1.0f / fHk2BSScaleSC_CombatPtr;
    return 1.0f / fHk2BSScaleSC_CombatPtr;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPtr

// @f4 0x142a72ff0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPtr {
extern float DEG_15_CombatPtr;
extern float fMaxAngleToConsiderForwardC_CombatPtr;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPtr()
{
    fMaxAngleToConsiderForwardC_CombatPtr = DEG_15_CombatPtr;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPtr

// @f4 0x142a73010
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPtr {
extern float DEG_1_CombatPtr;
extern float fSmallAngleS_CombatPtr;

void init_Movement_Constants_fSmallAngleS_CombatPtr()
{
    fSmallAngleS_CombatPtr = DEG_1_CombatPtr;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPtr

// @f4 0x142a73030
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPtr {
extern float DEG_1_CombatPtr;
extern float fSmallAngleSpeedS_CombatPtr;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPtr()
{
    fSmallAngleSpeedS_CombatPtr = DEG_1_CombatPtr;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPtr

// @f4 0x142a73050
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPtr {
extern float fBS2HkScaleSC_CombatPtr;
extern float vBS2HkScaleSC_CombatPtr;
extern float vBS2HkScaleSC_m128_f32_1_CombatPtr;
extern float vBS2HkScaleSC_m128_f32_2_CombatPtr;

void init_bhkConvert_vBS2HkScaleSC_CombatPtr()
{
	vBS2HkScaleSC_CombatPtr = fBS2HkScaleSC_CombatPtr;
	vBS2HkScaleSC_m128_f32_1_CombatPtr = fBS2HkScaleSC_CombatPtr;
	vBS2HkScaleSC_m128_f32_2_CombatPtr = fBS2HkScaleSC_CombatPtr;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPtr

// @f4 0x142a73080
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPtr {
extern float fHk2BSScaleSC_CombatPtr;
extern float vHk2BSScaleSC_CombatPtr;
extern float vHk2BSScaleSC_m128_f32_1_CombatPtr;
extern float vHk2BSScaleSC_m128_f32_2_CombatPtr;

void init_bhkConvert_vHk2BSScaleSC_CombatPtr()
{
	vHk2BSScaleSC_CombatPtr = fHk2BSScaleSC_CombatPtr;
	vHk2BSScaleSC_m128_f32_1_CombatPtr = fHk2BSScaleSC_CombatPtr;
	vHk2BSScaleSC_m128_f32_2_CombatPtr = fHk2BSScaleSC_CombatPtr;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPtr

// @f4 0x142bc5ca0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPtr

// @f4 0x142bc5d00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPtr

// @f4 0x142bc5d10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPtr

// @f4 0x142bc5d20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPtr
