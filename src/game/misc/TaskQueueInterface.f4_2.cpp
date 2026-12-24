// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140d5b420
namespace ns_TaskQueueInterface_QueueSet3DNull {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct EventTarget {
    uint8_t unk000[0x28];
    volatile long refCount;
    uint8_t unk02c[0xde];
    uint8_t state;
};

struct TargetEvent {
    uint32_t type;
    uint32_t unk04;
    EventTarget* target;
    uint8_t unk10[0x70];
};

class EventHandler {
public:
    virtual void Unk00();
    virtual bool Handle(TargetEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void TaskQueueInterface_TaskUnpackFunc(TargetEvent* event);

struct EventDispatcher {
    void TaskQueueInterface_QueueSet3DNull(EventTarget* target);

    uint8_t unk00[0x10];
    EventHandler* handler;
};

// Sends a type-0x15 event for the target (handled directly when another thread owns the queue).
void EventDispatcher::TaskQueueInterface_QueueSet3DNull(EventTarget* target) {
    if (!target) {
        return;
    }
    TargetEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x15;
    event.target = target;
    _InterlockedIncrement(&target->refCount);
    if (target->state == 2) {
        target->state = 4;
    }
    uint32_t ownerThread;
    if (TaskQueueInterface_bActive && (ownerThread = TaskQueueInterface_ThreadID, ownerThread != GetCurrentThreadId())) {
        bool handled;
        {
            BSAutoLock guard(&ActiveQueueLock_2);
            handled = handler->Handle(&event);
        }
        if (handled) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueSet3DNull

// @f4 0x140d5b5f0
namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class Ref {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void* GetActor();   // +0x460

    uint8_t unk08[0x20];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref* object;   // +0x08
    uint32_t value;      // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetSwitchnodeIndex(Ref* a_object, uint32_t a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x86 for an actor reference; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetSwitchnodeIndex(Ref* a_object, uint32_t a_value)
{
    if (!a_object || !a_object->GetActor()) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x86;
    task.object = a_object;
    task.value = a_value;
    _InterlockedIncrement(&a_object->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex

// @f4 0x140d5b6e0
namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref* object;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueObstacleDoorOpenClose(Ref* a_object, bool a_first);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x17 (or 0x18) with the object; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueObstacleDoorOpenClose(Ref* a_object, bool a_first)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = a_first ? 0x17 : 0x18;
    task.object = a_object;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose

// @f4 0x140d5b8a0
namespace ns_TaskQueueInterface_QueueSetOpenState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t pad11[0x7];
    bool arg3;   // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetOpenState(RefObject_1* a_arg1, bool a_arg2, bool a_arg3);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x1a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetOpenState(RefObject_1* a_arg1, bool a_arg2, bool a_arg3)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1a;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    task.arg3 = a_arg3;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetOpenState

// @f4 0x140d5bbb0
namespace ns_TaskQueueInterface_QueueWaterSplashEffects {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueWaterSplashEffects(float a_value, const NiPoint3& a_point);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x24 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::QueueWaterSplashEffects(float a_value, const NiPoint3& a_point)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x24;
    task.arg1 = a_value;
    task.x = a_point.x;
    task.y = a_point.y;
    task.z = a_point.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueWaterSplashEffects

// @f4 0x140d5bca0
namespace ns_TaskQueueInterface_QueueAddRipple {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddRipple(float a_value, const NiPoint3& a_point);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x25 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::QueueAddRipple(float a_value, const NiPoint3& a_point)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x25;
    task.arg1 = a_value;
    task.x = a_point.x;
    task.y = a_point.y;
    task.z = a_point.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddRipple

// @f4 0x140d5bf40
namespace ns_TaskQueueInterface_QueueActorMoveCharController {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorMoveCharController(Ref1* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x2a with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorMoveCharController(Ref1* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2a;
    task.object = a_object;
    task.flag = a_flag;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorMoveCharController

// @f4 0x140d5d000
namespace ns_TaskQueueInterface_QueueRemoveAllDecals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    union {
        bool b;
        uint32_t u;
        void* p;
    } arg0;                  // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTask(bool a_arg);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x3e with its argument; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueTask(bool a_arg)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3e;
    task.arg0.b = a_arg;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveAllDecals

// @f4 0x140d5d250
namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct RefObject_2 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
    RefObject_2* arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetRagdollPhysicsWorld(RefObject_1* a_arg1, RefObject_2* a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x42 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetRagdollPhysicsWorld(RefObject_1* a_arg1, RefObject_2* a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x42;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (a_arg2) {
        _InterlockedIncrement(&a_arg2->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld

// @f4 0x140d5d330
namespace ns_TaskQueueInterface_QueueAddRagdollToWorld {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddRagdollToWorld(RefObject_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x43 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueAddRagdollToWorld(RefObject_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x43;
    task.arg1 = a_arg1;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddRagdollToWorld

// @f4 0x140d5d3f0
namespace ns_TaskQueueInterface_QueueShow1stPerson {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    bool arg1;   // +0x08
    uint8_t rest[0x77];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueShow1stPerson(bool a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x45 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueShow1stPerson(bool a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x45;
    task.arg1 = a_arg1;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueShow1stPerson

// @f4 0x140d5d570
namespace ns_TaskQueueInterface_QueueRemoveTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveTempEffect(RefObject_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x49 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveTempEffect(RefObject_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x49;
    task.arg1 = a_arg1;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveTempEffect

// @f4 0x140d5d630
namespace ns_TaskQueueInterface_QueueDetachTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueDetachTempEffect(RefObject_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x4e with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueDetachTempEffect(RefObject_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4e;
    task.arg1 = a_arg1;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueDetachTempEffect

// @f4 0x140d5d960
namespace ns_TaskQueueInterface_QueueRemovePerk {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    void* object;        // +0x08
    bool flag;           // +0x10
    uint8_t pad11[7];
    uint32_t handle;     // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemovePerk(TESObjectREFR* a_ref, void* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x50 with the object, the flag and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueRemovePerk(TESObjectREFR* a_ref, void* a_object, bool a_flag)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x50;
    task.object = a_object;
    task.flag = a_flag;
    task.handle = a_ref->GetHandle().handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemovePerk

// @f4 0x140d5dcf0
namespace ns_TaskQueueInterface_QueueActorDisarm {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint32_t arg2;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorDisarm(const uint32_t& a_arg1, const uint32_t& a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x53 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueActorDisarm(const uint32_t& a_arg1, const uint32_t& a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x53;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorDisarm

// @f4 0x140d5ddc0
namespace ns_TaskQueueInterface_QueueWeaponKillForce {
class HandleManager;
class Actor;
class Projectile;
class BGSAttackData;
class TESObjectWEAP;
class TBO_InstanceData;
class SpellItem;
class VATSCommand;
class TESAmmo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (slots 01 to b5 of the primary virtual table are not used here; each carries its
// slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c();
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5();
    // src: reasoned name (slot b6: the reference itself when it is a projectile, else null; Projectile and the
    // projectile classes derived from it return this, while TESObjectREFR, Actor, Explosion and Hazard return null)
    virtual Projectile* AsProjectile();
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
// Q14: the handle is taken by value, so the lookup reads a copy of it on the stack; taken by const reference, the
// address of the handle inside the caller's object goes to the lookup and the stack copy is missing.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spref);
    return spref;
}

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 (DamageImpactData; 0x40 bytes at the start of HitData)
// src: modding-community layout (location, normal and velocity as 16-byte vectors, then the collision object)
class __declspec(align(16)) DamageImpactData
{
public:
    float fLocationX, fLocationY, fLocationZ, fLocationW;   // 00
    float fNormalX, fNormalY, fNormalZ, fNormalW;           // 10
    float fVelocityX, fVelocityY, fVelocityZ, fVelocityW;   // 20
    void* spCollisionObject;                                // 30  NiPointer<bhkNPCollisionObject>
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
// src: modding-community layout (the object, then its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                         // 00
    TBO_InstanceData* spInstanceData;   // 08  BSTSmartPointer<TBO_InstanceData>
};

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the members with their names; enum and smart pointer members are written
// as their plain value types)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbde80
    HitData(const HitData& arHitData);

    // Hit data is allocated from the game heap.
    void* operator new(size_t aSize) { return GetHeapManager().Allocate(aSize, 0, false); }

    DamageImpactData ImpactData;                       // 00
    BSPointerHandle<Actor> hAggressor;                 // 40
    BSPointerHandle<Actor> hTarget;                    // 44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // 48
    BGSAttackData* spAttackData;                       // 50  NiPointer<BGSAttackData>
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // 58
    SpellItem* pCriticalEffect;                        // 68
    SpellItem* pHitEffect;                             // 70
    VATSCommand* spVATSCommand;                        // 78  BSTSmartPointer<VATSCommand>
    const TESAmmo* pAmmo;                              // 80
    void* pDamageTypesA;                               // 88  BSTArray of damage types and their values
    float fHealthDamage;                               // 90
    float fTotalDamage;                                // 94
    float fPhysicalDamage;                             // 98
    float fTargetedLimbDamage;                         // 9c
    float fPercentBlocked;                             // a0
    float fResistedPhysicalDamage;                     // a4
    float fResistedTypedDamage;                        // a8
    int eStagger;                                      // ac  STAGGER_MAGNITUDE
    float fSneakAttackBonus;                           // b0
    float fBonusHealthDamageMult;                      // b4
    float fPushBack;                                   // b8
    float fReflectedDamage;                            // bc
    float fCriticalDamageMult;                         // c0
    unsigned int uiFlags;                              // c4
    unsigned int EquipIndex;                           // c8  BGSEquipIndex
    unsigned int uiMaterial;                           // cc
    int eDamageLimb;                                   // d0  BGSBodyPartDefs::LIMB_ENUM
};

static_assert(sizeof(HitData) == 0xe0, "HitData is 0xe0 bytes");

// src: PC_PDB_2019 (struct BSPackedTask)
// src: reasoned layout (0x80 bytes, as the clearing of a task shows: the task type at 00, then fifteen 8-byte
// argument slots)
struct BSPackedTask
{
    // src: reasoned name (task type 0x54, the force of a weapon kill)
    enum { kWeaponKillForce = 0x54 };

    union Argument
    {
        HitData* pHitData;
        bool bValue;
    };

    uint32_t eType;             // 00
    Argument Arguments[15];     // 08
};

static_assert(sizeof(BSPackedTask) == 0x80, "BSPackedTask is 0x80 bytes");

// src: PC_PDB_2019 (BSTMessageQueue<BSPackedTask>)
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    // src: PC_PDB_2019 0x140d51cd0 (BSTCommonMessageQueue<BSPackedTask>::Push, slot 1 of the queue tables)
    virtual bool Push(const T& arMessage);
};

// src: PC_PDB_2019 (BSPackedTaskQueue, the class of the three queues of TaskQueueInterface)
// src: reasoned layout (a message queue of packed tasks)
class BSPackedTaskQueue : public BSTMessageQueue<BSPackedTask>
{
};

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

extern "C" bool TaskQueueInterface_bActive;              // when clear, every task runs at once instead of being queued
extern "C" unsigned int TaskQueueInterface_ThreadID;      // id of the thread on which tasks run at once instead of being queued
extern "C" BSSpinLock ActiveQueueLock_2;        // ActiveQueueLock: guards the active queue

// src: PC_PDB_2019 (TaskQueueInterface; 0x18 bytes)
class TaskQueueInterface
{
public:
    void QueueWeaponKillForce(const HitData& arHitData);

    // src: PC_PDB_2019 0x140d60440
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // src: reasoned name (puts a task on the active queue; the task runs at once instead when tasks are not
    // queued, on the thread with the stored id, or when the queue does not take it)
    void QueueTask(const BSPackedTask& arTask)
    {
        bool bQueued = false;
        if (TaskQueueInterface_bActive) {
            // Q14: the thread id is read into a local inside the flag test, before the call; compared in place it
            // is read after GetCurrentThreadId returns, and read into a local ahead of the flag test the register
            // that holds it is saved in the prologue instead of around the call.
            const unsigned int uiTaskThreadID = TaskQueueInterface_ThreadID;
            if (uiTaskThreadID != GetCurrentThreadId()) {
                // Hold the lock of the active queue while the task is put on it.
                BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(ActiveQueueLock_2);
                bQueued = pActiveQueue->Push(arTask);
            }
        }
        if (!bQueued)
            TaskUnpackFunc(arTask);
    }

    BSPackedTaskQueue* pQueue;              // 00
    BSPackedTaskQueue* pSecondaryQueue;     // 08
    BSPackedTaskQueue* pActiveQueue;        // 10
};

// src: PC_PDB_2019 0x140d5ddc0
// Queues the force of a weapon kill: the task carries a copy of the hit and whether its source is a projectile.
void TaskQueueInterface::QueueWeaponKillForce(const HitData& arHitData)
{
    // Start from a cleared task of the weapon kill force type.
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = BSPackedTask::kWeaponKillForce;
    // The task keeps its own copy of the hit.
    task.Arguments[0].pHitData = new HitData(arHitData);
    // Look up the source of the hit and note whether it is a projectile.
    // Q14: the looked-up pointer is handed by value to a second holder that owns the release; one owning holder
    // handed straight to the lookup is re-read from the stack before the release and takes other saved registers.
    BSScopedHandleRef<TESObjectREFR> spsourceRef(LookupRefByHandle(arHitData.hSourceRef));
    task.Arguments[1].bValue = spsourceRef && spsourceRef->AsProjectile();
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueWeaponKillForce

// @f4 0x140d5df60
namespace ns_TaskQueueInterface_QueueSwapTextures {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSwapTextures(RefObject_1* a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x5a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSwapTextures(RefObject_1* a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5a;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSwapTextures

// @f4 0x140d5e030
namespace ns_TaskQueueInterface_QueueCullPlayerGeometry {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct UIMessage {
    uint32_t type;
    uint32_t unk04;
    bool first;
    uint8_t unk09[7];
    bool second;
    uint8_t unk11[0x6f];
};

extern bool TaskQueueInterface_bActive;
extern DWORD TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

class MessageQueue {
public:
    virtual void Unk00();
    virtual bool Post(UIMessage* message);
};

void TaskQueueInterface_TaskUnpackFunc(UIMessage* message);

struct UIBridge {
    void TaskQueueInterface_QueueCullPlayerGeometry(bool first, bool second);

    uint8_t unk00[0x10];
    MessageQueue* queue;
};

// Sends message 0x5b, queued from other threads.
void UIBridge::TaskQueueInterface_QueueCullPlayerGeometry(bool first, bool second) {
    UIMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x5b;
    message.first = first;
    message.second = second;
    if (TaskQueueInterface_bActive) {
        DWORD owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
        bool posted;
        {
            BSAutoLock lock(&ActiveQueueLock_2);
            posted = queue->Post(&message);
        }
        if (posted) {
            return;
        }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueCullPlayerGeometry

// @f4 0x140d5e100
namespace ns_TaskQueueInterface_QueueVATSEffectHighlight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted0 { volatile long refCount; };
struct Counted8 { uint64_t unk00; volatile long refCount; };

template <class T>
struct Ptr {
    Ptr(const Ptr& a_other) : ptr(a_other.ptr) {}
    T* ptr;
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Counted0* first;    // +0x08
    Counted8* second;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueVATSEffectHighlight(Counted0* const& a_first, Counted8* const& a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x5c with new references to both objects; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueVATSEffectHighlight(Counted0* const& a_first, Counted8* const& a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5c;
    if (a_first) {
        _InterlockedIncrement(&a_first->refCount);
    }
    task.first = a_first;
    if (a_second) {
        _InterlockedIncrement(&a_second->refCount);
    }
    task.second = a_second;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueVATSEffectHighlight

// @f4 0x140d5e380
namespace ns_TaskQueueInterface_QueueTintScenegraph {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject* arg1;   // +0x08
    float f0;        // +0x10
    uint32_t pad14;
    float f1;        // +0x18
    uint32_t pad1c;
    float f2;        // +0x20
    uint32_t pad24;
    float f3;        // +0x28
    uint8_t rest[0x54];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTintScenegraph(RefObject* a_object, const float* a_values);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x5f with the object and four values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueTintScenegraph(RefObject* a_object, const float* a_values)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5f;
    task.arg1 = a_object;
    task.f0 = a_values[0];
    task.f1 = a_values[1];
    task.f2 = a_values[2];
    task.f3 = a_values[3];
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueTintScenegraph

// @f4 0x140d5e550
namespace ns_TaskQueueInterface_QueueShowPipboy {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueShowPipboy(uint32_t a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x65 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueShowPipboy(uint32_t a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x65;
    task.arg1 = a_arg1;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueShowPipboy

// @f4 0x140d5e790
namespace ns_TaskQueueInterface_QueueSetTimeSlowdown {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float first;     // +0x08
    uint32_t pad0c;
    float second;    // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetTimeSlowdown(float a_first, float a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x68 with two values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetTimeSlowdown(float a_first, float a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x68;
    task.first = a_first;
    task.second = a_second;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetTimeSlowdown

// @f4 0x140d5e930
namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct Ref {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref* object;   // +0x08
    bool first;          // +0x10
    uint8_t pad11[7];
    void* other;         // +0x18
    bool second;         // +0x20
    uint8_t pad21[7];
    bool third;          // +0x28
    uint8_t rest[0x57];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSyncPowerArmorFurnitureVisuals(Ref* a_object, bool a_first, void* a_other, bool a_second, bool a_third);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x6a with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSyncPowerArmorFurnitureVisuals(Ref* a_object, bool a_first, void* a_other, bool a_second, bool a_third)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6a;
    task.object = a_object;
    task.first = a_first;
    task.other = a_other;
    task.second = a_second;
    task.third = a_third;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals

// @f4 0x140d5ea30
namespace ns_TaskQueueInterface_QueueAddFollower {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint32_t pad0c;
    uint32_t arg2;   // +0x10
    uint32_t pad14;
    float arg3;      // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddFollower(const uint32_t& a_first, const uint32_t& a_second, float a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x6b with two ids and a value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAddFollower(const uint32_t& a_first, const uint32_t& a_second, float a_value)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6b;
    task.arg1 = a_first;
    task.arg2 = a_second;
    task.arg3 = a_value;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddFollower

// @f4 0x140d5ebd0
namespace ns_TaskQueueInterface_QueueCallForHelp {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    void* arg2;        // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueCallForHelp(TESObjectREFR* a_ref, void* a_arg);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x6d with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueCallForHelp(TESObjectREFR* a_ref, void* a_arg)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6d;
    task.handle = a_ref->GetHandle().handle.handle;
    task.arg2 = a_arg;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueCallForHelp

// @f4 0x140d5ecb0
namespace ns_TaskQueueInterface_QueueAddActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref2 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;          // +0x08
    uint32_t pad0c;
    Ref2* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddActiveEffect(const uint32_t& a_id, Ref2* a_other);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x6e with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueAddActiveEffect(const uint32_t& a_id, Ref2* a_other)
{
    _InterlockedIncrement(&a_other->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6e;
    task.id = a_id;
    task.other = a_other;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddActiveEffect

// @f4 0x140d5ed80
namespace ns_TaskQueueInterface_QueueRemoveActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref {
    bool TestFlag(uint32_t a_bit) const { return ((flags >> a_bit) & 1) != 0; }

    uint64_t unk00;
    volatile long refCount;   // +0x08
    uint8_t unk0c[0x84 - 0x0c];
    uint32_t flags;           // +0x84
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;         // +0x08
    uint32_t pad0c;
    Ref* object;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveActiveEffect(const uint32_t& a_id, Ref* a_object);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Marks the object queued (flag bit 30) and packs task 0x6f once; queues it unless on the owning thread, else runs it.
void TaskQueueInterface::QueueRemoveActiveEffect(const uint32_t& a_id, Ref* a_object)
{
    if (a_object->TestFlag(30)) {
        return;
    }
    a_object->flags |= 0x40000000;
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6f;
    task.id = a_id;
    task.object = a_object;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock_2);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveActiveEffect
