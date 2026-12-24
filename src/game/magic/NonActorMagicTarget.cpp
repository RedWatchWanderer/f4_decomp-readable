// Functions of game/magic/NonActorMagicTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c783d0
namespace ns_NonActorMagicTarget_GetTargetStatsObject {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* NonActorMagicTarget_GetTargetStatsObject(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_NonActorMagicTarget_GetTargetStatsObject

// @f4 0x140c783e0
namespace ns_NonActorMagicTarget_SetTargetStatsObject {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void NonActorMagicTarget_SetTargetStatsObject(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace ns_NonActorMagicTarget_SetTargetStatsObject

// @f4 0x140c783f0
namespace ns_NonActorMagicTarget_AddTarget {
uint8_t MagicTarget_AddTarget(void*);
void MagicTarget_UpdateTarget(void*, float);

uint32_t NonActorMagicTarget_AddTarget(void* object)
{
    uint8_t result = MagicTarget_AddTarget(object);
    if (result != 0) {
        MagicTarget_UpdateTarget(object, 1.0f);
    }
    return result;
}
}   // namespace ns_NonActorMagicTarget_AddTarget

// @f4 0x140c78430
namespace ns_NonActorMagicTarget_CanAddActiveEffect {
class NonActorMagicTarget;

bool NonActorMagicTarget_CanAddActiveEffect(const NonActorMagicTarget*)
{
    return true;
}
}   // namespace ns_NonActorMagicTarget_CanAddActiveEffect

// @f4 0x140c78440
namespace ns_NonActorMagicTarget_GetActiveEffectList {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* NonActorMagicTarget_GetActiveEffectList(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_NonActorMagicTarget_GetActiveEffectList

// @f4 0x140c78450
namespace ns_NonActorMagicTarget_lambda_de97b4e3_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* NonActorMagicTarget_lambda_de97b4e3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_NonActorMagicTarget_lambda_de97b4e3_ctor

// @f4 0x140c78460
namespace ns_NonActorMagicTarget_lambda_de97b4e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicTarget_lambda_de97b4e3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicTarget_lambda_de97b4e3_operator_call

// @f4 0x140c784e0
namespace ns_NonActorMagicTarget_lambda_7a0c5f31_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicTarget_lambda_7a0c5f31_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicTarget_lambda_7a0c5f31_operator_call

// @f4 0x140c78570
namespace ns_NonActorMagicTarget_lambda_76c6664b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicTarget_lambda_76c6664b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicTarget_lambda_76c6664b_operator_call

// @f4 0x140c785c0
namespace ns_NonActorMagicTarget_lambda_76c6664b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicTarget_lambda_76c6664b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicTarget_lambda_76c6664b_helper_func_cdecl

// @f4 0x140c78640
namespace ns_NonActorMagicTarget_lambda_191cc6a1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NonActorMagicTarget_lambda_191cc6a1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_NonActorMagicTarget_lambda_191cc6a1_operator_call

// @f4 0x140c78660
namespace ns_NonActorMagicTarget_lambda_191cc6a1_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool NonActorMagicTarget_lambda_191cc6a1_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_NonActorMagicTarget_lambda_191cc6a1_helper_func_cdecl

// @f4 0x140c78690
namespace ns_ActiveEffectList_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActiveEffectList_ctor(char* arg0)
{
    BSTArrayHeapAllocator_ctor(arg0);
    BSTArrayBase_ctor((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0x0;
    return arg0;
}
}   // namespace ns_ActiveEffectList_ctor

// @f4 0x140c786e0
namespace ns_ActiveEffectList_dtor {
void ActiveEffectList_Revert(void*, int);
void BSTArray_dtor_ActiveEffect(void*);

void ActiveEffectList_dtor(void* apArg1)
{
    ActiveEffectList_Revert(apArg1, 0);
    BSTArray_dtor_ActiveEffect(apArg1);
}
}   // namespace ns_ActiveEffectList_dtor

// @f4 0x140c78700
namespace ns_NonActorMagicTarget_dtor {
struct Object;

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member38_Object k38;
};

extern void* BSExtraData_vftable[];
void ActiveEffectList_Revert(void*, unsigned int);
void BSTArray_dtor_ActiveEffect(void*);
void MagicTarget_dtor(void*);

void NonActorMagicTarget_dtor(Object* apThis)
{
	ActiveEffectList_Revert(&apThis->k38, 0);
	BSTArray_dtor_ActiveEffect(&apThis->k38);
	MagicTarget_dtor(&apThis->k18);
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_NonActorMagicTarget_dtor

// @f4 0x140c78750
namespace ns_NonActorMagicTarget_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member at 0x18; its destructor is MagicTarget_dtor.
class MemberA_MagicTarget_dtor
{
public:
    ~MemberA_MagicTarget_dtor() throw();
    char data[0x20];
};

// Stand-in for the member at 0x38; its destructor is BSTArray_dtor_ActiveEffect.
class MemberB_BSTArray_dtor_ActiveEffect
{
public:
    ~MemberB_BSTArray_dtor_ActiveEffect() throw();
    char data[0x20];
};

void ActiveEffectList_Revert(void* member, int flag) throw();

struct Holder
{
    ~Holder() throw() { ActiveEffectList_Revert(this, 0); }
    MemberB_BSTArray_dtor_ActiveEffect inner;
};

// src: RTTI (vtable ??_7BSExtraData@@6B@)
class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    char pad08[0x10];
};

// src: RTTI (class name, virtual slot 0: deleting destructor)
class NonActorMagicTarget : public BSExtraData
{
public:

    void* NonActorMagicTarget_scalar_deleting_dtor(uint32_t flags);

    MemberA_MagicTarget_dtor a;    // 0x18
    Holder b;    // 0x38
};

void* NonActorMagicTarget::NonActorMagicTarget_scalar_deleting_dtor(uint32_t flags)
{
    this->NonActorMagicTarget::~NonActorMagicTarget();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_NonActorMagicTarget_scalar_deleting_dtor

// @f4 0x142a97590
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget

// @f4 0x142a975c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NonActorMagicTarget {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NonActorMagicTarget()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NonActorMagicTarget

// @f4 0x142a975d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget

// @f4 0x142a975e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget

// @f4 0x142a975f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicTarget {
extern unsigned char EmptyIdentifierSC_NonActorMagicTarget[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicTarget()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NonActorMagicTarget, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicTarget

// @f4 0x142bd59f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicTarget

// @f4 0x142bd5a50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NonActorMagicTarget

// @f4 0x142bd5a60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonActorMagicTarget
