// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <limits.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407c0e20
namespace ns_lambda_3917b636_operator_call_BGSTerrainManager {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BGSTerrainManager(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSTerrainManager

// @f4 0x1407c0e70
namespace ns_lambda_4b841932_operator_call_BGSTerrainManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSTerrainManager(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSTerrainManager

// @f4 0x1407c1f60
namespace ns_BGSTerrainManager_GetLODLandRootForLevel {
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel;
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject;
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject;
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject;

uint64_t BGSTerrainManager_GetLODLandRootForLevel(int size)
{
    switch (size)
    {
    case 4:
        return BGSTerrainManager_spLODLandRootPerLevel;
    case 8:
        return BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject;
    case 0x10:
        return BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject;
    case 0x20:
        return BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject;
    default:
        return 0;
    }
}
}   // namespace ns_BGSTerrainManager_GetLODLandRootForLevel

// @f4 0x1407c1fa0
namespace ns_BGSTerrainManager_GetLODObjectRootForLevel {
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel;
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject;
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject;
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject;

uint64_t BGSTerrainManager_GetLODObjectRootForLevel(int size)
{
    switch (size)
    {
    case 4:
        return BGSTerrainManager_spLODObjectRootPerLevel;
    case 8:
        return BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject;
    case 0x10:
        return BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject;
    case 0x20:
        return BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject;
    default:
        return 0;
    }
}
}   // namespace ns_BGSTerrainManager_GetLODObjectRootForLevel

// @f4 0x1407c1fe0
namespace ns_BGSTerrainManager_SetNeedsImmediateUpdate {
extern const float CELL_WIDTH_FLOAT;
extern const float real_3f000000;

struct CellObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

struct CellGrid
{
    CellObject* BGSTerrainNode_GetNodeForPoint(const NiPoint3& point, uint32_t mode);
};

struct CellObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

struct CellTracker
{
    uint64_t unk00;
    uint64_t unk08;
    CellGrid* grid;
    uint32_t unk18;
    uint32_t mode;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    CellObjectArray objects;
    BSSpinLock lock;

    void BGSTerrainManager_SetNeedsImmediateUpdate(const int32_t& cellX, const int32_t& cellY);
};

void CellTracker::BGSTerrainManager_SetNeedsImmediateUpdate(const int32_t& cellX, const int32_t& cellY)
{
    float half = real_3f000000 * CELL_WIDTH_FLOAT;
    NiPoint3 point;
    point.x = static_cast<float>(cellX << 12) + half;
    point.y = static_cast<float>(cellY << 12) + half;
    point.z = 0.0f;
    if (!grid)
        return;
    CellObject* object = grid->BGSTerrainNode_GetNodeForPoint(point, mode);
    if (!object)
        return;
    BSSpinLock* spinLock = &lock;
    BSSpinLock_Lock(spinLock, 0);
    bool found = false;
    for (uint32_t i = 0; i < objects.size; ++i)
    {
        if (static_cast<CellObject**>(objects.data)[i] == object)
            found = true;
    }
    if (!found)
    {
        CellObjectArray& array = objects;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array);
        uint32_t index = array.AddUninitialized(functor, array.capacity, sizeof(CellObject*));
        if (index != 0xFFFFFFFF)
            new (static_cast<CellObject**>(array.data) + index) CellObject*(object);
        object->flags |= 0x1000;
    }
    spinLock->Unlock();
}
}   // namespace ns_BGSTerrainManager_SetNeedsImmediateUpdate

// @f4 0x1407c3940
namespace ns_BGSTerrainManager_InitChildNodeBuffer {
// src: PC_PDB_2019 0x1407c3940
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;

struct Terrain {
    uint8_t pad[0x20];
    uint32_t capacity;   // +0x20
    uint32_t size;       // +0x24
    uint8_t pad2[0x8c];
    uint32_t countB4;    // +0xb4
    uint8_t* buffer;     // +0xb8
    uint8_t* fieldC0;    // +0xc0
    uint8_t* fieldC8;    // +0xc8
};

uint8_t* BGSTerrainManager_InitChildNodeBuffer(Terrain* self)
{
    uint32_t size = self->size;
    uint32_t cap = self->capacity;
    uint32_t d = 4;
    uint32_t n = d - 3;
    if (size > cap) {
        do {
            n += d;
            size >>= 1;
            d <<= 2;
        } while (size > cap);
    }
    self->countB4 = n;
    uint32_t bytes = n * 5 * 16;
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint8_t* p = (uint8_t*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
    self->buffer = p;
    self->fieldC0 = p + 0x50;
    self->fieldC8 = p + bytes;
    return p;
}
}   // namespace ns_BGSTerrainManager_InitChildNodeBuffer

// @f4 0x1407c39e0
namespace ns_BGSTerrainManager_KillChildNodeBuffer {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void BGSTerrainNode_dtor(void* entry);    // destructor of the 0x50-byte pool entry

// A 0x50-byte entry of the pool; its destructor is not bound yet.
struct PoolEntry {
    ~PoolEntry() { BGSTerrainNode_dtor(this); }
    char contents[0x50];
};

// The owner of the entry pool; only the pool fields are known.
struct PoolOwner {
    void FreeEntries();

    char unknown[0xb4];
    uint32_t entryCount;     // b4
    PoolEntry* entries;      // b8
    PoolEntry* entriesUsed;  // c0
    PoolEntry* entriesEnd;   // c8
};

// src: reasoned name. Destroys every entry of the block, gives the block back to the MemoryManager and clears the pool.
void PoolOwner::FreeEntries()
{
    if (entries) {
        PoolEntry* end = entriesEnd;
        PoolEntry* entry = entries;
        do {
            entry->~PoolEntry();
            ++entry;
        } while (entry < end);
        void* block = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        entriesUsed = 0;
        entriesEnd = 0;
        entries = 0;
        entryCount = 0;
    }
}
}   // namespace ns_BGSTerrainManager_KillChildNodeBuffer

// @f4 0x1407c3a80
namespace ns_BGSTerrainManager_SetupActiveCullState {
struct Settings {
    uint8_t unk00[0x35];
    uint8_t flag35;
    uint8_t flag36;
    uint8_t unk37;
    uint8_t flag38;
    uint8_t flag39;
};

struct Dispatcher {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(uint8_t enabled);
    virtual void unk170();
};

struct State {
    uint8_t unk00[0x70];
    uint8_t flag70;
};

extern Dispatcher* BGSTerrainManager_spLODRoot;
extern Dispatcher* BGSTerrainManager_spLODLandRoot;
extern Dispatcher* BGSTerrainManager_spLODObjectRoot;

State* BSDistantObjectInstanceRenderer_QInstance();

void BGSTerrainManager_SetupActiveCullState(Settings* settings)
{
    BGSTerrainManager_spLODRoot->unk168(settings->flag35);
    BGSTerrainManager_spLODLandRoot->unk168(settings->flag35 || settings->flag36);
    BGSTerrainManager_spLODObjectRoot->unk168(settings->flag35 || settings->flag38);
    bool flag = settings->flag39 == 0;
    BSDistantObjectInstanceRenderer_QInstance()->flag70 = flag;
}
}   // namespace ns_BGSTerrainManager_SetupActiveCullState

// @f4 0x1407c3b00
namespace ns_BGSTerrainManager_GetActiveOffset {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}

    NiPoint3 operator-() const
    {
        NiPoint3 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        return result;
    }

    float x;
    float y;
    float z;
};

// What gives the point while there is a holder.
struct PointSource {
    NiPoint3 ExtraDataList_GetInteriorLODWorldSpaceOffset() const;
};

// Holds the point source.
struct SourceHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    PointSource* source;
};

// What the fallback point is read from.
struct FallbackState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    NiPoint3 point;
};

