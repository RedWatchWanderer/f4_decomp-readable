// Functions of shared/sky/Sun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140659840
namespace ns_Sun_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int Sun_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_Sun_lambda_b4f61d57_operator_call

// @f4 0x1406598a0
namespace ns_Sun_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int Sun_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_Sun_lambda_8070c6ed_operator_call

// @f4 0x1406598e0
namespace ns_Sun_GetSunOcclusionPercent {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x60];
    float m60; // +0x60
};

extern __declspec(thread) int etMemContextS;

float Sun_GetSunOcclusionPercent(Object* apArg1)
{
    int value = etMemContextS;
    etMemContextS = 0x5a;
    if (apArg1->m50 != 0)
    {
        float value3 = apArg1->m50->m60;
        etMemContextS = value;
        return value3;
    }
    etMemContextS = value;
    return 0.0f;
}
}   // namespace ns_Sun_GetSunOcclusionPercent

// @f4 0x140659930
namespace ns_Sun_CalcDirectionalAmbient {
struct Color32 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;
};

struct Float3 {
    float x;
    float y;
    float z;
};

void Sun_CalcDirectionalAmbient(Float3* out, const Float3* scale, const Color32* color)
{
    uint32_t packed = color->value;
    const float inv255 = 0.0078125f;

    out->x = (float)(packed >> 24) * scale->x * inv255;
    out->y = (float)((packed >> 16) & 0xFF) * scale->y * inv255;
    out->z = (float)((packed >> 8) & 0xFF) * scale->z * inv255;
}
}   // namespace ns_Sun_CalcDirectionalAmbient

// @f4 0x140659ad0
namespace ns_Sun_dtor {
struct Sun;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Sun
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    Object3* m10; // +0x10
    Object4* m18; // +0x18
    Object5* m20; // +0x20
    Object6* m28; // +0x28
    Object7* m30; // +0x30
    Object8* m38; // +0x38
    Object9* m40; // +0x40
    uint8_t pad48[0x8];
    Object10* m50; // +0x50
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

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char Sun_vftable[];
void SkyObject_dtor(void*);

void Sun_dtor(Sun* apThis)
{
    apThis->m0 = Sun_vftable;
    if (apThis->m8 != 0)
    {
        Object2* value = apThis->m8;
        apThis->m8 = 0;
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
    if (apThis->m18 != 0)
    {
        Object4* value5 = apThis->m18;
        apThis->m18 = 0;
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
        Object6* value9 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value9->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value11 = apThis->m30;
        apThis->m30 = 0;
        if (_InterlockedDecrement((long*)&value11->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value13 = apThis->m38;
        apThis->m38 = 0;
        if (_InterlockedDecrement((long*)&value13->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value15 = apThis->m40;
        apThis->m40 = 0;
        if (_InterlockedDecrement((long*)&value15->m8) == 0)
        {
            value15->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value17 = apThis->m50;
        apThis->m50 = 0;
        if (_InterlockedDecrement((long*)&value17->m8) == 0)
        {
            value17->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value19 = apThis->m50;
        if (_InterlockedDecrement((long*)&apThis->m50->m8) == 0)
        {
            value19->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value21 = apThis->m40;
        if (_InterlockedDecrement((long*)&apThis->m40->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value23 = apThis->m38;
        if (_InterlockedDecrement((long*)&apThis->m38->m8) == 0)
        {
            value23->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value25 = apThis->m30;
        if (_InterlockedDecrement((long*)&apThis->m30->m8) == 0)
        {
            value25->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value27 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value27->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value29 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value29->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value31 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value31->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value33 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value33->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace ns_Sun_dtor

// @f4 0x140659ca0
namespace ns_Sun_GetIntensity {
// Opaque descriptor object identified by address.
struct TypeDescriptor {
    char opaque;
};

extern TypeDescriptor BSSkyShaderProperty_ms_RTTI;

// Interface whose third virtual slot answers the type query.
struct IQueryable {
    virtual void slotZero() = 0;
    virtual void slotOne() = 0;
    virtual TypeDescriptor* getType() = 0;
};

// Object with the interface vtable at offset zero and a float payload.
struct QueryObject : IQueryable {
    char padding[0x74];
    float value;
};

// Intermediate object holding the queryable pointer.
struct Holder {
    char padding[0x138];
    QueryObject* queryable;
};

// Owning object holding the intermediate pointer.
struct Owner {
    char padding[0x30];
    Holder* holder;
};

float Sun_GetIntensity(Owner* self) {
    if (self->holder->queryable != nullptr &&
        self->holder->queryable->getType() == &BSSkyShaderProperty_ms_RTTI &&
        self->holder->queryable != nullptr)
        return self->holder->queryable->value;
    return 0.0f;
}
}   // namespace ns_Sun_GetIntensity

// @f4 0x14065b9d0
namespace ns_Sun_RemoveTextures {
struct TypeNode {
    uint64_t unk00;
    TypeNode* next;
};

extern TypeNode BSSkyShaderProperty_ms_RTTI;

struct FixedString {
    uint64_t unk00;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern uint64_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_atonexit(void* target);
void BSFixedString_operator_assign(void* destination, const FixedString* string);

struct RefObject {
    virtual void LocalUnk00() = 0;
    virtual void release() = 0;
    long refCount;

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            release();
    }
};

struct Holder {
    virtual void LocalUnk00() = 0;
    virtual void unk08() = 0;
    virtual TypeNode* unk10() = 0;
    uint8_t unk08Data[0x78];
    RefObject* ref;
    uint8_t unk88[0x10];
    uint64_t unk98;
};

struct Intermediate {
    uint8_t unk00[0x138];
    Holder* target;
};

struct Object {
    uint8_t unk00[0x20];
    Intermediate* primary;
    uint8_t pad28[0x8];
    Intermediate* secondary;
};

static __forceinline bool IsMatchingType(Holder* holder)
{
    TypeNode* node = holder->unk10();
    while (node != 0) {
        if (node == &BSSkyShaderProperty_ms_RTTI)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
}

static __forceinline void ProcessHolder(Holder* holder)
{
    if (holder != 0) {
        Holder* selected = IsMatchingType(holder) ? holder : 0;
        if (selected != 0) {
            RefObject* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString();
            BSFixedString_operator_assign((FixedString*)&selected->unk98, &BSFixedString_QEmptyString_empty);
        }
    }
}

void Sun_RemoveTextures(Object* object)
{
    ProcessHolder(object->primary->target);
    ProcessHolder(object->secondary->target);
}
}   // namespace ns_Sun_RemoveTextures

// @f4 0x14065bb70
namespace ns_Sun_SetAccumulator {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x50.  src: reasoned name
struct Holder {
    char unknown000[0x50];
    RefObject* object;

    void Sun_SetAccumulator(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::Sun_SetAccumulator(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_Sun_SetAccumulator

// @f4 0x14065bbb0
namespace ns_Sun_lambda_0588c63f_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* Sun_lambda_0588c63f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_Sun_lambda_0588c63f_ctor

// @f4 0x14065bbc0
namespace ns_Sun_lambda_0588c63f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Sun_lambda_0588c63f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_Sun_lambda_0588c63f_operator_call

// @f4 0x14065bc40
namespace ns_Sun_lambda_03a2ea4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Sun_lambda_03a2ea4f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_Sun_lambda_03a2ea4f_operator_call

// @f4 0x14065bcd0
namespace ns_Sun_lambda_43c268cf_operator_call {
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

bool Sun_lambda_43c268cf_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Sun_lambda_43c268cf_operator_call

// @f4 0x14065bd20
namespace ns_Sun_lambda_43c268cf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Sun_lambda_43c268cf_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Sun_lambda_43c268cf_helper_func_cdecl

// @f4 0x14065bda0
namespace ns_Sun_lambda_109c0dd0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Sun_lambda_109c0dd0_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_Sun_lambda_109c0dd0_operator_call

// @f4 0x14065bdc0
namespace ns_Sun_lambda_109c0dd0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Sun_lambda_109c0dd0_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_Sun_lambda_109c0dd0_helper_func_cdecl

// @f4 0x14065bea0
namespace ns_NiPointer_NiDirectionalLight_operator_assign {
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
RefCell42a* NiPointer_NiDirectionalLight_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiDirectionalLight_operator_assign

// @f4 0x14065bef0
namespace ns_Sun_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Sun_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Sun_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Sun_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Sun_scalar_deleting_dtor

// @f4 0x1429dbaf0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2 {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2

// @f4 0x1429dbb20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_2 {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_2(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_2

// @f4 0x1429dbb30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun

// @f4 0x1429dbb40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun

// @f4 0x1429dbb50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun

// @f4 0x1429dbb60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun

// @f4 0x1429dbb70
namespace ns_init_Sun_fSunAlphaTransTime {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunAlphaTransTime;
void SettingDestructor_fSunAlphaTransTime();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunAlphaTransTime"
void InitGameSetting_fSunAlphaTransTime()
{
    GameSettingCollection::Register(&Sun_fSunAlphaTransTime, 2.0f);
    atexit_atonexit(SettingDestructor_fSunAlphaTransTime);
}
}   // namespace ns_init_Sun_fSunAlphaTransTime

// @f4 0x1429dbbe0
namespace ns_init_Sun_fSunBaseSize {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunBaseSize;
void DestroyINISetting_fSunBaseSize_Weather();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunBaseSize:Weather"
void InitINISetting_fSunBaseSize_Weather()
{
    INISettingCollection::Register(&Sun_fSunBaseSize, 425.0f);
    atexit_atonexit(DestroyINISetting_fSunBaseSize_Weather);
}
}   // namespace ns_init_Sun_fSunBaseSize

// @f4 0x1429dbc50
namespace ns_init_Sun_fSunGlareSize {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunGlareSize;
void DestroyINISetting_fSunGlareSize_Weather();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunGlareSize:Weather"
void InitINISetting_fSunGlareSize_Weather()
{
    INISettingCollection::Register(&Sun_fSunGlareSize, 600.0f);
    atexit_atonexit(DestroyINISetting_fSunGlareSize_Weather);
}
}   // namespace ns_init_Sun_fSunGlareSize

// @f4 0x1429dbcc0
namespace ns_init_Sun_fSunMinimumGlareScale {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunMinimumGlareScale;
void SettingDestructor_fSunMinimumGlareScale();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunMinimumGlareScale"
void InitGameSetting_fSunMinimumGlareScale()
{
    GameSettingCollection::Register(&Sun_fSunMinimumGlareScale, 0.25f);
    atexit_atonexit(SettingDestructor_fSunMinimumGlareScale);
}
}   // namespace ns_init_Sun_fSunMinimumGlareScale

// @f4 0x1429dbd30
namespace ns_init_Sun_fSunReduceGlareSpeed {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunReduceGlareSpeed;
void SettingDestructor_fSunReduceGlareSpeed();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunReduceGlareSpeed"
void InitGameSetting_fSunReduceGlareSpeed()
{
    GameSettingCollection::Register(&Sun_fSunReduceGlareSpeed, 4.0f);
    atexit_atonexit(SettingDestructor_fSunReduceGlareSpeed);
}
}   // namespace ns_init_Sun_fSunReduceGlareSpeed

// @f4 0x1429dbda0
namespace ns_init_Sun_fSunShadowMinAngle {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunShadowMinAngle;
void SettingDestructor_fSunShadowMinAngle();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunShadowMinAngle"
void InitGameSetting_fSunShadowMinAngle()
{
    GameSettingCollection::Register(&Sun_fSunShadowMinAngle, 30.0f);
    atexit_atonexit(SettingDestructor_fSunShadowMinAngle);
}
}   // namespace ns_init_Sun_fSunShadowMinAngle

// @f4 0x1429dbe10
namespace ns_init_Sun_fSunShadowScale {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunShadowScale;
void SettingDestructor_fSunShadowScale();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunShadowScale"
void InitGameSetting_fSunShadowScale()
{
    GameSettingCollection::Register(&Sun_fSunShadowScale, 0.0f);
    atexit_atonexit(SettingDestructor_fSunShadowScale);
}
}   // namespace ns_init_Sun_fSunShadowScale

// @f4 0x1429dbe80
namespace ns_init_Sun_fSunXExtreme {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunXExtreme;
void SettingDestructor_fSunXExtreme();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunXExtreme"
void InitGameSetting_fSunXExtreme()
{
    GameSettingCollection::Register(&Sun_fSunXExtreme, 400.0f);
    atexit_atonexit(SettingDestructor_fSunXExtreme);
}
}   // namespace ns_init_Sun_fSunXExtreme

// @f4 0x1429dbef0
namespace ns_init_Sun_fSunYExtreme {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunYExtreme;
void SettingDestructor_fSunYExtreme();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunYExtreme"
void InitGameSetting_fSunYExtreme()
{
    GameSettingCollection::Register(&Sun_fSunYExtreme, 25.0f);
    atexit_atonexit(SettingDestructor_fSunYExtreme);
}
}   // namespace ns_init_Sun_fSunYExtreme

// @f4 0x1429dbf60
namespace ns_init_Sun_fSunZExtreme {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sun_fSunZExtreme;
void SettingDestructor_fSunZExtreme();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSunZExtreme"
void InitGameSetting_fSunZExtreme()
{
    GameSettingCollection::Register(&Sun_fSunZExtreme, -100.0f);
    atexit_atonexit(SettingDestructor_fSunZExtreme);
}
}   // namespace ns_init_Sun_fSunZExtreme

// @f4 0x1429dbfd0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Sun {
extern unsigned char EmptyIdentifierSC_Sun[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Sun()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Sun, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Sun

// @f4 0x142b71730
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2 {
struct ObjectReference
{
    virtual ~ObjectReference();
    virtual void DeleteThis();

    volatile long handleAndReferences;
};

struct HandleEntry
{
    ObjectReference* reference;
    uint32_t generation;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2()
{
    int32_t index = 0x1fffff;
    HandleEntry* cursor = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (index + 1);
    do
    {
        ObjectReference* reference = (--cursor)->reference;
        if (reference)
        {
            const long count = _InterlockedExchangeAdd(&reference->handleAndReferences, -1) - 1;
            if (!(count & 0x3ff))
                reference->DeleteThis();
        }
    }
    while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_2

// @f4 0x142b71790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sun

// @f4 0x142b717a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sun

// @f4 0x142b717b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sun

// @f4 0x142b717c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sun

// @f4 0x142b717d0
namespace ns_atexit_Sun_fSunAlphaTransTime {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunAlphaTransTime" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunAlphaTransTime;

void SettingDestructor_fSunAlphaTransTime()
{
    Sun_fSunAlphaTransTime = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunAlphaTransTime);

    Setting_dtor(&Sun_fSunAlphaTransTime);
}
}   // namespace ns_atexit_Sun_fSunAlphaTransTime

// @f4 0x142b71810
namespace ns_atexit_Sun_fSunBaseSize {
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

// The INI setting "fSunBaseSize:Weather".
extern SettingT<INISettingCollection> Sun_fSunBaseSize;

// Exit-time destructor of the INI setting "fSunBaseSize:Weather".  src: STRING "fSunBaseSize:Weather" (the setting's key)
void DestroyINISetting_fSunBaseSize_Weather()
{
    Sun_fSunBaseSize.~SettingT();
}
}   // namespace ns_atexit_Sun_fSunBaseSize

// @f4 0x142b71850
namespace ns_atexit_Sun_fSunGlareSize {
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

// The INI setting "fSunGlareSize:Weather".
extern SettingT<INISettingCollection> Sun_fSunGlareSize;

// Exit-time destructor of the INI setting "fSunGlareSize:Weather".  src: STRING "fSunGlareSize:Weather" (the setting's key)
void DestroyINISetting_fSunGlareSize_Weather()
{
    Sun_fSunGlareSize.~SettingT();
}
}   // namespace ns_atexit_Sun_fSunGlareSize

// @f4 0x142b71890
namespace ns_atexit_Sun_fSunMinimumGlareScale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunMinimumGlareScale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunMinimumGlareScale;

void SettingDestructor_fSunMinimumGlareScale()
{
    Sun_fSunMinimumGlareScale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunMinimumGlareScale);

    Setting_dtor(&Sun_fSunMinimumGlareScale);
}
}   // namespace ns_atexit_Sun_fSunMinimumGlareScale

// @f4 0x142b718d0
namespace ns_atexit_Sun_fSunReduceGlareSpeed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunReduceGlareSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunReduceGlareSpeed;

void SettingDestructor_fSunReduceGlareSpeed()
{
    Sun_fSunReduceGlareSpeed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunReduceGlareSpeed);

    Setting_dtor(&Sun_fSunReduceGlareSpeed);
}
}   // namespace ns_atexit_Sun_fSunReduceGlareSpeed

// @f4 0x142b71910
namespace ns_atexit_Sun_fSunShadowMinAngle {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunShadowMinAngle" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunShadowMinAngle;

void SettingDestructor_fSunShadowMinAngle()
{
    Sun_fSunShadowMinAngle = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunShadowMinAngle);

    Setting_dtor(&Sun_fSunShadowMinAngle);
}
}   // namespace ns_atexit_Sun_fSunShadowMinAngle

// @f4 0x142b71950
namespace ns_atexit_Sun_fSunShadowScale {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunShadowScale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunShadowScale;

void SettingDestructor_fSunShadowScale()
{
    Sun_fSunShadowScale = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunShadowScale);

    Setting_dtor(&Sun_fSunShadowScale);
}
}   // namespace ns_atexit_Sun_fSunShadowScale

// @f4 0x142b71990
namespace ns_atexit_Sun_fSunXExtreme {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunXExtreme" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunXExtreme;

void SettingDestructor_fSunXExtreme()
{
    Sun_fSunXExtreme = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunXExtreme);

    Setting_dtor(&Sun_fSunXExtreme);
}
}   // namespace ns_atexit_Sun_fSunXExtreme

// @f4 0x142b719d0
namespace ns_atexit_Sun_fSunYExtreme {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunYExtreme" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunYExtreme;

void SettingDestructor_fSunYExtreme()
{
    Sun_fSunYExtreme = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunYExtreme);

    Setting_dtor(&Sun_fSunYExtreme);
}
}   // namespace ns_atexit_Sun_fSunYExtreme

// @f4 0x142b71a10
namespace ns_atexit_Sun_fSunZExtreme {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSunZExtreme" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sun_fSunZExtreme;

void SettingDestructor_fSunZExtreme()
{
    Sun_fSunZExtreme = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sun_fSunZExtreme);

    Setting_dtor(&Sun_fSunZExtreme);
}
}   // namespace ns_atexit_Sun_fSunZExtreme
