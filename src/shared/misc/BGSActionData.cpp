// Functions of shared/misc/BGSActionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"

// @f4 0x14016a880
namespace ns_ActionInput_dtor {
struct RefCount {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

struct PackedReference {
    char fields[0x20];
    RefCount handle;
};

struct HandleRef {
    PackedReference* ref;

    ~HandleRef() throw()
    {
        if (ref) {
            RefCount* c = &ref->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
};

// src: RTTI
class ActionInput {
public:
    virtual ~ActionInput() throw();
    virtual void Execute() throw();
    HandleRef actor;      // 0x08
    HandleRef target;     // 0x10
    void* action;
    int priority;
    int value;
};

ActionInput::~ActionInput() throw()
{
}
}   // namespace ns_ActionInput_dtor

// @f4 0x14016a8f0
namespace ns_ActionInput_SetRef {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Holder
{
    uint8_t unknown000[0x8];
    Object* object;
};

void ActionInput_SetRef(Holder* holder, Object* object)
{
    Object* previous = holder->object;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->counted.refCount);
        holder->object = object;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedExchangeAdd(&oldCounted->refCount, -1) - 1;
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
}
}   // namespace ns_ActionInput_SetRef

// @f4 0x14016a940
namespace ns_ActionInput_SetTargetRef {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    uint8_t unknown000[0x10];
    Object* object;
};

void ActionInput_SetTargetRef(RefPtr* reference, Object* object)
{
    Object* oldObject = reference->object;
    if (oldObject != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->counted.refCount);
        reference->object = object;
        if (oldObject != NULL)
        {
            Counted* counted = &oldObject->counted;
            long newCount = _InterlockedExchangeAdd(&counted->refCount, -1) - 1;
            if ((newCount & 0x3ff) == 0)
                counted->unknown008();
        }
    }
}
}   // namespace ns_ActionInput_SetTargetRef

// @f4 0x14016a990
namespace ns_ActionInput_ctor {
extern uint8_t ActionInput_vftable[];

uint64_t *
ActionInput_ctor(uint64_t *argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,
             int64_t argument5,uint32_t argument6)

{
  *argument1 = (uint64_t)ActionInput_vftable;
  argument1[1] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 0x28)));
  }
  argument1[2] = argument5;
  if (argument5 != 0) {
        _InterlockedIncrement((long *)((int *)(argument5 + 0x28)));
  }
  argument1[3] = argument4;
  *(uint32_t *)(argument1 + 4) = argument2;
  *(uint32_t *)((int64_t)argument1 + 0x24) = argument6;
  return argument1;
}
}   // namespace ns_ActionInput_ctor

// @f4 0x14016a9e0
namespace ns_ActionInput_CopyTo {
struct BSHandleRefObject; // src: PDB 1.10.155

struct RefCountVtbl // src: PDB 1.10.155
{
    void (*dtr)(BSHandleRefObject* self);        // +0 dtr_NiRefObject
    void (*deleteThis)(BSHandleRefObject* self); // +8 DeleteThis
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    RefCountVtbl* vftable;      // +0x00
    volatile long m_uiRefCount; // +0x08
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char pad_0[0x20];
    BSHandleRefObject handleRef; // +0x20
};

struct NiPointerRef // src: PDB 1.10.155
{
    TESObjectREFR* object; // +0
};

struct ActionInput // src: PDB 1.10.155
{
    void* vftable;            // +0x00
    NiPointerRef spRef;       // +0x08
    NiPointerRef spTargetRef; // +0x10
    void* pAction;            // +0x18
    int ePriority;            // +0x20

    // Copy one action input into another, sharing the referenced objects. // src: PDB 1.10.155
    void CopyTo(ActionInput* arDest);
};

void ActionInput::CopyTo(ActionInput* arDest)
{
    TESObjectREFR* newRef = this->spRef.object;
    TESObjectREFR* oldRef = arDest->spRef.object;
    if (oldRef != newRef)
    {
        if (newRef)
            _InterlockedIncrement(&newRef->handleRef.m_uiRefCount);
        arDest->spRef.object = newRef;
        if (oldRef)
        {
            BSHandleRefObject* handle = &oldRef->handleRef;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
                handle->vftable->deleteThis(handle);
        }
    }

    TESObjectREFR* newTarget = this->spTargetRef.object;
    TESObjectREFR* oldTarget = arDest->spTargetRef.object;
    if (oldTarget != newTarget)
    {
        if (newTarget)
            _InterlockedIncrement(&newTarget->handleRef.m_uiRefCount);
        arDest->spTargetRef.object = newTarget;
        if (oldTarget)
        {
            BSHandleRefObject* handle = &oldTarget->handleRef;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
                handle->vftable->deleteThis(handle);
        }
    }

    arDest->pAction = this->pAction;
    arDest->ePriority = this->ePriority;
}
}   // namespace ns_ActionInput_CopyTo

// @f4 0x14016aaa0
namespace ns_BGSActionData_lambda_4a4f1d0d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSActionData_lambda_4a4f1d0d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSActionData_lambda_4a4f1d0d_operator_call

// @f4 0x14016ab20
namespace ns_BGSActionData_lambda_0634ee8a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSActionData_lambda_0634ee8a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSActionData_lambda_0634ee8a_operator_call

// @f4 0x14016abb0
namespace ns_BGSActionData_lambda_4e72473c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActionData_lambda_4e72473c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSActionData_lambda_4e72473c_operator_call

// @f4 0x14016ac00
namespace ns_BGSActionData_lambda_4e72473c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActionData_lambda_4e72473c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSActionData_lambda_4e72473c_helper_func_cdecl

// @f4 0x14016ac80
namespace ns_BGSActionData_lambda_fb49100f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSActionData_lambda_fb49100f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSActionData_lambda_fb49100f_operator_call

// @f4 0x14016aca0
namespace ns_BGSActionData_lambda_fb49100f_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSActionData_lambda_fb49100f_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSActionData_lambda_fb49100f_helper_func_cdecl

// @f4 0x14016acd0
namespace ns_ActionInput_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ActionInput_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ActionInput_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ActionInput_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ActionInput_scalar_deleting_dtor

// @f4 0x1429ad090
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData

// @f4 0x1429ad0a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData

// @f4 0x1429ad0b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSActionData {
extern unsigned char EmptyIdentifierSC_BGSActionData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSActionData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSActionData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSActionData

// @f4 0x142b58580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActionData

// @f4 0x142b58590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActionData
