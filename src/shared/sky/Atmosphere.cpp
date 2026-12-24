// Functions of shared/sky/Atmosphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140644750
namespace ns_Atmosphere_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Atmosphere_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Atmosphere_lambda_3763db3e_ctor

// @f4 0x140644770
namespace ns_Atmosphere_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool Atmosphere_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::Atmosphere_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_Atmosphere_lambda_3763db3e_operator_call

// @f4 0x1406447b0
namespace ns_Atmosphere_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* Atmosphere_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_Atmosphere_lambda_3917b636_ctor

// @f4 0x1406447c0
namespace ns_Atmosphere_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Atmosphere_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_Atmosphere_lambda_3917b636_operator_call

// @f4 0x140644810
namespace ns_Atmosphere_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool Atmosphere_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Atmosphere_lambda_4b841932_operator_call

// @f4 0x140644860
namespace ns_Atmosphere_ctor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class Base_SkyObject_ctor
{
public:
    Base_SkyObject_ctor() throw();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    char pad[8];                // 0x08
};

struct Ptr
{
    RefObject* p;
    Ptr() throw() : p(0) {}
    void Reset() throw()
    {
        RefObject* old = p;
        if (old)
        {
            p = 0;
            if (AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
    }
};

class Atmosphere : public Base_SkyObject_ctor
{
public:
    Atmosphere() throw();

    Ptr a;            // 0x10
    Ptr b;            // 0x18
    Ptr c;            // 0x20
    Ptr d;            // 0x28
    bool flag;                  // 0x30
};

Atmosphere::Atmosphere() throw()
{
    a.Reset();
    d.Reset();
    c.Reset();
    b.Reset();
    flag = true;
}
}   // namespace ns_Atmosphere_ctor

// @f4 0x140644920
namespace ns_Atmosphere_dtor {
struct Atmosphere;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Atmosphere
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    Object2* m18; // +0x18
    Object5* m20; // +0x20
    Object4* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char Atmosphere_vftable[];
void SkyObject_dtor(void*);

void Atmosphere_dtor(Atmosphere* apThis)
{
    apThis->m0 = Atmosphere_vftable;
    if (apThis->m18 != 0)
    {
        Object2* value = apThis->m18;
        apThis->m18 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value3 = apThis->m10;
        apThis->m10 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object4* value5 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value7 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object4* value9 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value11 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object2* value13 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value15 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value15->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace ns_Atmosphere_dtor

// @f4 0x140644a20
namespace ns_Atmosphere_GetFog {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* Atmosphere_GetFog(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_Atmosphere_GetFog

// @f4 0x140644a30
namespace ns_Atmosphere_GetAthmosphereGeo {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Atmosphere_GetAthmosphereGeo(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_Atmosphere_GetAthmosphereGeo

// @f4 0x140644a40
namespace ns_Atmosphere_GetSkyQuadGeo {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* Atmosphere_GetSkyQuadGeo(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_Atmosphere_GetSkyQuadGeo

// @f4 0x140645190
namespace ns_Atmosphere_lambda_82f55324_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Atmosphere_lambda_82f55324_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_Atmosphere_lambda_82f55324_operator_call

// @f4 0x140645210
namespace ns_Atmosphere_lambda_3035fe77_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Atmosphere_lambda_3035fe77_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_Atmosphere_lambda_3035fe77_operator_call

// @f4 0x1406452a0
namespace ns_Atmosphere_lambda_e6a5b772_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool Atmosphere_lambda_e6a5b772_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Atmosphere_lambda_e6a5b772_operator_call

// @f4 0x1406452f0
namespace ns_Atmosphere_lambda_e6a5b772_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Atmosphere_lambda_e6a5b772_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Atmosphere_lambda_e6a5b772_helper_func_cdecl

// @f4 0x140645370
namespace ns_Atmosphere_lambda_e1dd500f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Atmosphere_lambda_e1dd500f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_Atmosphere_lambda_e1dd500f_operator_call

// @f4 0x140645390
namespace ns_Atmosphere_lambda_e1dd500f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Atmosphere_lambda_e1dd500f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_Atmosphere_lambda_e1dd500f_helper_func_cdecl

// @f4 0x140645460
namespace ns_NiPointer_BSFogProperty_operator_assign {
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
RefCell42a* NiPointer_BSFogProperty_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSFogProperty_operator_assign

// @f4 0x140645570
namespace ns_Atmosphere_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Atmosphere_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Atmosphere_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Atmosphere_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Atmosphere_scalar_deleting_dtor

// @f4 0x1429da070
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere {
class RefObject;

struct Entry
{
    RefObject* object;
    uint64_t unk08;
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere();
int atexit_atonexit(void (*func)());

// Static initializer: clears the object pointer of every entry in a 0x200000-entry
// table (count-down construction loop), then registers the table's destructor at exit.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere()
{
    int remaining = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        entry->object = 0;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere

// @f4 0x1429da0a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Atmosphere {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Atmosphere(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Atmosphere

// @f4 0x1429da0b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere

// @f4 0x1429da0c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere

// @f4 0x1429da0d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere

// @f4 0x1429da0e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere

// @f4 0x1429da0f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere

// @f4 0x1429da100
namespace ns_init_DEG_15_Atmosphere {
extern float DEG_1_Atmosphere;
extern float real_41700000;
extern float DEG_15_Atmosphere;

void init_DEG_15_Atmosphere()
{
	DEG_15_Atmosphere = real_41700000 * DEG_1_Atmosphere;
}
}   // namespace ns_init_DEG_15_Atmosphere

// @f4 0x1429da120
namespace ns_init_DEG_1_Atmosphere {
extern float DEG_TO_RAD_Atmosphere;
extern float DEG_1_Atmosphere;

void init_DEG_1_Atmosphere()
{
    DEG_1_Atmosphere = DEG_TO_RAD_Atmosphere;
}
}   // namespace ns_init_DEG_1_Atmosphere

// @f4 0x1429da140
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Atmosphere {
extern unsigned char EmptyIdentifierSC_Atmosphere[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Atmosphere()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Atmosphere, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Atmosphere

// @f4 0x1429da150
namespace ns_init_bhkConvert_fBS2HkScaleSC_Atmosphere {
extern float fHk2BSScaleSC_Atmosphere;
extern float fBS2HkScaleSC_Atmosphere;

void init_bhkConvert_fBS2HkScaleSC_Atmosphere()
{
    fBS2HkScaleSC_Atmosphere = 1.0f / fHk2BSScaleSC_Atmosphere;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Atmosphere

// @f4 0x1429da170
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Atmosphere {
extern float DEG_15_Atmosphere;
extern float fMaxAngleToConsiderForwardC_Atmosphere;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Atmosphere()
{
    fMaxAngleToConsiderForwardC_Atmosphere = DEG_15_Atmosphere;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Atmosphere

// @f4 0x1429da190
namespace ns_init_Movement_Constants_fSmallAngleS_Atmosphere {
extern float DEG_1_Atmosphere;
extern float fSmallAngleS_Atmosphere;

void init_Movement_Constants_fSmallAngleS_Atmosphere()
{
    fSmallAngleS_Atmosphere = DEG_1_Atmosphere;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Atmosphere

// @f4 0x1429da1b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Atmosphere {
extern float DEG_1_Atmosphere;
extern float fSmallAngleSpeedS_Atmosphere;

void init_Movement_Constants_fSmallAngleSpeedS_Atmosphere()
{
    fSmallAngleSpeedS_Atmosphere = DEG_1_Atmosphere;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Atmosphere

// @f4 0x1429da1d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_Atmosphere {
extern float fBS2HkScaleSC_Atmosphere;
extern float vBS2HkScaleSC_Atmosphere;
extern float vBS2HkScaleSC_m128_f32_1_Atmosphere;
extern float vBS2HkScaleSC_m128_f32_2_Atmosphere;

void init_bhkConvert_vBS2HkScaleSC_Atmosphere()
{
	vBS2HkScaleSC_Atmosphere = fBS2HkScaleSC_Atmosphere;
	vBS2HkScaleSC_m128_f32_1_Atmosphere = fBS2HkScaleSC_Atmosphere;
	vBS2HkScaleSC_m128_f32_2_Atmosphere = fBS2HkScaleSC_Atmosphere;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Atmosphere

// @f4 0x1429da200
namespace ns_init_bhkConvert_vHk2BSScaleSC_Atmosphere {
extern float fHk2BSScaleSC_Atmosphere;
extern float vHk2BSScaleSC_Atmosphere;
extern float vHk2BSScaleSC_m128_f32_1_Atmosphere;
extern float vHk2BSScaleSC_m128_f32_2_Atmosphere;

void init_bhkConvert_vHk2BSScaleSC_Atmosphere()
{
	vHk2BSScaleSC_Atmosphere = fHk2BSScaleSC_Atmosphere;
	vHk2BSScaleSC_m128_f32_1_Atmosphere = fHk2BSScaleSC_Atmosphere;
	vHk2BSScaleSC_m128_f32_2_Atmosphere = fHk2BSScaleSC_Atmosphere;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Atmosphere

// @f4 0x142b707e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Atmosphere

// @f4 0x142b70840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Atmosphere

// @f4 0x142b70850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Atmosphere

// @f4 0x142b70860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Atmosphere

// @f4 0x142b70870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Atmosphere

// @f4 0x142b70880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Atmosphere
