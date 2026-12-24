// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <string.h>
#include "Actor.h"

// @f4 0x140d59100
namespace ns_TaskQueueInterface_QueueMHEInstantiateHitEffects {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class ActiveEffect;

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    ActiveEffect* pTarget;
    uint8_t ucData[0x70];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock_2;

class TaskQueueInterface {
public:
    void QueueMHEInstantiateHitEffects(ActiveEffect* __restrict apTarget);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock_2.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock_2.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the creation of the hit effects of a magic effect.
// src: PC_PDB_2019 0x140d59100
void TaskQueueInterface::QueueMHEInstantiateHitEffects(ActiveEffect* __restrict apTarget) {
    if (apTarget) {
        BSPackedTask task;
        task.eType = 0xf;
        task.pTarget = apTarget;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueMHEInstantiateHitEffects

// @f4 0x140d591d0
namespace ns_TaskQueueInterface_QueueActiveEffectStart {
struct Message;

struct Event
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
    uint8_t unk10[0x70];
};

struct Handler
{
    uint64_t unk00;
    uint64_t unk08;
    void* target;
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void memset_2(void* dest, int value, size_t size);
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message*);

void TaskQueueInterface_QueueActiveEffectStart(Handler* handler, void* payload)
{
    if (payload == 0)
        return;

    Event event;
    memset_2(&event, 0, 0x80);
    event.type = 0x3b;
    event.payload = payload;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId())
        {
            ActiveQueueLock_2.Lock(0);
            void* target = handler->target;
            bool handled = (*(bool (__fastcall**)(void*, Event*))(*(uint64_t*)target + 8))(target, &event);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc((Message*)&event);
}
}   // namespace ns_TaskQueueInterface_QueueActiveEffectStart

// @f4 0x140d592a0
namespace ns_TaskQueueInterface_QueueUpdateDestructibleObject {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
// The common head of every form.
class TESForm {
public:
    virtual ~TESForm();

    uint8_t ucFormData[0x18];
};

// A placed reference: a form that is also reference counted.
class TESObjectREFR : public TESForm, public NiRefObject {};

class ActorValueInfo;

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pObject;
    float fDamage;
    uint32_t uiPad14;
    const ActorValueInfo* pResistance;
    bool bSelfDamage;
    uint8_t ucData[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock_2;

class TaskQueueInterface {
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apObject, float afDamage,
                                       const ActorValueInfo* apResistance, bool abSelfDamage);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock_2.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock_2.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the update of a destructible reference after it took damage.
// src: PC_PDB_2019 0x140d592a0
void TaskQueueInterface::QueueUpdateDestructibleObject(TESObjectREFR* __restrict apObject, float afDamage,
                                                       const ActorValueInfo* apResistance, bool abSelfDamage) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 7;
        task.pObject = apObject;
        task.fDamage = afDamage;
        task.pResistance = apResistance;
        task.bSelfDamage = abSelfDamage;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueUpdateDestructibleObject

// @f4 0x140d593a0
namespace ns_TaskQueueInterface_QueuePickedUpObjectRemoval {
extern "C" unsigned char TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" uint32_t ActiveQueueLock_2;
extern "C" uint32_t ActiveQueueLock_uiLockCount;
extern "C" void BSSpinLock_Lock(void*, uint32_t);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void*);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

typedef volatile long LockCounter;

// A message block posted to a sink; the engine clears the whole 128-byte block.
struct Message {
    uint32_t kind;
    uint32_t unk04;
    void* source;
    uint8_t flag;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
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
};

// Reference-counted source object; the counter lives at offset 0x28.
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refs;
};

// The sink interface: the second virtual slot handles a message.
struct MessageSink {
    virtual void unk00();
    virtual bool handle(Message* msg);
};

// The owner keeps its sink at offset 0x10.
struct MessageOwner {
    uint64_t unk00;
    uint64_t unk08;
    MessageSink* sink;
};

// Posts a message for a source object, retaining the source.  When the calling
// thread already owns the processing lock the message is dispatched directly.
extern "C" void TaskQueueInterface_QueuePickedUpObjectRemoval(MessageOwner* self, Source* source, bool flag)
{
    if (!source)
        return;

    Message msg;
    memset(&msg, 0, sizeof(msg));
    msg.kind = 0x31;
    msg.source = source;
    msg.flag = flag;
    _InterlockedIncrement(&source->refs);

    bool handled = false;
    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            handled = self->sink->handle(&msg);
            uint32_t count = ActiveQueueLock_uiLockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                ActiveQueueLock_2 = next;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<LockCounter*>(&ActiveQueueLock_uiLockCount),
                                            static_cast<long>(next), static_cast<long>(count));
            } else {
                _InterlockedDecrement(reinterpret_cast<LockCounter*>(&ActiveQueueLock_uiLockCount));
            }
        }
    }
    if (!handled)
        TaskQueueInterface_TaskUnpackFunc(&msg);
}
}   // namespace ns_TaskQueueInterface_QueuePickedUpObjectRemoval

