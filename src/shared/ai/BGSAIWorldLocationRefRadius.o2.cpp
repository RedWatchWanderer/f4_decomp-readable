// Functions of shared/ai/BGSAIWorldLocationRefRadius in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14000c140
namespace ns_lambda_c0db0c28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c0db0c28_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_c0db0c28_operator_call

// @f4 0x14000c1c0
namespace ns_lambda_8c96de9a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8c96de9a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_8c96de9a_operator_call

// @f4 0x14000c250
namespace ns_lambda_d3b3fbed_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d3b3fbed_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_d3b3fbed_operator_call

// @f4 0x14000c2a0
namespace ns_lambda_d3b3fbed_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d3b3fbed_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_d3b3fbed_helper_func_cdecl

// @f4 0x14000c320
namespace ns_lambda_14563468_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_14563468_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_14563468_operator_call

// @f4 0x14000c340
namespace ns_lambda_14563468_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_14563468_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_14563468_helper_func_cdecl

// @f4 0x14000c3a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationRefRadius {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationRefRadius(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationRefRadius

// @f4 0x14000c400
namespace ns_BGSAIWorldLocationRefRadius_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationRefRadius_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_scalar_deleting_dtor

// @f4 0x14000c470
namespace ns_BGSAIWorldLocationRefRadius_GetRadius {
// BGSAIWorldLocationRefRadius_GetRadius: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00;
    int   f08;
    float value;
};
float BGSAIWorldLocationRefRadius_GetRadius(Self* self) { return self->value; }
}   // namespace ns_BGSAIWorldLocationRefRadius_GetRadius

// @f4 0x14000c480
namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QType {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

class BGSAIWorldLocationRefRadius;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::QType() const
{
    return &BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QType

// @f4 0x14299ff80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius

// @f4 0x14299ffb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationRefRadius {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationRefRadius(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationRefRadius

// @f4 0x14299ffc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius

// @f4 0x14299ffd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2

// @f4 0x14299ffe0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius

// @f4 0x1429a0000
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationRefRadius {
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationRefRadius[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationRefRadius()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSAIWorldLocationRefRadius, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationRefRadius

// @f4 0x142b51730
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_3;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_3;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius

// @f4 0x142b51790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius

// @f4 0x142b517a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationRefRadius_2

// @f4 0x142b517b0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSAIWorldLocationRefRadius
