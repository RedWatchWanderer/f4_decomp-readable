// Functions of bspathfinding/MovementPathManagerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <cstdint>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x1424fee20
namespace ns_IMovementPathManagerAgent_AddRestrictionsForRepath {
class IMovementPathManagerAgent;

void IMovementPathManagerAgent_AddRestrictionsForRepath(IMovementPathManagerAgent*)
{
}
}   // namespace ns_IMovementPathManagerAgent_AddRestrictionsForRepath

// @f4 0x1424fee30
namespace ns_IMovementPathManagerAgent_OnPathComplete {
class IMovementPathManagerAgent;

void IMovementPathManagerAgent_OnPathComplete(IMovementPathManagerAgent*)
{
}
}   // namespace ns_IMovementPathManagerAgent_OnPathComplete

// @f4 0x1424fee40
namespace ns_MovementPathManagerAgent_ctor {
extern void* MovementPathManagerAgent_vftable_MovementAgent[];
extern void* MovementPathManagerAgent_vftable_IMovementPathManagerAgent[];
void MovementAgent_ctor(void* apThis);

void** MovementPathManagerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = MovementPathManagerAgent_vftable_MovementAgent;
	apThis[3] = MovementPathManagerAgent_vftable_IMovementPathManagerAgent;
	return apThis;
}
}   // namespace ns_MovementPathManagerAgent_ctor

// @f4 0x1424fee80
namespace ns_MovementPathManagerAgent_dtor {
// IMovementPathManagerAgent subobject of MovementPathManagerAgent: only its vtable is touched here
struct MovementPathManagerAgent_IMovementPathManagerAgent {
    const void* const* vtable;
};

// MovementPathManagerAgent: a MovementAgent (vtable at +0) implementing IMovementPathManagerAgent (vtable at +0x18).  src: RTTI
struct MovementPathManagerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPathManagerAgent_IMovementPathManagerAgent iface;
};

// vtables of MovementPathManagerAgent and of its IMovementPathManagerAgent subobject (src: RTTI)
extern const void* const MovementPathManagerAgent_vftable_MovementAgent[];
extern const void* const MovementPathManagerAgent_vftable_IMovementPathManagerAgent[];
// IMovementPathManagerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementPathManagerAgent_IMovementPathManagerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementPathManagerAgent* agent);

// src: RTTI: destructor of MovementPathManagerAgent
void DestroyMovementPathManagerAgent(MovementPathManagerAgent* agent)
{
    agent->vtable = MovementPathManagerAgent_vftable_MovementAgent;
    agent->iface.vtable = MovementPathManagerAgent_vftable_IMovementPathManagerAgent;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace ns_MovementPathManagerAgent_dtor

// @f4 0x1424feec0
namespace ns_MovementPathManagerAgent_GetPathManagerAgentType {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementPathManagerAgent_GetPathManagerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace ns_MovementPathManagerAgent_GetPathManagerAgentType

// @f4 0x1424feee0
namespace ns_MovementPathManagerAgent_GetPipelineStageInterface {
extern "C" {
    extern const void* IMovementPathManagerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementPathManagerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementPathManagerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace ns_MovementPathManagerAgent_GetPipelineStageInterface

// @f4 0x1424fef00
namespace ns_MovementPathManagerArbiter_ctor {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// BSTArrayHeapAllocator / BSTArrayBase constructors (not declared by BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* apBase) throw();

// src: PC_PDB_2019 (BSReadWriteLock)
struct BSReadWriteLock
{
    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// BSReadWriteLock::BSReadWriteLock
BSReadWriteLock* BSReadWriteLock_ctor(BSReadWriteLock* apLock) throw();

// src: modding community (a spin lock constructed unlocked)
struct BSSpinLockConstructed
{
    BSSpinLockConstructed() { uiOwningThread = 0; uiLockCount = 0; }

    volatile uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};


// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: local storage flagged by the capacity's top bit)
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    BSTSmallArray()
    {
        BSTArrayBase& base = *this;
        BSTArrayBase_ctor(&base);
    }
};

// src: PC_PDB_2019 (BSActorPathingMessageQueue, reduced to what its constructor sets)
class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;                   // 00
    BSTSmallArray<void*, 3> messages;  // 08
    BSSpinLockConstructed lock;        // 30
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { if (pObject) pObject->IncRef(); }

    T* pObject;
};

class BSPathingRequest;
class BSPathingSolution;
class IMovementControllerRegisterInterface;

// src: PC_PDB_2019
class MovementArbiter
{
public:
    MovementArbiter() throw();
    virtual ~MovementArbiter();

    void* pMovementController;     // 08
    uint32_t uiFlags;              // 10
};

// src: PC_PDB_2019
class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
};

// src: PC_PDB_2019
class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
};

// src: PC_PDB_2019
class IMovementPathManagerDataTracker
{
public:
    virtual ~IMovementPathManagerDataTracker();
};

// src: PC_PDB_2019
class MovementPathManagerNullTracker : public IMovementPathManagerDataTracker
{
};

// src: PC_PDB_2019
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class IMovementPathManagerAgent;

// src: PC_PDB_2019
class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
{
public:
    enum PATH_MANAGER_STATE
    {
        PMS_NONE = 0
    };

    MovementPathManagerArbiter();
    virtual ~MovementPathManagerArbiter();

    BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator> pAgentsA; // 28
    IMovementControllerRegisterInterface* pRegisterInterface;         // 40
    PATH_MANAGER_STATE eState;                                        // 48
    BSTSmartPointer<BSPathingRequest> spRequest;                      // 50
    BSTSmartPointer<BSPathingSolution> spPath;                        // 58
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;       // 60
    BSReadWriteLock Lock;                                             // 68
    unsigned int MyID;                                                // 70
    IMovementPathManagerDataTracker* pDataTracker;                    // 78
};

// src: PC_PDB_2019 0x1424fef00
MovementPathManagerArbiter::MovementPathManagerArbiter()
    : pRegisterInterface(0), eState(PMS_NONE), spMessageQueue(new BSActorPathingMessageQueue)
{
    *BSReadWriteLock_ctor(&Lock);
    MyID = 0;
    pDataTracker = &BSTSingletonImplicit<MovementPathManagerNullTracker>::QInstance();
}
}   // namespace ns_MovementPathManagerArbiter_ctor

// @f4 0x1424ff000
namespace ns_MovementPathManagerArbiter_dtor {
class BSReadWriteLock;
class MemoryManager;
void MovementPathManagerArbiter_dtor(uint8_t *self);
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class MemoryManager {
    friend void MovementPathManagerArbiter_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t IMovementSetGoal_vftable;
extern uint8_t IMovementQueryPathingState_vftable;
extern uint8_t MovementPathManagerArbiter_vftable_MovementArbiter;
extern uint8_t MovementPathManagerArbiter_vftable_IMovementSetGoal;
extern uint8_t MovementPathManagerArbiter_vftable_IMovementQueryPathingState;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t IMovementSetGoal_TypeString;
extern uint8_t IMovementQueryPathingState_TypeString;
uint8_t * BSActorPathingMessageQueue_scalar_deleting_dtor(uint8_t *, uint32_t);

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSPathingSolution_dtor(uint8_t *);
uint8_t IMovementInterface_dtor(uint8_t *);
void MovementArbiter_dtor(uint8_t *);

void MovementPathManagerArbiter_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_this_00;
    int *v1;
    int64_t *v2;
    uint8_t *this_01;
    uint8_t *this_02;
    uint64_t *v3;

    w_this_00.v = (uint8_t *)(self + 0x68);
    *(uint8_t ***)self = (uint8_t **)(&MovementPathManagerArbiter_vftable_MovementArbiter);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&MovementPathManagerArbiter_vftable_IMovementSetGoal);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&MovementPathManagerArbiter_vftable_IMovementQueryPathingState);
    ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
    v2 = *(int64_t **)(self + 0x40);
    if (v2 != (int64_t *)0x0) {
        (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x20))(v2,&IMovementSetGoal_TypeString);
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x40) + 0x20))(*(int64_t **)(self + 0x40),&IMovementQueryPathingState_TypeString);
        *(uint64_t *)(self + 0x40) = 0;
    }
    if (w_this_00.v != (uint8_t *)0x0) {
        ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
    }
    this_01 = *(uint8_t **)(self + 0x60);
    if (this_01 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_01) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(this_01,1);
        }
    }
    this_02 = *(uint8_t **)(self + 0x58);
    if (this_02 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_02) == 0) {
            BSPathingSolution_dtor(this_02);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_02), false);
        }
    }
    v3 = *(uint64_t **)(self + 0x50);
    if (v3 != (uint64_t *)0x0) {
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v3)(v3,1);
        }
    }
    if (*(int64_t *)(self + 0x28) != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x28));
        *(uint32_t *)(self + 0x38) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x38));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x28));
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&IMovementQueryPathingState_vftable);
    IMovementInterface_dtor(self + 0x20);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&IMovementSetGoal_vftable);
    IMovementInterface_dtor(self + 0x18);
    MovementArbiter_dtor((uint8_t *)self);
    return;
}
}   // namespace ns_MovementPathManagerArbiter_dtor

// @f4 0x1424ff180
namespace ns_MovementPathManagerArbiter_GetPipelineStage {
extern char IMovementPathManagerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementPathManagerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementPathManagerArbiter_GetPipelineStage() const
{
    return &IMovementPathManagerAgent_StageString;
}
}   // namespace ns_MovementPathManagerArbiter_GetPipelineStage

