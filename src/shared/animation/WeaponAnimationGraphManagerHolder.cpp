// Functions of shared/animation/WeaponAnimationGraphManagerHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1408223f0
namespace ns_WeaponAnimationGraphManagerHolder_ctor {
struct WeaponAnimationGraphManagerHolder;

struct WeaponAnimationGraphManagerHolder
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[4];
    void* __restrict m18; // +0x18
    int m20; // +0x20
};

extern uint8_t WeaponAnimationGraphManagerHolder_vftable_IAnimationGraphManagerHolder[];
extern unsigned char WeaponAnimationGraphManagerHolder_vftable_BSTEventSink[];
void IAnimationGraphManagerHolder_ctor(void*);

void* WeaponAnimationGraphManagerHolder_ctor(WeaponAnimationGraphManagerHolder* apThis)
{
    IAnimationGraphManagerHolder_ctor(apThis);
    apThis->m10 = 0;
    (&apThis->m0)[0] = WeaponAnimationGraphManagerHolder_vftable_IAnimationGraphManagerHolder;
    apThis->m8 = WeaponAnimationGraphManagerHolder_vftable_BSTEventSink;
    (&apThis->m18)[0] = 0;
    (&apThis->m20)[0] = 0;
    return apThis;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_ctor

// @f4 0x140822430
namespace ns_WeaponAnimationGraphManagerHolder_dtor {
extern "C" void* WeaponAnimationGraphManagerHolder_vftable_IAnimationGraphManagerHolder;
extern "C" void* WeaponAnimationGraphManagerHolder_vftable_BSTEventSink;
extern "C" void* BSTEventSink_BSAnimationGraphEvent_vftable;
extern "C" void IAnimationGraphManagerHolder_dtor(void* self);

struct RefCounted {
    void* vtable;
    volatile long refCount;
    uint32_t pad0c;
};

struct WeaponAnimationGraphManagerHolder {
    void* vtable;
    void* vtable08;
    uint64_t unk10;
    RefCounted* ptr18;
};

extern "C" void WeaponAnimationGraphManagerHolder_dtor(WeaponAnimationGraphManagerHolder* self)
{
    self->vtable = &WeaponAnimationGraphManagerHolder_vftable_IAnimationGraphManagerHolder;
    self->vtable08 = &WeaponAnimationGraphManagerHolder_vftable_BSTEventSink;
    RefCounted* p = self->ptr18;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*DtorFn)(void*, int);
            DtorFn fn = reinterpret_cast<DtorFn>(vt[0]);
            fn(p, 1);
        }
    }
    self->vtable08 = &BSTEventSink_BSAnimationGraphEvent_vftable;
    IAnimationGraphManagerHolder_dtor(self);
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_dtor

// @f4 0x140822490
namespace ns_WeaponAnimationGraphManagerHolder_CreateWeaponManager {
extern "C" bool IAnimationGraphManagerHolder_CreateAnimationGraphManager_char(void* self, void* arg);

struct Cls {
    void* vtable;
    uint8_t unk08[0x18];
    uint32_t field20;
};

extern "C" bool WeaponAnimationGraphManagerHolder_CreateWeaponManager(Cls* self, void* arg2, void* arg3, uint32_t* arg4)
{
    self->field20 = *arg4;
    if (arg2 != nullptr) {
        if (IAnimationGraphManagerHolder_CreateAnimationGraphManager_char(self, arg2)) {
            void* vtable = self->vtable;
            typedef bool (*Fn)(Cls*, void*);
            Fn fn = *reinterpret_cast<Fn*>(reinterpret_cast<uint8_t*>(vtable) + 0xd0);
            fn(self, arg3);
            return true;
        }
    }
    return false;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_CreateWeaponManager

// @f4 0x1408224f0
namespace ns_WeaponAnimationGraphManagerHolder_TargetWeaponManager {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(void*, void*, unsigned char);

void WeaponAnimationGraphManagerHolder_TargetWeaponManager(void* apArg1, void* apArg2)
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(apArg1, apArg2, 1);
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_TargetWeaponManager

// @f4 0x140822500
namespace ns_WeaponAnimationGraphManagerHolder_UpdateWeaponManager {
void IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData();

void WeaponAnimationGraphManagerHolder_UpdateWeaponManager(void)
{
    IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData();
    return;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_UpdateWeaponManager

// @f4 0x140822670
namespace ns_WeaponAnimationGraphManagerHolder_GetAnimationGraphManagerImpl {
// src: reasoned name. A counted object (count at +8).
class OutCountedD {
public:
    virtual ~OutCountedD();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. A counted smart pointer.
struct OutCountedDPointer {
    OutCountedD* object;  // 00
};

// src: reasoned name. An owner with a counted member at +0x18.
struct OutCountedDOwner18 {
    char unk00[0x18];
    OutCountedD* member;  // 18
};

// src: reasoned name (one instance of a getter template). Copies the owner's member into the smart pointer (taking a
// reference, dropping the old one) and says whether there is one.
bool WeaponAnimationGraphManagerHolder_GetAnimationGraphManagerImpl(OutCountedDOwner18* owner, OutCountedDPointer* result)
{
    OutCountedD* object = owner->member;
    OutCountedD* old = result->object;
    if (object != old) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old) {
            old->DecRef();
        }
    }
    return result->object != 0;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_GetAnimationGraphManagerImpl

// @f4 0x1408226c0
namespace ns_WeaponAnimationGraphManagerHolder_SetAnimationGraphManagerImpl {
struct AnimationGraphManager {
    virtual ~AnimationGraphManager();
    volatile long refCount;
};

struct WeaponAnimationGraphManagerHolder {
    char unknown[0x18];
    AnimationGraphManager* manager;

    bool SetAnimationGraphManagerImpl(AnimationGraphManager* const& value);
};

bool WeaponAnimationGraphManagerHolder::SetAnimationGraphManagerImpl(AnimationGraphManager* const& value)
{
    AnimationGraphManager* next = value;
    AnimationGraphManager* previous = manager;
    if (next != previous) {
        if (next) {
            _InterlockedIncrement(&next->refCount);
        }
        manager = next;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            delete previous;
        }
    }
    return true;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_SetAnimationGraphManagerImpl

// @f4 0x140822710
namespace ns_WeaponAnimationGraphManagerHolder_ConstructAnimationGraph {
struct AnimationGraph
{
    virtual void Destroy(uint32_t deletionFlags);

    volatile long references;
};

struct AnimationGraphPtr
{
    AnimationGraph* graph;

    void Assign(AnimationGraph* replacement)
    {
        AnimationGraph* previous = graph;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            graph = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                previous->Destroy(1);
        }
    }
};

struct MemoryManager;
struct WeaponAnimationGraphManagerHolder;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
AnimationGraph* BShkbAnimationGraph_ctor(void* storage, void* behavior, void* project);

bool WeaponAnimationGraphManagerHolder_ConstructAnimationGraph(WeaponAnimationGraphManagerHolder*, AnimationGraphPtr& output)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x3d0, 16, true);
    output.Assign(storage ? BShkbAnimationGraph_ctor(storage, 0, 0) : 0);
    return output.graph != 0;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_ConstructAnimationGraph

// @f4 0x1408227b0
namespace ns_WeaponAnimationGraphManagerHolder_SetupAnimEventSinks {
struct GraphUpdateState {
    char reserved[8];
};

struct AnimationGraph {
    char reserved[0x68];
    GraphUpdateState update;
};

struct WeaponAnimationGraphManagerHolder {
    char reserved[8];
    GraphUpdateState update;
    char reserved10[0x10];
    unsigned int context;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(GraphUpdateState* graphState, GraphUpdateState* managerState);

bool WeaponAnimationGraphManagerHolder_SetupAnimEventSinks(WeaponAnimationGraphManagerHolder* holder, AnimationGraph* const* graph) {
    if (*graph && holder->context != BSUntypedPointerHandle_21_5_hNull) {
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&(*graph)->update, &holder->update);
    }
    return *graph != 0;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_SetupAnimEventSinks

// @f4 0x1408227f0
namespace ns_WeaponAnimationGraphManagerHolder_SetManagerAsDependent {
// Stand-in (Q5 flagged until include/ has the class).
class Obj {
public:
    virtual void Slot0(int);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4(void*);
};

class Rel {
public:
    virtual void Slot0(int);
    virtual void Slot1();
    long refc;          // +0x08
};

extern void BSAnimationGraphManager_AddDependentManager(void*, void*, bool);

void WeaponAnimationGraphManagerHolder_SetManagerAsDependent(Obj* p1, Obj* p2)
{
    void* out1 = 0;
    void* out2 = 0;
    if (p2->Slot4(&out1)) {
        if (p1->Slot4(&out2)) {
            BSAnimationGraphManager_AddDependentManager(out1, &out2, true);
        }
    }
    void* a = out2;
    if (a != 0) {
        if (_InterlockedDecrement(&((Rel*)a)->refc) == 0) {
            ((Rel*)a)->Slot0(1);
        }
    }
    void* b = out1;
    if (b != 0) {
        if (_InterlockedDecrement(&((Rel*)b)->refc) == 0) {
            ((Rel*)b)->Slot0(1);
        }
    }
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_SetManagerAsDependent

// @f4 0x140822880
namespace ns_WeaponAnimationGraphManagerHolder_DetachWeaponManagerImpl {
extern "C" void BSAnimationGraphManager_RemoveDependentManager(void* a, void** b);

struct Cls {
    void** vtbl;
};

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};

extern "C" void WeaponAnimationGraphManagerHolder_DetachWeaponManagerImpl(Cls* self, Cls* other)
{
    void* local40 = nullptr;
    void* local38 = nullptr;
    void** vtbl = other->vtbl;
    if (reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(other, &local40)) {
        void** vtbl2 = self->vtbl;
        if (reinterpret_cast<bool(*)(void*, void**)>(vtbl2[4])(self, &local38)) {
            BSAnimationGraphManager_RemoveDependentManager(local40, &local38);
        }
    }
    if (local38 != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(local38);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    if (local40 != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(local40);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_DetachWeaponManagerImpl

// @f4 0x140822920
namespace ns_WeaponAnimationGraphManagerHolder_lambda_44e762e2_operator_call {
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
bool WeaponAnimationGraphManagerHolder_lambda_44e762e2_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_lambda_44e762e2_operator_call

// @f4 0x1408229a0
namespace ns_WeaponAnimationGraphManagerHolder_lambda_85ee85fe_operator_call {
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
bool WeaponAnimationGraphManagerHolder_lambda_85ee85fe_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_lambda_85ee85fe_operator_call

// @f4 0x140822a30
namespace ns_WeaponAnimationGraphManagerHolder_lambda_7e0992a2_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WeaponAnimationGraphManagerHolder_lambda_7e0992a2_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_WeaponAnimationGraphManagerHolder_lambda_7e0992a2_operator_call

// @f4 0x140822a80
namespace ns_WeaponAnimationGraphManagerHolder_lambda_7e0992a2_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WeaponAnimationGraphManagerHolder_lambda_7e0992a2_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_WeaponAnimationGraphManagerHolder_lambda_7e0992a2_helper_func_cdecl

// @f4 0x140822b00
namespace ns_WeaponAnimationGraphManagerHolder_lambda_a9dbbb9f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool WeaponAnimationGraphManagerHolder_lambda_a9dbbb9f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_lambda_a9dbbb9f_operator_call

// @f4 0x140822b20
namespace ns_WeaponAnimationGraphManagerHolder_lambda_a9dbbb9f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool WeaponAnimationGraphManagerHolder_lambda_a9dbbb9f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_WeaponAnimationGraphManagerHolder_lambda_a9dbbb9f_helper_func_cdecl

// @f4 0x140822b60
namespace ns_WeaponAnimationGraphManagerHolder_scalar_deleting_dtor {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-member/base/delete workflow; target's secondary event-sink vptr transitions independently resolved.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern const unsigned char WeaponAnimationGraphManagerHolder_vftable_IAnimationGraphManagerHolder[],WeaponAnimationGraphManagerHolder_vftable_BSTEventSink[],BSTEventSink_BSAnimationGraphEvent_vftable[];
// src: original RTTI WeaponAnimationGraphManagerHolder and BSTEventSink<BSAnimationGraphEvent>.
struct WeaponAnimationGraphManagerHolder {const void* vtable0;const void* vtable8;void* field10;Child* child;void IAnimationGraphManagerHolder_dtor();WeaponAnimationGraphManagerHolder* WeaponAnimationGraphManagerHolder_scalar_deleting_dtor(unsigned);};
WeaponAnimationGraphManagerHolder* WeaponAnimationGraphManagerHolder::WeaponAnimationGraphManagerHolder_scalar_deleting_dtor(unsigned flags){vtable0=WeaponAnimationGraphManagerHolder_vftable_IAnimationGraphManagerHolder;vtable8=WeaponAnimationGraphManagerHolder_vftable_BSTEventSink;Release(child);vtable8=BSTEventSink_BSAnimationGraphEvent_vftable;IAnimationGraphManagerHolder_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_WeaponAnimationGraphManagerHolder_scalar_deleting_dtor

// @f4 0x142a6cac0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder

// @f4 0x142a6caf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder

// @f4 0x142a6cb00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder

// @f4 0x142a6cb10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_WeaponAnimationGraphManagerHolder {
extern unsigned char EmptyIdentifierSC_WeaponAnimationGraphManagerHolder[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_WeaponAnimationGraphManagerHolder()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_WeaponAnimationGraphManagerHolder, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_WeaponAnimationGraphManagerHolder

// @f4 0x142a6cb20
namespace ns_init_UncullBoneTagC {
struct BSFixedString;
extern BSFixedString UncullBoneTagC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_UncullBoneTagC();
int atexit_atonexit(void (*function)());

// Builds the global "UncullBone" string and schedules its release.  src: STRING "UncullBone"
int init_UncullBoneTagC()
{
    BSFixedString_ctor_char(&UncullBoneTagC, "UncullBone");
    return atexit_atonexit(atexit_UncullBoneTagC);
}
}   // namespace ns_init_UncullBoneTagC

// @f4 0x142bc2b30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WeaponAnimationGraphManagerHolder

// @f4 0x142bc2b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WeaponAnimationGraphManagerHolder

// @f4 0x142bc2ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WeaponAnimationGraphManagerHolder

// @f4 0x142bc2bb0
namespace ns_atexit_UncullBoneTagC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UncullBoneTagC;
void BSFixedString_dtor(void *object);

void atexit_UncullBoneTagC() { BSFixedString_dtor(&UncullBoneTagC); }
}   // namespace ns_atexit_UncullBoneTagC