// The object everything is reached through.
struct Owner {
    FallbackState* TES_GetWorldSpace();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    SourceHolder* holder;
};

extern Owner* tes_2;

// Something that asks for the point; nothing of it is used.
struct PointUser {
    NiPoint3 BGSTerrainManager_GetActiveOffset() const;
};

// The point from the owner's source when there is a holder, else the fallback point turned around.
NiPoint3 PointUser::BGSTerrainManager_GetActiveOffset() const
{
    Owner* owner = tes_2;
    if (owner->holder) {
        return owner->holder->source->ExtraDataList_GetInteriorLODWorldSpaceOffset();
    }
    NiPoint3 point = owner->TES_GetWorldSpace()->point;
    return -point;
}
}   // namespace ns_BGSTerrainManager_GetActiveOffset

// @f4 0x1407c3b80
namespace ns_BGSTerrainManager_RunUpdate {
uint64_t BGSTerrainNode_Update(uint64_t, uint64_t, uint64_t, uint32_t);
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSTerrainManager_SetupActiveCullState(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_96;
extern uint64_t BSTSingletonSDMBase_pinstanceS_95;
extern uint64_t BSTSingletonSDMBase_pinstanceS_94;

uint64_t BGSTerrainManager_RunUpdate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    BGSTerrainNode_Update(arg2, arg3, arg4, (static_cast<uint8_t>(arg5) != 0) ? 0xa7 : 0x87);
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_96;
    reinterpret_cast<DispatchInterface_42*>(value2)->Invoke();
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_95;
    reinterpret_cast<DispatchInterface_4f*>(value5)->Invoke();
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_94;
    reinterpret_cast<DispatchInterface_5c*>(value8)->Invoke();
    const uint64_t callResult5 = BGSTerrainManager_SetupActiveCullState(arg1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x40) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x40) & 0xffffefffu);
    return callResult5;
}
}   // namespace ns_BGSTerrainManager_RunUpdate

// @f4 0x1407c3c00
namespace ns_BGSTerrainManager_RunUpdate_CellGridShift {
uint64_t BGSTerrainNode_Update(uint64_t, uint64_t, uint64_t, uint32_t);
uint64_t TES_InitDistantTextureBlending(uint64_t);

extern uint8_t BGSTerrainManager_bLoadScreen;
extern uint64_t tes_2;

uint64_t BGSTerrainManager_RunUpdate_CellGridShift(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = BGSTerrainManager_bLoadScreen;
    if (value1 != 0) {
        return arg4;
    }
    BGSTerrainNode_Update(arg2, arg3, arg4, 0xe2);
    const uint64_t value3 = tes_2;
    return TES_InitDistantTextureBlending(value3);
}
}   // namespace ns_BGSTerrainManager_RunUpdate_CellGridShift

// @f4 0x1407c3c50
namespace ns_lambda_03b557a2_operator_call {
uint64_t BGSTerrainNode_UpdateFade(uint64_t);

uint32_t lambda_03b557a2_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BGSTerrainNode_UpdateFade(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}
}   // namespace ns_lambda_03b557a2_operator_call

// @f4 0x1407c3c90
namespace ns_lambda_03b557a2_helper_func_cdecl {
uint64_t BGSTerrainNode_UpdateFade();

uint32_t lambda_03b557a2_helper_func_cdecl(uint64_t arg1, uint64_t arg2)
{
    BGSTerrainNode_UpdateFade();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}
}   // namespace ns_lambda_03b557a2_helper_func_cdecl

// @f4 0x1407c3cf0
namespace ns_lambda_3d684896_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3d684896_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3d684896_operator_call

// @f4 0x1407c3d70
namespace ns_lambda_a79d7a53_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a79d7a53_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_a79d7a53_operator_call

// @f4 0x1407c3e00
namespace ns_lambda_7dd96f9e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_7dd96f9e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_7dd96f9e_operator_call

// @f4 0x1407c3e20
namespace ns_lambda_7dd96f9e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7dd96f9e_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_7dd96f9e_helper_func_cdecl

// @f4 0x1407c3eb0
namespace ns_lambda_4308c4c3_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4308c4c3_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4308c4c3_operator_call

// @f4 0x1407c3f00
namespace ns_lambda_4308c4c3_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4308c4c3_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_4308c4c3_helper_func_cdecl

// @f4 0x1407c4140
namespace ns_Find_BGSTerrainManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSTerrainManager(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSTerrainManager

// @f4 0x1407c4190
namespace ns_Find_BGSTerrainNode_BSTArrayHeapAllocator_BGSTerrainNode {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSTerrainNode_BSTArrayHeapAllocator_BGSTerrainNode(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSTerrainNode_BSTArrayHeapAllocator_BGSTerrainNode

// @f4 0x1407c41e0
namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfd1e5af {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES_3(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_bfd1e5af(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES_3(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfd1e5af

// @f4 0x1407c42d0
namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfe0b102 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES_2(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_bfe0b102(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES_2(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfe0b102

// @f4 0x1407c43c0
namespace ns_BSResource_EntryBucketQueue_Process_lambda_ea97aef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_ea97aef0(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_ea97aef0

// @f4 0x1407c44b0
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_ctor

// @f4 0x1407c44d0
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_u_int {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_u_int(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x1407c4530
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_void {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_void(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_void

// @f4 0x1407c4590
namespace ns_BGSTerrainUpdateManager_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BGSTerrainUpdateManager_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BGSTerrainUpdateManager_ctor

// @f4 0x1407c45c0
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQueuedTerrainUpdatePtrArray::BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor

// @f4 0x1407c4600
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor {
struct BGSTerrainNode;  // BGSTerrainNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTerrainNodePtrArray::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor

// @f4 0x1407c4660
namespace ns_BGSTerrainUpdateManager_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSTerrainUpdateManager_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSTerrainUpdateManager_dtor

// @f4 0x1407c4710
namespace ns_BGSTerrainNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSTerrainNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSTerrainNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSTerrainNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSTerrainNode_scalar_deleting_dtor

// @f4 0x1407c4770
namespace ns_BGSTerrainUpdateManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BGSTerrainUpdateManager_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTerrainUpdateManager_scalar_deleting_dtor

// @f4 0x1407c47f0
namespace ns_BSDistantObjectInstanceRenderer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDistantObjectInstanceRenderer_dtor(void*, int);

void* BSDistantObjectInstanceRenderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDistantObjectInstanceRenderer_dtor(apArg1, apArg2);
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
}   // namespace ns_BSDistantObjectInstanceRenderer_scalar_deleting_dtor

// @f4 0x1407c4850
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Add

// @f4 0x1407c48b0
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_AddUninitialized {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerrainNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTerrainNode*));
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407c48f0
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_Clear {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQueuedTerrainUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_Clear

// @f4 0x1407c4920
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Clear {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTerrainNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Clear

// @f4 0x1407c4a10
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1407c4a50
namespace ns_BSDistantObjectInstanceRenderer_KillSDM {
// Guards teardown of the global runtime against an uninitialized state.
// src: reasoned name — global guard object in the shutdown path.
extern "C" {
    extern void* BSDistantObjectInstanceRenderer_pInstance;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];

    void BSDistantObjectInstanceRenderer_dtor(void* p);
    void MemoryManager_UpdateInitState(void* a, const int* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

void BSDistantObjectInstanceRenderer_KillSDM(void)
{
    void* p = BSDistantObjectInstanceRenderer_pInstance;
    if (!p) return;
    BSDistantObjectInstanceRenderer_dtor(p);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
}
}   // namespace ns_BSDistantObjectInstanceRenderer_KillSDM

// @f4 0x1407c4ab0
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_MoveItems {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSTerrainNodePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSTerrainNode*));
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407c4b30
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Remove {
void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Remove

// @f4 0x1407c4b90
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt {

struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1407c4c30
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSTerrainNode {
struct ArrayEntry;

struct ArrayIterator
{
    ArrayEntry** position;

    ArrayIterator(ArrayEntry** entry) : position(entry) {}
    ArrayIterator(const ArrayIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* size, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    size_t capacity;
    uint32_t size;

    uint32_t IndexOf(ArrayIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    ArrayIterator BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSTerrainNode(const ArrayIterator& position);
};

ArrayIterator EntryArray::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSTerrainNode(const ArrayIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t following = size - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&size, entries, index, size - replacementCount, replacementCount, sizeof(*entries));
    if (!--size)
        return ArrayIterator(0);
    return ArrayIterator(entries + index);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BGSTerrainNode

// @f4 0x1407c4cc0
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x142a67350
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager

// @f4 0x142a67380
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSTerrainManager {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSTerrainManager()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSTerrainManager

// @f4 0x142a67390
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSTerrainManager {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSTerrainManager

// @f4 0x142a673e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager

// @f4 0x142a673f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2

// @f4 0x142a67400
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3

// @f4 0x142a67410
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4

// @f4 0x142a67420
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5

// @f4 0x142a67430
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6

// @f4 0x142a67440
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7

// @f4 0x142a67450
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8

// @f4 0x142a67460
namespace ns_init_BGSTerrainManager_spLODLandRoot {
extern uint8_t atexit_BGSTerrainManager_spLODLandRoot;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spLODLandRoot(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spLODLandRoot);
}
}   // namespace ns_init_BGSTerrainManager_spLODLandRoot

// @f4 0x142a67470
namespace ns_init_BGSTerrainManager_spLODLandRootPerLevel {
extern void* BGSTerrainManager_spLODLandRootPerLevel;
extern void* BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject;
extern void* BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject;
extern void* BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject;
void atexit_atonexit(void (*)());
void atexit_BGSTerrainManager_spLODLandRootPerLevel();

void init_BGSTerrainManager_spLODLandRootPerLevel()
{
    BGSTerrainManager_spLODLandRootPerLevel = 0;
    BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject = 0;
    BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject = 0;
    BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject = 0;
    atexit_atonexit(atexit_BGSTerrainManager_spLODLandRootPerLevel);
}
}   // namespace ns_init_BGSTerrainManager_spLODLandRootPerLevel

// @f4 0x142a674a0
namespace ns_init_BGSTerrainManager_spLODObjectRoot {
extern uint8_t atexit_BGSTerrainManager_spLODObjectRoot;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spLODObjectRoot(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spLODObjectRoot);
}
}   // namespace ns_init_BGSTerrainManager_spLODObjectRoot

// @f4 0x142a674b0
namespace ns_init_BGSTerrainManager_spLODObjectRootPerLevel {
extern void* BGSTerrainManager_spLODObjectRootPerLevel;
extern void* BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject;
extern void* BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject;
extern void* BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject;
void atexit_atonexit(void (*)());
void atexit_BGSTerrainManager_spLODObjectRootPerLevel();

void init_BGSTerrainManager_spLODObjectRootPerLevel()
{
    BGSTerrainManager_spLODObjectRootPerLevel = 0;
    BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject = 0;
    BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject = 0;
    BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject = 0;
    atexit_atonexit(atexit_BGSTerrainManager_spLODObjectRootPerLevel);
}
}   // namespace ns_init_BGSTerrainManager_spLODObjectRootPerLevel

// @f4 0x142a674e0
namespace ns_init_BGSTerrainManager_spLODRoot {
extern uint8_t atexit_BGSTerrainManager_spLODRoot;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spLODRoot(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spLODRoot);
}
}   // namespace ns_init_BGSTerrainManager_spLODRoot

// @f4 0x142a674f0
namespace ns_init_BGSTerrainManager_spTreeNode {
extern uint8_t atexit_BGSTerrainManager_spTreeNode;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spTreeNode(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spTreeNode);
}
}   // namespace ns_init_BGSTerrainManager_spTreeNode

// @f4 0x142a67500
namespace ns_init_BGSTerrainManager_spWaterNode {
extern uint8_t atexit_BGSTerrainManager_spWaterNode;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spWaterNode(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spWaterNode);
}
}   // namespace ns_init_BGSTerrainManager_spWaterNode

// @f4 0x142a67510
namespace ns_init_DEG_15_BGSTerrainManager {
extern float DEG_1_BGSTerrainManager;
extern float DEG_15_BGSTerrainManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTerrainManager()
{
    DEG_15_BGSTerrainManager = DEG_1_BGSTerrainManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTerrainManager

// @f4 0x142a67530
namespace ns_init_DEG_1_BGSTerrainManager {
extern float DEG_TO_RAD_BGSTerrainManager;
extern float DEG_1_BGSTerrainManager;

void init_DEG_1_BGSTerrainManager()
{
    DEG_1_BGSTerrainManager = DEG_TO_RAD_BGSTerrainManager;
}
}   // namespace ns_init_DEG_1_BGSTerrainManager

// @f4 0x142a67550
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTerrainManager {
extern unsigned char EmptyIdentifierSC_BGSTerrainManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTerrainManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSTerrainManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTerrainManager

// @f4 0x142a67560
namespace ns_init_bDisplayCloudLOD {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDisplayCloudLOD_2;   // INISetting "bDisplayCloudLOD:TerrainManager"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDisplayCloudLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCloudLOD:TerrainManager": registers it with the INISettingCollection.
// src: STRING "bDisplayCloudLOD:TerrainManager" (the key of the setting at bDisplayCloudLOD_2)
void InitINISetting_bDisplayCloudLOD_TerrainManager()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDisplayCloudLOD_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDisplayCloudLOD);
}
}   // namespace ns_init_bDisplayCloudLOD

// @f4 0x142a67680
namespace ns_init_cameraTerrainLock {
extern uint32_t cameraTerrainLock_uiLockCount;

void init_cameraTerrainLock()
{
    cameraTerrainLock_uiLockCount = 0;
}
}   // namespace ns_init_cameraTerrainLock

// @f4 0x142a67690
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTerrainManager {
extern float fHk2BSScaleSC_BGSTerrainManager;
extern float fBS2HkScaleSC_BGSTerrainManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTerrainManager()
{
    fBS2HkScaleSC_BGSTerrainManager = 1.0f / fHk2BSScaleSC_BGSTerrainManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTerrainManager

// @f4 0x142a67720
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerrainManager {
extern float DEG_15_BGSTerrainManager;
extern float fMaxAngleToConsiderForwardC_BGSTerrainManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerrainManager()
{
    fMaxAngleToConsiderForwardC_BGSTerrainManager = DEG_15_BGSTerrainManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerrainManager

// @f4 0x142a67740
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTerrainManager {
extern float DEG_1_BGSTerrainManager;
extern float fSmallAngleS_BGSTerrainManager;

void init_Movement_Constants_fSmallAngleS_BGSTerrainManager()
{
    fSmallAngleS_BGSTerrainManager = DEG_1_BGSTerrainManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTerrainManager

// @f4 0x142a67760
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTerrainManager {
extern float DEG_1_BGSTerrainManager;
extern float fSmallAngleSpeedS_BGSTerrainManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTerrainManager()
{
    fSmallAngleSpeedS_BGSTerrainManager = DEG_1_BGSTerrainManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTerrainManager

// @f4 0x142a67780
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTerrainManager {
extern float fBS2HkScaleSC_BGSTerrainManager;
extern float vBS2HkScaleSC_BGSTerrainManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSTerrainManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSTerrainManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSTerrainManager()
{
    vBS2HkScaleSC_BGSTerrainManager = fBS2HkScaleSC_BGSTerrainManager;
    vBS2HkScaleSC_m128_f32_1_BGSTerrainManager = fBS2HkScaleSC_BGSTerrainManager;
    vBS2HkScaleSC_m128_f32_2_BGSTerrainManager = fBS2HkScaleSC_BGSTerrainManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTerrainManager

// @f4 0x142a677b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTerrainManager {
extern float fHk2BSScaleSC_BGSTerrainManager;
extern float vHk2BSScaleSC_BGSTerrainManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSTerrainManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSTerrainManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSTerrainManager()
{
    vHk2BSScaleSC_BGSTerrainManager = fHk2BSScaleSC_BGSTerrainManager;
    vHk2BSScaleSC_m128_f32_1_BGSTerrainManager = fHk2BSScaleSC_BGSTerrainManager;
    vHk2BSScaleSC_m128_f32_2_BGSTerrainManager = fHk2BSScaleSC_BGSTerrainManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTerrainManager

// @f4 0x142bbeb70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager

// @f4 0x142bbebd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager

// @f4 0x142bbebe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_2

// @f4 0x142bbebf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_3

// @f4 0x142bbec00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_4

// @f4 0x142bbec10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_5

// @f4 0x142bbec20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_6

// @f4 0x142bbec30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_7

// @f4 0x142bbec40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainManager_8

// @f4 0x142bbec50
namespace ns_atexit_BGSTerrainManager_spLODLandRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSTerrainManager_spLODLandRoot;

void atexit_BGSTerrainManager_spLODLandRoot()
{
    RefObject* object = BGSTerrainManager_spLODLandRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spLODLandRoot

// @f4 0x142bbec70
namespace ns_atexit_BGSTerrainManager_spLODLandRootPerLevel {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; atexit_BGSTerrainManager_spLODLandRootPerLevel is its atexit destructor.
extern NiPointer<NiRefObject> BGSTerrainManager_spLODLandRootPerLevel[4];

void atexit_BGSTerrainManager_spLODLandRootPerLevel()
{
	NiPointer<NiRefObject>* element = BGSTerrainManager_spLODLandRootPerLevel + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_BGSTerrainManager_spLODLandRootPerLevel

// @f4 0x142bbecc0
namespace ns_atexit_BGSTerrainManager_spLODObjectRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSTerrainManager_spLODObjectRoot;

void atexit_BGSTerrainManager_spLODObjectRoot()
{
    RefObject* object = BGSTerrainManager_spLODObjectRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spLODObjectRoot

// @f4 0x142bbece0
namespace ns_atexit_BGSTerrainManager_spLODObjectRootPerLevel {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; atexit_BGSTerrainManager_spLODObjectRootPerLevel is its atexit destructor.
extern NiPointer<NiRefObject> BGSTerrainManager_spLODObjectRootPerLevel[4];

void atexit_BGSTerrainManager_spLODObjectRootPerLevel()
{
	NiPointer<NiRefObject>* element = BGSTerrainManager_spLODObjectRootPerLevel + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_BGSTerrainManager_spLODObjectRootPerLevel

// @f4 0x142bbed30
namespace ns_atexit_BGSTerrainManager_spLODRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSTerrainManager_spLODRoot;

void atexit_BGSTerrainManager_spLODRoot()
{
    RefObject* object = BGSTerrainManager_spLODRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spLODRoot

// @f4 0x142bbed50
namespace ns_atexit_BGSTerrainManager_spTreeNode {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSTerrainManager_spTreeNode;

void atexit_BGSTerrainManager_spTreeNode()
{
    RefObject* object = BGSTerrainManager_spTreeNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spTreeNode

// @f4 0x142bbed70
namespace ns_atexit_BGSTerrainManager_spWaterNode {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BGSTerrainManager_spWaterNode;

void atexit_BGSTerrainManager_spWaterNode()
{
    RefObject* object = BGSTerrainManager_spWaterNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spWaterNode

// @f4 0x142bbed90
namespace ns_atexit_bDisplayCloudLOD {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisplayCloudLOD:TerrainManager".
extern SettingT<INISettingCollection> bDisplayCloudLOD_2;

// Exit-time destructor of the INI setting "bDisplayCloudLOD:TerrainManager".  src: STRING "bDisplayCloudLOD:TerrainManager" (the setting's key)
void DestroyINISetting_bDisplayCloudLOD_TerrainManager()
{
    bDisplayCloudLOD_2.~SettingT();
}
}   // namespace ns_atexit_bDisplayCloudLOD
