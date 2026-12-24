// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstdint>
#include <cstring>
#include <emmintrin.h>
#include "Actor.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x140d57f00
namespace ns_lambda_3917b636_operator_call_TaskQueueInterface {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_TaskQueueInterface(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TaskQueueInterface

// @f4 0x140d57f50
namespace ns_lambda_4b841932_operator_call_TaskQueueInterface {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_TaskQueueInterface(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TaskQueueInterface

// @f4 0x140d57fa0
namespace ns_TaskQueueInterface_ProcessQueues {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};

struct BSPackedTask {
  unsigned __int64 data[16];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual bool QueueTask(const BSPackedTask &arTask);
  virtual void Unused2();
  virtual void Unused3();
  virtual bool GetNextTask(BSPackedTask &arTask);
  char queueData[0x10];
  unsigned __int64 uiQueuedBytes;
  char queueData2[0x8];
  void (*pUnpackFunc)(const BSPackedTask &arTask);
};

extern float BSPrecisionTimer_fFrequencyMS;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  bool ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations);
};

// src: PC_PDB_2019 0x140d57fa0
bool TaskQueueInterface::ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations) {
  unsigned int uiEmptyQueues = 0;
  __int64 iStartTime = BSPrecisionTimer::GetTimer();
  unsigned int uiIterations = 0;
  __int64 iBudget = (__int64)(BSPrecisionTimer_fFrequencyMS * afBudgetMS);
  do {
    unsigned thread = GetCurrentThreadId();
    long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&ActiveQueueLock_2.lockCount));
    if (ActiveQueueLock_2.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SafeSleep backoff;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        backoff.Wait();
      }
      ActiveQueueLock_2.owningThread = thread;
      _mm_mfence();
    }
    TaskQueueInterface_ThreadID = GetCurrentThreadId();
    BSPackedTaskQueue *pqueue = pActiveQueue;
    pActiveQueue = pqueue == pQueue ? pSecondaryQueue : pQueue;
    ActiveQueueLock_2.Unlock();
    if (!pqueue->uiQueuedBytes) {
      ++uiEmptyQueues;
    } else {
      BSPackedTask task;
      memset(&task, 0, sizeof(task));
      bool bmore;
      do {
        bmore = pqueue->GetNextTask(task);
        if (bmore)
          pqueue->pUnpackFunc(task);
      } while (bmore);
      uiEmptyQueues = 1;
    }
  } while (uiEmptyQueues < 2 && ++uiIterations < auiMaxIterations &&
           BSPrecisionTimer::GetTimer() - iStartTime <= iBudget);
  TaskQueueInterface_ThreadID = 0;
  return uiEmptyQueues >= 2;
}
}   // namespace ns_TaskQueueInterface_ProcessQueues

// @f4 0x140d5b030
namespace ns_TaskQueueInterface_QueueRemoveWeapon {
// src: PC_PDB_2019 0x140d5b030

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorStub {
    uint8_t u0[0x28];
    volatile long refCount;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    ActorStub* actor;
    void* weapon;
    BGSEquipIndex equipIdx;
    uint8_t u1C[0x80 - 0x1C];
};
}  // namespace

extern "C" {
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueRemoveWeapon(ActorStub* apActor, void* apWeapon, BGSEquipIndex aEquipIndex);
};

void TaskQueueInterface::QueueRemoveWeapon(ActorStub* apActor, void* apWeapon, BGSEquipIndex aEquipIndex) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x13;
    task.actor = apActor;
    task.weapon = apWeapon;
    task.equipIdx = aEquipIndex;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock_2.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveWeapon

// @f4 0x140d5b120
namespace ns_TaskQueueInterface_QueueReparentWeapon {
// src: PC_PDB_2019 0x140d5b120

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorStub {
    uint8_t u0[0x28];
    volatile long refCount;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    ActorStub* actor;
    const void* weapon;
    BGSEquipIndex equipIdx;
    uint32_t u1C;
    bool drawn;
    uint8_t u21[0x80 - 0x21];
};
}  // namespace

extern "C" {
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueReparentWeapon(ActorStub* apActor, const void* apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn);
};

void TaskQueueInterface::QueueReparentWeapon(ActorStub* apActor, const void* apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn) {
    if (!apActor || !apWeapon) {
        return;
    }
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x14;
    task.drawn = abDrawn;
    task.actor = apActor;
    task.weapon = apWeapon;
    task.equipIdx = aEquipIndex;
    _InterlockedIncrement(&apActor->refCount);
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock_2.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueReparentWeapon

// @f4 0x140d5b220
namespace ns_TaskQueueInterface_QueueAttachTorch {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A four-byte value passed and stored by value.
struct EventValue
{
	uint32_t m_value;
};

// A queued script event, 0x80 bytes: the kind at +0, the source's handle at +8, the target at +0x10 and a value at
// +0x18; the rest is zero here.
struct QueuedEvent
{
	uint32_t m_kind;
	uint32_t m_unk04;
	uint32_t m_handle;
	uint32_t m_unk0C;
	void* m_target;
	EventValue m_value;
	uint32_t m_unk1C;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	void* m_unk68;
	void* m_unk70;
	void* m_unk78;
};

// The handler that may take the event at once (its second virtual).
class EventHandler
{
public:
	virtual void Unk00();
	virtual bool HandleEvent(QueuedEvent* a_event);
};

struct EventSource;

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

const uint32_t* TESObjectREFR_GetHandle(EventSource* a_source, uint32_t* a_handle);
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);
void TaskQueueInterface_TaskUnpackFunc(QueuedEvent* a_event);

inline bool IsOtherThread()
{
	uint32_t owner = TaskQueueInterface_ThreadID;
	return owner != GetCurrentThreadId();
}

struct EventDispatcher
{
	void* m_unk00;
	void* m_unk08;
	EventHandler* m_handler;

	void TaskQueueInterface_QueueAttachTorch(EventSource* a_source, void* a_target, EventValue a_value);
};

// Builds an event of kind 0x30 for a source and a target; when events are handled at once and this is not the
// thread that owns the queue, the handler is offered it under the global lock; otherwise, or when the handler
// declines it, it is queued.
void EventDispatcher::TaskQueueInterface_QueueAttachTorch(EventSource* a_source, void* a_target, EventValue a_value)
{
	if (!a_source || !a_target)
		return;

	QueuedEvent event;
	memset(&event, 0, sizeof(event));
	event.m_kind = 0x30;
	uint32_t handle;
	event.m_handle = *TESObjectREFR_GetHandle(a_source, &handle);
	event.m_target = a_target;
	event.m_value = a_value;

	if (TaskQueueInterface_bActive && IsOtherThread())
	{
		BSSpinLock_Lock(&ActiveQueueLock_2, 0);
		bool handled = m_handler->HandleEvent(&event);
		uint32_t count = ActiveQueueLock_2.lockCount;
		uint32_t next = count - 1;
		if (next == 0)
		{
			ActiveQueueLock_2.owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&ActiveQueueLock_2.lockCount, next, count);
		}
		else
		{
			_InterlockedDecrement((long*)&ActiveQueueLock_2.lockCount);
		}
		if (handled)
			return;
	}
	TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueAttachTorch

// @f4 0x140d5b320
namespace ns_TaskQueueInterface_QueueAttachAmmo {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A four-byte value passed and stored by value.
struct EventValue
{
	uint32_t m_value;
};

// A queued script event, 0x80 bytes: the kind at +0, the source's handle at +8, the target at +0x10 and a value at
// +0x18; the rest is zero here.
struct QueuedEvent
{
	uint32_t m_kind;
	uint32_t m_unk04;
	uint32_t m_handle;
	uint32_t m_unk0C;
	void* m_target;
	EventValue m_value;
	uint32_t m_unk1C;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	void* m_unk68;
	void* m_unk70;
	void* m_unk78;
};

// The handler that may take the event at once (its second virtual).
class EventHandler
{
public:
	virtual void Unk00();
	virtual bool HandleEvent(QueuedEvent* a_event);
};

struct EventSource;

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

const uint32_t* TESObjectREFR_GetHandle(EventSource* a_source, uint32_t* a_handle);
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);
void TaskQueueInterface_TaskUnpackFunc(QueuedEvent* a_event);

inline bool IsOtherThread()
{
	uint32_t owner = TaskQueueInterface_ThreadID;
	return owner != GetCurrentThreadId();
}

struct EventDispatcher
{
	void* m_unk00;
	void* m_unk08;
	EventHandler* m_handler;

	void TaskQueueInterface_QueueAttachAmmo(EventSource* a_source, void* a_target, EventValue a_value);
};

// Builds an event of kind 0x2f for a source and a target; when events are handled at once and this is not the
// thread that owns the queue, the handler is offered it under the global lock; otherwise, or when the handler
// declines it, it is queued.
void EventDispatcher::TaskQueueInterface_QueueAttachAmmo(EventSource* a_source, void* a_target, EventValue a_value)
{
	if (!a_source || !a_target)
		return;

	QueuedEvent event;
	memset(&event, 0, sizeof(event));
	event.m_kind = 0x2f;
	uint32_t handle;
	event.m_handle = *TESObjectREFR_GetHandle(a_source, &handle);
	event.m_target = a_target;
	event.m_value = a_value;

	if (TaskQueueInterface_bActive && IsOtherThread())
	{
		BSSpinLock_Lock(&ActiveQueueLock_2, 0);
		bool handled = m_handler->HandleEvent(&event);
		uint32_t count = ActiveQueueLock_2.lockCount;
		uint32_t next = count - 1;
		if (next == 0)
		{
			ActiveQueueLock_2.owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&ActiveQueueLock_2.lockCount, next, count);
		}
		else
		{
			_InterlockedDecrement((long*)&ActiveQueueLock_2.lockCount);
		}
		if (handled)
			return;
	}
	TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueAttachAmmo

// @f4 0x140d5b500
namespace ns_TaskQueueInterface_QueueUpdate3D {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

// The dispatch-enabled flag and the cached main-thread id.  src: reasoned name
extern "C" uint8_t TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;

// The event dispatch lock.  src: reasoned name
struct EventLock
{
    uint32_t m_uOwningThread;   // 0x00
    volatile long m_uLockCount; // 0x04
};
extern "C" EventLock ActiveQueueLock_2;

extern "C" void BSSpinLock_Lock(EventLock* lock, uint32_t spin);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* event);
extern "C" void memset_2(void* destination, int32_t value, size_t size);

// The object that raises the event.  src: reasoned name
struct EventObjectVtbl
{
    void* m_apSlots[0x8c];          // 0x000
    void* (*m_pfnResolve)(void* self);  // 0x460
};

struct EventObject
{
    EventObjectVtbl* m_pVtable;  // 0x00
    uint8_t m_auGap08[0x20];
    volatile long m_uRefCount;   // 0x28
};

// The event record passed to the handlers.  src: reasoned name
struct DispatchEvent
{
    uint32_t m_uType;      // 0x00
    uint32_t m_uField04;   // 0x04
    void* m_pObject;       // 0x08
    uint32_t m_uArgument;  // 0x10
    uint32_t m_uField14;   // 0x14
    uint8_t m_auRest[0x68];  // 0x18
};

// The object that receives the event.  src: reasoned name
struct DispatchVtbl
{
    void* m_pSlot0;
    bool (*m_pfnDispatch)(void* self, DispatchEvent* event);
};

struct DispatchTarget
{
    DispatchVtbl* m_pVtable;
};

struct DispatchOwner
{
    uint8_t m_auGap00[0x10];
    DispatchTarget* m_pTarget;  // 0x10
};

// src: reasoned name — raises the object's event, dispatching it under the lock.
void TaskQueueInterface_QueueUpdate3D(DispatchOwner* self, EventObject* object, uint32_t argument)
{
    if (!object)
        return;
    if (!object->m_pVtable->m_pfnResolve(object))
        return;

    DispatchEvent event;
    memset_2(&event, 0, sizeof(event));
    event.m_uType = 0x16;
    event.m_pObject = object;
    event.m_uArgument = argument;
    _InterlockedIncrement(&object->m_uRefCount);

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread == GetCurrentThreadId())
            goto dispatch_done;

        BSSpinLock_Lock(&ActiveQueueLock_2, 0);

        bool handled = self->m_pTarget->m_pVtable->m_pfnDispatch(self->m_pTarget, &event);

        uint32_t count = ActiveQueueLock_2.m_uLockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            ActiveQueueLock_2.m_uOwningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange(&ActiveQueueLock_2.m_uLockCount, next, count);
        }
        else
        {
            _InterlockedDecrement(&ActiveQueueLock_2.m_uLockCount);
        }

        if (handled)
            return;
    }

dispatch_done:
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueUpdate3D

// @f4 0x140d5b7b0
namespace ns_TaskQueueInterface_QueueCharacterReset3D {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class Actor
{
public:
    char pad000[0x28];
    volatile long refCount;             // 0x28
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    Actor* actor;                       // 0x08
    uint8_t reloadAll;                  // 0x10
    uint8_t pad11[7];
    uint32_t additionalFlags;           // 0x18
    uint32_t pad1c;
    uint32_t excludeFlags;              // 0x20
    char rest[0x80 - 0x24];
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
    void QueueCharacterReset3D(Actor* apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// src: PC_PDB_2019 0x140d5b7b0
void TaskQueueInterface::QueueCharacterReset3D(Actor* apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x19;
    task.actor = apActor;
    task.reloadAll = abReloadAll;
    task.additionalFlags = auiAdditionalFlags;
    task.excludeFlags = auiExcludeFlags;
    if (apActor)
        _InterlockedIncrement(&apActor->refCount);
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
}   // namespace ns_TaskQueueInterface_QueueCharacterReset3D

// @f4 0x140d5b990
namespace ns_TaskQueueInterface_QueueActorSetPosition {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

struct Actor {
    unsigned char unk0[0x28];
    long refCount28;
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    Actor* actor;
    float x;
    unsigned int unk14;
    float y;
    unsigned int unk1C;
    float z;
    unsigned int unk24;
    float f48;
    unsigned int unk2C;
    bool b50;
    unsigned char unk31[7];
    bool b58;
    unsigned char unk39[7];
    void* p60;
    unsigned char unk48[0x38];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueActorSetPosition(Actor* actor, void* p60, const NiPoint3& pos, float f48, bool b50, bool b58);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5b990
void TaskQueueInterface::QueueActorSetPosition(Actor* actor, void* p60, const NiPoint3& pos, float f48, bool b50, bool b58) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1D;
    task.actor = actor;
    task.x = pos.x;
    task.y = pos.y;
    task.z = pos.z;
    task.f48 = f48;
    task.b50 = b50;
    task.b58 = b58;
    task.p60 = p60;
    if (actor) {
        _InterlockedIncrement(&actor->refCount28);
    }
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
}   // namespace ns_TaskQueueInterface_QueueActorSetPosition

// @f4 0x140d5bac0
namespace ns_TaskQueueInterface_QueueActorSetRotation {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

struct Counted
{
    char pad00[0x28];
    volatile long refCount;
};

struct Vec3 { float x, y, z; };

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Counted* target;      // 0x08
    float x;                        // 0x10
    float pad14;
    float y;                        // 0x18
    float pad1c;
    float z;                        // 0x20
    char rest[0x80 - 0x24];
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

    void TaskQueueInterface_QueueActorSetRotation(Counted* target, const Vec3* position);
};

void Owner::TaskQueueInterface_QueueActorSetRotation(Counted* target, const Vec3* position)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x1e;
    request.target = target;
    request.x = position->x;
    request.y = position->y;
    request.z = position->z;
    _InterlockedIncrement(&target->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            ActiveQueueLock_2.Lock();
            bool handled = handler->Handle(&request);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&request);
}
}   // namespace ns_TaskQueueInterface_QueueActorSetRotation

// @f4 0x140d5bd90
namespace ns_TaskQueueInterface_QueueActorTriggerPain {
// TaskQueueInterface_QueueActorTriggerPain: stage a state-change message and hand it to the sink on the
// owning thread; otherwise take the global lock and let the sink decide whether
// the slow path is still required.  // src: reasoned name

struct CountedTarget {
    uint8_t pad[0x28];
    volatile long refCount;             // 0x28
};

struct MsgSink {
    virtual void unusedVirtual() = 0;
    virtual bool submit(void* msg) = 0; // second vtable entry
};

struct Dispatcher {
    uint8_t pad[0x10];
    MsgSink* sink;                      // 0x10
};

struct Msg {
    uint32_t code;                      // 0x00
    uint8_t pad0[4];                    // 0x04
    CountedTarget* target;              // 0x08
    uint8_t valueA;                     // 0x10
    uint8_t pad1[7];                    // 0x11
    uint8_t valueB;                     // 0x18
    uint8_t pad2[0x67];                 // 0x19
};

extern "C" {
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void TaskQueueInterface_TaskUnpackFunc(Msg* msg);
}

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void TaskQueueInterface_QueueActorTriggerPain(Dispatcher* self, CountedTarget* target, uint8_t valueA, uint8_t valueB)
{
    Msg msg;
    memset(&msg, 0, sizeof(msg));
    msg.code = 0x26;
    msg.target = target;
    msg.valueA = valueA;
    msg.valueB = valueB;

    if (target)
        _InterlockedIncrement(&target->refCount);

    if (TaskQueueInterface_bActive) {
        uint32_t mainThreadId = TaskQueueInterface_ThreadID;
        uint32_t currentThreadId = GetCurrentThreadId();
        if (mainThreadId != currentThreadId) {
            BSSpinLock* lock = &ActiveQueueLock_2;
            BSSpinLock_Lock(lock, 0);
            bool handled = self->sink->submit(&msg);
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&msg);
}
}   // namespace ns_TaskQueueInterface_QueueActorTriggerPain

// @f4 0x140d5be80
namespace ns_TaskQueueInterface_QueueActorApplyCriticalStage {
struct BSPackedTask {
    uint32_t taskKind;
    uint32_t field_4;
    Actor* actor;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
};

struct BSPackedTaskQueue {
    virtual void Reserved0() = 0;
    virtual bool Push(const BSPackedTask& task) = 0;
};

struct TaskQueueInterface {
    BSPackedTaskQueue* field_0;
    BSPackedTaskQueue* field_8;
    BSPackedTaskQueue* activeQueue;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* task);

// Queues a critical-stage task for the actor when the queue lock can be taken, otherwise runs it here.
void TaskQueueInterface_QueueActorApplyCriticalStage(TaskQueueInterface* taskQueue, Actor* actor) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.taskKind = 0x27;
    task.actor = actor;
    if (actor) {
        _InterlockedIncrement(reinterpret_cast<long*>(&actor->m_uiRefCount));
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owningThread = TaskQueueInterface_ThreadID;
        if (owningThread != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            const bool queued = taskQueue->activeQueue->Push(task);
            ActiveQueueLock_2.Unlock();
            if (queued) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorApplyCriticalStage

// @f4 0x140d5c2a0
namespace ns_TaskQueueInterface_QueueDispelSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A 32-bit handle to an object.
struct ObjectHandle {
    uint32_t value;
};

struct TaskArguments;

// A task for the main thread: what to do, on which object, with which arguments.
struct QueuedTask {
    uint32_t operation;
    uint32_t flags;
    ObjectHandle target;
    uint32_t options;
    TaskArguments* arguments;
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

// Takes tasks for later.
struct TaskQueue {
    virtual ~TaskQueue();
    virtual bool Enqueue(const QueuedTask& task);
};

struct TaskDispatcher {
    void TaskQueueInterface_QueueDispelSpell(const ObjectHandle& target, TaskArguments* arguments);

    void* unk00;
    void* unk08;
    TaskQueue* queue;
};

// Whether tasks from other threads are queued.
extern bool TaskQueueInterface_bActive;
// The id of the main thread.
extern unsigned long TaskQueueInterface_ThreadID;
// The lock of the task queue.
extern BSSpinLock ActiveQueueLock_2;

void BSSpinLock_Lock(BSSpinLock* lock, int32_t spinCount);
void TaskQueueInterface_TaskUnpackFunc(QueuedTask* task);

// Gives up one hold on the lock; the last hold clears the owner first.
inline void ReleaseLock(BSSpinLock* lock)
{
    long* lockCount = (long*)&lock->lockCount;
    const uint32_t count = *lockCount;
    const uint32_t remaining = count - 1;
    if (remaining == 0) {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(lockCount, remaining, count);
    } else {
        _InterlockedDecrement(lockCount);
    }
}

// Sends task 0x56 for the target: from another thread it is queued under the queue's lock when queueing is on, and
// run directly when it could not be queued or the caller is the main thread.
void TaskDispatcher::TaskQueueInterface_QueueDispelSpell(const ObjectHandle& target, TaskArguments* arguments)
{
    QueuedTask task;
    memset(&task, 0, sizeof(task));
    task.operation = 0x56;
    task.target = target;
    task.arguments = arguments;

    if (TaskQueueInterface_bActive) {
        const unsigned long mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            const bool queued = queue->Enqueue(task);
            ReleaseLock(&ActiveQueueLock_2);
            if (queued) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueDispelSpell

// @f4 0x140d5c590
namespace ns_TaskQueueInterface_QueueQuickRelease {
extern "C" void* memset(void* dst, int val, size_t n);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct Handle {
    uint32_t id;
    Handle() {}
    Handle(const Handle& o) : id(o.id) {}
};

struct RefStub {
    char pad_00[8];
};

struct QuickParams {
    void* spell;
    RefStub* target;
    void* source;
    void (*callback)(void*, RefStub*, uint32_t);
    uint32_t payload;
    bool loadCast;
};

struct PackedTask {
    uint32_t type;
    uint32_t pad_04;
    uint32_t casterHandle;
    uint32_t pad_0c;
    void* spell;
    uint32_t targetHandle;
    uint32_t pad_1c;
    void* source;
    uint8_t loadCast;
    char pad_29[7];
    void (*callback)(void*, RefStub*, uint32_t);
    uint32_t payload;
    char rest[0x80 - 0x3C];
};

struct TaskQueue {
    virtual void v00();
    virtual bool Push(const PackedTask& task);
};

struct Interface {
    char pad_00[0x10];
    TaskQueue* queue;
    void TaskQueueInterface_QueueQuickRelease(RefStub* caster, const QuickParams& params);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern Handle BSUntypedPointerHandle_21_5_hNull;
Handle* TESObjectREFR_GetHandle(RefStub* ref, Handle* out);
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);

void Interface::TaskQueueInterface_QueueQuickRelease(RefStub* caster, const QuickParams& params)
{
    if (caster) {
        if (params.spell) {
            PackedTask task;
            memset(&task, 0, sizeof(task));
            task.type = 0x7e;
            Handle casterTmp;
            task.casterHandle = TESObjectREFR_GetHandle(caster, &casterTmp)->id;
            task.spell = params.spell;
            Handle targetTmp;
            task.targetHandle = (params.target ? Handle(*TESObjectREFR_GetHandle(params.target, &targetTmp)) : Handle(BSUntypedPointerHandle_21_5_hNull)).id;
            task.source = params.source;
            task.loadCast = params.loadCast;
            task.callback = params.callback;
            task.payload = params.payload;
            bool queued = false;
            if (TaskQueueInterface_bActive) {
                uint32_t owner = TaskQueueInterface_ThreadID;
                if (owner != GetCurrentThreadId()) {
                    ActiveQueueLock_2.Lock();
                    queued = queue->Push(task);
                    ActiveQueueLock_2.Unlock();
                }
            }
            if (!queued) {
                TaskQueueInterface_TaskUnpackFunc(&task);
            }
        }
    }
}
}   // namespace ns_TaskQueueInterface_QueueQuickRelease

// @f4 0x140d5cb70
namespace ns_TaskQueueInterface_QueueAttachHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int A, int B> class BSUntypedPointerHandle {};

template <class T, class U> class BSPointerHandle
{
public:
    BSPointerHandle() throw() : handle(0) {}
    explicit BSPointerHandle(uint32_t h) throw() : handle(h) {}
    uint32_t handle;
};

class HandleManager;
class Hazard;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

class Hazard
{
public:
    char pad00[0x28];
    uint32_t uiHandleFlags;             // 0x28
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    uint32_t hHazard;                   // 0x08
    char rest[0x80 - 12];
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
    void QueueAttachHazardLight(Hazard* apHazard);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

inline BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > GetHazardHandle(Hazard* apHazard)
{
    if (apHazard && !(apHazard->uiHandleFlags & 0x3ff))
        return BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(apHazard);
}

// src: PC_PDB_2019 0x140d5cb70
void TaskQueueInterface::QueueAttachHazardLight(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x38;
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > handle = GetHazardHandle(apHazard);
    task.hHazard = handle.handle;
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
}   // namespace ns_TaskQueueInterface_QueueAttachHazardLight

// @f4 0x140d5f120
namespace ns_TaskQueueInterface_QueueRebuildBendableSpline {
struct NiRefObject { void* vtbl; long refCount; };
struct TESObjectREFR;
struct NiAVObject;
struct BSPackedTask {
    unsigned int type;
    unsigned int pad4;
    unsigned int handle;
    unsigned int pad12;
    unsigned char flag;
    unsigned char pad1[7];
    NiRefObject* node;
    unsigned char rest[0x80 - 0x20];
};
struct TaskQueue {
    virtual void v0();
    virtual bool Push(const BSPackedTask& t);
};
struct TaskQueueInterface {
    void* pad0;
    void* pad8;
    TaskQueue* queue;
    void QueueRebuildBendableSpline(TESObjectREFR* ref, bool createPhysics, NiRefObject* child);
};

extern bool TESObjectREFR_IsSpline(TESObjectREFR* r);
extern unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* r, unsigned int* tmp);
extern void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* t);
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface::QueueRebuildBendableSpline(TESObjectREFR* ref, bool createPhysics, NiRefObject* child)
{
    if (TESObjectREFR_IsSpline(ref)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x76;
        unsigned int tmp;
        task.handle = *TESObjectREFR_GetHandle(ref, &tmp);
        task.flag = createPhysics;
        task.node = child;
        if (child) _InterlockedIncrement(&child->refCount);
        if (TaskQueueInterface_bActive) {
          unsigned int owner = TaskQueueInterface_ThreadID;
          if (owner != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = queue->Push(task);
            ActiveQueueLock_2.Unlock();
            if (ok) return;
          }
        }
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueRebuildBendableSpline

// @f4 0x140d5f230
namespace ns_TaskQueueInterface_QueueRepairWorkshopObject {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace Workshop {
bool IsWorkshopItem(const TESObjectREFR& arRef);
}

// One queued task: its type, then the type's arguments.
struct BSPackedTask {
    uint32_t eType;                        // +0x00
    uint32_t pad04;
    BSPointerHandle<TESObjectREFR> hRef;   // +0x08
    uint8_t data[0x80 - 0x0c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);
};

// The lock of the active queue, and the thread that runs the queued tasks.
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t TaskQueueInterface_ThreadID;
extern bool TaskQueueInterface_bActive;

class TaskQueueInterface {
public:
    void QueueRepairWorkshopObject(TESObjectREFR& arRef);
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // Whether the caller is the thread that runs the queued tasks.
    static bool IsTaskThread() {
        const uint32_t taskThread = TaskQueueInterface_ThreadID;
        return taskThread == GetCurrentThreadId();
    }

    // Queues the task on the active queue when tasks are queued and the caller is not the task thread.
    bool QueueTask(const BSPackedTask& arTask) {
        bool bQueued = false;
        if (TaskQueueInterface_bActive && !IsTaskThread()) {
            ActiveQueueLock_2.Lock();
            bQueued = pActiveQueue->QueueTask(arTask);
            ActiveQueueLock_2.Unlock();
        }
        return bQueued;
    }

    BSPackedTaskQueue* pQueue;            // +0x00
    BSPackedTaskQueue* pSecondaryQueue;   // +0x08
    BSPackedTaskQueue* pActiveQueue;      // +0x10
};

// Repairs a workshop object on the task thread (task type 0x7d), or right away when tasks are not queued.
// src: PC_PDB_2019 0x140d5f230
void TaskQueueInterface::QueueRepairWorkshopObject(TESObjectREFR& arRef) {
    if (Workshop::IsWorkshopItem(arRef)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.eType = 0x7d;
        task.hRef = arRef.GetHandle();
        if (!QueueTask(task)) {
            TaskUnpackFunc(task);
        }
    }
}
}   // namespace ns_TaskQueueInterface_QueueRepairWorkshopObject

// @f4 0x140d5f310
namespace ns_TaskQueueInterface_QueueProcessWorkshopSwitchEvent {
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

namespace Workshop {
    bool IsWorkshopActi(const TESObjectREFR& r);
    bool IsWorkshopItem(const TESObjectREFR& r);
}

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h1;
    unsigned int unk0C;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h2;
    unsigned int unk14;
    bool flag;
    unsigned char unk19[0x67];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueProcessWorkshopSwitchEvent(TESObjectREFR* a1, TESObjectREFR* a2, bool flag);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5f310
void TaskQueueInterface::QueueProcessWorkshopSwitchEvent(TESObjectREFR* a1, TESObjectREFR* a2, bool flag) {
    if (!Workshop::IsWorkshopActi(*a1) || !Workshop::IsWorkshopItem(*a2)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7F;
    task.h1 = a1->GetHandle();
    task.h2 = a2->GetHandle();
    task.flag = flag;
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
}   // namespace ns_TaskQueueInterface_QueueProcessWorkshopSwitchEvent

// @f4 0x140d5f430
namespace ns_TaskQueueInterface_QueueProcessWorkshopDestructionEvent {
struct TESObjectREFR;
struct BSPackedTask {
    unsigned int type;
    unsigned int pad4;
    unsigned int handleA;
    unsigned int pad12;
    unsigned int handleB;
    unsigned int pad20;
    unsigned char flagA;
    unsigned char pad25[7];
    unsigned char flagB;
    unsigned char rest[0x80 - 0x21];
};
struct TaskQueue {
    virtual void v0();
    virtual bool Push(const BSPackedTask& t);
};
struct TaskQueueInterface {
    void* pad0;
    void* pad8;
    TaskQueue* queue;
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR* a, TESObjectREFR* b, bool flagA, bool flagB);
};

extern bool Workshop_IsWorkshopActi(TESObjectREFR* r);
extern bool Workshop_IsWorkshopItem(TESObjectREFR* r);
extern unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* r, unsigned int* tmp);
extern void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* t);
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface::QueueProcessWorkshopDestructionEvent(TESObjectREFR* a, TESObjectREFR* b, bool flagA, bool flagB)
{
    if (Workshop_IsWorkshopActi(a) && Workshop_IsWorkshopItem(b)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x80;
        unsigned int tmpA;
        unsigned int tmpB;
        task.handleA = *TESObjectREFR_GetHandle(a, &tmpB);
        task.handleB = *TESObjectREFR_GetHandle(b, &tmpA);
        task.flagA = flagA;
        task.flagB = flagB;
        if (TaskQueueInterface_bActive) {
          unsigned int owner = TaskQueueInterface_ThreadID;
          if (owner != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = queue->Push(task);
            ActiveQueueLock_2.Unlock();
            if (ok) return;
          }
        }
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueProcessWorkshopDestructionEvent

// @f4 0x140d5f560
namespace ns_TaskQueueInterface_QueueRefillSharedWorkshopContainer {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask
{
    uint32_t type;
    char pad04[0x7c];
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
    void QueueRefillSharedWorkshopContainer();
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// src: PC_PDB_2019 0x140d5f560
void TaskQueueInterface::QueueRefillSharedWorkshopContainer()
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x81;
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
}   // namespace ns_TaskQueueInterface_QueueRefillSharedWorkshopContainer

// @f4 0x140d5f620
namespace ns_TaskQueueInterface_QueueGetWorkshopBudgetCounts {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        uint32_t lockCount = lock->lockCount;
        uint32_t remaining = lockCount - 1;
        if (remaining == 0) {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    BSSpinLock* lock;
};

union TaskArg {
    uint32_t u;
    void* p;
};

struct TaskMessage {
    uint32_t type;              // 00
    TaskArg args[15];  // 08
};

class TaskQueue
{
public:
    virtual void Unk00() = 0;
    virtual bool Push(TaskMessage* message) throw() = 0;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void TaskQueueInterface_TaskUnpackFunc(TaskMessage* message) throw();

inline bool IsMainThread()
{
    uint32_t mainThread = TaskQueueInterface_ThreadID;
    return mainThread == GetCurrentThreadId();
}

class TaskPoster
{
public:
    void QueueOrRunTask(uint32_t a, uint32_t b, uint32_t c, uint32_t d) throw();

    void* vtable;                // 00
    void* unk08;                 // 08
    TaskQueue* queue;   // 10
};

// src: reasoned name (builds a task message and queues it from worker threads, otherwise runs it at once)
void TaskPoster::QueueOrRunTask(uint32_t a, uint32_t b, uint32_t c, uint32_t d) throw()
{
    TaskMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x77;
    message.args[0].u = a;
    message.args[1].u = b;
    message.args[2].u = c;
    message.args[3].u = d;
    if (TaskQueueInterface_bActive && !IsMainThread()) {
        bool queued;
        {
            BSAutoLock guard(&ActiveQueueLock_2);
            queued = queue->Push(&message);
        }
        if (queued)
            return;
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueGetWorkshopBudgetCounts

// @f4 0x140d5f700
namespace ns_TaskQueueInterface_QueueAttackedBy {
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

class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

struct RefInner {
    unsigned char unk0[8];
    long refCount;
};

struct Arg3Obj {
    unsigned char unk0[8];
    RefInner* inner;
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > h1;
    unsigned int unk0C;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > h2;
    unsigned int unk14;
    Arg3Obj* p1;
    void* p2;
    unsigned char unk28[0x58];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueAttackedBy(Actor* a1, Actor* a2, Arg3Obj* a3, void* a4);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5f700
void TaskQueueInterface::QueueAttackedBy(Actor* a1, Actor* a2, Arg3Obj* a3, void* a4) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x78;
    task.h1 = a1->GetActorHandle();
    task.h2 = a2->GetActorHandle();
    task.p1 = a3;
    task.p2 = a4;
    if (a3 && a3->inner) {
        _InterlockedIncrement(&a3->inner->refCount);
    }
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
}   // namespace ns_TaskQueueInterface_QueueAttackedBy

// @f4 0x140d5fbc0
namespace ns_TaskQueueInterface_QueueStartAnimatedCamera {
// src: PC_PDB_2019 0x140d5fbc0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    char* payload;
    bool applyOffsets;
    uint8_t u11[0x80 - 0x11];
};
}  // namespace

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
uint32_t BSFixedString_QLength(const void* bsFixedString);
void MemoryManager_UpdateInitState(void* mem, uint32_t* state);
char* MemoryManager_Allocate(void* mem, size_t size, uint32_t align, uint32_t zero);
const char* BSFixedString_QString(const void* bsFixedString);
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueStartAnimatedCamera(const void* arPayload, bool abApplyOffsets);
};

void TaskQueueInterface::QueueStartAnimatedCamera(const void* arPayload, bool abApplyOffsets) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    size_t len = BSFixedString_QLength(arPayload) + 1;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* buf = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, len, 0, 0);
    const char* src = BSFixedString_QString(arPayload);
    char* dst = buf;
    char ch;
    do {
        ch = src[dst - buf];
        *dst++ = ch;
    } while (ch);
    task.type = 0x82;
    task.payload = buf;
    task.applyOffsets = abApplyOffsets;
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock_2.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueStartAnimatedCamera

// @f4 0x140d5fcf0
namespace ns_TaskQueueInterface_QueueStopInteractingQuick {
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
    uint32_t id;            // 0x08
    uint32_t pad0c;
    uint8_t flagA;          // 0x10
    char pad11[7];
    uint8_t flagB;          // 0x18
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

    void TaskQueueInterface_QueueStopInteractingQuick(const uint32_t* id, uint8_t flagA, uint8_t flagB);
};

void Owner::TaskQueueInterface_QueueStopInteractingQuick(const uint32_t* id, uint8_t flagA, uint8_t flagB)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x83;
    request.id = *id;
    request.flagA = flagA;
    request.flagB = flagB;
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
}   // namespace ns_TaskQueueInterface_QueueStopInteractingQuick

// @f4 0x140d5fdd0
namespace ns_TaskQueueInterface_QueueRemoveFromSkyCell {
// The object that owns the receiver.  src: reasoned name
struct MessageTarget {
    uint8_t pad00[0x10];
    void* receiver; // +0x10
};

// A message handed to the engine's dispatcher: a type word, then the payload.
// src: reasoned name
struct EngineMessage {
    uint32_t type;  // +0x00
    uint32_t pad04;
    uint32_t value; // +0x08
    uint8_t pad0c[0x80 - 0x0c];
};

// Set while messages are moved to the owner thread.  src: reasoned name
extern "C" uint8_t TaskQueueInterface_bActive;

// The thread that owns the message queue.  src: reasoned name
extern "C" uint32_t TaskQueueInterface_ThreadID;

// The queue's message lock.  src: reasoned name
extern "C" BSSpinLock ActiveQueueLock_2;

// Takes the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

// Processes a message on the calling thread.  src: reasoned name
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* message);

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId();

typedef bool (*ReceiveFn)(void* receiver, void* message);

// Hands a message to the receiver on the owning thread, or processes it here
// when the queue is off or the caller already is the owning thread.
// src: reasoned name
void SendMessage(void* holder, uint32_t* payload)
{
    EngineMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x88;
    message.value = *payload;

    if (TaskQueueInterface_bActive != 0) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);

            void* receiver = ((MessageTarget*)holder)->receiver;
            bool handled = ((ReceiveFn)(*(void***)receiver)[1])(receiver, &message);

            uint32_t count = ActiveQueueLock_2.lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                ActiveQueueLock_2.owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_2.lockCount,
                                            (long)remaining, (long)count);
            } else {
                _InterlockedDecrement((long*)&ActiveQueueLock_2.lockCount);
            }

            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveFromSkyCell

// @f4 0x140d5fe90
namespace ns_TaskQueueInterface_QueueAlertActorsToDoorOpen {
// The object that owns the receiver.  src: reasoned name
struct MessageTarget {
    uint8_t pad00[0x10];
    void* receiver; // +0x10
};

// A reference-counted engine object carried by a message.  src: reasoned name
struct RefObject {
    uint8_t pad00[0x28];
    volatile long refCount; // +0x28
};

// A message handed to the engine's dispatcher: a type word, then the payload.
// src: reasoned name
struct EngineMessage {
    uint32_t type;     // +0x00
    uint32_t pad04;
    RefObject* ref;    // +0x08
    uint8_t pad10[0x80 - 0x10];
};

// Set while messages are moved to the owner thread.  src: reasoned name
extern "C" uint8_t TaskQueueInterface_bActive;

// The thread that owns the message queue.  src: reasoned name
extern "C" uint32_t TaskQueueInterface_ThreadID;

// The queue's message lock.  src: reasoned name
extern "C" BSSpinLock ActiveQueueLock_2;

// Takes the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

// Processes a message on the calling thread.  src: reasoned name
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* message);

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId();

typedef bool (*ReceiveFn)(void* receiver, void* message);

// Hands a reference to the receiver on the owning thread, or processes it here
// when the queue is off or the caller already is the owning thread.
// src: reasoned name
void SendReference(void* holder, RefObject* ref)
{
    EngineMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x84;
    message.ref = ref;
    _InterlockedIncrement(&ref->refCount);

    if (TaskQueueInterface_bActive != 0) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);

            void* receiver = ((MessageTarget*)holder)->receiver;
            bool handled = ((ReceiveFn)(*(void***)receiver)[1])(receiver, &message);

            uint32_t count = ActiveQueueLock_2.lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                ActiveQueueLock_2.owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_2.lockCount,
                                            (long)remaining, (long)count);
            } else {
                _InterlockedDecrement((long*)&ActiveQueueLock_2.lockCount);
            }

            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueAlertActorsToDoorOpen

// @f4 0x140d5ff50
namespace ns_TaskQueueInterface_QueueEquipItem {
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
    uint32_t id;            // 0x08
    uint32_t pad0c;
    void* target;           // 0x10
    uint8_t flagA;          // 0x18
    char pad19[7];
    uint8_t flagB;          // 0x20
    char rest[0x80 - 0x21];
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

    void TaskQueueInterface_QueueEquipItem(const uint32_t* id, void* target, uint8_t flagA, uint8_t flagB);
};

void Owner::TaskQueueInterface_QueueEquipItem(const uint32_t* id, void* target, uint8_t flagA, uint8_t flagB)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x85;
    request.id = *id;
    request.target = target;
    request.flagA = flagA;
    request.flagB = flagB;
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
}   // namespace ns_TaskQueueInterface_QueueEquipItem

// @f4 0x140d60120
namespace ns_TaskQueueInterface_QueueInventoryItemStackUpdated {
extern "C" void BSSpinLock_Lock(void* lock, uint32_t spin);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* message);
extern "C" void* memset_2(void* destination, int value, size_t count);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern "C" uint8_t TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
// The engine's spin lock.  src: modding community
struct SpinLock
{
    uint32_t m_uOwningThread;    // 0x00
    volatile long m_uLockCount;  // 0x04
};

extern "C" SpinLock ActiveQueueLock_2;

// The message posted to the target.  src: reasoned name
struct PostMessage
{
    uint32_t m_uType;        // 0x00
    uint32_t m_uField04;     // 0x04
    uint32_t m_uValue;       // 0x08
    uint32_t m_uField0c;     // 0x0c
    void* m_pPayload;        // 0x10
    uint8_t m_auRest[0x68];  // 0x18
};

// The object that receives the message.  src: reasoned name
struct MessageSink
{
    virtual void m_vfunc00();
    virtual bool m_vfunc08(PostMessage* message);
};

// The poster object.  src: reasoned name
struct Poster
{
    uint8_t m_auGap00[0x10];
    MessageSink* m_pSink;  // 0x10
};

// src: reasoned name — posts the value and payload to the sink, or queues them.
void TaskQueueInterface_QueueInventoryItemStackUpdated(Poster* self, const uint32_t* value, void* payload)
{
    if (!payload)
        return;

    PostMessage message;
    memset_2(&message, 0, sizeof(message));
    message.m_uType = 0x89;
    message.m_uValue = *value;
    message.m_pPayload = payload;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t posterThread = TaskQueueInterface_ThreadID;
        if (posterThread != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            bool delivered = self->m_pSink->m_vfunc08(&message);

            long current = ActiveQueueLock_2.m_uLockCount;
            long next = current - 1;
            if (next == 0)
            {
                ActiveQueueLock_2.m_uOwningThread = (uint32_t)next;
                _mm_mfence();
                _InterlockedCompareExchange(&ActiveQueueLock_2.m_uLockCount, next, current);
            }
            else
            {
                _InterlockedDecrement(&ActiveQueueLock_2.m_uLockCount);
            }

            if (delivered)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueInventoryItemStackUpdated

// @f4 0x140d60200
namespace ns_TaskQueueInterface_Instantiate {
// src: PC_PDB_2019 0x140d60200
extern __declspec(thread) unsigned int etMemContextS_2; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
    unsigned int previous;
};

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
    static MemoryManager& GetSingleton() throw();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSPackedTaskQueue;

class TaskQueueInterface
{
public:
    TaskQueueInterface(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondaryQueue)
        : pQueue(&apQueue), pSecondaryQueue(&apSecondaryQueue), pCurrentQueue(&apQueue) {}
    static void* operator new(size_t uiSize) throw() { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void Instantiate(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondayQueue);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pCurrentQueue;
};

extern TaskQueueInterface* TaskQueueInterface_pInstance; // TaskQueueInterface singleton

void TaskQueueInterface::Instantiate(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondayQueue)
{
    MemoryContextScope scope(0x57);
    TaskQueueInterface_pInstance = new TaskQueueInterface(apQueue, apSecondayQueue);
}
}   // namespace ns_TaskQueueInterface_Instantiate

// @f4 0x140d63690
namespace ns_TaskQueueInterface_QueueIfActive {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* self);
extern "C" uint8_t TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" uint32_t ActiveQueueLock_2;
extern "C" volatile long ActiveQueueLock_uiLockCount;

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void TaskQueueInterface_QueueIfActive(Cls* self, void* arg)
{
    if (TaskQueueInterface_bActive != 0) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(&ActiveQueueLock_2), 0);
            void** vtbl = *reinterpret_cast<void***>(self->unk10);
            bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[1])(self->unk10, arg);
            long old = ActiveQueueLock_uiLockCount;
            long next = old - 1;
            if (next == 0) {
                ActiveQueueLock_2 = static_cast<uint32_t>(next);
                _mm_mfence();
                _InterlockedCompareExchange(&ActiveQueueLock_uiLockCount, next, old);
            } else {
                _InterlockedDecrement(&ActiveQueueLock_uiLockCount);
            }
            if (r) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(arg);
}
}   // namespace ns_TaskQueueInterface_QueueIfActive

// @f4 0x140d63740
namespace ns_lambda_d32bb2b5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d32bb2b5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_d32bb2b5_operator_call

// @f4 0x140d63770
namespace ns_lambda_d77ed87e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d77ed87e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_d77ed87e_operator_call

// @f4 0x140d63790
namespace ns_KillHighProcessActor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


extern int BSUntypedPointerHandle_21_5_hNull;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(Object*, void*);
void* Actor_Kill(void*, int, float, unsigned char, unsigned char);

bool KillHighProcessActor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(Object* apArg1)
{
    void* tmp;
    if (apArg1->m0 != BSUntypedPointerHandle_21_5_hNull)
    {
        tmp = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(apArg1, &tmp);
        void* value7 = tmp;
        if (tmp != 0)
        {
            Object2* value2 = (Object2*)tmp;
            Actor_Kill(tmp, 0, 0.0f, 1, 0);
            Object3* sub = (Object3*)&value2->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->unk8();
            }
            value7 = value2;
        }
    }
    return true;
}
}   // namespace ns_KillHighProcessActor

// @f4 0x140d63810
namespace ns_QueueDeferredCells {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: RTTI
// src: RTTI
class NiAVObject : public NiObject {};
// src: RTTI
class NiNode : public NiAVObject {};

// src: modding community, intrusive reference ownership
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (RunAnimationsParams, 0x18 bytes: fDeltaTime, fElapsedTime, pAnimJobList, pPostRenderJobList)
struct RunAnimationsParams;

namespace CELLJobs
{
void QueuePostRenderUpdate(NiAVObject* apObject, const RunAnimationsParams& arParams);
}

// src: PC_PDB_2019 (BSTSetKeyValuePolicy: a set entry stores only the key, which is also its value)
template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    static void Deallocate(Entry* apEntries) { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    // src: reasoned (the mirror of ConstructEntry: unlink the slot, then destroy the stored key in place)
    // Q14: the key destroyed by an explicit destructor call on the member (an entry destructor that unlinks, with the
    // key destroyed as part of the entry, stores the link before it reads the key; the game reads the key first)
    static void DestructEntry(Entry* apEntry)
    {
        apEntry->pNext = 0;
        apEntry->key.~Key();
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableBase: the kernel, then the allocator; begin/end/ForEachImpl as in the kept
// ForEachImpl copy 0x140d644e0)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // the iterator kept in registers (no destructor)
    struct Iterator
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end() const
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (Iterator it = begin(), itEnd = end(); it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->key, it->key);
    }

    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copy for this set 0x140d64660)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        Entry* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiCapacity;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->key);
                    Kernel::DestructEntry(pEntry);
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::AllocatorType::Deallocate(pTable);
                this->uiCapacity = 0;
                pTable = 0;
            }
        } else {
            this->uiCapacity = 0;
        }
        this->uiFree = this->uiCapacity;
        this->uiGood = this->uiCapacity;
    }

    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

// BSTScatterTableKernel<...NiPointer<NiNode>...>::NoOpFunctor: no decorated name in the shared symbol map
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode(const NiPointer<NiNode>& arKey, const NiPointer<NiNode>& arValue);

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::NiNodeSetHashPolicy)
template <class Key>
struct NiNodeSetHashPolicy
{
};
}

typedef BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy> >, 8> NodeSetTraits;
typedef BSTScatterTableBase<NodeSetTraits> NodeTable;

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<...>>::ForEach<F> 0x140d641e0 and SetForEachConstShimFunctor<F>::operator()
// 0x140d65020 for this very set and lambda: the shim calls the functor and continues)
template <class Table>
class BSTSetBase
{
public:
    typedef typename Table::Key Key;

    template <class F>
    struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(const F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const Key& arKey, const Key&) const
        {
            rFunctor(arKey);
            return BSContainer::kContinue;
        }
        const F& rFunctor;
    };

    template <class F>
    void ForEach(const F& aFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim(aFunctor);
        kTable.ForEachImpl(kShim);
    }

    void Clear(bool abFreeMemory = true) { kTable.KillTable(BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode, abFreeMemory); }

    void* pPad00;       // 0x00 (8 bytes in front of the table: the ForEach kept copy 0x140d641e0 reads it at +0x8)
    Table kTable;       // 0x08
};


// the deferred node set (a file static of TaskQueueInterface.cpp; no map name)
extern BSTSetBase<NodeTable> ForcedDeferredCellNodes_TaskQueueInterface;

// src: PC_PDB_2019 (<lambda_68e8c22766065a9d7732705e38264945>: queues one node; captures arParams by reference)
struct lambda_68e8c22766065a9d7732705e38264945
{
    void operator()(const NiPointer<NiNode>& aspNode) const { CELLJobs::QueuePostRenderUpdate(aspNode, arParams); }
    const RunAnimationsParams& arParams;
};

// src: PC_PDB_2019 0x140d63810
void QueueDeferredCells(const RunAnimationsParams& arParams)
{
    lambda_68e8c22766065a9d7732705e38264945 kQueue = {arParams};
    ForcedDeferredCellNodes_TaskQueueInterface.ForEach(kQueue);
    ForcedDeferredCellNodes_TaskQueueInterface.Clear(false);
}
}   // namespace ns_QueueDeferredCells

// @f4 0x140d63950
namespace ns_lambda_68e8c227_operator_call {
struct Owner;
struct Item;
void CELLJobs_QueuePostRenderUpdate(Item* item, Owner* owner);

// Hands each item to the captured owner; always continues.
int lambda_68e8c227_operator_call(Owner** capture, Item** item)
{
    CELLJobs_QueuePostRenderUpdate(*item, *capture);
    return 1;
}
}   // namespace ns_lambda_68e8c227_operator_call

// @f4 0x140d63980
namespace ns_lambda_20997ad3_operator_call {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_20997ad3_operator_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg2;
    if (!(arg2 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    }
    NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(value281 == 0)) {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface_2f*>(value281)->Invoke();
        }
    }
    return 2;
}
}   // namespace ns_lambda_20997ad3_operator_call

// @f4 0x140d639d0
namespace ns_lambda_20997ad3_helper_func_cdecl {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_20997ad3_helper_func_cdecl(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    if (!(arg1 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg1)->value);
    }
    NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(value281 == 0)) {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface_2f*>(value281)->Invoke();
        }
    }
    return 2;
}
}   // namespace ns_lambda_20997ad3_helper_func_cdecl

// @f4 0x140d63a30
namespace ns_lambda_49578dbc_operator_call {
class Object
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void* GetTarget();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void Apply(bool flag);
};

int lambda_49578dbc_operator_call(void* unused, Object* object)
{
    if (object->GetTarget())
        object->Apply(true);
    return 0;
}
}   // namespace ns_lambda_49578dbc_operator_call

// @f4 0x140d63a70
namespace ns_lambda_49578dbc_helper_func_cdecl {
struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0xa0 / 8];
    void* (*acquire)(Object*);          // +0xa0
    void* pad0a8[(0x168 - 0xa8) / 8];
    void (*setActive)(Object*, bool);   // +0x168
};

struct Object {
    ObjectVTable* vtable;  // 0x00
};

// Makes sure the object's resource is acquired; marks the object active when it is.
// Returns 0.  src: reasoned name
int lambda_49578dbc_helper_func_cdecl(Object* self)
{
    if (self->vtable->acquire(self) != NULL)
        self->vtable->setActive(self, true);

    return 0;
}
}   // namespace ns_lambda_49578dbc_helper_func_cdecl

// @f4 0x140d63ac0
namespace ns_lambda_93b8699e_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_93b8699e_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[20](arg1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(arg1))[45](arg1, 0);
    }
    return 0;
}
}   // namespace ns_lambda_93b8699e_operator_call

// @f4 0x140d63b00
namespace ns_lambda_93b8699e_helper_func_cdecl {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_93b8699e_helper_func_cdecl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[20](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[45](arg0, 0);
    }
    return 0;
}
}   // namespace ns_lambda_93b8699e_helper_func_cdecl

// @f4 0x140d63b60
namespace ns_lambda_046e47ec_operator_call {
char* NiObjectNET_GetExtraData(char*, char*);
void BSClothExtraData_ScaleSkinBones(char*, char*);
extern char BSClothExtraData_ExtraDataStr[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_046e47ec_operator_call(char* arg0, char* arg1)
{
    char* result1 = NiObjectNET_GetExtraData(arg1, BSClothExtraData_ExtraDataStr);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        BSClothExtraData_ScaleSkinBones(result1, value2);
    }
    return 0;
}
}   // namespace ns_lambda_046e47ec_operator_call

// @f4 0x140d63bb0
namespace ns_lambda_d371b116_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_d371b116_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_d371b116_operator_call

// @f4 0x140d63c30
namespace ns_lambda_ba0c422b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ba0c422b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ba0c422b_operator_call

// @f4 0x140d63cb0
namespace ns_lambda_654ee7f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_654ee7f8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_654ee7f8_operator_call

// @f4 0x140d63d30
namespace ns_lambda_f236cbd4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f236cbd4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f236cbd4_operator_call

// @f4 0x140d63db0
namespace ns_lambda_ab6930e9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ab6930e9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ab6930e9_operator_call

// @f4 0x140d63e60
namespace ns_lambda_2900124f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2900124f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_2900124f_operator_call

// @f4 0x140d63eb0
namespace ns_lambda_2900124f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2900124f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_2900124f_helper_func_cdecl

// @f4 0x140d63f30
namespace ns_lambda_9e5c1624_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_9e5c1624_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_9e5c1624_operator_call

// @f4 0x140d63f50
namespace ns_lambda_9e5c1624_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_9e5c1624_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_9e5c1624_helper_func_cdecl

// @f4 0x140d63f80
namespace ns_lambda_38709a48_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38709a48_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_38709a48_operator_call

// @f4 0x140d63fd0
namespace ns_lambda_38709a48_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38709a48_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_38709a48_helper_func_cdecl

// @f4 0x140d64030
namespace ns_lambda_efa42fa0_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_efa42fa0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_efa42fa0_operator_call

// @f4 0x140d64050
namespace ns_lambda_efa42fa0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_efa42fa0_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_efa42fa0_helper_func_cdecl

// @f4 0x140d64080
namespace ns_lambda_139e19a0_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_139e19a0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_139e19a0_operator_call

// @f4 0x140d640a0
namespace ns_lambda_139e19a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_139e19a0_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, apArg);
	return true;
}
}   // namespace ns_lambda_139e19a0_helper_func_cdecl

// @f4 0x140d64130
namespace ns_lambda_6efa06ed_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6efa06ed_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_6efa06ed_operator_call

// @f4 0x140d64170
namespace ns_lambda_3bdb9d06_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_3bdb9d06_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_3bdb9d06_operator_call

// @f4 0x140d641b0
namespace ns_lambda_45be05ef_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_45be05ef_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_45be05ef_operator_call

// @f4 0x140d641e0
namespace ns_BSTSetBase_ForEach_lambda_68e8c227 {
extern "C" void CELLJobs_QueuePostRenderUpdate(uint64_t key, void* ctx);
struct _140d641e0_Entry {
    uint64_t key;
    _140d641e0_Entry* next;
};

struct _140d641e0_Iter {
    _140d641e0_Entry* cur;
    _140d641e0_Entry* end;

    _140d641e0_Iter(_140d641e0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140d641e0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140d641e0_Entry* entries;

    _140d641e0_Iter Begin() const {
        return _140d641e0_Iter(entries, cap);
    }

    _140d641e0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140d641e0
void _140d641e0_TraverseEntries(_140d641e0_Table* table, void** ctx) {
    _140d641e0_Iter it = table->Begin();
    _140d641e0_Entry* end = table->End();
    while (it.cur != end) {
        CELLJobs_QueuePostRenderUpdate(it.cur->key, *ctx);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_68e8c227

// @f4 0x140d64360
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor

// @f4 0x140d643b0
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor {
extern __declspec(thread) uint32_t etMemContextS_2; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }

    uint32_t previous;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock for a scope.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~Locker()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item;
struct Visitor;

uint32_t RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call(Visitor* visitor, Item** item) throw(); // 1 to continue

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray
{
    Item** Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item**>(&heap) : heap; }

    uint32_t         capacity; // 0x00
    uint32_t         unk04;
    Item** heap;     // 0x08
    uint32_t         size;     // 0x10
};

struct Owner
{
    void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(Visitor* visitor);

    uint8_t              unk00[0x40];
    SmallArray items; // 0x40
    uint8_t              unk58[0x70];
    BSSpinLock           lock;  // 0xC8
};

// Visits every item under the lock, in memory context 0x73, until the visitor stops.
void Owner::BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(Visitor* visitor)
{
    MemoryContextScope scope(0x73);
    Locker locker(&lock);
    uint32_t result = 1;
    for (uint32_t i = 0; i < items.size && result == 1; ++i)
    {
        result = RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call(visitor, &items.Data()[i]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor

// @f4 0x140d64490
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor

// @f4 0x140d644e0
namespace ns_BSTScatterTableBase_ForEachImpl_TaskQueueInterface {
class NiNode;  // src: CommonLibF4

// One slot of BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>:
// a set entry holds the node plus the chain pointer; an empty slot has pNext == nullptr.
// src: PDB 1.10.155
struct NiNodeSetEntry {
    NiNode* m_pObject;          // Item.m_pObject  // src: CommonLibF4
    NiNodeSetEntry* pNext;
};

// Header of the node hash set's scatter table (BSTScatterTableBase<...NiNodeSet...>).
// src: PDB 1.10.155
struct NiNodeSetTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;            // slot count
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    NiNodeSetEntry* pTable;
};

// <lambda_68e8c22766065a9d7732705e38264945>: carries the post-render-update arguments.
// src: PDB 1.10.155
struct SetForEachLambda {
    void* arParams;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: wraps the caller's lambda for ForEach.
// src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const SetForEachLambda* rFunctor;
};

// CELLJobs::QueuePostRenderUpdate
void CELLJobs_QueuePostRenderUpdate(NiNode* object, void* arParams);

// BSTScatterTableBase<...>::ForEachImpl: queues a post-render update for every node in the set.
// Real name (// src: PDB 1.10.155):
//   BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy,
//   NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<...>, 8>>::ForEachImpl<
//   BSTSetBase<...>::SetForEachConstShimFunctor<<lambda_68e8c22766065a9d7732705e38264945>>>
void BSTScatterTableBase_ForEachImpl_TaskQueueInterface(NiNodeSetTable* set, const SetForEachConstShimFunctor* aFunctor) {
    NiNodeSetEntry* pTable = set->pTable;
    NiNodeSetEntry* end = nullptr;
    NiNodeSetEntry* current = nullptr;
    NiNodeSetEntry* scanEnd = nullptr;
    if (pTable != nullptr) {
        current = set->pTable;
        scanEnd = &pTable[set->uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (set->pTable != nullptr)
        end = &pTable[set->uiSize];
    while (current != end) {
        CELLJobs_QueuePostRenderUpdate(current->m_pObject, aFunctor->rFunctor->arParams);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TaskQueueInterface

// @f4 0x140d64580
namespace ns_ProcessLists_ForHighProcessArray_bool_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
struct IndexedBuffer {
    char unk00[0x40];
    uint32_t* items;
    char unk48[0x08];
    uint32_t count;
};

void ProcessLists_ForHighProcessArray_bool_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(IndexedBuffer* buffer, bool (*callback)(uint32_t*))
{
    uint32_t index = 0;
    bool keepGoing = true;
    if (buffer->count > index) {
        do {
            if (!keepGoing)
                break;
            uint32_t* items = buffer->items;
            keepGoing = callback(&items[index]);
            ++index;
        } while (index < buffer->count);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_bool_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5

// @f4 0x140d645d0
namespace ns_BSTScatterTableKernel_GetAt_TaskQueueInterface {
struct NiNode
{
    void** vtable;
    long refCount;
};

struct NiPointer
{
    NiNode* ptr;
};

struct BSTScatterTableEntry
{
    NiPointer key;
    BSTScatterTableEntry* next;
    NiPointer value;
};

struct BSTScatterTableKernel
{
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;

    bool GetAt(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey, NiPointer& aValue) const;
};

bool BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey, NiPointer& aValue) const
{
    BSTScatterTableEntry* found = 0;
    if (apTable)
    {
        BSTScatterTableEntry* entry = (BSTScatterTableEntry*)((uint8_t*)apTable + ((uint64_t)(uiSize - 1) & (uint64_t)auiHashValue) * 16);
        if (entry)
        {
            if (entry->next)
            {
                NiNode* keyNode = aKey.ptr;
                do
                {
                    if (entry->key.ptr == keyNode)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        NiNode* oldValue = aValue.ptr;
        NiNode* newValue = found->key.ptr;
        if (oldValue != newValue)
        {
            if (newValue)
            {
                _InterlockedIncrement(&newValue->refCount);
            }
            aValue.ptr = newValue;
            if (oldValue)
            {
                if (_InterlockedDecrement(&oldValue->refCount) == 0)
                {
                    void** vtable = oldValue->vtable;
                    void (*destroy)(NiNode*) = (void (*)(NiNode*))vtable[1];
                    destroy(oldValue);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TaskQueueInterface

// @f4 0x140d64660
namespace ns_BSTScatterTableBase_KillTable_void_NiPointer_NiNode_NiPointer_NiNode_bool {
// A reference-counted scene-graph object: the vtable pointer first, the reference count at 0x08.
// src: CommonLibF4
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long refCount;
};

// src: CommonLibF4
class NiNode : public NiRefObject {
};

// Owning pointer to a node.
struct NiPointer {
	NiNode* m_pObject;
};

// One slot of the node hash set: the item (for a set the key is the value) and its chain link.
// src: PDB 1.10.155
struct NiNodeSetEntry {
	NiPointer Item;
	NiNodeSetEntry* pNext;
};

// Header of the node hash set's scatter table.
// src: PDB 1.10.155
struct NiNodeSetTable {
	uint32_t unusedHeader0;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	uint64_t unusedHeader10;
	uint64_t unusedHeader18;
	NiNodeSetEntry* pTable;
};

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);        // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* block, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155
}

// BSTScatterTableBase<...NiNode...>::KillTable: visits every used slot through the functor, releases the
// node each slot holds and, when asked, returns the storage to the memory manager.
// src: PC_PDB_2019 0x140d64660
void BSTScatterTableBase_KillTable_void_NiPointer_NiNode_NiPointer_NiNode_bool(NiNodeSetTable* aTable, void (&aFunctor)(const NiPointer&, const NiPointer&), bool abFreeMemory)
{
	NiNodeSetEntry* entry = aTable->pTable;
	if (entry != nullptr) {
		for (uint32_t i = aTable->uiSize; i != 0; ++entry) {
			--i;
			if (entry->pNext != nullptr) {
				aFunctor(entry->Item, entry->Item);
				NiNode* object = entry->Item.m_pObject;
				entry->pNext = nullptr;
				if (object != nullptr) {
					uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
					if (newRefCount == 0)
						object->DeleteThis();
				}
			}
		}
		if (abFreeMemory) {
			NiNodeSetEntry* entries = aTable->pTable;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entries, false);
			aTable->uiSize = 0;
			aTable->pTable = nullptr;
		}
	} else {
		aTable->uiSize = 0;
	}
	aTable->uiFree = aTable->uiSize;
	aTable->uiLastFree = aTable->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_NiPointer_NiNode_NiPointer_NiNode_bool

// @f4 0x140d64730
namespace ns_BSTScatterTableKernel_SetAt_TaskQueueInterface {
extern "C" {
void* __fastcall BSTScatterTableKernel_GetNewEntry_TaskQueueInterface(void* table, void* entries);
}

struct RefObj {
    uint64_t pad00;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* p;
    __forceinline SmartPtr(const SmartPtr& o) : p(o.p) {
        RefObj* q = o.p;
        if (q) {
            _InterlockedIncrement(&q->refCount);
        }
        p = q;
    }
};

struct ScatterEntry {
    SmartPtr key;
    ScatterEntry* next;
    __forceinline ScatterEntry(const SmartPtr& k, ScatterEntry* n) : key(k), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts a ref-counted smart pointer key into the scatter set, resolving bucket collisions.
    // src: PC_PDB_2019 0x140d64730
    bool SetAt(ScatterEntry* entries, uint32_t hash, const SmartPtr& key, void* const& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const SmartPtr& key, void* const& val, void* functor) {
    (void)val;
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            RefObj* k = key.p;
            bool found = false;
            do {
                if (cur->key.p == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_TaskQueueInterface(this, entries));
                if (spare) {
                    uint32_t homeHash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot->key.p) >> 4);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TaskQueueInterface

// @f4 0x140d64890
namespace ns_BSTScatterTableBase_SetAtImpl_TaskQueueInterface {
extern bool BSTScatterTableKernel_SetAt_TaskQueueInterface(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_TaskQueueInterface(void* table);

void BSTScatterTableBase_SetAtImpl_TaskQueueInterface(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 4);
    while (!BSTScatterTableKernel_SetAt_TaskQueueInterface(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_TaskQueueInterface(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TaskQueueInterface

// @f4 0x140d64930
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec {
extern uint8_t BSClothExtraData_ExtraDataStr;
void* NiObjectNET_GetExtraData(void* obj, void* rtti);
void BSClothExtraData_ScaleSkinBones(void* casted, void* target);

struct Obj;

struct NiPointer {
    Obj* ptr;
    operator Obj*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node* v4();
};

int BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec(Obj* obj, void** arg)
{
    int result = 0;
    if (obj) {
        void* casted = NiObjectNET_GetExtraData(obj, &BSClothExtraData_ExtraDataStr);
        if (casted) {
            BSClothExtraData_ScaleSkinBones(casted, *arg);
        }
        Node* node = obj->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec(node->children.data[i], arg);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec

// @f4 0x140d649f0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_20997ad3 {
// src: PC_PDB_2019 0x140d649f0 (declaration types; members are read and written at byte offsets)

bool NiObjectGarbage_Add(uint8_t*);

uint32_t BSVisit_TraverseScenegraphAVObjects_lambda_20997ad3(uint8_t* a0, uint64_t u1)
{
    uint64_t h18;
    uint64_t t0;
    int32_t r1;
    if (((uint64_t)a0 != (uint64_t)0)) {
        h18 = (uint64_t)a0;
        _InterlockedIncrement((long*)(a0 + 0x8));
        NiObjectGarbage_Add((uint8_t*)&h18);
        t0 = h18;
        if ((t0 != (uint64_t)0)) {
            r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r1 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    return 0;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_20997ad3

// @f4 0x140d64a30
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc {
class NiNode;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void* Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D(bool a_flag);
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject* GetAt(uint32_t a_index) const { return data[a_index]; }
    uint16_t GetSize() const { return size; }

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTObjectArray children;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc(NiAVObject* a_object, void* a_arg)
{
    int result = 0;
    if (a_object) {
        if (a_object->Unk14()) {
            a_object->Unk2D(true);
        }
        NiNode* node = a_object->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc(node->children.GetAt(i), a_arg);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc

// @f4 0x140d64b00
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e {
class NiNode;
struct SceneVisitor;

class NiAVObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* IsNode();                 // 0x20
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* GetCollisionObject();       // 0xA0
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetCollisionActive(bool active);  // 0x168
};

// Array of child objects: data, capacity, count.
struct NiChildArray {
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    uint16_t GetSize() const { return size; }
    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

// The child array of a scene node.
class NiNode {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiChildArray children;   // 0x128
};

// Visits object and its subtree; stops when a visit returns 1.
int BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e(NiAVObject* object, SceneVisitor& visitor)
{
    int result = 0;
    if (object) {
        if (object->GetCollisionObject())
            object->SetCollisionActive(false);
        NiNode* node = object->IsNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                result = BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e(node->children.GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e

// @f4 0x140d64be0
namespace ns_BSTScatterTable_ctor_TaskQueueInterface {
void BSTScatterTableBase_ctor_TaskQueueInterface(void* apThis);

void* BSTScatterTable_ctor_TaskQueueInterface(void* apThis)
{
	BSTScatterTableBase_ctor_TaskQueueInterface(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_TaskQueueInterface

// @f4 0x140d64c00
namespace ns_BSTScatterTableBase_ctor_TaskQueueInterface {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_237;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_TaskQueueInterface(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_237);
    HashEntry* entries;
    if (count != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_TaskQueueInterface

// @f4 0x140d64d60
namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_ctor {
void BSTScatterTableBase_ctor_TaskQueueInterface(void*);

void* BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TaskQueueInterface(ptr);
    return apArg1;
}
}   // namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_ctor

// @f4 0x140d64d80
namespace ns_BSTSetBase_ctor_TaskQueueInterface {
void BSTScatterTableBase_ctor_TaskQueueInterface(void*);

void* BSTSetBase_ctor_TaskQueueInterface(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TaskQueueInterface(ptr);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_TaskQueueInterface

// @f4 0x140d64e40
namespace ns_BSTScatterTableBase_dtor_TaskQueueInterface {
struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode(void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_dtor_TaskQueueInterface(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode(pTable, pTable);
                    Object3* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TaskQueueInterface

// @f4 0x140d64f40
namespace ns_BSTScatterTableKernel_dtor_TaskQueueInterface {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_TaskQueueInterface()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_TaskQueueInterface

// @f4 0x140d64f50
namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_TaskQueueInterface(void*);

void BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_TaskQueueInterface(&apArg1->m8);
}
}   // namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_dtor

// @f4 0x140d64f60
namespace ns_BSTSetBase_dtor_TaskQueueInterface {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_TaskQueueInterface(void*);

void BSTSetBase_dtor_TaskQueueInterface(Object* apArg1)
{
    BSTScatterTableBase_dtor_TaskQueueInterface(&apArg1->m8);
}
}   // namespace ns_BSTSetBase_dtor_TaskQueueInterface

// @f4 0x140d64f70
namespace ns_BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor {
// Reference-counted engine object (NiRefObject layout): slot 1 deletes the object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer).
struct RefPointer
{
    NiRefObject* object;

    void BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor();
};

// Destructor: drops the reference, deleting the object on the last release.
void RefPointer::BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor()
{
    NiRefObject* held = object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis();
}
}   // namespace ns_BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor

// @f4 0x140d64f90
namespace ns_BSTScatterTableBase_ConstIterator_dtor_TaskQueueInterface {
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_TaskQueueInterface()
{
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_dtor_TaskQueueInterface

// @f4 0x140d64fa0
namespace ns_NiPointer_BSTextureSet_operator_assign_BSTextureSet {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTextureSet_operator_assign_BSTextureSet(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTextureSet_operator_assign_BSTextureSet

// @f4 0x140d65020
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_68e8c227_operator_call {
void CELLJobs_QueuePostRenderUpdate(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_68e8c227_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>(arg1);
    CELLJobs_QueuePostRenderUpdate(value3, value2);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_68e8c227_operator_call

// @f4 0x140d65040
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TaskQueueInterface {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* BSTScatterTableEntry_scalar_deleting_dtor_TaskQueueInterface(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TaskQueueInterface

// @f4 0x140d650b0
namespace ns_HitData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HitData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HitData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HitData_dtor(apArg1, apArg2);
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
}   // namespace ns_HitData_scalar_deleting_dtor

// @f4 0x140d65110
namespace ns_BSJobs_JobList_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobList_dtor(void*, int);

void* BSJobs_JobList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSJobs_JobList_dtor(apArg1, apArg2);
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
}   // namespace ns_BSJobs_JobList_scalar_deleting_dtor

// @f4 0x140d65170
namespace ns_TaskQueueInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TaskQueueInterface_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_TaskQueueInterface_scalar_deleting_dtor

// @f4 0x140d651e0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TaskQueueInterface {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TaskQueueInterface(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TaskQueueInterface

// @f4 0x140d652d0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TaskQueueInterface {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TaskQueueInterface(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TaskQueueInterface

// @f4 0x140d653d0
namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiNode_NiPointer_NiNode {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void BSTScatterTableKernel_GetAt_TaskQueueInterface(Object*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void BSTScatterTableBase_GetAtImpl_NiPointer_NiNode_NiPointer_NiNode(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = apArg1->u0 >> 4;
	BSTScatterTableKernel_GetAt_TaskQueueInterface(apThis, apThis->u20, (unsigned int)(v0), apArg1, auiArg2);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiNode_NiPointer_NiNode

// @f4 0x140d65420
namespace ns_BSTSetBase_GetIsElement_NiPointer_NiNode {
struct Object
{
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct PointerMapNode
{
    uint64_t key;
    PointerMapNode* next;
};

struct PointerMap
{
    uint64_t unk00;
    uint32_t field08;
    uint32_t bucketMask;
    uint64_t unk10;
    PointerMapNode* end;
    uint64_t unk20;
    PointerMapNode* buckets;
};

bool BSTSetBase_GetIsElement_NiPointer_NiNode(PointerMap* map, const uint64_t* key)
{
    PointerMapNode* found = nullptr;
    PointerMapNode* bucket = map->buckets;
    if (bucket != nullptr)
    {
        uint64_t index = ((uint32_t)(*key >> 4)) & (map->bucketMask - 1);
        PointerMapNode* node = &bucket[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr)
                    break;
            } while (node != map->end);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        Object* object = (Object*)found->key;
        if (object != nullptr)
        {
            _InterlockedIncrement((long*)&object->field08);
            if (_InterlockedDecrement((long*)&object->field08) == 0)
                object->unk08();
        }
    }
    return result;
}
}   // namespace ns_BSTSetBase_GetIsElement_NiPointer_NiNode

// @f4 0x140d654a0
namespace ns_BSTScatterTableKernel_GetNewEntry_TaskQueueInterface {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TaskQueueInterface(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TaskQueueInterface

// @f4 0x140d654f0
namespace ns_BSTScatterTableKernel_GetOccupied_TaskQueueInterface {
// BSTScatterTableKernel_GetOccupied_TaskQueueInterface: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TaskQueueInterface(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TaskQueueInterface

// @f4 0x140d65510
namespace ns_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_GetPtr {
// Returns the pointer stored at the start of the object it is given.
void* BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_GetPtr(void* const* holder)
{
    return *holder;
}
}   // namespace ns_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_GetPtr

// @f4 0x140d65520
namespace ns_NiNodeSetHashPolicy_NiPointer_NiNode_Hash {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftRightQwordAt0By4(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) >> 0x4;
}
}   // namespace ns_NiNodeSetHashPolicy_NiPointer_NiNode_Hash

// @f4 0x140d65530
namespace ns_BSTScatterTableKernel_HashToEntry_TaskQueueInterface {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TaskQueueInterface(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TaskQueueInterface

// @f4 0x140d65550
namespace ns_BSTScatterTableKernel_HashToEntry_TaskQueueInterface_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_TaskQueueInterface_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TaskQueueInterface_2

// @f4 0x140d65570
namespace ns_BSTScatterTableKernel_HashToIndex_TaskQueueInterface {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_TaskQueueInterface(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_TaskQueueInterface(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_TaskQueueInterface

// @f4 0x140d65580
namespace ns_BSTScatterTableKernel_InitializeTable_TaskQueueInterface {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_TaskQueueInterface

// @f4 0x140d655a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode_NiPointer_NiNode

// @f4 0x140d655b0
namespace ns_BSPackedTaskQueue_Process {
// The object's virtual table; slot 4 is the buffer predicate.  src: reasoned name
struct ObjectVTable {
    void* m_pad000[4];
    bool (*m_pMethod4)(void* self, void* buf);   // +0x20
};

// The object.  src: reasoned name
struct Object {
    ObjectVTable* m_pVTable;          // +0x00
    uint8_t m_pad008[0x20];
    void (*m_pMethod5)(void* buf);    // +0x28
};

// Drains the buffer until the predicate returns false.  src: reasoned name
bool BSPackedTaskQueue_Process(Object* self)
{
    uint8_t buf[0x80];
    memset(buf, 0, 0x80);

    bool more = true;
    while (more)
    {
        more = self->m_pVTable->m_pMethod4(self, buf);
        if (more)
            self->m_pMethod5(buf);
    }

    return false;
}
}   // namespace ns_BSPackedTaskQueue_Process

// @f4 0x140d65680
namespace ns_BSTScatterTableBase_Rehash_TaskQueueInterface {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): hash chain cells; the entry word carries the
// key tagged in its upper bits.
struct Cell16D {
    unsigned long long entry;    // 0x00
    Cell16D* next;               // 0x08
};

// Private stand-in (Q5 debt): hash table header.
struct Hash16D {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    Cell16D* buckets;           // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_TaskQueueInterface_2(Hash16D* self, Cell16D* table, unsigned long long key,
                    Cell16D* cell);

// Doubles the bucket table (minimum 8 cells), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked cells of the old
// table under their untagged key, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_TaskQueueInterface(Hash16D* self)
{
    unsigned int oldCount = self->bucketCount;
    Cell16D* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    Cell16D* newTable = (Cell16D*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        Cell16D* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        Cell16D* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_TaskQueueInterface_2(self, self->buckets, s->entry >> 4, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TaskQueueInterface

// @f4 0x140d657e0
namespace ns_BSTScatterTableKernel_SetAt_TaskQueueInterface_2 {
// src: reasoned names for a pointer-key hash table and its collision chains.
struct PointerHashEntry {
    uintptr_t key;
    PointerHashEntry* next;
};

struct PointerHashTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    PointerHashEntry* sentinel;
};

// src: reasoned name for insertion into a pointer-key hash table.
bool InsertPointerHashEntry(PointerHashTable* table, PointerHashEntry* entries,
                            uint32_t hash, const PointerHashEntry* value)
{
    if (entries) {
    uint32_t mask = table->capacity - 1;
    PointerHashEntry* bucket = &entries[hash & static_cast<uint64_t>(mask)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
        bucket->next = table->sentinel;
        --table->freeCount;
        return true;
    }

    PointerHashEntry* freeEntry = 0;
    if (table->freeCount) {
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            PointerHashEntry* entry = &entries[table->freeIndex];
            if (!entry->next)
                freeEntry = entry;
        } while (!freeEntry);
        --table->freeCount;
    }

    PointerHashEntry* owner = &entries[static_cast<uint32_t>(bucket->key >> 4) & static_cast<uint64_t>(mask)];
    if (bucket == owner) {
        memcpy_s(freeEntry, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {

    while (owner->next != bucket)
        owner = owner->next;
    memcpy_s(freeEntry, sizeof(PointerHashEntry), bucket, sizeof(PointerHashEntry));
    owner->next = freeEntry;
    memcpy_s(bucket, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
    bucket->next = table->sentinel;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TaskQueueInterface_2

// @f4 0x140d65970
namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiNode_NiPointer_NiNode {
extern uint32_t BSTScatterTableKernel_SetAt_TaskQueueInterface(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
extern void BSTScatterTableBase_Rehash_TaskQueueInterface(uint64_t);

void BSTScatterTableBase_SetAtImpl_NiPointer_NiNode_NiPointer_NiNode(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint64_t value1;
  char value2;
  uint8_t buffer8 [8];

  value1 = *argument2;
  value2 = BSTScatterTableKernel_SetAt_TaskQueueInterface((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint32_t)(value1 >> 4 & 0xffffffff), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(buffer8));
  while (value2 == '\0') {
    BSTScatterTableBase_Rehash_TaskQueueInterface((uint64_t)(argument1));
    value2 = BSTScatterTableKernel_SetAt_TaskQueueInterface((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint32_t)(value1 >> 4 & 0xffffffff), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(buffer8));
  }
  return;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiNode_NiPointer_NiNode

// @f4 0x140d65a50
namespace ns_FilterBipedPartOnAdd_ShouldAddToWorld {
char* bhkNPCollisionObject_GetCollisionFilterInfo(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FilterBipedPartOnAdd_ShouldAddToWorld(char* arg0, char* arg1)
{
    uint64_t out1;
    char* result1 = bhkNPCollisionObject_GetCollisionFilterInfo(arg1, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(result1);
    uint32_t value3 = value2 >> 8;
    uint32_t value4 = value3 & 0x1f;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    bool value6 = value4 != value5;
    return value6;
}
}   // namespace ns_FilterBipedPartOnAdd_ShouldAddToWorld

// @f4 0x142aa3d70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface

// @f4 0x142aa3da0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TaskQueueInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TaskQueueInterface()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TaskQueueInterface

// @f4 0x142aa3db0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TaskQueueInterface {
struct FloatPair
{
    union
    {
        uint64_t bits;
        float components[2];
    };
};

extern FloatPair Scaleform_Render_Matrix3x4_float_Identity;
extern FloatPair Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
extern FloatPair Scaleform_Render_Matrix3x4_float_Identity_M_2_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_0_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_1_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_2_0;

void init_Scaleform_Render_Matrix3x4_float_Identity_TaskQueueInterface()
{
    Scaleform_Render_Matrix3x4_float_Identity.bits = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.bits = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.bits = 0;

    Scaleform_Render_Matrix3x4_float_Identity.components[0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.components[1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.components[0] = 1.0f;

    Scaleform_Render_Matrix3x4_float_Identity_M_0_2 = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_2 = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_0 = 0;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TaskQueueInterface

// @f4 0x142aa3e00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface

// @f4 0x142aa3e10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2

// @f4 0x142aa3e20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3

// @f4 0x142aa3e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4

// @f4 0x142aa3e40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5

// @f4 0x142aa3e50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6

// @f4 0x142aa3e60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7

// @f4 0x142aa3e70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8

// @f4 0x142aa3e80
namespace ns_init_ActiveQueueLock {
extern int ActiveQueueLock_uiLockCount;

void init_ActiveQueueLock()
{
    ActiveQueueLock_uiLockCount = 0;
}
}   // namespace ns_init_ActiveQueueLock

// @f4 0x142aa3e90
namespace ns_init_DEG_15_TaskQueueInterface {
extern float DEG_1_TaskQueueInterface;
extern float real_41700000;
extern float DEG_15_TaskQueueInterface;

void init_DEG_15_TaskQueueInterface()
{
	DEG_15_TaskQueueInterface = real_41700000 * DEG_1_TaskQueueInterface;
}
}   // namespace ns_init_DEG_15_TaskQueueInterface

// @f4 0x142aa3eb0
namespace ns_init_DEG_1_TaskQueueInterface {
extern float DEG_TO_RAD_TaskQueueInterface;
extern float DEG_1_TaskQueueInterface;

void init_DEG_1_TaskQueueInterface()
{
    DEG_1_TaskQueueInterface = DEG_TO_RAD_TaskQueueInterface;
}
}   // namespace ns_init_DEG_1_TaskQueueInterface

// @f4 0x142aa3ed0
namespace ns_init_DeferredCellNodeLock {
extern int DeferredCellNodeLock_uiLockCount;

void init_DeferredCellNodeLock()
{
    DeferredCellNodeLock_uiLockCount = 0;
}
}   // namespace ns_init_DeferredCellNodeLock

// @f4 0x142aa3ee0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TaskQueueInterface {
extern unsigned char EmptyIdentifierSC_TaskQueueInterface[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TaskQueueInterface()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TaskQueueInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TaskQueueInterface

// @f4 0x142aa3ef0
namespace ns_init_ForcedDeferredCellNodes {
struct DeferredCellNodeEntry
{
    uint64_t cell;
    DeferredCellNodeEntry* next;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t ForcedDeferredCellNodes_uiSize;
extern uint32_t ForcedDeferredCellNodes_uiFree;
extern uint32_t ForcedDeferredCellNodes_uiLastFree;
extern DeferredCellNodeEntry* ForcedDeferredCellNodes_pTable;

void MemoryManager_UpdateInitState(MemoryManager* heap, unsigned int* state);
void atexit_ForcedDeferredCellNodes();
void atexit_atonexit(void (*destroy)());

// src: PC_PDB_2019 0x142aa3ef0
void InitForcedDeferredCellNodes()
{
    uint32_t capacity = 1;
    uint32_t shifts = 31;
    do
    {
        if (shifts-- == 0)
            break;
        capacity *= 2;
    } while (capacity < 64);

    const bool heapInitialized = MemoryManager_Instance_uiinitFence == 2;
    ForcedDeferredCellNodes_uiSize = capacity;
    ForcedDeferredCellNodes_uiFree = capacity;
    ForcedDeferredCellNodes_uiLastFree = capacity;
    if (!heapInitialized)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    DeferredCellNodeEntry* entries = static_cast<DeferredCellNodeEntry*>(
        MemoryManager_Instance_cbuffer.Allocate(static_cast<size_t>(capacity) * sizeof(*entries), 0, false));
    ForcedDeferredCellNodes_pTable = entries;

    if (entries != nullptr)
    {
        uint32_t remaining = ForcedDeferredCellNodes_uiSize;
        if (remaining != 0)
        {
            do
            {
                entries->next = nullptr;
                ++entries;
            } while (--remaining != 0);
        }
    }

    atexit_atonexit(atexit_ForcedDeferredCellNodes);
}
}   // namespace ns_init_ForcedDeferredCellNodes

// @f4 0x142aa3f90
namespace ns_init_bhkConvert_fBS2HkScaleSC_TaskQueueInterface {
extern float fHk2BSScaleSC_TaskQueueInterface;
extern float fBS2HkScaleSC_TaskQueueInterface;

float init_bhkConvert_fBS2HkScaleSC_TaskQueueInterface()
{
    fBS2HkScaleSC_TaskQueueInterface = 1.0f / fHk2BSScaleSC_TaskQueueInterface;
    return 1.0f / fHk2BSScaleSC_TaskQueueInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TaskQueueInterface

// @f4 0x142aa3fb0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TaskQueueInterface {
extern float DEG_15_TaskQueueInterface;
extern float fMaxAngleToConsiderForwardC_TaskQueueInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TaskQueueInterface()
{
    fMaxAngleToConsiderForwardC_TaskQueueInterface = DEG_15_TaskQueueInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TaskQueueInterface

// @f4 0x142aa3fd0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface {
extern float DEG_15_TaskQueueInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface = DEG_15_TaskQueueInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface

// @f4 0x142aa3ff0
namespace ns_init_Movement_Constants_fSmallAngleS_TaskQueueInterface {
extern float DEG_1_TaskQueueInterface;
extern float fSmallAngleS_TaskQueueInterface;

void init_Movement_Constants_fSmallAngleS_TaskQueueInterface()
{
    fSmallAngleS_TaskQueueInterface = DEG_1_TaskQueueInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TaskQueueInterface

// @f4 0x142bdc6f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface

// @f4 0x142bdc750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface

// @f4 0x142bdc760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_2

// @f4 0x142bdc770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_3

// @f4 0x142bdc780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_4

// @f4 0x142bdc790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_5

// @f4 0x142bdc7a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_6

// @f4 0x142bdc7b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_7

// @f4 0x142bdc7c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TaskQueueInterface_8

// @f4 0x142bdc7d0
namespace ns_atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DynamicNodeName_TaskQueueInterface;
void BSFixedString_dtor(void *object);

void atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName() { BSFixedString_dtor(&DynamicNodeName_TaskQueueInterface); }
}   // namespace ns_atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName

// @f4 0x142bdc7e0
namespace ns_atexit_ForcedDeferredCellNodes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ForcedDeferredCellNodes_at_8;
void BSTScatterTableBase_dtor_TaskQueueInterface(void *object);

void atexit_ForcedDeferredCellNodes() { BSTScatterTableBase_dtor_TaskQueueInterface(&ForcedDeferredCellNodes_at_8); }
}   // namespace ns_atexit_ForcedDeferredCellNodes