// @f4 0x140d59600
namespace ns_TaskQueueInterface_QueueActorKillAll {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t first;
    uint32_t pad0c;
    uint32_t second;
    uint32_t pad14;
    uint8_t flag;
    char rest[0x80 - 0x19];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct Handler
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct Owner
{
    char pad00[0x10];
    Handler* handler;

    void TaskQueueInterface_QueueActorKillAll();
};

void Owner::TaskQueueInterface_QueueActorKillAll()
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4b;
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            bool handled = handler->Handle(&request);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock_2.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&request);
}
}   // namespace ns_TaskQueueInterface_QueueActorKillAll

// @f4 0x140d596c0
namespace ns_TaskQueueInterface_QueueActorMeleeAttack {
// addr: 0x140d596c0
// src: PC_PDB_2019 0x140d596c0
// src: public symbol name, PC_PDB_2019 0x140d596c0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern unsigned char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

struct Actor_140d596c0 {
    unsigned char beforeHandle[0x28];
    uint32_t handle;
};

struct BGSEquipIndex {
    uint32_t uiIndex;
};

struct ActorHandle {
    uint32_t value;
    ActorHandle() {}
    explicit ActorHandle(uint32_t v) : value(v) {}
};

struct HandleManagerInterface {
    // BSPointerHandleManagerInterface<Actor>::CreateHandle
    static ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor_140d596c0* apObject);
};

struct BSPackedTask {
    uint32_t taskType;
    uint32_t reserved0;
    uint32_t actorHandle;
    uint32_t reserved1;
    BGSEquipIndex equipIndex;
    uint32_t reserved2;
    bool inCombatAttack;
    unsigned char reserved3[0x67];
};

struct BSPackedTaskQueue {
    virtual void UnpackTask(BSPackedTask& task);
    virtual bool Push(const BSPackedTask& task);
};

struct TaskQueueInterface_140d596c0 {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    // TaskQueueInterface::TaskUnpackFunc
    static void TaskQueueInterface_TaskUnpackFunc(const BSPackedTask& task);

    void TaskQueueInterface_QueueActorMeleeAttack(Actor_140d596c0* apActor, BGSEquipIndex aEquipIndex, bool abInCombatAttack);
};

static ActorHandle GetHandle(Actor_140d596c0* a)
{
    if ((a->handle & 0x3ff) == 0)
        return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
    return HandleManagerInterface::BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(a);
}

void TaskQueueInterface_140d596c0::TaskQueueInterface_QueueActorMeleeAttack(Actor_140d596c0* apActor, BGSEquipIndex aEquipIndex, bool abInCombatAttack)
{
    if (!apActor)
        return;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.taskType = 9;
    task.actorHandle = GetHandle(apActor).value;
    task.equipIndex = aEquipIndex;
    task.inCombatAttack = abInCombatAttack;

    bool pushed = false;
    if (TaskQueueInterface_bActive) {
        const uint32_t ownerThreadId = TaskQueueInterface_ThreadID;
        if (ownerThreadId != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            pushed = pActiveQueue->Push(task);
            ActiveQueueLock_2.Unlock();
        }
    }
    if (!pushed)
        TaskQueueInterface_TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorMeleeAttack

// @f4 0x140d598b0
namespace ns_TaskQueueInterface_QueueActorKnockExplosion {
extern "C" unsigned char TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" BSSpinLock ActiveQueueLock_2;
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

class BSPackedTaskQueue {
public:
    virtual void slot0();
    virtual bool Push(const struct BSPackedTask& task);
};

struct BSPackedTask {
    uint32_t type;                      // +0x00
    uint32_t unk04;                     // +0x04
    Actor* pActor;                      // +0x08
    float fLocationZ;                   // +0x10
    uint32_t unk14;                     // +0x14
    float fMagnitude;                   // +0x18
    uint32_t unk1c;                     // +0x1c
    float fLocationX;                   // +0x20
    uint32_t unk24;                     // +0x24
    float fLocationY;                   // +0x28
    char reserved[0x80 - 0x2c];         // +0x2c, total 0x80 bytes
};

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;          // +0x00
    BSPackedTaskQueue* pSecondaryQueue; // +0x08
    BSPackedTaskQueue* pActiveQueue;    // +0x10

    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueActorKnockExplosion(Actor* __restrict apActor, float afLocationZ, float afMagnitude, float afLocationX, float afLocationY);
};

// src: PC_PDB_2019 0x140d598b0
void TaskQueueInterface::QueueActorKnockExplosion(Actor* __restrict apActor, float afLocationZ, float afMagnitude, float afLocationX, float afLocationY)
{
    if (!apActor)
        return;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 10;
    task.pActor = apActor;
    task.fLocationZ = afLocationZ;
    task.fLocationX = afLocationX;
    task.fLocationY = afLocationY;
    task.fMagnitude = afMagnitude;
    _InterlockedIncrement(&apActor->m_uiRefCount);

    bool queued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            queued = pActiveQueue->Push(task);
            ActiveQueueLock_2.Unlock();
        }
    }
    if (!queued)
        TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorKnockExplosion

// @f4 0x140d59c60
namespace ns_TaskQueueInterface_QueueActorStartCombat {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t first;
    uint32_t pad0c;
    uint32_t second;
    uint32_t pad14;
    uint8_t flag;
    char rest[0x80 - 0x19];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();
uint32_t* TESObjectREFR_GetHandle(void* object, uint32_t* out);

struct Handler
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct Owner
{
    char pad00[0x10];
    Handler* handler;

    void TaskQueueInterface_QueueActorStartCombat(void* a, void* b, uint8_t flag);
};

void Owner::TaskQueueInterface_QueueActorStartCombat(void* a, void* b, uint8_t flag)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x61;
    uint32_t tmpA;
    uint32_t tmpB;
    request.first = *TESObjectREFR_GetHandle(a, &tmpA);
    request.second = *TESObjectREFR_GetHandle(b, &tmpB);
    request.flag = flag;
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            bool handled = handler->Handle(&request);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock_2.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&request);
}
}   // namespace ns_TaskQueueInterface_QueueActorStartCombat

// @f4 0x140d59f00
namespace ns_TaskQueueInterface_QueueGetUpFromKnock {
struct Message;

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message*);

struct Event {
    uint32_t type;
    uint32_t unk04;
    void* payload;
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
};

struct RefTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    long refCount;
};

struct Dispatcher {
    virtual bool unk00(Event* event);
    virtual bool unk08(Event* event);
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    Dispatcher* dispatcher;
};

void TaskQueueInterface_QueueGetUpFromKnock(Owner* owner, RefTarget* target)
{
    Event event;
    memset(&event, 0, 0x80);
    event.type = 0xd;
    event.payload = target;
    _InterlockedIncrement(&target->refCount);

    if (TaskQueueInterface_bActive != 0) {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock(0);
            Dispatcher* dispatcher = owner->dispatcher;
            bool handled = dispatcher->unk08(&event);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc((Message*)&event);
}
}   // namespace ns_TaskQueueInterface_QueueGetUpFromKnock

// @f4 0x140d59fc0
namespace ns_TaskQueueInterface_QueueHavokInit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;        // ActiveQueueLock
extern uint32_t ActiveQueueLock_uiLockCount;          // its lock count

class BSHandleRefObject
{
public:
    char pad00[0x28];
    volatile long refCount;             // 0x28
};

class TESObjectREFR : public BSHandleRefObject {};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* ref;                 // 0x08
    char rest[0x80 - 0x10];
};

class BSPackedTaskQueue
{
public:
    virtual void Dummy0();
    virtual bool Add(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueHavokInit(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

// src: PC_PDB_2019 0x140d59fc0
void TaskQueueInterface::QueueHavokInit(TESObjectREFR* apRef)
{
    if (apRef)
    {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x2c;
        task.ref = apRef;
        _InterlockedIncrement(&apRef->refCount);
        if (TaskQueueInterface_bActive)
        {
            uint32_t owner = TaskQueueInterface_ThreadID;
            if (owner != GetCurrentThreadId())
            {
                ActiveQueueLock_2.Lock();
                bool queued = pActiveQueue->Add(task);
                uint32_t expected = ActiveQueueLock_uiLockCount;
                uint32_t count = expected - 1;
                if (0 == count)
                {
                    ActiveQueueLock_2.owningThread = 0;
                    _mm_mfence();
                    _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
                }
                else
                {
                    _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
                }
                if (queued)
                    return;
            }
        }
        TaskUnpackFunc(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokInit
