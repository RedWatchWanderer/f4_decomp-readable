// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"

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
void BSFixedString_ctor_BSFixedString(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);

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
            BSFixedString_ctor_BSFixedString(&action->mTarget, (void*)(&arTarget));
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
    BSFixedString_operator_assign_BSFixedString(&existing->mTarget, (void*)(&arTarget));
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
namespace ns_lambda_571b29cc_operator_call {
struct VT_140059e80 { char pad[8]; void (*fn1)(void*, void*); };
struct Obj { VT_140059e80* vt; };

bool lambda_571b29cc_operator_call(void* a, Obj* b)
{
    b->vt->fn1(b, *(void**)a);
    return true;
}
}   // namespace ns_lambda_571b29cc_operator_call

// @f4 0x140059eb0
namespace ns_lambda_3d8b9731_operator_call {
struct VT_140059eb0 { char pad[0x10]; void (*fn)(void*, void*); };
struct Obj { VT_140059eb0* vt; };

bool lambda_3d8b9731_operator_call(void* a, Obj* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace ns_lambda_3d8b9731_operator_call

// @f4 0x140059ee0
namespace ns_lambda_21e5af72_operator_call {
struct VT_140059ee0 { char pad[0x28]; void (*fn)(void*, void*); };
struct Obj { VT_140059ee0* vt; };

bool lambda_21e5af72_operator_call(void* a, Obj* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace ns_lambda_21e5af72_operator_call

// @f4 0x140059f10
namespace ns_lambda_58efd480_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_58efd480_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_58efd480_operator_call

// @f4 0x140059f90
namespace ns_lambda_c9bc311e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c9bc311e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_c9bc311e_operator_call
