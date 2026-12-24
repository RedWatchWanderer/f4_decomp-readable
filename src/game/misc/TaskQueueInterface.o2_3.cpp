// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <string.h>

// @f4 0x140d5d0c0
namespace ns_TaskQueueInterface_QueueAddDecalEmitter {
// Game globals and helper routines used by this function.
extern "C" unsigned char TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" uint32_t ActiveQueueLock_2;
extern "C" uint32_t ActiveQueueLock_uiLockCount;
extern "C" void memset_2(void*, int, size_t);
extern "C" void BSSpinLock_Lock(void*, uint32_t);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void*);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

typedef volatile long LockCounter;

// A script message passed to the sink; the engine zeroes the whole block first.
struct ScriptMessage {
    uint32_t kind;
    uint32_t unk04;
    void* source;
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

// The sink interface: the second virtual slot handles a message.
struct MessageSink {
    virtual void unk00();
    virtual bool handle(ScriptMessage* msg);
};

// The owner keeps its sink at offset 0x10.
struct MessageOwner {
    uint64_t unk00;
    uint64_t unk08;
    MessageSink* sink;
};

// Delivers a message, dispatching it directly when the calling thread already
// owns the processing lock and through the sink otherwise.
extern "C" void TaskQueueInterface_QueueAddDecalEmitter(MessageOwner* self, void* source)
{
    ScriptMessage msg;
    memset_2(&msg, 0, sizeof(msg));
    msg.kind = 0x3f;
    msg.source = source;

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
}   // namespace ns_TaskQueueInterface_QueueAddDecalEmitter

// @f4 0x140d5d180
namespace ns_TaskQueueInterface_QueueMenuTextureDegrade {
struct Message_140d5e6d0;

struct Message_140d5d180
{
    uint32_t type;
    uint32_t unk04;
    uint32_t arg0;
    uint32_t unk0C;
    uint32_t arg1;
    uint32_t unk14;
    uint8_t  rest[0x80 - 0x18];
};

struct Dispatcher
{
    virtual bool unk00(Message_140d5d180* msg);
    virtual bool unk08(Message_140d5d180* msg);
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Dispatcher* dispatcher;
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message_140d5e6d0*);

void TaskQueueInterface_QueueMenuTextureDegrade(Owner* owner, uint32_t arg0, uint32_t arg1)
{
    Message_140d5d180 msg;
    memset(&msg, 0, 0x80);
    msg.type = 0x41;
    msg.arg0 = arg0;
    msg.arg1 = arg1;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock_2.Lock(0);
            bool handled = owner->dispatcher->unk08(&msg);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc((Message_140d5e6d0*)&msg);
}
}   // namespace ns_TaskQueueInterface_QueueMenuTextureDegrade

// @f4 0x140d5d4b0
namespace ns_TaskQueueInterface_QueueAddTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class BSTempEffect
{
public:
    void* vtbl;                         // 0x00
    volatile long refCount;             // 0x08
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    BSTempEffect* effect;               // 0x08
    char rest[0x80 - 0x10];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueAddTempEffect(BSTempEffect* apEffect);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// src: PC_PDB_2019 0x140d5d4b0
void TaskQueueInterface::QueueAddTempEffect(BSTempEffect* apEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x48;
    task.effect = apEffect;
    _InterlockedIncrement(&apEffect->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock_2.Lock();
            bool handled = pActiveQueue->Process(task);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddTempEffect

// @f4 0x140d5d6f0
namespace ns_TaskQueueInterface_QueueDisableReference {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Counted
{
    char pad00[0x28];
    volatile long refCount;
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Counted* first;
    void* second;
    void* third;
    char rest[0x80 - 0x20];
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

    void TaskQueueInterface_QueueDisableReference(Counted* a);
};

void Owner::TaskQueueInterface_QueueDisableReference(Counted* a)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4a;
    request.first = a;
    if (a)
        _InterlockedIncrement(&a->refCount);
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
}   // namespace ns_TaskQueueInterface_QueueDisableReference

// @f4 0x140d5d7b0
namespace ns_TaskQueueInterface_QueueMoveRefToNewSpace {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Counted
{
    char pad00[0x28];
    volatile long refCount;
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Counted* first;
    void* second;
    void* third;
    char rest[0x80 - 0x20];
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

    void TaskQueueInterface_QueueMoveRefToNewSpace(Counted* a, void* b, void* c);
};

void Owner::TaskQueueInterface_QueueMoveRefToNewSpace(Counted* a, void* b, void* c)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4c;
    request.first = a;
    request.second = b;
    request.third = c;
    if (a)
        _InterlockedIncrement(&a->refCount);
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
}   // namespace ns_TaskQueueInterface_QueueMoveRefToNewSpace

// @f4 0x140d5d8a0
namespace ns_TaskQueueInterface_QueueTutorialMenu {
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
    uint32_t value;         // 0x08
    char rest[0x80 - 0x0c];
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

    void TaskQueueInterface_QueueTutorialMenu(uint32_t value);
};

void Owner::TaskQueueInterface_QueueTutorialMenu(uint32_t value)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x4f;
    request.value = value;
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
}   // namespace ns_TaskQueueInterface_QueueTutorialMenu

// @f4 0x140d5da50
namespace ns_TaskQueueInterface_QueueApplyPerk {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <typename T, typename U>
class BSPointerHandle {
public:
    U handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refrHandle;
    unsigned int unk0C;
    void* perk;
    int flag1;
    unsigned int unk1C;
    int flag2;
    unsigned char unk24[0x5C];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueApplyPerk(TESObjectREFR* refr, void* perk, bool flag1, bool flag2);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5da50
void TaskQueueInterface::QueueApplyPerk(TESObjectREFR* refr, void* perk, bool flag1, bool flag2) {
    if (!refr || !perk) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x57;
    task.refrHandle = refr->GetHandle();
    task.perk = perk;
    task.flag1 = flag1;
    task.flag2 = flag2;
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = queue->Enqueue(task);
            ActiveQueueLock_2.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueApplyPerk

// @f4 0x140d5db60
namespace ns_TaskQueueInterface_QueueSendRaceSwitchComplete {
struct Message_140d5e6d0;

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message_140d5e6d0*);

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    long refCount;
};

struct Message_140d5db60 {
    uint32_t type;
    uint32_t unk04;
    RefCounted* payload;
    uint8_t unk10[0x70];
};

struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    void* target;
};

void TaskQueueInterface_QueueSendRaceSwitchComplete(Dispatcher* dispatcher, RefCounted* payload)
{
    Message_140d5db60 message;
    memset(&message, 0, 0x80);
    message.type = 0x51;
    message.payload = payload;
    if (payload != 0)
        _InterlockedIncrement(&payload->refCount);

    if (TaskQueueInterface_bActive != 0) {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock(0);
            void* target = dispatcher->target;
            bool handled = (*(bool (__fastcall**)(void*, Message_140d5db60*))(*(uint64_t*)target + 8))(target, &message);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc((Message_140d5e6d0*)&message);
}
}   // namespace ns_TaskQueueInterface_QueueSendRaceSwitchComplete

// @f4 0x140d5dc20
namespace ns_TaskQueueInterface_QueueUpdateActorInWater {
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
    uint32_t id;
    uint32_t pad0c;
    uint8_t flag;
    char rest[0x80 - 0x11];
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

    void TaskQueueInterface_QueueUpdateActorInWater(const uint32_t* id, uint8_t flag);
};

void Owner::TaskQueueInterface_QueueUpdateActorInWater(const uint32_t* id, uint8_t flag)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x52;
    request.id = *id;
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
}   // namespace ns_TaskQueueInterface_QueueUpdateActorInWater