// @f4 0x1424ff190
namespace ns_MovementPathManagerArbiter_GetArbiterType {
extern int S4_MovementPathManagerArbiter;
extern unsigned char typeString_MovementPathManagerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerArbiter_QClassArbiterType_typeString();

void* MovementPathManagerArbiter_GetArbiterType()
{
    if ((S4_MovementPathManagerArbiter & 1) == 0)
    {
        S4_MovementPathManagerArbiter = S4_MovementPathManagerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerArbiter, "Path Manager Arbiter");
        atexit_atonexit(atexit_MovementPathManagerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPathManagerArbiter;
}
}   // namespace ns_MovementPathManagerArbiter_GetArbiterType

// @f4 0x1424ff1f0
namespace ns_MovementPathManagerArbiter_QClassArbiterType {
extern int S4_MovementPathManagerArbiter;
extern unsigned char typeString_MovementPathManagerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerArbiter_QClassArbiterType_typeString();

void* MovementPathManagerArbiter_QClassArbiterType()
{
    if ((S4_MovementPathManagerArbiter & 1) == 0)
    {
        S4_MovementPathManagerArbiter = S4_MovementPathManagerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerArbiter, "Path Manager Arbiter");
        atexit_atonexit(atexit_MovementPathManagerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPathManagerArbiter;
}
}   // namespace ns_MovementPathManagerArbiter_QClassArbiterType

// @f4 0x1424ff250
namespace ns_MovementPathManagerArbiter_GetArbiterSaveType {
class MovementPathManagerArbiter;

bool MovementPathManagerArbiter_GetArbiterSaveType(const MovementPathManagerArbiter*)
{
    return true;
}
}   // namespace ns_MovementPathManagerArbiter_GetArbiterSaveType

// @f4 0x1424ff260
namespace ns_MovementPathManagerArbiter_QClassArbiterSaveType {
// Always true (a trivial override).
bool MovementPathManagerArbiter_QClassArbiterSaveType()
{
    return true;
}
}   // namespace ns_MovementPathManagerArbiter_QClassArbiterSaveType

// @f4 0x1424ff270
namespace ns_MovementPathManagerArbiter_Activate {
class MovementPathManagerArbiter;

struct Source {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x70.
void MovementPathManagerArbiter_Activate(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x70) = (*reinterpret_cast<Source**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementPathManagerArbiter_Activate

// @f4 0x1424ff2a0
namespace ns_MovementPathManagerArbiter_RegisterWithController {
extern "C" void* IMovementSetGoal_TypeString;
extern "C" void* IMovementQueryPathingState_TypeString;

struct VTable {
    void* unk00;
    void (*func08)(void* self, void* key, void* out);
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" void MovementPathManagerArbiter_RegisterWithController(Object* self, void* obj)
{
    self->unk40 = obj;
    VTable* vtable = *reinterpret_cast<VTable**>(obj);
    vtable->func08(obj, &IMovementSetGoal_TypeString, &self->unk18);
    VTable* vtable2 = *reinterpret_cast<VTable**>(obj);
    vtable2->func08(obj, &IMovementQueryPathingState_TypeString, &self->unk20);
}
}   // namespace ns_MovementPathManagerArbiter_RegisterWithController

// @f4 0x1424ff2f0
namespace ns_MovementPathManagerArbiter_UnregisterWithController {
uint64_t BSReadWriteLock_LockForWrite(uint64_t);
uint64_t BSReadWriteLock_UnlockWrite(uint64_t);
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char IMovementSetGoal_TypeString[];
extern unsigned char IMovementQueryPathingState_TypeString[];

uint64_t MovementPathManagerArbiter_UnregisterWithController(uint64_t arg1)
{
    const uint64_t callResult1 = BSReadWriteLock_LockForWrite(arg1 + 0x68);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (value2 == 0) {
        if (arg1 + 0x68 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = BSReadWriteLock_UnlockWrite(arg1 + 0x68);
        return callResult2;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_2c*>(value2)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetGoal_TypeString));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_3d*>(value5)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryPathingState_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = 0;
    if (arg1 + 0x68 == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = BSReadWriteLock_UnlockWrite(arg1 + 0x68);
    return callResult4;
}
}   // namespace ns_MovementPathManagerArbiter_UnregisterWithController

// @f4 0x1424ff360
namespace ns_MovementPathManagerArbiter_UpdateSmallDelta {
void MovementPathManagerArbiter_Update();

void MovementPathManagerArbiter_UpdateSmallDelta(void)
{
    MovementPathManagerArbiter_Update();
    return;
}
}   // namespace ns_MovementPathManagerArbiter_UpdateSmallDelta

// @f4 0x1424ff370
namespace ns_MovementPathManagerArbiter_UpdateLargeDelta {
void MovementPathManagerArbiter_Update();

void MovementPathManagerArbiter_UpdateLargeDelta(void)
{
    MovementPathManagerArbiter_Update();
    return;
}
}   // namespace ns_MovementPathManagerArbiter_UpdateLargeDelta

// @f4 0x1424ff380
namespace ns_MovementPathManagerArbiter_AddAgent {
// 0x1424ff380

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lock;
    BSAutoWriteLock(BSReadWriteLock& l) : lock(&l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

struct Listener {
    virtual void v00();
    virtual void v08();
    virtual void OnState2(void* a, void* b);
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void OnStateOther();
};

struct Factory {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual Listener* Create(void* arg);
};

struct FactoryHolder {
    Factory* factory;
};

template <class T>
class ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        if (idx != 0xffffffffu) {
            T* slot = static_cast<T*>(data) + idx;
            if (slot) {
                *slot = item;
            }
        }
    }
};

struct Manager {
    virtual void v00();
    virtual void* GetArg();
    char pad08[0x20];
    ListenerArray<Listener*> listeners;
    char pad40[0x08];
    int32_t state;
    uint32_t pad4C;
    uint64_t field50;
    uint64_t field58;
    uint64_t pad60;
    BSReadWriteLock lock;
};

extern "C" bool MovementPathManagerArbiter_AddAgent(Manager* self, const FactoryHolder* holder) {
    BSAutoWriteLock guard(self->lock);
    Factory* factory = holder->factory;
    bool ok = false;
    if (factory) {
        Listener* item = factory->Create(self->GetArg());
        ok = (item != nullptr);
        if (ok) {
            self->listeners.Add(item);
            switch (self->state) {
            case 0:
            case 1:
            case 3:
                item->OnStateOther();
                break;
            case 2:
                item->OnState2(&self->field50, &self->field58);
                break;
            }
        }
    }
    return ok;
}
}   // namespace ns_MovementPathManagerArbiter_AddAgent

// @f4 0x1424ff490
namespace ns_MovementPathManagerArbiter_RemoveAgent {
struct BSReadWriteLock {
    volatile int32_t writerThread;
    volatile int32_t lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);  // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);  // unlock for write

struct BSWriteLocker {
    BSWriteLocker(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSWriteLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
    BSReadWriteLock* lock;
};

struct MovementPathAgentEntry;

struct MovementPathAgent {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual MovementPathAgentEntry* GetEntry(void* arbiterType);
};

struct MovementPathAgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    MovementPathAgentEntry*& operator[](uint32_t index) { return static_cast<MovementPathAgentEntry**>(data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - 1;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(MovementPathAgentEntry*));
        size -= count;
    }
};

class MovementPathManagerArbiter {
public:
    virtual void Unk00();
    virtual void* GetType();
    bool RemoveAgent(MovementPathAgent* const& agent) throw();

    char unk08[0x20];
    MovementPathAgentArray agents;
    char unk40[0x28];
    BSReadWriteLock lock;
};

// src: reasoned name (MovementPathManagerArbiter virtual slot 16; removes the agent's entry from the list)
bool MovementPathManagerArbiter::RemoveAgent(MovementPathAgent* const& agent) throw()
{
    BSWriteLocker locker(&lock);
    bool removed = false;
    MovementPathAgent* current = agent;
    if (current) {
        MovementPathAgentEntry* entry = current->GetEntry(GetType());
        removed = entry != 0;
        if (removed) {
            uint32_t index = static_cast<uint32_t>(-1);
            for (uint32_t i = 0; i < agents.size && index == static_cast<uint32_t>(-1); ++i) {
                if (agents[i] == entry)
                    index = i;
            }
            agents.RemoveFast(index, 1);
        }
    }
    return removed;
}
}   // namespace ns_MovementPathManagerArbiter_RemoveAgent

// @f4 0x1424ff580
namespace ns_MovementPathManagerArbiter_RemoveAllAgents {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);

struct Cls {
    uint8_t unk00[0x28];
    void* ptr28;
    uint8_t unk30[0x8];
    uint32_t field38;
    uint8_t unk3c[0x2c];
    uint8_t lock68[0x10];
};

extern "C" void MovementPathManagerArbiter_RemoveAllAgents(Cls* self)
{
    uint8_t* lock = self->lock68;
    BSReadWriteLock_LockForWrite(lock);
    if (self->ptr28 != nullptr) {
        self->field38 = 0;
    }
    if (lock != nullptr) {
        BSReadWriteLock_UnlockWrite(lock);
    }
}
}   // namespace ns_MovementPathManagerArbiter_RemoveAllAgents

// @f4 0x1424ff7d0
namespace ns_MovementPathManagerArbiter_SetRequestRestrictions {
// Pathing request: only the request's restriction word is read here.
class BSPathingRequest {
public:
    unsigned char reserved[0xd8];
    uint32_t restrictionFlags;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

// Agents are notified through virtual slot 4 of their interface.
class IMovementPathManagerAgent {
public:
    virtual void OnActivated() = 0;
    virtual void OnDeactivated() = 0;
    virtual void OnRequestChanged() = 0;
    virtual void OnPathUpdated() = 0;
    virtual void ApplyRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest) = 0;
};

class MovementPathManagerArbiter {
public:
    virtual void SetRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);

private:
    unsigned char basePadding[8];
    IMovementPathManagerAgent** pAgents;
    unsigned char arrayPadding[8];
    uint32_t agentCount;
};

// src: PC_PDB_2019 0x1424ff7d0
void MovementPathManagerArbiter::SetRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
{
    BSPathingRequest* pRequest = arspRequest.pPtr;
    bool restricted = ((pRequest->restrictionFlags >> 9) & 1u) != 0;
    if (restricted)
        return;

    for (uint32_t i = 0; i < agentCount; ++i) {
        IMovementPathManagerAgent* pAgent = pAgents[i];
        pAgent->ApplyRequestRestrictions(arspRequest);
    }
}
}   // namespace ns_MovementPathManagerArbiter_SetRequestRestrictions

// @f4 0x1424ffb30
namespace ns_MovementPathManagerArbiter_ForcePathFailure {
// Reasoned: the record that holds this part at 0x18.
struct MovementPathManagerArbiter_ForcePathFailure_Outer
{
    void MovementPathManagerArbiter_ClearPath(bool flag);
    uint8_t unk00[0x18];
};

struct MovementPathManagerArbiter_ForcePathFailure_Inner
{
    void MovementPathManagerArbiter_ForcePathFailure();
};

// Forwards to the record with the flag set.
void MovementPathManagerArbiter_ForcePathFailure_Inner::MovementPathManagerArbiter_ForcePathFailure()
{
    reinterpret_cast<MovementPathManagerArbiter_ForcePathFailure_Outer*>(reinterpret_cast<char*>(this) - 0x18)->MovementPathManagerArbiter_ClearPath(true);
}
}   // namespace ns_MovementPathManagerArbiter_ForcePathFailure

// @f4 0x1424ffcc0
namespace ns_MovementPathManagerArbiter_GetCurrentRequest {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (.?AVMovementPathManagerArbiter@@); fields from these functions
class MovementPathManagerArbiter {
public:
    virtual ~MovementPathManagerArbiter();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t pathState;      // 28 (0 done, 1-3 in progress)
    uint32_t unk2C;
    void* currentRequest;    // 30
    void* unk38;
    void* unk40;
    BSReadWriteLock lock;    // 48
};

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class ArbiterRequestObject {
public:
    virtual ~ArbiterRequestObject();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct ArbiterRequestPointer {
    ArbiterRequestObject* object;

    ArbiterRequestPointer& operator=(const ArbiterRequestPointer& other) throw()
    {
        ArbiterRequestObject* next = other.object;
        ArbiterRequestObject* old = object;
        if (next != old) {
            if (next) {
                _InterlockedIncrement(&next->refCount);
            }
            object = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

// src: RTTI (slot 1 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the arbiter's read
// lock, copies the current request into the output and reports whether there is one.
bool MovementPathManagerArbiter_GetCurrentRequest(MovementPathManagerArbiter* arbiter, ArbiterRequestPointer& request)
{
    BSAutoReadLock locker(&arbiter->lock);
    ArbiterRequestPointer& current = reinterpret_cast<ArbiterRequestPointer&>(arbiter->currentRequest);
    request = current;
    return current.object != 0;
}
}   // namespace ns_MovementPathManagerArbiter_GetCurrentRequest

// @f4 0x1424ffdb0
namespace ns_MovementPathManagerArbiter_DidRequestComplete {
class MovementPath;

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct MovementPathPointer
{
    MovementPath* path;
};

struct MovementPathManagerArbiter
{
    const void* const* vtable;  // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint32_t pathState;         // 28
    uint32_t unk2C;             // 2C
    MovementPath* currentPath;  // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    BSReadWriteLock lock;       // 48

    uint32_t DidRequestComplete(const MovementPathPointer& path);
};

// Maps the state of the current path to a result when the given path is the current one: states 0-2 give 0, state 3
// gives 1; anything else, or another path, gives 2.
uint32_t MovementPathManagerArbiter::DidRequestComplete(const MovementPathPointer& path)
{
    ReadLockScope scope = {&lock};
    scope.lock->BSReadWriteLock_LockForRead();
    uint32_t result = 2;
    if (currentPath == path.path)
    {
        switch (pathState)
        {
        case 0:
            result = 0;
            break;
        case 1:
            result = 0;
            break;
        case 2:
            result = 0;
            break;
        case 3:
            result = 1;
            break;
        }
    }
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace ns_MovementPathManagerArbiter_DidRequestComplete

// @f4 0x1424ffe30
namespace ns_MovementPathManagerArbiter_DidRequestFail {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout. A path request handle (the request pointer first).
struct PathRequestHandle {
    void* request;
};

// src: RTTI (.?AVMovementPathManagerArbiter@@); fields from these functions
class MovementPathManagerArbiter {
public:
    virtual ~MovementPathManagerArbiter();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t pathState;      // 28 (0 done, 1-3 in progress)
    uint32_t unk2C;
    void* currentRequest;    // 30
    void* unk38;
    void* unk40;
    BSReadWriteLock lock;    // 48
};

// src: RTTI (slot 4 of MovementPathManagerArbiter's vtable) and a reasoned name. For the request the arbiter is
// working on: 1 when its path is done, 0 while it is being built; 2 for any other request.
uint32_t GetPathStatus(MovementPathManagerArbiter* arbiter, const PathRequestHandle& handle)
{
    BSAutoReadLock locker(&arbiter->lock);
    uint32_t status = 2;
    if (arbiter->currentRequest == handle.request) {
        switch (arbiter->pathState) {
        case 0:
            status = 1;
            break;
        case 1:
        case 2:
        case 3:
            status = 0;
            break;
        }
    }
    return status;
}
}   // namespace ns_MovementPathManagerArbiter_DidRequestFail

// @f4 0x1424ffeb0
namespace ns_MovementPathManagerArbiter_IsRequestProcessing {
class BSPathingRequest;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiThreadID;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
};

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT {
        REQUEST_QUERY_RESULT_NONE = 0,
        REQUEST_QUERY_RESULT_PROCESSING = 1,
        REQUEST_QUERY_RESULT_COMPLETED = 2
    };
};

class MovementPathManagerArbiter {
public:
    enum PATH_MANAGER_STATE {
        STATE_NONE = 0,
        STATE_QUEUED = 1,
        STATE_PROCESSING = 2,
        STATE_COMPLETED = 3
    };

    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestProcessing(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const;

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    PATH_MANAGER_STATE eState;
    uint32_t unk2C;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk38;
    uint64_t unk40;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1424ffeb0
IMovementQueryPathingState::REQUEST_QUERY_RESULT MovementPathManagerArbiter::IsRequestProcessing(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(Lock);
    IMovementQueryPathingState::REQUEST_QUERY_RESULT eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
    if (spRequest.pPtr == aspRequest.pPtr) {
        switch (eState) {
        case STATE_NONE:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
            break;
        case STATE_QUEUED:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_PROCESSING;
            break;
        case STATE_PROCESSING:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_PROCESSING;
            break;
        case STATE_COMPLETED:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
            break;
        }
    }
    return eResult;
}
}   // namespace ns_MovementPathManagerArbiter_IsRequestProcessing

// @f4 0x1424fff30
namespace ns_MovementPathManagerArbiter_IsRequestBuilding {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the read side of a lock until Leave.
struct ReadLockScope {
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Object {
    uint8_t unk00[0x28];
    uint32_t state;
    uint8_t unk2C[0x4];
    void* key;
    uint8_t unk38[0x10];
    BSSpinLock lock;
};

// Whether the object holds this key in state 1, checked under its lock.
uint32_t MovementPathManagerArbiter_IsRequestBuilding(Object* object, void* const* key)
{
    ReadLockScope scope;
    scope.Enter(object->lock);
    uint32_t result = 0;
    if (object->key == *key && object->state == 1)
        result = 1;
    scope.Leave();
    return result;
}
}   // namespace ns_MovementPathManagerArbiter_IsRequestBuilding

// @f4 0x1424fffa0
namespace ns_MovementPathManagerArbiter_GetCurrentPathingState {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int MovementPathManagerArbiter_GetCurrentPathingState(const Record* record)
{
    return record->unk28;
}
}   // namespace ns_MovementPathManagerArbiter_GetCurrentPathingState

// @f4 0x1424fffb0
namespace ns_MovementPathManagerArbiter_GetRequestState {
class MovementPathManagerArbiter;

// src: RTTI (slot 8 of MovementPathManagerArbiter's vtable); the function's name is not known. Returns the 32-bit value
// at +0x28 when the key it is given matches the pointer at +0x30, otherwise -1.
int MovementPathManagerArbiter_GetRequestState(MovementPathManagerArbiter* object, void** key)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x30) == *key) {
        return *reinterpret_cast<int*>(bytes + 0x28);
    }
    return -1;
}
}   // namespace ns_MovementPathManagerArbiter_GetRequestState

// @f4 0x1424fffd0
namespace ns_MovementPathManagerArbiter_SaveGame {
class MovementPathManagerArbiter;

struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void WriteFirst(void* value);
    virtual void WriteSecond(void* value);
};

// src: RTTI (slot 13 of MovementPathManagerArbiter's vtable); the function's name is not known. Writes the 32-bit value
// at +0x48 and the members at +0x50 and +0x58 to the stream.
void MovementPathManagerArbiter_SaveGame(MovementPathManagerArbiter* object, Stream* stream)
{
    char* bytes = reinterpret_cast<char*>(object);
    stream->WriteUInt32(*reinterpret_cast<uint32_t*>(bytes + 0x48));
    stream->WriteFirst(bytes + 0x50);
    stream->WriteSecond(bytes + 0x58);
}
}   // namespace ns_MovementPathManagerArbiter_SaveGame

// @f4 0x142500020
namespace ns_MovementPathManagerArbiter_LoadGame {
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf12();
    virtual void vf11();

    virtual void vf13(void*);
    virtual void vf14(void*);
};

struct Object4
{
    int m0;
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48;
    uint8_t pad4c[0x4];
    void* m50;
    void* m58;
    Object4* m60;
};

struct Object3
{
    volatile int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x1c];
    unsigned char m28;
    uint8_t pad29[0x7];
    volatile int m30;
    volatile int m34;
};

struct Object3q
{
    uint8_t pad0[0x30];
    volatile uint64_t m30;
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSPathManager_QInstance_local_static_guard;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSPathManager_QInstance_instance[];
extern unsigned char atexit_BSPathManager_QInstance_instance[];
void* BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
bool BSPathingSolution_IsValid(void*);
void* BSPathManager_ctor(void*);
extern "C" bool BSPathManager_BuildPath(void*, void*, void*, bool);
void* MovementPathManagerArbiter_ClearPath(void*, unsigned char);
extern "C" int __cdecl atexit(void (__cdecl*)(void));

void MovementPathManagerArbiter_LoadGame(Object2* apArg1, Object* apArg2)
{
    int state;
    apArg2->vf4(&state);
    (&apArg1->m48)[0] = state;
    apArg2->vf13(&apArg1->m50);
    apArg2->vf14(&apArg1->m58);

    if (apArg1->m58 != 0)
    {
        if (BSPathingSolution_IsValid((&apArg1->m58)[0]) == 0)
        {
            MovementPathManagerArbiter_ClearPath(apArg1, 1);
        }
    }

    if ((&apArg1->m48)[0] == 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        Object3* pNew = (Object3*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x38, 0, 0);

        Object3* value10;
        if (pNew != 0)
        {
            (&pNew->m0)[0] = 0;
            (&pNew->m8)[0] = 0x80000000;
            BSTArrayBase_ctor(&pNew->m28);
            (&pNew->m30)[0] = 0;
            (&pNew->m34)[0] = 0;
            (void)((Object3q*)pNew)->m30;
            value10 = pNew;
        }
        else
        {
            value10 = 0;
        }

        Object4* pOld = (&apArg1->m60)[0];
        if ((void*)value10 != (void*)pOld)
        {
            if (value10 != 0)
            {
                _InterlockedIncrement((long*)&value10->m0);
            }
            (&apArg1->m60)[0] = (Object4*)value10;
            if (pOld != 0)
            {
                if (_InterlockedDecrement((long*)&pOld->m0) == 0)
                {
                    BSActorPathingMessageQueue_scalar_deleting_dtor(pOld, 1);
                }
            }
        }

        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
            BSPathManager_ctor(BSPathManager_QInstance_instance);
            atexit((void (__cdecl*)(void))(void*)atexit_BSPathManager_QInstance_instance);
        }

        if (BSPathManager_BuildPath(BSPathManager_QInstance_instance, &apArg1->m50, &apArg1->m60, 1) == 0)
        {
            MovementPathManagerArbiter_ClearPath(apArg1, 1);
        }
    }
}
}   // namespace ns_MovementPathManagerArbiter_LoadGame

// @f4 0x142500190
namespace ns_MovementPathManagerArbiter_DidPathingFail {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 9 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 0.
bool MovementPathManagerArbiter_DidPathingFail(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 0;
}
}   // namespace ns_MovementPathManagerArbiter_DidPathingFail

// @f4 0x1425001e0
namespace ns_MovementPathManagerArbiter_IsPathingComplete {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 10 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 3.
bool MovementPathManagerArbiter_IsPathingComplete(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 3;
}
}   // namespace ns_MovementPathManagerArbiter_IsPathingComplete

// @f4 0x142500230
namespace ns_MovementPathManagerArbiter_IsPathing {
// src: PC_PDB_2019 0x142500230
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// src: reasoned
struct AutoReadLock {
    BSReadWriteLock* pLock;
    AutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~AutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x142500230 (sub-object view starting at the arbiter's secondary base)
struct ArbiterView {
    uint8_t pad00[0x28];          // src: reasoned
    uint32_t eState;              // src: PC_PDB_2019 0x142500230
    uint32_t pad2c;               // src: reasoned
    void* spRequest;              // src: PC_PDB_2019 0x142500230
    uint8_t pad38[0x10];          // src: reasoned
    BSReadWriteLock Lock;         // src: PC_PDB_2019 0x142500230
    bool MovementPathManagerArbiter_IsPathing() const;
};

// src: PC_PDB_2019 0x142500230 (MovementPathManagerArbiter::IsPathing)
bool ArbiterView::MovementPathManagerArbiter_IsPathing() const {
    AutoReadLock guard(const_cast<BSReadWriteLock*>(&Lock));
    bool result;
    if (spRequest && (eState - 1) <= 1) {
        result = true;
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_MovementPathManagerArbiter_IsPathing

// @f4 0x142500290
namespace ns_MovementPathManagerArbiter_IsPathValid {
// Acquires the spin lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);

// Releases one level of the spin lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// The arbiter state the query reads.  src: RTTI (MovementPathManagerArbiter)
struct MovementPathManagerArbiter
{
    uint8_t pad000[0x28];   // 0x000
    uint32_t mode;          // 0x028
    uint8_t pad02c[0x04];   // 0x02c
    void* owner;            // 0x030
    uint8_t pad038[0x10];   // 0x038
    BSSpinLock lock;        // 0x048
};

// The lock scope, released at the end of the query.  src: reasoned name
struct Guard
{
    BSSpinLock* lock;   // 0x00
};

// Reports whether the arbiter has an owner in the ready mode.  src: RTTI
// (MovementPathManagerArbiter, virtual function slot 12)
bool MovementPathManagerArbiter_IsPathValid(MovementPathManagerArbiter* self)
{
    Guard guard;
    guard.lock = &self->lock;
    BSReadWriteLock_LockForRead(guard.lock);

    bool result = self->owner != NULL && self->mode == 2;

    if (guard.lock != NULL)
        BSReadWriteLock_UnlockRead(guard.lock);
    return result;
}
}   // namespace ns_MovementPathManagerArbiter_IsPathValid

// @f4 0x1425002e0
namespace ns_MovementPathManagerArbiter_IsWaitingOnPath {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 13 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 1.
bool MovementPathManagerArbiter_IsWaitingOnPath(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 1;
}
}   // namespace ns_MovementPathManagerArbiter_IsWaitingOnPath

// @f4 0x142500400
namespace ns_MovementPathManagerArbiter_UpdateBuildingPath {
extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void* buffer, void* ptr, int zero);
void MemoryManager_UpdateInitState(void* buffer, void* fence);
void BSPathingSolution_dtor(void* solution);
void BSActorPathingMessage_ctor_BSPathManager(void* message);
bool BSActorPathingMessageQueue_TryPop(void* queue, void* message);
void MovementPathManagerArbiter_SetCurrentPath(void* self, void* solution);
void MovementPathManagerArbiter_ClearPath(void* self, char flag);
}

// BSPathingRequest  // src: PDB 1.10.155
struct BSPathingRequest
{
    virtual void dtr_BSPathingRequest(int flags) {} // +0x00 scalar deleting destructor
    volatile long refCount;                         // +0x08
    char pad[0xae];                                 // +0x0c
    unsigned char uiFlags;                          // +0xba
};

// BSPathingSolution  // src: PDB 1.10.155
struct BSPathingSolution
{
    volatile long refCount;        // +0x00
    char pad0[0x7c];               // +0x04
    unsigned int virtualNodeCount; // +0x80
    char pad1[0x28];               // +0x84
    unsigned char bIncompletePath; // +0xac
};

// BSActorPathingMessage  // src: PDB 1.10.155
struct BSActorPathingMessage
{
    int msgType;                       // +0x00
    char pad[4];                       // +0x04
    BSPathingRequest* spRequest;       // +0x08
    BSPathingSolution* spSolution;     // +0x10
};

// MovementPathManagerArbiter  // src: PDB 1.10.155
struct MovementPathManagerArbiter
{
    char pad0[0x50];
    BSPathingRequest* spRequest;       // +0x50
    void* spPath;                      // +0x58
    void* spMessageQueue;              // +0x60
};

// MovementPathManagerArbiter::UpdateBuildingPath  // src: PDB 1.10.155
extern "C" void MovementPathManagerArbiter_UpdateBuildingPath(MovementPathManagerArbiter* self, void* formal)
{
    BSActorPathingMessage message;
    BSActorPathingMessage_ctor_BSPathManager(&message);
    if (BSActorPathingMessageQueue_TryPop(self->spMessageQueue, &message))
    {
        if (message.msgType == 0)
        {
            MovementPathManagerArbiter_SetCurrentPath(self, &message.spSolution);
        }
        else if ((self->spRequest->uiFlags & 1) != 0
                 && message.spSolution->bIncompletePath != 0
                 && message.spSolution->virtualNodeCount >= 2)
        {
            MovementPathManagerArbiter_SetCurrentPath(self, &message.spSolution);
        }
        else
        {
            MovementPathManagerArbiter_ClearPath(self, 1);
        }
    }

    BSPathingSolution* solution = message.spSolution;
    if (solution != nullptr && _InterlockedDecrement(&solution->refCount) == 0)
    {
        BSPathingSolution_dtor(solution);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, solution, 0);
    }

    BSPathingRequest* request = message.spRequest;
    if (request != nullptr && _InterlockedDecrement(&request->refCount) == 0)
    {
        request->dtr_BSPathingRequest(1);
    }
}
}   // namespace ns_MovementPathManagerArbiter_UpdateBuildingPath

// @f4 0x1425004f0
namespace ns_MovementPathManagerArbiter_UpdateProcessingPath {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3(__int64, __int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1(__int64, float, int);
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS[];
void BSTArrayBase_ctor(__int64);
__int64 BSTArrayBase_InitialReserve(__int64, __int64, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
__int64 BSPathingLocation_ctor(__int64);
void BSPathingLocation_dtor(__int64);
__int64 MovementPathManagerArbiter_ProcessAgentResult(__int64, int, __int64);

struct U_lframe { __int64 q[6]; U_lframe() {} }; void MovementPathManagerArbiter_UpdateProcessingPath(__int64 a0, __int64 a1)
{
    U_lframe lframe;
    unsigned int v1011; int v_pre108;
    __int64 v1012; int v_pre102;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1029;
    unsigned int v1030;
    unsigned __int64 v1031;
    unsigned int v1032;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    unsigned int v1066;
    unsigned int v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    int v_lh0;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1112;
    unsigned int v1113;
    __int64 v1114;
    unsigned int v1115;
    __int64 v1116;
    __int64 v1121;
    unsigned int v1130;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    float v1135;
    __int64 v1136;
    __int64 v1137;
    unsigned int v1138;
    __int64 v1152;
    unsigned int v1155;
    __int64 v1156;
    __int64 v1157;
    __int64 v1158;
    __int64 v1172;
    __int64 v1186;
    unsigned char t22;
    unsigned char t30;
    v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
    v1012 = (unsigned int)((unsigned int)0);
    v1013 = (__int64)((__int64)(a0));
    v1014 = (__int64)((__int64)&lframe + (__int64)40);
    v1015 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1012);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1012);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1012));
    v_pre102 = *(int*)((char*)((__int64)(a0)) + 56); v_pre108 = *(int*)((char*)((__int64)(a0)) + 56); BSTArrayBase_ctor((__int64)(v1014));
    v1029 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1030 = (unsigned int)(((unsigned int)(v_pre102)));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    v1031 = (__int64)((__int64)&lframe + (__int64)16);
    v1032 = (unsigned int)((unsigned int)(v1012) + (unsigned int)64);
    v1033 = (__int64)((__int64)&lframe);
    v1034 = (__int64)((__int64)&lframe + (__int64)40);
    v1035 = (unsigned int)((((unsigned int)(v_pre108)) > v1011) ? v1011 : v1030);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1012));
    v1040 = (__int64)BSTArrayBase_InitialReserve((__int64)(v1034), (__int64)(v1033), (int)((int)(v1035)), (int)((int)(v1032)));
    v1049 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1049);
    if ((unsigned char)(v1040) != (unsigned char)0) {
        if (v1011 != (unsigned int)0) {
            v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1051 = (unsigned int)(v1011);
            v1052 = (__int64)(v1050);
            do {
                v1040 = (__int64)((v1052 + (__int64)50) + (__int64)(-50));
                if (v1040 != (__int64)0) {
                    v1053 = (__int64)((v1052 + (__int64)50) + (__int64)(-42));
                    *(int*)((char*)(v1040)) = (int)((unsigned int)(v1012));
                    v1040 = (__int64)BSPathingLocation_ctor((__int64)(v1053));
                    *(int*)((char*)((v1052 + (__int64)50)) + 6) = (int)((unsigned int)(v1012));
                    std::atomic_signal_fence(std::memory_order_seq_cst); *(unsigned char*)((char*)((v1052 + (__int64)50))) |= (unsigned char)2;
                }
                v1052 = (__int64)(v1052 + (__int64)64);
                v1051 = (__int64)(v1051 - (__int64)1);
            } while (v1051 != (__int64)0);
            *(int*)((char*)((__int64)&lframe) + 40) = (int)(v1011);
        }
    }
    v1066 = (unsigned int)((unsigned int)(v1012));
    v1067 = (unsigned int)((unsigned int)(v1012));
    if ((unsigned int)*(int*)((char*)(v1013) + 56) > (unsigned int)(v1012)) {
        do {
            v1068 = (__int64)(*(__int64*)((char*)(v1013) + 40));
            v1069 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1070 = (unsigned int)(v1067);
            v1071 = (__int64)(*(__int64*)((char*)(v1068) + (v1070)*8));
            v1072 = (__int64)(v1070 << (unsigned char)6);
            v1073 = (__int64)(v1015);
            v1074 = (__int64)(*(__int64*)((char*)(v1071)));
            v1075 = (__int64)(v1069 + v1072);
            v1076 = (__int64)(v1071);
            ((vc0*)(v1076))->s3((__int64)(v1073), (__int64)(v1075));
            v1090 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1091 = (__int64)((__int64)&v_lh0);
            v1092 = (unsigned int)(*(int*)((char*)(v1072) + v1090));
            v1093 = (__int64)(v1071);
            v_lh0 = (int)(v1092);
            v1094 = (__int64)(*(__int64*)((char*)(v1013) + 120));
            v1095 = (__int64)(*(__int64*)((char*)(v1094)));
            ((vc1*)(v1094))->s1((__int64)(v1093), (__int64)(v1091));
            v1066 = (unsigned int)((v_lh0 > (int)(v1066)) ? (unsigned int)(v_lh0) : v1066);
            v1067 = (unsigned int)(v1067 + (unsigned int)1);
        } while (v1067 < (unsigned int)*(int*)((char*)(v1013) + 56));
    }
    v1109 = (__int64)(*(__int64*)((char*)(v1013) + 80));
    if (v1109 != (__int64)0) {
        v1112 = (unsigned int)(*(int*)((char*)(v1109) + 216));
        v1113 = (unsigned int)(v1112 >> (unsigned char)11);
        t22 = (unsigned char)((unsigned char)(v1113) & (unsigned char)1);
        if (t22 != (unsigned char)0) goto LocalL;
    }
    v1114 = (__int64)((__int64)&v_lh0);
    v1115 = (unsigned int)(v1066);
    v1116 = (__int64)(v1013);
    *(unsigned char*)&v_lh0 = (unsigned char)((unsigned char)(v1012));
    v1121 = (__int64)MovementPathManagerArbiter_ProcessAgentResult((__int64)(v1116), (int)((int)(v1115)), (__int64)(v1114));
    if ((unsigned char)(v_lh0) != (unsigned char)(v1012)) {
        v1130 = (unsigned int)((unsigned int)(v1012));
        if ((unsigned int)*(int*)((char*)(v1013) + 56) > v1130) {
            do {
                v1131 = (unsigned int)(v1130);
                v1132 = (__int64)(v1131 << (unsigned char)6);
                v1133 = (__int64)(v1132 + (__int64)*(__int64*)((char*)((__int64)&lframe) + 24));
                if ((int)*(int*)((char*)(v1133)) == (int)4) {
                    t30 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1133) + 50) & (unsigned char)2);
                    if (t30 <= (unsigned char)0) {
                        v1134 = (__int64)((__int64)(*(__int64*)BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS));
                        v1135 = (float)(*(float*)((char*)(v1133) + 56));
                        v1136 = (__int64)(v1133 + (__int64)8);
                        v1137 = (__int64)(*(__int64*)((char*)(v1134)));
                        v1138 = (unsigned int)((unsigned int)0);
                        ((vc2*)(v1134))->s1((__int64)(v1136), (float)(v1135), (int)((int)(v1138)));
                    }
                }
                v1130 = (unsigned int)(v1130 + (unsigned int)1);
            } while (v1130 < (unsigned int)*(int*)((char*)(v1013) + 56));
        }
    }
    LocalL:;
    v1152 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1152 != (__int64)0) {
        v1155 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
        if (v1155 != (unsigned int)0) {
            v1156 = (__int64)(v1152 + (__int64)8);
            v1157 = (unsigned int)(v1155);
            do {
                v1158 = (__int64)(v1156);
                BSPathingLocation_dtor((__int64)(v1158));
                v1156 = (__int64)(v1156 + (__int64)64);
                v1157 = (__int64)(v1157 - (__int64)1);
            } while (v1157 != (__int64)0);
        }
        v1172 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1172));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1012));
    }
    v1186 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1186));
    return;
}
}   // namespace ns_MovementPathManagerArbiter_UpdateProcessingPath

// @f4 0x1425008f0
namespace ns_MovementPathManagerArbiter_ProcessAgentResult {
extern char IMovementSetPathFollowing_TypeString;
extern char IMovementPlannerSetArbitration_TypeString;

class Movie
{
public:
    virtual void v00();
    virtual int Advance(int mode);          // 0x08
    virtual void v02();
    virtual void v03();
    virtual void Release();                 // 0x20
};

class Registry
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual Movie* Find(const void* key);    // 0x18
};

struct Target
{
    char pad000[0xd8];
    uint32_t flags;                         // 0xd8

    bool IsBlocked() const { return (flags >> 8) & 1; }
};

class Loader
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual bool Load(Target** target);  // 0xc8
};

class Listener
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Notify(Target** target);  // 0x10
};

struct Handle
{
    void* ptr;
};

void BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(Handle* handle, void* value);
void* BSPathManager_QInstance();
bool BSPathManager_BuildPath(void* manager, Target** target, Handle* out, bool flag);

class Menu
{
public:
    void MovementPathManagerArbiter_ProcessAgentResult(int state, bool* handled);
    void MovementPathManagerArbiter_ClearPath(bool flag);

    void* vtable;                           // 0x00
    char pad08[0x10 - 0x08];
    Loader* loader;               // 0x10
    Listener listener;            // 0x18
    char pad20[0x40 - 0x20];
    Registry* registry;           // 0x40
    uint32_t status;                        // 0x48
    char pad4c[0x50 - 0x4c];
    Target* target;               // 0x50
    Handle pending;               // 0x58
    Handle result;                // 0x60
};


void Menu::MovementPathManagerArbiter_ProcessAgentResult(int state, bool* handled)
{
    *handled = false;
    switch (state)
    {
    case 0:
        return;
    case 1:
    {
        Movie* movie = registry->Find(&IMovementSetPathFollowing_TypeString);
        if (movie)
            movie->Advance(1);
        break;
    }
    case 2:
    {
        Movie* movie = registry->Find(&IMovementPlannerSetArbitration_TypeString);
        if (movie)
            movie->Release();
        break;
    }
    case 3:
    {
        int progress = 0;
        Movie* movie = registry->Find(&IMovementSetPathFollowing_TypeString);
        if (movie)
            progress = movie->Advance(1);
        if (target->IsBlocked() || progress == 1 || status == 1)
        {
            if (target->IsBlocked() && progress == 0)
                MovementPathManagerArbiter_ProcessAgentResult(4, handled);
        }
        else
        {
        bool loaded = loader->Load(&target);
        listener.Notify(&target);
        BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(&pending, 0);
        if (loaded && BSPathManager_BuildPath(BSPathManager_QInstance(), &target, &result, true))
            status = 1;
        else
            MovementPathManagerArbiter_ClearPath(true);
        }
        break;
    }
    case 4:
    {
        Movie* movie = registry->Find(&IMovementSetPathFollowing_TypeString);
        if (movie && movie->Advance(0) == 2)
        {
            MovementPathManagerArbiter_ClearPath(true);
            *handled = true;
        }
        break;
    }
    }
}
}   // namespace ns_MovementPathManagerArbiter_ProcessAgentResult

// @f4 0x142500ac0
namespace ns_MovementPathManagerArbiter_SetStaticPathState {
struct Object;
class Type1_40;
class Result3;
struct Local8;
class Type4_0;
class Result0;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result0* V3(void*);
};

class Result3
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Local8
{
	Type4_0* p0;
};

class Type4_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Result0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(void*);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char IMovementMessageInterface_TypeString[];
void MemoryManager_UpdateInitState(void*, void*);
Result3* MovementMessageSetStaticPath_ctor_bool(unsigned __int64, unsigned int);

void MovementPathManagerArbiter_SetStaticPathState(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	Type1_40* v0 = (Type1_40*)apThis->p40;
	if (v0)
	{
	Result0* r0 = v0->V3(IMovementMessageInterface_TypeString);
	if (r0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
	Result3* v1;
	if (r2)
	{
	Result3* r3 = MovementMessageSetStaticPath_ctor_bool(r2, (unsigned char)((unsigned char)auiArg1));
	if (r3)
	{
	_InterlockedIncrement(&r3->u8);
	}
	v1 = (Result3*)r3;
	}
	else
	{
	v1 = 0;
	}
	kLocal8.p0 = (Type4_0*)v1;
	if (v1)
	{
	_InterlockedIncrement(&v1->u8);
	}
	r0->V2(&kLocal8);
	Type4_0* v2 = (Type4_0*)kLocal8.p0;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	}
	}
}
}   // namespace ns_MovementPathManagerArbiter_SetStaticPathState

// @f4 0x142501060
namespace ns_MovementPathManagerNullTracker_TrackAgentData {
class MovementPathManagerNullTracker;

void MovementPathManagerNullTracker_TrackAgentData(MovementPathManagerNullTracker*)
{
}
}   // namespace ns_MovementPathManagerNullTracker_TrackAgentData

// @f4 0x142501070
namespace ns_MovementPathManagerNullTracker_TrackPathingRequest {
class MovementPathManagerNullTracker;

void MovementPathManagerNullTracker_TrackPathingRequest(MovementPathManagerNullTracker*)
{
}
}   // namespace ns_MovementPathManagerNullTracker_TrackPathingRequest

// @f4 0x142501080
namespace ns_MovementPathManagerNullTracker_TrackPathingRequestResult {
class MovementPathManagerNullTracker;

void MovementPathManagerNullTracker_TrackPathingRequestResult(MovementPathManagerNullTracker*)
{
}
}   // namespace ns_MovementPathManagerNullTracker_TrackPathingRequestResult

// @f4 0x142501090
namespace ns_IStaticAvoidNodeManager_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;
extern void* IStaticAvoidNodeManager_vftable[];

void IStaticAvoidNodeManager_dtor(Object* apThis)
{
	apThis->pVtable = IStaticAvoidNodeManager_vftable;
	BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_IStaticAvoidNodeManager_dtor

// @f4 0x1425010b0
namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageNewPath {
extern "C" void* BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageNewPath(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageNewPath

// @f4 0x1425010d0
namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathCleared {
extern "C" void* BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathCleared(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathCleared

// @f4 0x1425010f0
namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathComplete {
extern "C" void* BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathComplete(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathComplete

// @f4 0x142501110
namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathFailed {
extern "C" void* BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathFailed(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessagePathFailed

// @f4 0x142501130
namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageSetStaticPath {
struct Counted {
    void* vtable;
    volatile long refCount;
};

// Copies a reference-counted pointer into the target and takes one more reference on the pointee; returns the target.
Counted** BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageSetStaticPath(Counted** target, Counted* const* source)
{
    *target = *source;
    if (*source) {
        _InterlockedIncrement(&(*source)->refCount);
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageSetStaticPath

// @f4 0x142501150
namespace ns_BSTArray_ConstructItems_IMovementPathManagerAgent {
// Copies the value into `count` consecutive pointer slots of the storage, beginning at slot `start`.
void BSTArray_ConstructItems_IMovementPathManagerAgent(void*** storage, uint32_t start, uint32_t count, void* const* value)
{
    void** slot = *storage + start;
    if (count) {
        size_t left = count;
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace ns_BSTArray_ConstructItems_IMovementPathManagerAgent

// @f4 0x142501180
namespace ns_Find_IMovementPathManagerAgent_ArrayEqualFunctor {
// An array of pointer-sized items: BSTArray<T*> layout (data +0, capacity +8, size +0x10).
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    int Find_IMovementPathManagerAgent(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::Find_IMovementPathManagerAgent(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (static_cast<void**>(data)[i] == item)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_IMovementPathManagerAgent_ArrayEqualFunctor

// @f4 0x1425011d0
namespace ns_Find_IMovementPathManagerAgent_BSTArray {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementPathManagerAgentPtrArray& array, IMovementPathManagerAgent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementPathManagerAgent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IMovementPathManagerAgent_BSTArray

// @f4 0x142501240
namespace ns_BSPathingStreamRead_ReadEnum_MovementPathManagerArbiter {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementPathManagerArbiter(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementPathManagerArbiter

// @f4 0x142501270
namespace ns_AutoRegisterCreator_ctor_MovementPathManagerArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPathManagerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPathManagerArbiter

// @f4 0x1425012c0
namespace ns_AutoRegisterFactory_ctor_MovementPathManagerArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPathManagerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPathManagerArbiter

// @f4 0x142501310
namespace ns_AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_ctor {
struct MovementCreator
{
    const void* const* vtable;
};

struct FixedString
{
    const char* text;
};

struct CreatorTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
};

struct CreatorManager
{
    const void* vtable;
    CreatorTable table;
};

extern const void* const AutoRegisterFactory_vftable_MovementPathManagerArbiter[];
extern const void* const AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_vftable[];

CreatorManager* BSTSingletonImplicit_QInstance_MovementArbiter();
void BSTScatterTableBase_SetAtImpl_MovementArbiter(CreatorTable* table, const FixedString& name, MovementCreator* const& creator);
void MovementArbiter_RegisterSaveType(uint8_t category, const FixedString& name);

MovementCreator* AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_ctor(MovementCreator* creator, const FixedString& name, uint8_t category)
{
    MovementCreator* const entry = creator;
    creator->vtable = AutoRegisterFactory_vftable_MovementPathManagerArbiter;
    BSTScatterTableBase_SetAtImpl_MovementArbiter(&BSTSingletonImplicit_QInstance_MovementArbiter()->table, name, entry);

    creator->vtable = AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_vftable;
    MovementArbiter_RegisterSaveType(category, name);
    return creator;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_ctor

// @f4 0x142501380
namespace ns_BSScrapArray_MovementPathManagerAgentReturnData_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_MovementPathManagerAgentReturnData(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_MovementPathManagerAgentReturnData_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_MovementPathManagerAgentReturnData(object, count, flags);
    return object;
}
}   // namespace ns_BSScrapArray_MovementPathManagerAgentReturnData_ctor

// @f4 0x1425013d0
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_ctor

// @f4 0x1425013f0
namespace ns_BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_MovementPathManagerAgentReturnData(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_MovementPathManagerAgentReturnData(object, count, flags);
    return object;
}
}   // namespace ns_BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_ctor

// @f4 0x142501550
namespace ns_MovementMessageNewPath_ctor {
extern "C" void MovementMessagePathEvent_ctor(void* self);
extern "C" void* MovementMessageNewPath_vftable;

struct RefCounted {
    volatile long refCount;
};

struct MovementMessageNewPath {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern "C" MovementMessageNewPath* MovementMessageNewPath_ctor(MovementMessageNewPath* self, void* a2, RefCounted** src)
{
    MovementMessagePathEvent_ctor(self);
    self->vtable = &MovementMessageNewPath_vftable;
    self->ref = *src;
    RefCounted* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    return self;
}
}   // namespace ns_MovementMessageNewPath_ctor

// @f4 0x142501590
namespace ns_MovementMessageUpdateRequestImmediate_ctor {
extern "C" void MovementMessagePathEvent_ctor(void* self);
extern "C" void* MovementMessageNewPath_vftable;
extern "C" void* MovementMessageUpdateRequestImmediate_vftable;

struct MovementMessageNewPath {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    volatile long* ref18;
};

extern "C" MovementMessageNewPath* MovementMessageUpdateRequestImmediate_ctor(MovementMessageNewPath* self, void* a2, void** a3)
{
    MovementMessagePathEvent_ctor(self);
    self->vtable = &MovementMessageNewPath_vftable;
    long* p = static_cast<long*>(*a3);
    self->ref18 = p;
    long* q = static_cast<long*>(*a3);
    if (q != nullptr) {
        _InterlockedIncrement(q);
    }
    self->vtable = &MovementMessageUpdateRequestImmediate_vftable;
    return self;
}
}   // namespace ns_MovementMessageUpdateRequestImmediate_ctor

// @f4 0x1425015e0
namespace ns_MovementPathManagerAgentReturnData_ctor {
struct BSPathingLocation
{
    BSPathingLocation();
    void SetFlag() { bFlag1 = 1; }
    unsigned long long unk00;
    char unk08[0x22];
    unsigned char bFlag0 : 1;
    unsigned char bFlag1 : 1;
    unsigned char bFlagRest : 6;
    char unk2b[5];
};

struct MovementPathManagerAgentReturnData
{
    enum AGENT_RESULT { AR_0 = 0 };
    AGENT_RESULT eResult;
    BSPathingLocation FailureLocation;
    float fFailureRadius;
    MovementPathManagerAgentReturnData();
};

// src: PC_PDB_2019 0x1425015e0
MovementPathManagerAgentReturnData::MovementPathManagerAgentReturnData()
    : eResult(AR_0), FailureLocation(), fFailureRadius(0.0f)
{
    FailureLocation.SetFlag();
}
}   // namespace ns_MovementPathManagerAgentReturnData_ctor

// @f4 0x142501660
namespace ns_BSScrapArray_MovementPathManagerAgentReturnData_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct Elem {
    uint8_t pad0[0x8];
    void* name;
    uint8_t tail[0x30];
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSScrapArray_MovementPathManagerAgentReturnData_dtor

// @f4 0x1425016c0
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_dtor

// @f4 0x142501700
namespace ns_BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct Elem {
    uint8_t pad0[0x8];
    void* name;
    uint8_t tail[0x30];
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_dtor

// @f4 0x142501860
namespace ns_MovementMessageNewPath_dtor {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MovementMessagePathEvent_dtor(void* self);
extern "C" void* MovementMessageNewPath_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t unk08[0x10];
    RefCounted* unk18;
};

extern "C" void MovementMessageNewPath_dtor(Cls* self)
{
    RefCounted* rbx = self->unk18;
    self->vtable = &MovementMessageNewPath_vftable;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSPathingSolution_dtor(rbx);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    MovementMessagePathEvent_dtor(self);
}
}   // namespace ns_MovementMessageNewPath_dtor

// @f4 0x14250192c
namespace ns_MovementPathManagerAgent_vector_deleting_dtor {
struct MovementPathManagerAgentPrimaryBase {
    virtual ~MovementPathManagerAgentPrimaryBase();
    char pad[0x10];
};

struct MovementPathManagerAgentSecondaryBase {
    virtual ~MovementPathManagerAgentSecondaryBase();
};

class MovementPathManagerAgent : public MovementPathManagerAgentPrimaryBase, public MovementPathManagerAgentSecondaryBase {
public:
    // src: RTTI 0x14250192c
    virtual ~MovementPathManagerAgent();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPathManagerAgent>();
}   // namespace ns_MovementPathManagerAgent_vector_deleting_dtor

// @f4 0x142501938
namespace ns_MovementPathManagerArbiter_vector_deleting_dtor {
struct MovementPathManagerArbiterPrimaryBase {
    virtual ~MovementPathManagerArbiterPrimaryBase();
    char pad[0x10];
};

struct MovementPathManagerArbiterSecondaryBase {
    virtual ~MovementPathManagerArbiterSecondaryBase();
};

class MovementPathManagerArbiter : public MovementPathManagerArbiterPrimaryBase, public MovementPathManagerArbiterSecondaryBase {
public:
    // src: RTTI 0x142501938
    virtual ~MovementPathManagerArbiter();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPathManagerArbiter>();
}   // namespace ns_MovementPathManagerArbiter_vector_deleting_dtor

// @f4 0x142501944
namespace ns_MovementPathManagerArbiter_vector_deleting_dtor_2 {
struct MovementPathManagerArbiterPrimaryBase {
    virtual ~MovementPathManagerArbiterPrimaryBase();
    char pad[0x18];
};

struct MovementPathManagerArbiterSecondaryBase {
    virtual ~MovementPathManagerArbiterSecondaryBase();
};

class MovementPathManagerArbiter : public MovementPathManagerArbiterPrimaryBase, public MovementPathManagerArbiterSecondaryBase {
public:
    // src: RTTI 0x142501944
    virtual ~MovementPathManagerArbiter();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPathManagerArbiter>();
}   // namespace ns_MovementPathManagerArbiter_vector_deleting_dtor_2

// @f4 0x142501950
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerArbiter

// @f4 0x1425019a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerArbiter

// @f4 0x1425019f0
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPathManagerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPathManagerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPathManagerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPathManagerArbiter

// @f4 0x142501a40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPathManagerArbiter {
class MovementArbiter;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPathManagerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPathManagerArbiter

// @f4 0x142501a90
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_IMovementPathManagerAgent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_IMovementPathManagerAgent[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IMovementAgentDataTracker_scalar_deleting_dtor_IMovementPathManagerAgent(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_IMovementPathManagerAgent;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_IMovementPathManagerAgent

// @f4 0x142501ae0
namespace ns_IMovementPathManagerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPipelineStageInterface_dtor(void*, int);

void* IMovementPathManagerAgent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPipelineStageInterface_dtor(apArg1, apArg2);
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
}   // namespace ns_IMovementPathManagerAgent_scalar_deleting_dtor

// @f4 0x142501b40
namespace ns_IMovementPathManagerDataTracker_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_IMovementPathManagerAgent[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IMovementPathManagerDataTracker_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_IMovementPathManagerAgent;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IMovementPathManagerDataTracker_scalar_deleting_dtor

// @f4 0x142501b90
namespace ns_IMovementQueryPathingState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryPathingState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryPathingState
{
public:
	virtual ~IMovementQueryPathingState() { IMovementInterface_dtor(this); }

	void* IMovementQueryPathingState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryPathingState::IMovementQueryPathingState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryPathingState::~IMovementQueryPathingState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryPathingState_scalar_deleting_dtor

// @f4 0x142501bf0
namespace ns_IMovementSetGoal_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetGoal, vtable slot 0 is its scalar deleting destructor)
class IMovementSetGoal
{
public:
	virtual ~IMovementSetGoal() { IMovementInterface_dtor(this); }

	void* IMovementSetGoal_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetGoal::IMovementSetGoal_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetGoal::~IMovementSetGoal();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetGoal_scalar_deleting_dtor

// @f4 0x142501c50
namespace ns_MovementMessageNewPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessageNewPath_dtor(void*, int);

void* MovementMessageNewPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementMessageNewPath_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementMessageNewPath_scalar_deleting_dtor

// @f4 0x142501cb0
namespace ns_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessageNewPath_dtor(void* object);

// src: RTTI (MovementMessageUpdateRequestImmediate, vtable slot 0 is its scalar deleting destructor)
class MovementMessageUpdateRequestImmediate
{
public:
	virtual ~MovementMessageUpdateRequestImmediate() { MovementMessageNewPath_dtor(this); }

	void* MovementMessageUpdateRequestImmediate_scalar_deleting_dtor(unsigned int flags);
};

void* MovementMessageUpdateRequestImmediate::MovementMessageUpdateRequestImmediate_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementMessageUpdateRequestImmediate::~MovementMessageUpdateRequestImmediate();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor

// @f4 0x142501d10
namespace ns_MovementPathManagerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementPathManagerAgent (src: RTTI)
struct MovementPathManagerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPathManagerAgent;
};

// src: RTTI vtable ??_7MovementPathManagerAgent@@6B@
extern const void* const MovementPathManagerAgent_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementPathManagerAgent@@6BIMovementPathManagerAgent@@@
extern const void* const MovementPathManagerAgent_vftable_IMovementPathManagerAgent[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementPathManagerAgent vtable)
MovementPathManagerAgent* MovementPathManagerAgent_ScalarDeletingDestructor(MovementPathManagerAgent* object, uint32_t flags)
{
    object->vtable = MovementPathManagerAgent_vftable_MovementAgent;
    object->vtableIMovementPathManagerAgent = MovementPathManagerAgent_vftable_IMovementPathManagerAgent;
    IPipelineStageInterface_dtor(&object->vtableIMovementPathManagerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementPathManagerAgent_scalar_deleting_dtor

// @f4 0x142501d90
namespace ns_MovementPathManagerAgentReturnData_scalar_deleting_dtor {
struct MovementPathManagerAgentReturnData_scalar_deleting_dtor_Object {
    uint8_t base[8];
    uint8_t member[1];
};

void BSPathingLocation_dtor(void* member);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: destroys the member at +8 and releases the object on request.
MovementPathManagerAgentReturnData_scalar_deleting_dtor_Object* MovementPathManagerAgentReturnData_scalar_deleting_dtor(MovementPathManagerAgentReturnData_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    BSPathingLocation_dtor(object->member);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementPathManagerAgentReturnData_scalar_deleting_dtor

// @f4 0x142501df0
namespace ns_MovementPathManagerArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPathManagerArbiter_dtor(void*, int);

void* MovementPathManagerArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementPathManagerArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementPathManagerArbiter_scalar_deleting_dtor

// @f4 0x142501e50
namespace ns_MovementPathManagerNullTracker_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_IMovementPathManagerAgent[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementPathManagerNullTracker_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_IMovementPathManagerAgent;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementPathManagerNullTracker_scalar_deleting_dtor

// @f4 0x142501ef0
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_Add

// @f4 0x142501f50
namespace ns_BSTArray_AddUninitialized_IMovementPathManagerAgent {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementPathManagerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementPathManagerAgent*));
}
}   // namespace ns_BSTArray_AddUninitialized_IMovementPathManagerAgent

// @f4 0x142501f90
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_Clear {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementPathManagerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_Clear

// @f4 0x142501fc0
namespace ns_BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_Clear {
void BSPathingLocation_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_Clear(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSPathingLocation_dtor((uint64_t)(value1));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_MovementPathManagerAgentReturnData_BSScrapArrayAllocator_Clear

// @f4 0x1425020a0
namespace ns_BSTDerivedCreator_MovementPathManagerArbiter_MovementArbiter_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPathManagerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementPathManagerArbiter_ctor(void* memory);  // MovementPathManagerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return MovementPathManagerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementPathManagerArbiter_MovementArbiter_Create

// @f4 0x1425020f0
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementPathManagerArbiter_MovementArbiter_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void BSTDerivedCreator_MovementPathManagerArbiter_MovementArbiter_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementPathManagerArbiter_MovementArbiter_Destroy
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x142502110
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_DestructItems

// @f4 0x142502120
namespace ns_BSTArray_DestructItems_MovementPathManagerAgentReturnData {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

struct PathLocation;
extern void BSPathingLocation_dtor(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { BSPathingLocation_dtor(this); }
};

struct MovementPathManagerAgentReturnData {
    unsigned char agentData[8];
    PathLocation location;
    unsigned char resultData[8];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x142502120
void BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    MovementPathManagerAgentReturnData* first = static_cast<MovementPathManagerAgentReturnData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~MovementPathManagerAgentReturnData();
}
}   // namespace ns_BSTArray_DestructItems_MovementPathManagerAgentReturnData

// @f4 0x142502160
namespace ns_MovementMessageNewPath_GetType {
extern int MovementMessageNewPath_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageNewPath_GetType()
{
    if (MovementMessageNewPath_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", 0, 0);
    }
    return MovementMessageNewPath_GetClassType_icrc;
}
}   // namespace ns_MovementMessageNewPath_GetType

// @f4 0x1425021a0
namespace ns_MovementMessageUpdateRequestImmediate_GetType {
extern int MovementMessageUpdateRequestImmediate_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageUpdateRequestImmediate_GetType()
{
    if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageUpdateRequestImmediate_GetClassType_icrc, "MovementMessageNewPathImmediate", 0, 0);
    }
    return MovementMessageUpdateRequestImmediate_GetClassType_icrc;
}
}   // namespace ns_MovementMessageUpdateRequestImmediate_GetType

// @f4 0x1425021e0
namespace ns_BSTArray_InitialReserve_MovementPathManagerAgentReturnData {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_MovementPathManagerAgentReturnData(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_MovementPathManagerAgentReturnData(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 64);
}
}   // namespace ns_BSTArray_InitialReserve_MovementPathManagerAgentReturnData

// @f4 0x142502220
namespace ns_BSTArray_InitialSetup_MovementPathManagerAgentReturnData {
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray : public BSScrapArrayAllocator
{
public:
    bool BSTArray_InitialSetup_MovementPathManagerAgentReturnData(uint32_t minCount, uint32_t count);
    void BSTArray_ConstructDefaultItems_MovementPathManagerAgentReturnData(uint32_t first, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool ScrapArray::BSTArray_InitialSetup_MovementPathManagerAgentReturnData(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t n = minCount > count ? minCount : count;
    bool ok = BSTArrayBase_InitialReserve(&base, functor, n, 0x40);
    if (ok && count != 0) {
        BSTArray_ConstructDefaultItems_MovementPathManagerAgentReturnData(0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_MovementPathManagerAgentReturnData

// @f4 0x1425022b0
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_MoveItems {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementPathManagerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementPathManagerAgent*));
}
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_MoveItems

// @f4 0x142502320
namespace ns_BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int BSTSingletonImplicit_initBarrier_MovementPathManagerNullTracker;
extern uint32_t BSTSingletonImplicit_local_static_guard_MovementPathManagerNullTracker;
extern StaticObject BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance_instance;
extern char MovementPathManagerNullTracker_vftable;
extern void atexit_BSTSingletonImplicit_instance_MovementPathManagerNullTracker();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_MovementPathManagerNullTracker);
    if ((BSTSingletonImplicit_local_static_guard_MovementPathManagerNullTracker & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_MovementPathManagerNullTracker |= 1;
        BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance_instance.vtable = &MovementPathManagerNullTracker_vftable;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MovementPathManagerNullTracker);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_MovementPathManagerNullTracker = 2;
    }
    return &BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance_instance;
}
}   // namespace ns_BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance

// @f4 0x1425024e0
namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_IMovementPathManagerAgent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x142b3a820
namespace ns_init_IMovementPathManagerAgent_StageString {
class BSFixedString;

extern BSFixedString IMovementPathManagerAgent_StageString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementPathManagerAgent_StageString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementPathManagerAgent_StageString()
{
    BSFixedString_ctor_char(&IMovementPathManagerAgent_StageString, "Path Manager Stage");
    atexit_atonexit(atexit_IMovementPathManagerAgent_StageString);
}
}   // namespace ns_init_IMovementPathManagerAgent_StageString

// @f4 0x142b3a850
namespace ns_init_IMovementQueryPathingState_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryPathingState_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryPathingState_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryPathingStateFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryPathingState_TypeString, "IMovementQueryPathingState");
    atexit_atonexit(atexit_IMovementQueryPathingState_TypeString);
}
}   // namespace ns_init_IMovementQueryPathingState_TypeString

// @f4 0x142b3a880
namespace ns_init_IMovementSetGoal_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetGoal_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementSetGoal_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetGoalFixedString()
{
    BSFixedString_ctor_char(&IMovementSetGoal_TypeString, "IMovementSetGoal");
    atexit_atonexit(atexit_IMovementSetGoal_TypeString);
}
}   // namespace ns_init_IMovementSetGoal_TypeString

// @f4 0x142b3a8b0
namespace ns_init_DEG_15_MovementPathManagerArbiter {
extern float DEG_1_MovementPathManagerArbiter;
extern float real_41700000;
extern float DEG_15_MovementPathManagerArbiter;

void init_DEG_15_MovementPathManagerArbiter()
{
	DEG_15_MovementPathManagerArbiter = real_41700000 * DEG_1_MovementPathManagerArbiter;
}
}   // namespace ns_init_DEG_15_MovementPathManagerArbiter

// @f4 0x142b3a8d0
namespace ns_init_DEG_1_MovementPathManagerArbiter {
extern float DEG_TO_RAD_MovementPathManagerArbiter;
extern float DEG_1_MovementPathManagerArbiter;

void init_DEG_1_MovementPathManagerArbiter()
{
    DEG_1_MovementPathManagerArbiter = DEG_TO_RAD_MovementPathManagerArbiter;
}
}   // namespace ns_init_DEG_1_MovementPathManagerArbiter

// @f4 0x142b3aa10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerArbiter {
extern float DEG_15_MovementPathManagerArbiter;
extern float fMaxAngleToConsiderForwardC_MovementPathManagerArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerArbiter()
{
    fMaxAngleToConsiderForwardC_MovementPathManagerArbiter = DEG_15_MovementPathManagerArbiter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerArbiter

// @f4 0x142b3aa30
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerArbiter {
extern float DEG_1_MovementPathManagerArbiter;
extern float fSmallAngleS_MovementPathManagerArbiter;

void init_Movement_Constants_fSmallAngleS_MovementPathManagerArbiter()
{
    fSmallAngleS_MovementPathManagerArbiter = DEG_1_MovementPathManagerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerArbiter

// @f4 0x142b3aa50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerArbiter {
extern float DEG_1_MovementPathManagerArbiter;
extern float fSmallAngleSpeedS_MovementPathManagerArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerArbiter()
{
    fSmallAngleSpeedS_MovementPathManagerArbiter = DEG_1_MovementPathManagerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerArbiter

// @f4 0x142c02740
namespace ns_atexit_IMovementPathManagerAgent_StageString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPathManagerAgent_StageString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPathManagerAgent_StageString() { BSFixedString_dtor(&IMovementPathManagerAgent_StageString); }
}   // namespace ns_atexit_IMovementPathManagerAgent_StageString

// @f4 0x142c02750
namespace ns_atexit_IMovementQueryPathingState_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryPathingState_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryPathingState_TypeString() { BSFixedString_dtor(&IMovementQueryPathingState_TypeString); }
}   // namespace ns_atexit_IMovementQueryPathingState_TypeString

// @f4 0x142c02760
namespace ns_atexit_IMovementSetGoal_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetGoal_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetGoal_TypeString() { BSFixedString_dtor(&IMovementSetGoal_TypeString); }
}   // namespace ns_atexit_IMovementSetGoal_TypeString

// @f4 0x142c02770
namespace ns_atexit_autoRegisterPathManagerArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterPathManagerArbiter;

void atexit_autoRegisterPathManagerArbiter()
{
    autoRegisterPathManagerArbiter = &IBSTCreator_MovementArbiter_vftable;
}
}   // namespace ns_atexit_autoRegisterPathManagerArbiter

// @f4 0x142c02780
namespace ns_atexit_BSTSingletonImplicit_instance_MovementPathManagerNullTracker {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_IMovementPathManagerAgent;
extern void* BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance_instance;

void atexit_BSTSingletonImplicit_instance_MovementPathManagerNullTracker()
{
    BSTSingletonImplicit_MovementPathManagerNullTracker_QInstance_instance = &IMovementAgentDataTracker_vftable_IMovementPathManagerAgent;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementPathManagerNullTracker

// @f4 0x142c02790
namespace ns_atexit_MovementPathManagerArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPathManagerArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementPathManagerArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementPathManagerArbiter); }
}   // namespace ns_atexit_MovementPathManagerArbiter_QClassArbiterType_typeString
