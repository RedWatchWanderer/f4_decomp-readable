// Functions of shared/extradata/MultiBoundMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400ded90
namespace ns_MultiBoundMarkerData_ctor {
extern float MultiBoundMarkerData_DefHalfExtents;
extern float MultiBoundMarkerData_DefHalfExtents_y;
extern float MultiBoundMarkerData_DefHalfExtents_z;

uint64_t MultiBoundMarkerData_ctor(uint64_t arg1)
{
    const float value1 = MultiBoundMarkerData_DefHalfExtents;
    *reinterpret_cast<float*>(arg1) = value1;
    const float value3 = MultiBoundMarkerData_DefHalfExtents_y;
    *reinterpret_cast<float*>(arg1 + 0x4) = value3;
    const float value5 = MultiBoundMarkerData_DefHalfExtents_z;
    *reinterpret_cast<float*>(arg1 + 0x8) = value5;
    return arg1;
}
}   // namespace ns_MultiBoundMarkerData_ctor

// @f4 0x1400dedc0
namespace ns_MultiBoundMarkerData_Load {
uint32_t TESFile_GetTESChunk(void*);
void TESFile_GetChunkData_uint(void*, void*, uint32_t);

bool MultiBoundMarkerData_Load(void* object, void* object2)
{
    if (object2 != 0) {
        if (TESFile_GetTESChunk(object2) == 0x4f424d58) {
            TESFile_GetChunkData_uint(object2, object, 12);
            return true;
        }
    }
    return false;
}
}   // namespace ns_MultiBoundMarkerData_Load

// @f4 0x1400dee50
namespace ns_MultiBoundMarkerData_Copy {
struct Point {
    float x;
    float y;
    float z;
};

// Copies the point when there is one.
void MultiBoundMarkerData_Copy(Point* destination, const Point* source)
{
    if (source) {
        destination->x = source->x;
        destination->y = source->y;
        destination->z = source->z;
    }
}
}   // namespace ns_MultiBoundMarkerData_Copy

// @f4 0x1400deeb0
namespace ns_MultiBoundMarkerData_DrawMultiBound {
// Returns zero.
int MultiBoundMarkerData_DrawMultiBound()
{
    return 0;
}
}   // namespace ns_MultiBoundMarkerData_DrawMultiBound

// @f4 0x1400df9f0
namespace ns_MultiBoundMarkerData_lambda_16439753_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MultiBoundMarkerData_lambda_16439753_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_MultiBoundMarkerData_lambda_16439753_operator_call

// @f4 0x1400dfa70
namespace ns_MultiBoundMarkerData_lambda_86adb0f9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MultiBoundMarkerData_lambda_86adb0f9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_MultiBoundMarkerData_lambda_86adb0f9_operator_call

// @f4 0x1400dfb00
namespace ns_MultiBoundMarkerData_lambda_de4ff7ce_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MultiBoundMarkerData_lambda_de4ff7ce_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_MultiBoundMarkerData_lambda_de4ff7ce_operator_call

// @f4 0x1400dfb50
namespace ns_MultiBoundMarkerData_lambda_de4ff7ce_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MultiBoundMarkerData_lambda_de4ff7ce_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_MultiBoundMarkerData_lambda_de4ff7ce_helper_func_cdecl

// @f4 0x1400dfbd0
namespace ns_MultiBoundMarkerData_lambda_9a1aba18_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MultiBoundMarkerData_lambda_9a1aba18_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_MultiBoundMarkerData_lambda_9a1aba18_operator_call

// @f4 0x1400dfbf0
namespace ns_MultiBoundMarkerData_lambda_9a1aba18_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MultiBoundMarkerData_lambda_9a1aba18_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MultiBoundMarkerData_lambda_9a1aba18_helper_func_cdecl

// @f4 0x1400dfc20
namespace ns_BSMultiBoundAABB_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSMultiBoundAABB_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}
}   // namespace ns_BSMultiBoundAABB_operator_new

// @f4 0x1400dfc70
namespace ns_NiPointer_BSMultiBoundShape_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiBoundShape_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSMultiBoundShape_operator_assign

// @f4 0x1400dfdc0
namespace ns_BSMultiBoundNode_SetMultiBound {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefHolder140 {
    NiRefObject*& GetObject() { return *reinterpret_cast<NiRefObject**>(reinterpret_cast<uint8_t*>(this) + 0x140); }

    void BSMultiBoundNode_SetMultiBound(NiRefObject* object);
};

// Replaces the held object pointer, adjusting both reference counts.
void RefHolder140::BSMultiBoundNode_SetMultiBound(NiRefObject* object)
{
    NiRefObject*& slot = GetObject();
    NiRefObject* old = slot;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSMultiBoundNode_SetMultiBound

// @f4 0x1400dfe00
namespace ns_BSMultiBound_SetShape {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x18];
    RefCounted* current;
};

void BSMultiBound_SetShape(Holder* holder, RefCounted* object)
{
    RefCounted* previous = holder->current;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        holder->current = object;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
}
}   // namespace ns_BSMultiBound_SetShape

// @f4 0x1429a7710
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData

// @f4 0x1429a7740
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData

// @f4 0x1429a7750
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData

// @f4 0x1429a7760
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MultiBoundMarkerData {
extern unsigned char EmptyIdentifierSC_MultiBoundMarkerData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MultiBoundMarkerData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MultiBoundMarkerData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MultiBoundMarkerData

// @f4 0x142b551b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiBoundMarkerData

// @f4 0x142b55210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MultiBoundMarkerData

// @f4 0x142b55220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MultiBoundMarkerData
