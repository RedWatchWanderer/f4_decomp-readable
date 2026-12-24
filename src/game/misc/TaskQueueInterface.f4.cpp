// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x140d597d0
namespace ns_TaskQueueInterface_QueueActorKnockParalyze {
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
    void QueueActorKnockParalyze(Ref1* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0xb with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorKnockParalyze(Ref1* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0xb;
    task.object = a_object;
    task.flag = a_flag;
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
}   // namespace ns_TaskQueueInterface_QueueActorKnockParalyze

// @f4 0x140d599c0
namespace ns_TaskQueueInterface_QueueActorClearKnock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	Actor* pActor;
	bool bQueryMobilityForKnockState;
	unsigned char Data[0x80 - 0x11];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive_global;
extern unsigned int TaskQueueInterface_ThreadID_global;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID_global;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_2_global;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_CLEAR_KNOCK = 0x0c
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d599c0
void TaskQueueInterface::QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState)
{
	if (apActor)
	{
		BSPackedTask task;
		task.eType = TASK_ACTOR_CLEAR_KNOCK;
		task.pActor = apActor;
		task.bQueryMobilityForKnockState = aQueryMobilityForKnockState;
		apActor->IncRefCount();
		if (TaskQueueInterface_bActive_global && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(ActiveQueueLock_2_global);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace ns_TaskQueueInterface_QueueActorClearKnock

// @f4 0x140d59aa0
namespace ns_TaskQueueInterface_QueueActorUpdateModel {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool TaskQueueInterface_bActive;              // tasks may be queued
extern uint32_t TaskQueueInterface_ThreadID;          // main thread id
extern BSSpinLock ActiveQueueLock_2;        // task queue lock
class Actor {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long m_uiRefCount;   // 28
};
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }
    uint32_t eType;          // 00
    uint32_t pad04;
    void* pData;             // 08
    uint32_t uiData;         // 10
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
class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);   // 08
};
class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    void QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags);
    BSPackedTaskQueue* pQueue;            // 00
    BSPackedTaskQueue* pSecondaryQueue;   // 08
    BSPackedTaskQueue* pActiveQueue;      // 10
};

// src: PC_PDB_2019 0x140d59aa0
void TaskQueueInterface::QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags) {
    BSPackedTask task;
    task.eType = 0x4d;
    task.pData = &arActor;
    task.uiData = ausUpdateFlags;
    arActor.IncRefCount();
    if (TaskQueueInterface_bActive) {
        const uint32_t uiMainThread = TaskQueueInterface_ThreadID;
        if (uiMainThread != GetCurrentThreadId()) {
        bool bQueued;
        {
            BSAutoLock<BSSpinLock> kLock(ActiveQueueLock_2);
            bQueued = pActiveQueue->QueueTask(task);
        }
        if (bQueued)
            return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorUpdateModel

// @f4 0x140d59b70
namespace ns_TaskQueueInterface_QueueActorGreetPlayer {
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

struct Form {
    uint8_t unk00[0x14];
    uint32_t formID;   // +0x14
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t formID;     // +0x08
    uint32_t pad0c;
    uint32_t handle;     // +0x10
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
    void QueueActorGreetPlayer(TESObjectREFR* a_ref, Form* a_form);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x60 with the form's id (0 without one) and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueActorGreetPlayer(TESObjectREFR* a_ref, Form* a_form)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x60;
    const uint32_t formID = a_form ? a_form->formID : 0;
    task.formID = formID;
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
}   // namespace ns_TaskQueueInterface_QueueActorGreetPlayer

// @f4 0x140d59d60
namespace ns_TaskQueueInterface_QueueActorStopCombat {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive_global;
extern unsigned int TaskQueueInterface_ThreadID_global;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID_global;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_2_global;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_STOP_COMBAT = 0x62
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorStopCombat(Actor& arActor);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d59d60
void TaskQueueInterface::QueueActorStopCombat(Actor& arActor)
{
	BSPackedTask task;
	task.eType = TASK_ACTOR_STOP_COMBAT;
	task.hRef = arActor.GetHandle();
	if (TaskQueueInterface_bActive_global && !IsMainThread())
	{
		bool queued;
		{
			BSAutoLock<BSSpinLock> lock(ActiveQueueLock_2_global);
			queued = pActiveQueue->Queue(task);
		}
		if (queued)
		{
			return;
		}
	}
	TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorStopCombat

// @f4 0x140d59e30
namespace ns_TaskQueueInterface_QueueCombatEvent {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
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
    void QueueCombatEvent(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x63 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueCombatEvent(const uint32_t& a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x63;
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
}   // namespace ns_TaskQueueInterface_QueueCombatEvent

// @f4 0x140d5a090
namespace ns_TaskQueueInterface_QueueHavokAdd {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct RefCounted {
    uint64_t unk00;
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    RefCounted* source;
    RefCounted* target;
    uint32_t value;
    uint32_t unk1c;
    uint32_t extra;
    uint8_t unk24[0x5c];
};

class EventSink {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct EventDispatcher {
    void TaskQueueInterface_QueueHavokAdd(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra);

    uint8_t unk00[0x10];
    EventSink* sink;
};

// Sends event 0x10 for source and target, queueing it unless the sink handles it immediately.
void EventDispatcher::TaskQueueInterface_QueueHavokAdd(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra) {
    if (!source) {
        return;
    }
    _InterlockedIncrement(&source->refCount);
    if (target) {
        _InterlockedIncrement(&target->refCount);
    }
    GameEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x10;
    event.source = source;
    event.target = target;
    event.value = value;
    event.extra = extra;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&ActiveQueueLock_2);
                handled = sink->Handle(&event);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueHavokAdd

// @f4 0x140d5a260
namespace ns_TaskQueueInterface_QueueHavokMotionChange {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1* object;   // +0x08
    uint32_t value;       // +0x10
    uint32_t pad14;
    bool flag;            // +0x18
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
    void QueueHavokMotionChange(Ref1* a_object, uint32_t a_value, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x1f with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueHavokMotionChange(Ref1* a_object, uint32_t a_value, bool a_flag)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1f;
    task.object = a_object;
    task.value = a_value;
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
}   // namespace ns_TaskQueueInterface_QueueHavokMotionChange

// @f4 0x140d5a8c0
namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest {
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
    void QueueHavokCollisionGroupChangeForFlyActionRequest(Ref1* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x46 with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueHavokCollisionGroupChangeForFlyActionRequest(Ref1* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x46;
    task.object = a_object;
    task.flag = a_flag;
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
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest

// @f4 0x140d5ab40
namespace ns_TaskQueueInterface_QueueCharConBumperState {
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
    void QueueCharConBumperState(RefObject_1* a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x44 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueCharConBumperState(RefObject_1* a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x44;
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
}   // namespace ns_TaskQueueInterface_QueueCharConBumperState

// @f4 0x140d5acd0
namespace ns_TaskQueueInterface_QueueClothScaleSkinBones {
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

struct RefObject {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject* arg1;   // +0x08
    uint32_t handle;   // +0x10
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
    void QueueClothScaleSkinBones(RefObject* a_object, TESObjectREFR* a_ref);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x59 with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueClothScaleSkinBones(RefObject* a_object, TESObjectREFR* a_ref)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x59;
    task.arg1 = a_object;
    task.handle = a_ref->GetHandle().handle.handle;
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
}   // namespace ns_TaskQueueInterface_QueueClothScaleSkinBones

// @f4 0x140d5ae70
namespace ns_TaskQueueInterface_QueueAttachAnimationObject {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x30];
    volatile long refCount;   // +0x30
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
    void QueueAttachAnimationObject(RefObject_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x72 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueAttachAnimationObject(RefObject_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x72;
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
}   // namespace ns_TaskQueueInterface_QueueAttachAnimationObject

// @f4 0x140d5c020
namespace ns_TaskQueueInterface_QueueActorSetWorldCharController {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct Ref2 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1* object;   // +0x08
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
    void QueueActorSetWorldCharController(Ref1* a_object, Ref2* a_other);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x2b with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorSetWorldCharController(Ref1* a_object, Ref2* a_other)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    if (a_other) {
        _InterlockedIncrement(&a_other->refCount);
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2b;
    task.object = a_object;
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
}   // namespace ns_TaskQueueInterface_QueueActorSetWorldCharController

// @f4 0x140d5c100
namespace ns_TaskQueueInterface_QueueDeleteActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class ActiveEffect {
public:
    void ClearTarget();

    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    ActiveEffect* effect;   // +0x08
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
    void QueueDeleteActiveEffect(ActiveEffect* a_effect);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Holds a new reference to the effect, clears its target and packs task 0x2d with it; queues it unless on the owning
// thread, else runs it now.
void TaskQueueInterface::QueueDeleteActiveEffect(ActiveEffect* a_effect)
{
    if (!a_effect) {
        return;
    }
    _InterlockedIncrement(&a_effect->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2d;
    task.effect = a_effect;
    a_effect->ClearTarget();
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
}   // namespace ns_TaskQueueInterface_QueueDeleteActiveEffect

// @f4 0x140d5c1d0
namespace ns_TaskQueueInterface_QueueRemoveSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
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
    void QueueRemoveSpell(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x55 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveSpell(const uint32_t& a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x55;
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
}   // namespace ns_TaskQueueInterface_QueueRemoveSpell

// @f4 0x140d5c370
namespace ns_TaskQueueInterface_QueueSetDisplacementSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Target {
    uint8_t unk000[0x1b0];
    void* loaded;   // +0x1b0
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;           // +0x08
    uint32_t pad0c;
    Target* target;  // +0x10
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
    void QueueSetDisplacementSpell(const uint32_t& a_id, Target* a_target);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x71 for a loaded target; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetDisplacementSpell(const uint32_t& a_id, Target* a_target)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    if (!a_target || !a_target->loaded) {
        return;
    }
    task.type = 0x71;
    task.id = a_id;
    task.target = a_target;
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
}   // namespace ns_TaskQueueInterface_QueueSetDisplacementSpell

// @f4 0x140d5c450
namespace ns_TaskQueueInterface_QueueNonActorMagicCasterUpdate {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

class BSExtraData;
class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

struct ReadLockGuard {
    BSReadWriteLock* target;
    explicit ReadLockGuard(BSReadWriteLock* l) : target(l) { target->LockForRead(); }
    ~ReadLockGuard() { if (target) target->UnlockRead(); }
};

struct ExtraDataHolder {
    unsigned char unk0[8];
    BaseExtraList extraList;
    unsigned char unk10[0x17];
    BSReadWriteLock lock;
};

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
    unsigned char unk0[0x100];
    ExtraDataHolder* extra;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TESObjectREFR_IsCellAttached(TESObjectREFR* r);

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
    unsigned int unk0C;
    float f;
    unsigned char unk14[0x6C];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueNonActorMagicCasterUpdate(TESObjectREFR* refr, float f);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5c450
void TaskQueueInterface::QueueNonActorMagicCasterUpdate(TESObjectREFR* refr, float f) {
    BSExtraData* ed;
    {
        ExtraDataHolder* eh = refr->extra;
        ReadLockGuard guard(&eh->lock);
        ed = eh->extraList.GetExtraData(0x31);
    }
    if (!ed || !TESObjectREFR_IsCellAttached(refr)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x73;
    task.h = refr->GetHandle();
    task.f = f;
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
}   // namespace ns_TaskQueueInterface_QueueNonActorMagicCasterUpdate

// @f4 0x140d5c6e0
namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref* object;   // +0x08
    uint32_t value;      // +0x10
    uint32_t pad14;
    bool first;          // +0x18
    uint8_t pad19[7];
    bool second;         // +0x20
    uint8_t rest[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAttachDetachCastingAudioVisuals(Ref* a_object, uint32_t a_value, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x32 with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAttachDetachCastingAudioVisuals(Ref* a_object, uint32_t a_value, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x32;
    task.object = a_object;
    task.value = a_value;
    task.second = a_second;
    task.first = a_first;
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
}   // namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals

// @f4 0x140d5c7d0
namespace ns_TaskQueueInterface_QueueClearShaderReferenceEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

class Source {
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
    virtual Counted* GetCounted();   // +0x208

    uint8_t unk08[0x30];
    uint32_t value;      // +0x38
    uint8_t unk3c[0xf0 - 0x3c];
    void* second;        // +0xf0
    void* first;         // +0xf8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;      // +0x08
    uint32_t pad0c;
    void* first;         // +0x10
    void* second;        // +0x18
    Counted* counted;   // +0x20
    uint8_t rest[0x58];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueClearShaderReferenceEffect(Source* a_source);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x34 from the source (with a new reference to its counted object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueClearShaderReferenceEffect(Source* a_source)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x34;
    task.value = a_source->value;
    task.first = a_source->first;
    task.second = a_source->second;
    Counted* counted = a_source->GetCounted();
    if (counted) {
        _InterlockedIncrement(&counted->refCount);
    }
    task.counted = counted;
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
}   // namespace ns_TaskQueueInterface_QueueClearShaderReferenceEffect

// @f4 0x140d5c8c0
namespace ns_TaskQueueInterface_QueueForceWeather {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint64_t arg1;   // +0x08
    bool arg2;   // +0x10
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
    void QueueForceWeather(uint64_t a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x35 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueForceWeather(uint64_t a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x35;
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
}   // namespace ns_TaskQueueInterface_QueueForceWeather

// @f4 0x140d5c990
namespace ns_TaskQueueInterface_QueueKillHazard {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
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
    void QueueKillHazard(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x36 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueKillHazard(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x36;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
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
}   // namespace ns_TaskQueueInterface_QueueKillHazard

// @f4 0x140d5ca80
namespace ns_TaskQueueInterface_QueueInitializeHazard3D {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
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
    void QueueInitializeHazard3D(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x37 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueInitializeHazard3D(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x37;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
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
}   // namespace ns_TaskQueueInterface_QueueInitializeHazard3D

// @f4 0x140d5cc60
namespace ns_TaskQueueInterface_QueueUpdateHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    float value;       // +0x10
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
    void QueueUpdateHazardLight(Hazard* a_hazard, float a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x39 with the hazard's handle and the value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueUpdateHazardLight(Hazard* a_hazard, float a_value)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x39;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
    task.value = a_value;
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
}   // namespace ns_TaskQueueInterface_QueueUpdateHazardLight

// @f4 0x140d5cd70
namespace ns_TaskQueueInterface_QueueDetachHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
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
    void QueueDetachHazardLight(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x3a with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueDetachHazardLight(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3a;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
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
}   // namespace ns_TaskQueueInterface_QueueDetachHazardLight

// @f4 0x140d5ce60
namespace ns_TaskQueueInterface_QueueActorSetFlyState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_1* arg1;   // +0x08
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
    void QueueActorSetFlyState(RefObject_1* a_arg1, uint32_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x3c with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueActorSetFlyState(RefObject_1* a_arg1, uint32_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3c;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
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
}   // namespace ns_TaskQueueInterface_QueueActorSetFlyState

// @f4 0x140d5cf30
namespace ns_TaskQueueInterface_QueueRemoveDecal {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    bool arg2;   // +0x10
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
    void QueueRemoveDecal(uint32_t a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x3d with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveDecal(uint32_t a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3d;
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
}   // namespace ns_TaskQueueInterface_QueueRemoveDecal

// @f4 0x140d5f040
namespace ns_TaskQueueInterface_QueueReplaceHeadPart {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;       // +0x08
    uint32_t pad0c;
    void* first;       // +0x10
    void* second;      // +0x18
    uint8_t rest[0x60];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueReplaceHeadPart(const uint32_t& a_id, void* a_first, void* a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x75 with the id and two pointers; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueReplaceHeadPart(const uint32_t& a_id, void* a_first, void* a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x75;
    task.id = a_id;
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
}   // namespace ns_TaskQueueInterface_QueueReplaceHeadPart

// @f4 0x140d5f820
namespace ns_TaskQueueInterface_QueueSetLightState {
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
    void QueueSetLightState(RefObject_1* a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x79 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetLightState(RefObject_1* a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x79;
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
}   // namespace ns_TaskQueueInterface_QueueSetLightState

// @f4 0x140d5f8f0
namespace ns_TaskQueueInterface_QueueAddOrRemoveLight {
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
    bool arg2;         // +0x10
    uint8_t pad11[7];
    bool arg3;         // +0x18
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
    void QueueAddOrRemoveLight(TESObjectREFR* a_ref, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x7a with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAddOrRemoveLight(TESObjectREFR* a_ref, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7a;
    task.handle = a_ref->GetHandle().handle.handle;
    task.arg2 = a_first;
    task.arg3 = a_second;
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
}   // namespace ns_TaskQueueInterface_QueueAddOrRemoveLight

// @f4 0x140d5f9e0
namespace ns_TaskQueueInterface_QueueProjectileCombatHit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct HandleObject {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    HandleObject* source;
    HandleObject* target;
    uint8_t unk18[0x68];
};

class EventSink {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct EventDispatcher {
    void TaskQueueInterface_QueueProjectileCombatHit(HandleObject* source, HandleObject* target);

    uint8_t unk00[0x10];
    EventSink* sink;
};

// Sends event 0x7b for source and target, queueing it unless the sink handles it immediately.
void EventDispatcher::TaskQueueInterface_QueueProjectileCombatHit(HandleObject* source, HandleObject* target) {
    GameEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x7b;
    event.source = source;
    event.target = target;
    _InterlockedIncrement(&source->refCount);
    if (target) {
        _InterlockedIncrement(&target->refCount);
    }
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&ActiveQueueLock_2);
                handled = sink->Handle(&event);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueProjectileCombatHit

// @f4 0x140d5fac0
namespace ns_TaskQueueInterface_QueueApplyMaterialSwap {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref* object;   // +0x08
    void* other;         // +0x10
    float value;         // +0x18
    uint32_t pad1c;
    bool first;          // +0x20
    uint8_t pad21[7];
    bool second;         // +0x28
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
    void QueueApplyMaterialSwap(Ref* a_object, void* a_other, float a_value, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// Packs task 0x7c with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueApplyMaterialSwap(Ref* a_object, void* a_other, float a_value, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7c;
    task.object = a_object;
    task.other = a_other;
    task.value = a_value;
    task.first = a_first;
    task.second = a_second;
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
}   // namespace ns_TaskQueueInterface_QueueApplyMaterialSwap

// @f4 0x140d60040
namespace ns_TaskQueueInterface_QueueProjectile3DLoaded {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Projectile : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_2;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_PROJECTILE_3D_LOADED = 0x87
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueProjectile3DLoaded(Projectile* apProjectileRef);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d60040
void TaskQueueInterface::QueueProjectile3DLoaded(Projectile* apProjectileRef)
{
	if (apProjectileRef)
	{
		BSPackedTask task;
		task.eType = TASK_PROJECTILE_3D_LOADED;
		task.hRef = apProjectileRef->GetHandle();
		if (TaskQueueInterface_bActive && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(ActiveQueueLock_2);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace ns_TaskQueueInterface_QueueProjectile3DLoaded

// @f4 0x140d602c0
namespace ns_TaskQueueInterface_Shutdown {
// src: PC_PDB_2019 TaskQueueInterface::Shutdown

namespace BSJobs {
class JobList {
public:
    ~JobList();
};
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

struct TaskQueueEntry {
    NiRefObject* ptr;
    TaskQueueEntry* next;
};

struct TaskQueueMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    uint64_t pad18;
    TaskQueueEntry* entries;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern TaskQueueMap ForcedDeferredCellNodes_at_8;
extern BSJobs::JobList* pSJobList;
extern void* TaskQueueInterface_pInstance;
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode(void* a, void* b);
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) : prev(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~AutoMemContext() { etMemContextS_2 = prev; }
};

static inline void FreeMemory(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void TaskQueueInterface::Shutdown()
{
    AutoMemContext ctx(0x57);

    if (ForcedDeferredCellNodes_at_8.entries) {
        uint32_t count = ForcedDeferredCellNodes_at_8.capacity;
        TaskQueueEntry* entry = ForcedDeferredCellNodes_at_8.entries;
        while (count--) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode(entry, entry);
                NiRefObject* obj = entry->ptr;
                entry->next = 0;
                if (obj) {
                    obj->DecRefCount();
                }
            }
            ++entry;
        }
        FreeMemory(ForcedDeferredCellNodes_at_8.entries);
        ForcedDeferredCellNodes_at_8.entries = 0;
        ForcedDeferredCellNodes_at_8.capacity = 0;
    } else {
        ForcedDeferredCellNodes_at_8.capacity = 0;
    }
    ForcedDeferredCellNodes_at_8.freeCount = 0;
    ForcedDeferredCellNodes_at_8.lastFree = 0;

    BSJobs::JobList* jobList = pSJobList;
    if (jobList) {
        jobList->~JobList();
        FreeMemory(jobList);
        pSJobList = 0;
    }

    void* aux = TaskQueueInterface_pInstance;
    if (aux) {
        FreeMemory(aux);
    }
    TaskQueueInterface_pInstance = 0;
}
}   // namespace ns_TaskQueueInterface_Shutdown

// @f4 0x140d64280
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS_2; etMemContextS_2 = value; }
    ~TagScope() { etMemContextS_2 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(context, &container->list.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor
