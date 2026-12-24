// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1400599c0
namespace ns_BGSMotorAction_Add {
struct BSFixedString;
struct ExtraInitActions;
struct InitActionI;
struct FanMotor;
struct ActionTemp;

struct ExtraData
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

struct BSFixedString
{
    void* mData;
};

struct FanMotor
{
    void* volatile vtable;
    void* m8;
    FanMotor* m10;
    BSFixedString mTarget;
    hkVector4f mVelForce;
    uint8_t mOn;
};

struct FanMotorVTable
{
    void* vf0;
    void (__fastcall* vf1)(FanMotor*, TESObjectREFR*);
};

struct ActionTemp
{
    void* action;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BGSMotorAction_FanMotor_vftable[];

ExtraInitActions* ExtraInitActions_GetOrCreate(TESObjectREFR&);
InitActionI* ExtraInitActions_Find(ExtraInitActions*, unsigned int);
void ExtraInitActions_Append(ExtraInitActions*, ActionTemp&);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_operator_assign(void*, void*);

static inline void Help_1(FanMotor*& action)
{
    (&action->vtable)[0] = BGSMotorAction_FanMotor_vftable;
    action->m10 = 0;
}

static inline void Help_2(const hkVector4f& arVelForce, FanMotor*& existing)
{
    FanMotor* linked = existing->m10;
    hkVector4f vel = arVelForce;
    (&existing->mVelForce)[0] = vel;
    if (linked)
        (&linked->mVelForce)[0] = vel;
}

int BGSMotorAction_Add(TESObjectREFR& arReference, const BSFixedString& arTarget, const hkVector4f& arVelForce, bool abOn)
{
    int ret_p2;

    ExtraInitActions* actions;
    FanMotor* action;
    actions = ExtraInitActions_GetOrCreate(arReference);
    InitActionI* found = ExtraInitActions_Find(actions, 1);

    if (!found)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        action = (FanMotor*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, 0);
        if (action)
        {
            action->m8 = 0;
            Help_1(action);
            BSFixedString_ctor_2(&action->mTarget, (void*)(&arTarget));
            (&action->mVelForce)[0] = arVelForce;
            (&action->mOn)[0] = static_cast<uint8_t>(abOn);
        }
        else
        {
            action = 0;
        }
        ExtraData* extra = (ExtraData*)arReference.pLoadedData;
        uint8_t flag = 0;
        if (extra)
        {
            flag = extra->flags;
            flag = static_cast<uint8_t>(flag & 1);
        }
        if (flag) {
                ((FanMotorVTable*)((&action->vtable)[0]))->vf1(action, &arReference);
            }
        {
            ActionTemp temp;
            (&temp.action)[0] = action;
            ExtraInitActions_Append(actions, temp);
        }
        { ret_p2 = 0; goto exit_p2; }
    }
    FanMotor* existing = (FanMotor*)found;
    BSFixedString_operator_assign(&existing->mTarget, (void*)(&arTarget));
    Help_2(arVelForce, existing);
    if ((&existing->mOn)[0] != static_cast<uint8_t>(abOn))
    {
        (&existing->mOn)[0] = static_cast<uint8_t>(abOn);
        if ((&existing->m10)[0])
            existing->m10->mOn = static_cast<uint8_t>(abOn);
    }
    ret_p2 = 4;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BGSMotorAction_Add

// @f4 0x140059b10
namespace ns_BGSMotorAction_Remove {
struct LockHolder;
struct Record;
struct Handle;
struct Owner;
struct DataList
{
    void* head;
};

struct LockedObject
{
    void* vtable;
    DataList list;
    void* unknown10;
    void* unknown18;
    uint8_t lock[0x20];
};

struct Owner
{
    uint8_t unknown00[0x100];
    LockedObject* target;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
Record* BaseExtraList_GetExtraData(DataList* list, uint8_t type);
Handle* ExtraInitActions_Find(Record* record, uint32_t flags);
int32_t BGSMotorAction_FanMotor_Remove(Handle* handle, Owner* owner);
void ExtraInitActions_RemoveAction(Owner* owner, Handle* handle);

// Holds a lock for the length of a lookup; releases it only when it exists.
struct LockScope
{
    void* lock;

    void Enter(void* newLock)
    {
        lock = newLock;
        BSReadWriteLock_LockForRead(newLock);
    }
    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

int32_t BGSMotorAction_Remove(Owner* owner)
{
    LockedObject* target = owner->target;
    LockScope scope;
    scope.Enter(target->lock);
    Record* record = BaseExtraList_GetExtraData(&target->list, 0x16);
    scope.Leave();
    if (record)
    {
        Handle* handle = ExtraInitActions_Find(record, 1);
        if (handle)
        {
            int32_t result = BGSMotorAction_FanMotor_Remove(handle, owner);
            ExtraInitActions_RemoveAction(owner, handle);
            return result;
        }
    }
    return 5;
}
}   // namespace ns_BGSMotorAction_Remove

// @f4 0x140059bb0
namespace ns_BGSMotorAction_HasMotorAction {
class BSExtraData
{
public:
    BSExtraData* pNext;
    uint8_t eType;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList baseExtraList;
    BSReadWriteLock lock;
};

class InitActionI;

class ExtraInitActions : public BSExtraData
{
public:
    InitActionI* Find(unsigned int aeType) const;
};

class TESObjectREFR
{
public:
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
};

struct LockHolder
{
    BSReadWriteLock* pLock;
};

namespace BGSMotorAction
{
// src: PC_PDB_2019 0x140059bb0
// Whether the reference carries the motor action init data.
bool HasMotorAction(TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockHolder holder;
    holder.pLock = &pExtraList->lock;
    holder.pLock->LockForRead();
    BSExtraData* pExtraData = pExtraList->baseExtraList.GetExtraData(0x16);
    if (holder.pLock)
        holder.pLock->UnlockRead();
    if (pExtraData)
        return static_cast<ExtraInitActions*>(pExtraData)->Find(1) != 0;
    return false;
}
}  // namespace BGSMotorAction
}   // namespace ns_BGSMotorAction_HasMotorAction

// @f4 0x140059cb0
namespace ns_BGSMotorAction_SetVelForce {
void BSReadWriteLock_LockForRead(void* lock) throw(); // locks for reading
void BSReadWriteLock_UnlockRead(void* lock) throw(); // unlocks

// Holds a read lock for its scope.
struct ReadLocker
{
    ReadLocker(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    void* lock;
};

// src: reasoned (a node holding a 16-byte value, with an optional linked copy)
struct ValueNode
{
    uint8_t              unk00[0x10];
    ValueNode* linked; // 0x10
    uint64_t             unk18;
    __m128               value;  // 0x20
};

void*                BaseExtraList_GetExtraData(void* table, uint8_t type) throw();
ValueNode* ExtraInitActions_Find(void* object, uint32_t index) throw();

// src: reasoned
struct Data
{
    uint64_t unk00;
    uint8_t  table[0x18]; // 0x08
    uint8_t  lock[0x10];  // 0x20
};

// src: reasoned
struct Owner
{
    bool BGSMotorAction_SetVelForce(const __m128* value);

    uint8_t         unk000[0x100];
    Data* data; // 0x100
};

// Sets the value on the type-0x16 entry's first node (and its linked copy); false when there is none.
bool Owner::BGSMotorAction_SetVelForce(const __m128* value)
{
    Data* d = data;
    void* object;
    {
        ReadLocker locker(d->lock);
        object = BaseExtraList_GetExtraData(d->table, 0x16);
    }
    if (object)
    {
        ValueNode* node = ExtraInitActions_Find(object, 1);
        if (node)
        {
            __m128 v = *value;
            node->value = v;
            if (node->linked)
                node->linked->value = v;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSMotorAction_SetVelForce

// @f4 0x140059d50
namespace ns_BGSMotorAction_SetOn {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSExtraData
{
public:
    char pad00[0x18];
};

class InitActionI
{
public:
    char pad00[0x10];
    InitActionI* linked;    // 0x10
    char pad18[0x18];
    bool enabled;           // 0x30
};

class ExtraInitActions : public BSExtraData
{
public:
    InitActionI* Find(uint32_t index) const throw();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
};

class ExtraDataList
{
public:
    char pad00[8];
    BaseExtraList list;         // 0x08
    char pad09[0x17];
    BSReadWriteLock lock;       // 0x20
};

class TESObjectREFR
{
public:
    char pad00[0x100];
    ExtraDataList* extraList;   // 0x100
};

namespace BGSMotorAction
{
    // src: PC_PDB_2019 0x140059d50
    bool SetOn(TESObjectREFR& arReference, bool abOn);
}

bool BGSMotorAction::SetOn(TESObjectREFR& arReference, bool abOn)
{
    BSExtraData* extra;
    {
        ExtraDataList* extraList = arReference.extraList;
        BSAutoReadLock guard(&extraList->lock);
        extra = extraList->list.GetExtraData(0x16);
    }
    if (extra)
    {
        InitActionI* action = static_cast<ExtraInitActions*>(extra)->Find(1);
        if (action)
        {
            if (action->enabled != abOn)
            {
                InitActionI* linked = action->linked;
                action->enabled = abOn;
                if (linked)
                    linked->enabled = abOn;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSMotorAction_SetOn

// @f4 0x140059e80
namespace ns_BGSMotorAction_lambda_571b29cc_operator_call {
struct LocalVT { char pad[8]; void (*fn1)(void*, void*); };
struct Obj { LocalVT* vt; };

bool BGSMotorAction_lambda_571b29cc_operator_call(void* a, Obj* b)
{
    b->vt->fn1(b, *(void**)a);
    return true;
}
}   // namespace ns_BGSMotorAction_lambda_571b29cc_operator_call

// @f4 0x140059eb0
namespace ns_BGSMotorAction_lambda_3d8b9731_operator_call {
struct LocalVT { char pad[0x10]; void (*fn)(void*, void*); };
struct Obj { LocalVT* vt; };

bool BGSMotorAction_lambda_3d8b9731_operator_call(void* a, Obj* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace ns_BGSMotorAction_lambda_3d8b9731_operator_call

// @f4 0x140059ee0
namespace ns_BGSMotorAction_lambda_21e5af72_operator_call {
struct LocalVT { char pad[0x28]; void (*fn)(void*, void*); };
struct Obj { LocalVT* vt; };

bool BGSMotorAction_lambda_21e5af72_operator_call(void* a, Obj* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace ns_BGSMotorAction_lambda_21e5af72_operator_call

// @f4 0x140059f10
namespace ns_BGSMotorAction_lambda_58efd480_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMotorAction_lambda_58efd480_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSMotorAction_lambda_58efd480_operator_call

// @f4 0x140059f90
namespace ns_BGSMotorAction_lambda_c9bc311e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMotorAction_lambda_c9bc311e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSMotorAction_lambda_c9bc311e_operator_call

// @f4 0x14005a020
namespace ns_BGSMotorAction_lambda_0c283921_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMotorAction_lambda_0c283921_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSMotorAction_lambda_0c283921_operator_call

// @f4 0x14005a070
namespace ns_BGSMotorAction_lambda_0c283921_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMotorAction_lambda_0c283921_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSMotorAction_lambda_0c283921_helper_func_cdecl

// @f4 0x14005a0f0
namespace ns_BGSMotorAction_lambda_5d2e33e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSMotorAction_lambda_5d2e33e9_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSMotorAction_lambda_5d2e33e9_operator_call

// @f4 0x14005a110
namespace ns_BGSMotorAction_lambda_5d2e33e9_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSMotorAction_lambda_5d2e33e9_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSMotorAction_lambda_5d2e33e9_helper_func_cdecl

// @f4 0x14005a160
namespace ns_AutoRegisterCreator_ctor_BGSMotorAction {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterFactory_vftable_BGSMotorAction;
// vtable of AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterCreator_vftable_BGSMotorAction;

void* BSTSingletonImplicit_QInstance_InitActionI();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMotorActionFanMotor(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSMotorAction;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(static_cast<char*>(BSTSingletonImplicit_QInstance_InitActionI()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSMotorAction;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSMotorAction

// @f4 0x14005a1b0
namespace ns_AutoRegisterFactory_ctor_BGSMotorAction {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const AutoRegisterFactory_vftable_BGSMotorAction;

void* BSTSingletonImplicit_QInstance_InitActionI();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSMotorActionFanMotor(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSMotorAction;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSConveyorBelt_2(static_cast<char*>(BSTSingletonImplicit_QInstance_InitActionI()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSMotorAction

// @f4 0x14005a2b0
namespace ns_BGSMotorAction_FanMotor_ctor {
// FanMotor vtable.  src: RTTI (??_7FanMotor@BGSMotorAction@@6B@)
extern "C" char BGSMotorAction_FanMotor_vftable[];

// The initial 16-byte vector.  src: literal data
extern "C" __m128 xmm_3f8000003f8000000000000000000000;

// The BSFixedString default constructor.  src: traced callee
extern "C" void BSFixedString_ctor(void* pString);

// The fan-motor action.  src: RTTI (FanMotor@BGSMotorAction)
struct FanMotor {
    void* m_pVTable;       // +0x00
    void* m_pField08;      // +0x08
    void* m_pField10;      // +0x10
    uint64_t m_string18;   // +0x18
    __m128 m_vField20;     // +0x20
    uint8_t m_ucField30;   // +0x30
};

// Constructs the fan-motor action.  src: RTTI (FanMotor@BGSMotorAction)
FanMotor* BGSMotorAction_FanMotor_ctor(FanMotor* self)
{
    void** pVTable = &self->m_pVTable;
    self->m_pField08 = 0;
    *pVTable = BGSMotorAction_FanMotor_vftable;
    self->m_pField10 = 0;

    BSFixedString_ctor(&self->m_string18);

    __m128* pVector = &self->m_vField20;
    *pVector = xmm_3f8000003f8000000000000000000000;
    self->m_ucField30 = 0;
    return self;
}
}   // namespace ns_BGSMotorAction_FanMotor_ctor

// @f4 0x14005a390
namespace ns_hkRefPtr_BGSMotorAction_Action_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_BGSMotorAction_Action_dtor

// @f4 0x14005a400
namespace ns_BGSMotorAction_FanMotor_dtor {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
namespace BGSMotorAction
{
struct FanMotor;
struct Object2;

struct FanMotor
{
    ~FanMotor();
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};


extern unsigned char InitActionI_vftable[];
void* BSFixedString_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x14005a400
FanMotor::~FanMotor()
{
    BSFixedString_dtor(&this->m18);
    if (this->m10 != 0)
    {
        HkRemoveReference(this->m10);
    }
    this->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&this->m0)[0] = InitActionI_vftable;
    if (this->m8 != 0)
    {
        this->m8->vf0(1);
        return;
    }
}
}
}   // namespace ns_BGSMotorAction_FanMotor_dtor

// @f4 0x14005a4c0
namespace ns_BGSMotorAction_Action_operator_new {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*__imp_TlsGetValue)(uint32_t index);

struct I { virtual void f1(uint32_t) = 0; virtual void f2(uint32_t) = 0; };

void BGSMotorAction_Action_operator_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    I* p = *(I**)((char*)tls + 0x58);
    p->f2((uint32_t)a);
}
}   // namespace ns_BGSMotorAction_Action_operator_new

// @f4 0x14005a4f0
namespace ns_BGSMotorAction_Action_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void BGSMotorAction_Action_operator_delete(uint64_t a2);
};

void Cls::BGSMotorAction_Action_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_BGSMotorAction_Action_operator_delete

// @f4 0x14005a540
namespace ns_hkReferencedObject_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkReferencedObject_operator_delete(uint64_t a2);
};

void Cls::hkReferencedObject_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hkReferencedObject_operator_delete

// @f4 0x14005a590
namespace ns_hknpAction_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpAction_operator_delete(uint64_t a2);
};

void Cls::hknpAction_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpAction_operator_delete

// @f4 0x14005a5e0
namespace ns_hknpUnaryAction_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpUnaryAction_operator_delete(uint64_t a2);
};

void Cls::hknpUnaryAction_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpUnaryAction_operator_delete

// @f4 0x14005a630
namespace ns_hkRefPtr_BGSMotorAction_Action_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_BGSMotorAction_Action_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_BGSMotorAction_Action_operator_assign

// @f4 0x14005a700
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMotorAction {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterCreator_scalar_deleting_dtor_BGSMotorAction(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMotorAction
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a750
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMotorAction {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterFactory_scalar_deleting_dtor_BGSMotorAction(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMotorAction
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a7a0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSMotorAction {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* BSTDerivedCreator_scalar_deleting_dtor_BGSMotorAction(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSMotorAction
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a7f0
namespace ns_BGSMotorAction_Action_scalar_deleting_dtor {
extern "C" char hkBaseObject_vftable[];
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*__imp_TlsGetValue)(uint32_t index);

struct Self { void* vtbl; char pad[2]; uint16_t idx; };
struct I { virtual void f1() = 0; virtual void f2() = 0; virtual void f3(Self*, uint32_t) = 0; };

Self* BGSMotorAction_Action_scalar_deleting_dtor(Self* self, uint32_t flag)
{
    self->vtbl = hkBaseObject_vftable;
    if (flag & 1) {
        uint32_t key = 0x40;
        uint16_t idx = self->idx;
        if (idx != 0xffff)
            key = idx;
        void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        I* p = *(I**)((char*)tls + 0x58);
        p->f3(self, key);
    }
    return self;
}
}   // namespace ns_BGSMotorAction_Action_scalar_deleting_dtor

// @f4 0x14005a850
namespace ns_BGSMotorAction_FanMotor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSMotorAction_FanMotor_dtor(void* object);

void* BGSMotorAction_FanMotor_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSMotorAction_FanMotor_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSMotorAction_FanMotor_scalar_deleting_dtor

// @f4 0x14005a8b0
namespace ns_hkReferencedObject_scalar_deleting_dtor {
// The hkBaseObject vtable installed while the object is torn down.
extern char hkBaseObject_vftable[];

// The Havok memory router's TLS index.
extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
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
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok reference-counted object: vtable at 0, packed memory size in the
// high half of m_memSizeAndRefCount.
struct hkReferencedObject
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08

    void* hkReferencedObject_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a8b0
void* hkReferencedObject::hkReferencedObject_scalar_deleting_dtor(unsigned int flags)
{
    vtable = hkBaseObject_vftable;

    if (flags & 1)
    {
        int size = sizeof(hkReferencedObject);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hkReferencedObject_scalar_deleting_dtor

// @f4 0x14005a910
namespace ns_hknpAction_scalar_deleting_dtor {
// The hkBaseObject vtable installed while the object is torn down.
extern char hkBaseObject_vftable[];

// The Havok memory router's TLS index.
extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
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
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok action: vtable at 0, packed memory size in the high half of
// m_memSizeAndRefCount, and the action's user data at 0x10.
struct hknpAction
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08
    unsigned __int64 m_userData;       // 0x10

    void* hknpAction_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a910
void* hknpAction::hknpAction_scalar_deleting_dtor(unsigned int flags)
{
    vtable = hkBaseObject_vftable;

    if (flags & 1)
    {
        int size = sizeof(hknpAction);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hknpAction_scalar_deleting_dtor

// @f4 0x14005a970
namespace ns_hknpUnaryAction_scalar_deleting_dtor {
// The hkBaseObject vtable installed while the object is torn down.
extern char hkBaseObject_vftable[];

// The Havok memory router's TLS index.
extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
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
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok reference-counted object: vtable at 0, packed memory size in the
// high half of m_memSizeAndRefCount.
struct hkReferencedObject
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08
};

// A Havok action: the base reference-counted object plus user data.
struct hknpAction : hkReferencedObject
{
    unsigned __int64 m_userData; // 0x10
};

// The body identifier attached to a unary action.
struct hknpBodyId
{
    unsigned int m_value;
};

// A unary action: the action plus the body it applies to.
struct hknpUnaryAction : hknpAction
{
    hknpBodyId m_bodyId; // 0x18

    void* hknpUnaryAction_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a970
void* hknpUnaryAction::hknpUnaryAction_scalar_deleting_dtor(unsigned int flags)
{
    vtable = hkBaseObject_vftable;

    if (flags & 1)
    {
        int size = sizeof(hknpUnaryAction);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hknpUnaryAction_scalar_deleting_dtor

// @f4 0x14005a9d0
namespace ns_BGSMotorAction_Action_Attach {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpActionManager_addAction(__int64, __int64, __int64);
__int64 hknpBSWorld_getActionManager(__int64);
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);

int BGSMotorAction_Action_Attach(__int64 obj, __int64 value)
{
    unsigned char flag;
    __int64 value2;
    unsigned int value3;
    __int64 value4;
    __int64 value5;
    flag = *(unsigned char*)((char*)obj + 0x31) == 0;
    if (flag != 0) {
        value2 = value;
        value3 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            if (value == 0) goto done;
            hknpBSWorld_markForWrite(value);
            goto done;
        }
        value2 = 0;
        value3 = (unsigned int)value2 + 2;
        done:
        hknpActionManager_addAction(hknpBSWorld_getActionManager(value), (__int64)&value4, obj);
        *(unsigned char*)((char*)obj + 0x31) = 1;
        if (value2 != 0) {
            value5 = value2;
            if (value3 == 0) {
                hknpBSWorld_unmarkForRead(value5);
                goto done2;
            }
            hknpBSWorld_unmarkForWrite(value5);
        }
        done2:;
    }
    return (unsigned int)flag;
}
}   // namespace ns_BGSMotorAction_Action_Attach

// @f4 0x14005ab30
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSMotorAction_FanMotor_InitActionI_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void BSTDerivedCreator_BGSMotorAction_FanMotor_InitActionI_Destroy(void*, InitActionI* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSMotorAction_FanMotor_InitActionI_Destroy
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x14005ab50
namespace ns_BGSMotorAction_Action_Detach {
// src: PC_PDB_2019 0x14005ab50
// Shared/Havok/BGSMotorAction.cpp

class hknpBSWorld;
class hknpAction;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

// Havok returns its result object through a hidden pointer.
struct hkResult
{
    int m_enum;

    hkResult(int aeResult) : m_enum(aeResult) {}
    hkResult(const hkResult& arResult) : m_enum(arResult.m_enum) {}
};

class hknpAction
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class hknpUnaryAction : public hknpAction
{
};

class hknpActionManager
{
public:
    hkResult removeAction(hknpAction* apAction); // 0x1414d5440
};

hknpActionManager* hknpBSWorld_getActionManager(hknpBSWorld* apWorld); // 0x141d6d880: the world's action manager
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);               // 0x141d6d890: lock the world for write
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);               // 0x141d6d8b0: unlock the world write lock
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);               // 0x141d6d8f0: unlock the world read lock

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks; // the thread's world-mark guard flag

namespace BGSMotorAction
{
    class Action : public hknpUnaryAction
    {
    public:
        bool Detach(hknpBSWorld* apWorld);

        hkVector4f VelForce; // 0x20
        bool bOn;            // 0x30
        bool bAttached;      // 0x31
    };
}

bool BGSMotorAction::Action::Detach(hknpBSWorld* apWorld)
{
    bool bAttached = this->bAttached;
    if (bAttached)
    {
        hknpBSWorld* pLockedWorld = apWorld;
        int eMarkType = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pLockedWorld)
            {
                hknpBSWorld_markForWrite(pLockedWorld);
            }
        }
        else
        {
            pLockedWorld = 0;
            eMarkType = 2;
        }

        hknpBSWorld_getActionManager(apWorld)->removeAction(this);
        this->bAttached = false;

        if (pLockedWorld)
        {
            if (eMarkType == 0)
            {
                hknpBSWorld_unmarkForRead(pLockedWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(pLockedWorld);
            }
        }
    }
    return bAttached;
}
}   // namespace ns_BGSMotorAction_Action_Detach

// @f4 0x14005ac00
namespace ns_BGSMotorAction_FanMotor_GetType {
// BGSMotorAction_FanMotor_GetType: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int BGSMotorAction_FanMotor_GetType(void* self) { return 1; }
}   // namespace ns_BGSMotorAction_FanMotor_GetType

// @f4 0x14005ac10
namespace ns_BGSMotorAction_FanMotor_LoadGame {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class ExtraInitActions;

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);   // slot 2

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions
{
public:
    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSMotorAction
{
    class Action;

    // src: PC_PDB_2019 (BGSMotorAction::FanMotor)
    class FanMotor : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        Action* spAction;       // 10
        BSFixedString Target;   // 18
        hkVector4f VelForce;    // 20
        bool bOn;               // 30
    };
}

// src: PC_PDB_2019 0x14005ac10
void BGSMotorAction::FanMotor::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    apLoadGameBuffer->LoadStringA(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    VelForce.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&bOn, 1, 1);
}
}   // namespace ns_BGSMotorAction_FanMotor_LoadGame

// @f4 0x14005b140
namespace ns_BGSMotorAction_FanMotor_SaveGame {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    template <int I>
    float getComponent() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I))); }

    __m128 m_quad;
};

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;    // slot 3

    uint8_t pad08[0x10 - 0x08];
};

namespace BGSMotorAction
{
    class Action;

    // src: PC_PDB_2019 (BGSMotorAction::FanMotor)
    class FanMotor : public InitActionI
    {
    public:
        virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        Action* spAction;       // 10
        BSFixedString Target;   // 18
        hkVector4f VelForce;    // 20
        bool bOn;               // 30
    };
}

// src: PC_PDB_2019 0x14005b140
void BGSMotorAction::FanMotor::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    InitActionI::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(Target.QString(), 0);
    float x = VelForce.getComponent<0>();
    float y = VelForce.getComponent<1>();
    float z = VelForce.getComponent<2>();
    float w = VelForce.getComponent<3>();
    apSaveGameBuffer->Write(x);
    apSaveGameBuffer->Write(y);
    apSaveGameBuffer->Write(z);
    apSaveGameBuffer->Write(w);
    apSaveGameBuffer->Write(bOn);
}
}   // namespace ns_BGSMotorAction_FanMotor_SaveGame

// @f4 0x14005b4f0
namespace ns_hknpUnaryAction_getBodies {
class hknpBodyId
{
public:
    unsigned int m_value;
};

class hknpAction
{
public:
    virtual ~hknpAction();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
};

class hknpUnaryAction : public hknpAction
{
public:
    hknpBodyId m_bodyId;

    virtual void getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const;
};

// src: PC_PDB_2019 0x14005b4f0
void hknpUnaryAction::getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = &m_bodyId;
    numBodiesOut = 1;
}
}   // namespace ns_hknpUnaryAction_getBodies

// @f4 0x14005b500
namespace ns_hknpWorld_getBodyUnchecked {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody {
    char pad[0x90];
};

struct hknpBodyId {
    int32_t value;
};

struct hknpThreadSafetyCheck {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    hknpThreadSafetyCheck& check;

    ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct LocalHknpWorld {
    char pad000[0x20];
    hknpBody* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck safetyCheck;

    const hknpBody& hknpWorld_getBodyUnchecked(hknpBodyId bodyId) const;
};

const hknpBody& LocalHknpWorld::hknpWorld_getBodyUnchecked(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace ns_hknpWorld_getBodyUnchecked

// @f4 0x14005b5c0
namespace ns_hknpWorld_isBodyValid {
// src: PC_PDB_2019 0x14005b5c0

typedef int hkBool;

// Handle to a body in the world, invalid value 0x7fffffff.
struct hknpBodyId
{
    unsigned int m_value;

    bool isValid() const { return m_value != 0x7fffffff; }
    unsigned int getValue() const { return m_value; }
};

// One body slot, 144 bytes; the low flag bits mark a live slot.
class hknpBody
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    unsigned char m_flags;      // 0x40
    unsigned char unk041;
    unsigned char unk042;
    unsigned char unk043;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;

    bool isValid() const { return (m_flags & 3) != 0; }
};

// The body pool: a buffer of hknpBody plus its capacity.
class hknpBodyManager
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    hknpBody* m_bodies;              // 0x10
    int m_numBodies;                 // 0x18
    unsigned int m_capacityAndFlags; // 0x1c
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;

    unsigned int getBodyCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    hkBool isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid()
            && bodyId.getValue() < getBodyCapacity()
            && m_bodies[(int)bodyId.getValue()].isValid();
    }
};

// Read lock around a query on the world.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    hknpBodyManager m_bodyManager;   // 0x10
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    unsigned int isBodyValid(hknpBodyId bodyId) const;
};

unsigned int hknpWorld::isBodyValid(hknpBodyId bodyId) const
{
    hknpThreadSafetyCheck::ReadAccess lock(m_threadSafetyCheck);
    return bodyId.isValid()
        && bodyId.getValue() < (m_bodyManager.m_capacityAndFlags & 0x3fffffff)
        && m_bodyManager.m_bodies[(int)bodyId.getValue()].isValid();
}
}   // namespace ns_hknpWorld_isBodyValid

// @f4 0x14005b660
namespace ns_hknpAction_onActionAdded {
class hknpActionManager;

class hknpAction
{
public:
    virtual void onActionAdded(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b660
void hknpAction::onActionAdded(hknpActionManager* manager)
{
}
}   // namespace ns_hknpAction_onActionAdded

// @f4 0x14005b670
namespace ns_hknpAction_onActionRemoved {
class hknpActionManager;

class hknpAction {
public:
    virtual void __stdcall onActionRemoved(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b670
void __stdcall hknpAction::onActionRemoved(hknpActionManager* manager) {}
}   // namespace ns_hknpAction_onActionRemoved

// @f4 0x14005b680
namespace ns_hknpAction_onWorldShifted {
class hkVector4f;

class hknpAction
{
public:
    virtual void onWorldShifted(hkVector4f const& offset);
};

// src: PC_PDB_2019 0x14005b680
void hknpAction::onWorldShifted(hkVector4f const& offset)
{
}
}   // namespace ns_hknpAction_onWorldShifted

// @f4 0x14005b690
namespace ns_hknpAction_removeBody {
struct hknpBodyId
{
    unsigned int m_uiId;   // 0x00
};

class hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x14005b690
void hknpAction::removeBody(hknpBodyId bodyId)
{
}
}   // namespace ns_hknpAction_removeBody

// @f4 0x14005b6a0
namespace ns_hknpUnaryAction_removeBody {
// src: PC_PDB_2019 0x14005b6a0

// The Havok physics action classes are not part of the shared headers, so the pieces this
// override needs are declared here.

// A body id: the id value. The engine keeps the top value of the id space for "no body".
class hknpBodyId
{
public:
    bool operator==(const hknpBodyId& other) const
    {
        return m_value == other.m_value;
    }

    unsigned int m_value;
};

// The base action: its virtual table and the world it was registered with.
class hknpAction
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();

    void* m_pWorld;           // 0x08
    unsigned int m_flags;     // 0x10
    unsigned int m_type;      // 0x14
};

// An action that drives exactly one body.
class hknpUnaryAction : public hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);

    hknpBodyId m_bodyId;      // 0x18
};

// Forgets the driven body when the action is asked to remove it.
void hknpUnaryAction::removeBody(hknpBodyId bodyId)
{
    if (m_bodyId == bodyId)
        m_bodyId.m_value = 0x7fffffffu;
}
}   // namespace ns_hknpUnaryAction_removeBody

// @f4 0x14005b6b0
namespace ns_hkVector4f_setAbs {
void hkVector4f_setAbs(void* dst, const void* src)
{
    __m128i v = _mm_load_si128((const __m128i*)src);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(v));
}
}   // namespace ns_hkVector4f_setAbs

// @f4 0x14005b6d0
namespace ns_hkVector4f_setMul {
void hkVector4f_setMul(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_mul_ps(*a, *b);
}
}   // namespace ns_hkVector4f_setMul

// @f4 0x14005b6e0
namespace ns_hkVector4f_setSelect {
struct SimdVector
{
    __m128 quad;

    void SetSelect(const SimdVector& mask, const SimdVector& trueValue, const SimdVector& falseValue);
};

// src: reasoned name (bitwise select: mask ? trueValue : falseValue per lane)
void SimdVector::SetSelect(const SimdVector& mask, const SimdVector& trueValue, const SimdVector& falseValue)
{
    quad = _mm_or_ps(_mm_and_ps(trueValue.quad, mask.quad), _mm_andnot_ps(mask.quad, falseValue.quad));
}
}   // namespace ns_hkVector4f_setSelect

// @f4 0x14005b700
namespace ns_hkRefPtr_BGSMotorAction_Action_val {
// Returns the pointer held at the start of the object.
void* hkRefPtr_BGSMotorAction_Action_val(void** object)
{
    return *object;
}
}   // namespace ns_hkRefPtr_BGSMotorAction_Action_val

// @f4 0x14005b710
namespace ns_hkHandle_unsigned_int_2147483647_hknpBodyIdBaseDiscriminant_value {
// Reads the 32-bit value stored at the address passed in.
int hkHandle_unsigned_int_2_hknpBodyIdBaseDiscriminant_value(int *pValue)
{
    return *pValue;
}
}   // namespace ns_hkHandle_unsigned_int_2147483647_hknpBodyIdBaseDiscriminant_value

// @f4 0x1429a2c50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction

// @f4 0x1429a2c60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction

// @f4 0x1429a2c70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSMotorAction {
extern unsigned char EmptyIdentifierSC_BGSMotorAction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMotorAction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSMotorAction, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSMotorAction

// @f4 0x1429a2c80
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSMotorAction {
extern float fHk2BSScaleSC_BGSMotorAction;
extern float fBS2HkScaleSC_BGSMotorAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSMotorAction()
{
    fBS2HkScaleSC_BGSMotorAction = 1.0f / fHk2BSScaleSC_BGSMotorAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSMotorAction

// @f4 0x1429a2ca0
namespace ns_init_BGSMotorAction_registerFanMotor {
struct BSTScatterTable {
    uint8_t pad[0x198];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* BGSMotorAction_registerFanMotor;
    extern const uint32_t BGSMotorAction_FanMotor_TypeC;
    extern const void* AutoRegisterCreator_vftable_BGSMotorAction[];
    void atexit_BGSMotorAction_registerFanMotor();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_InitActionI();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_InitActionI(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(table, table->entries, hh, keyRef, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_InitActionI(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_InitActionI_BGSConveyorBelt(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2ca0
int InitCreator() {
    {
        void* creator = &BGSMotorAction_registerFanMotor;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_InitActionI();
        InsertEntry(&mgr.table, 1, BGSMotorAction_FanMotor_TypeC, creator);
        BGSMotorAction_registerFanMotor = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSMotorAction));
    }
    return atexit(atexit_BGSMotorAction_registerFanMotor);
}
}   // namespace ns_init_BGSMotorAction_registerFanMotor

// @f4 0x1429a2d70
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSMotorAction {
extern "C" float fBS2HkScaleSC_BGSMotorAction;
extern "C" float vBS2HkScaleSC_BGSMotorAction;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSMotorAction;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSMotorAction;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSMotorAction()
{
    float v = fBS2HkScaleSC_BGSMotorAction;
    vBS2HkScaleSC_BGSMotorAction = v;
    vBS2HkScaleSC_m128_f32_1_BGSMotorAction = v;
    vBS2HkScaleSC_m128_f32_2_BGSMotorAction = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSMotorAction

// @f4 0x1429a2da0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSMotorAction {
extern "C" float fHk2BSScaleSC_BGSMotorAction;
extern "C" float vHk2BSScaleSC_BGSMotorAction;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSMotorAction;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSMotorAction;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSMotorAction()
{
    float v = fHk2BSScaleSC_BGSMotorAction;
    vHk2BSScaleSC_BGSMotorAction = v;
    vHk2BSScaleSC_m128_f32_1_BGSMotorAction = v;
    vHk2BSScaleSC_m128_f32_2_BGSMotorAction = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSMotorAction

// @f4 0x142b529e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMotorAction

// @f4 0x142b529f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMotorAction

// @f4 0x142b52a00
namespace ns_atexit_BGSMotorAction_registerFanMotor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_InitActionI_vftable;
extern void* BGSMotorAction_registerFanMotor;

void atexit_BGSMotorAction_registerFanMotor()
{
    BGSMotorAction_registerFanMotor = &IBSTCreator_InitActionI_vftable;
}
}   // namespace ns_atexit_BGSMotorAction_registerFanMotor
