// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <windows.h>
#include "TESObjectREFR.h"
#include <stdarg.h>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x140d58140
namespace ns_TaskQueueInterface_FlushQueues {
void TaskQueueInterface_ProcessQueues(void*, float, int);

void TaskQueueInterface_FlushQueues(void* apArg1)
{
    TaskQueueInterface_ProcessQueues(apArg1, 2e+03f, 0x80);
}
}   // namespace ns_TaskQueueInterface_FlushQueues

// @f4 0x140d58160
namespace ns_TaskQueueInterface_ForceFlushQueues {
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

extern float BSPrecisionTimer_fFrequencyMS;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

struct BSPackedTask {
  unsigned int data[32];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual bool GetNextTask(BSPackedTask &arTask);
  char pad8[0x10];
  void *pTaskBuffer;
  char pad20[8];
  void (*pUnpackFunc)(const BSPackedTask &arTask);
};

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  void ForceFlushQueues();
};

// src: PC_PDB_2019 0x140d58160
void TaskQueueInterface::ForceFlushQueues() {
  unsigned int uiEmptyCount;
  do {
    uiEmptyCount = 0;
    __int64 iStart = BSPrecisionTimer::GetTimer();
    unsigned int uiPass = 0;
    __int64 iMaxTicks = (__int64)(BSPrecisionTimer_fFrequencyMS * 2000.0f);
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
      BSPackedTaskQueue *pFlushQueue = pActiveQueue;
      pActiveQueue = pFlushQueue == pQueue ? pSecondaryQueue : pQueue;
      ActiveQueueLock_2.Unlock();
      if (!pFlushQueue->pTaskBuffer) {
        if (++uiEmptyCount >= 2)
          break;
      } else {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        bool bMore = true;
        while (bMore) {
          bMore = pFlushQueue->GetNextTask(task);
          if (bMore)
            pFlushQueue->pUnpackFunc(task);
        }
        uiEmptyCount = 1;
      }
    } while (++uiPass < 128 && BSPrecisionTimer::GetTimer() - iStart <= iMaxTicks);
    TaskQueueInterface_ThreadID = 0;
  } while (uiEmptyCount < 2);
}
}   // namespace ns_TaskQueueInterface_ForceFlushQueues

// @f4 0x140d58300
namespace ns_TaskQueueInterface_QueueSkyEmittanceUpdate {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};

class NiColor {
public:
    float r;
    float g;
    float b;
};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiNode* pNode;
    float fRed;
    uint32_t uiPad14;
    float fGreen;
    uint32_t uiPad1c;
    float fBlue;
    uint8_t ucData[0x5c];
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
    void QueueSkyEmittanceUpdate(NiNode* __restrict apNode, NiColor* __restrict apEmitColor);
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

// Queues the update of the sky's emittance color.
// src: PC_PDB_2019 0x140d58300
void TaskQueueInterface::QueueSkyEmittanceUpdate(NiNode* __restrict apNode, NiColor* __restrict apEmitColor) {
    BSPackedTask task;
    task.eType = 2;
    task.pNode = apNode;
    task.fRed = apEmitColor->r;
    task.fGreen = apEmitColor->g;
    task.fBlue = apEmitColor->b;
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueSkyEmittanceUpdate

// @f4 0x140d583f0
namespace ns_TaskQueueInterface_QueueScriptFunctionCall {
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

struct SCRIPT_PARAMETER {
  const char *paramName;
  unsigned int paramType;
  bool optional;
};

struct SCRIPT_FUNCTION {
  const char *functionName;
  const char *shortName;
  unsigned int output;
  const char *helpString;
  bool referenceFunction;
  unsigned short paramCount;
  SCRIPT_PARAMETER *parameters;
  char rest[0x50 - 0x30];
};

extern SCRIPT_FUNCTION scriptFunctions_2[];
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

union BSPackedTaskData {
  unsigned int uiValue;
  int iValue;
  float fValue;
  void *pValue;
  TESObjectREFR *pRef;
};

struct BSPackedTask {
  BSPackedTaskData data[16];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual bool QueueTask(const BSPackedTask &arTask);
};

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  static void TaskUnpackFunc(const BSPackedTask &arTask);
  void QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...);
};

// src: PC_PDB_2019 0x140d583f0
void TaskQueueInterface::QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...) {
  BSPackedTask task;
  memset(&task, 0, sizeof(task));
  task.data[0].uiValue = 0x1b;
  task.data[1].uiValue = aeFunc;
  task.data[2].pRef = apRefObject;
  if (apRefObject)
    _InterlockedIncrement(&apRefObject->m_uiRefCount);
  va_list argList;
  va_start(argList, apRefObject);
  int iSlot = 3;
  int iCount = scriptFunctions_2[aeFunc - 0x1000].paramCount;
  for (int i = 0; i < iCount; ++i) {
    if (iSlot < 16) {
      switch (scriptFunctions_2[aeFunc - 0x1000].parameters[i].paramType) {
      case 1:
      case 8:
        task.data[iSlot++].iValue = va_arg(argList, int);
        break;
      case 2:
        task.data[iSlot++].fValue = (float)va_arg(argList, double);
        break;
      case 4:
      case 6: {
        TESObjectREFR *pRef = va_arg(argList, TESObjectREFR *);
        task.data[iSlot].pRef = pRef;
        if (pRef)
          _InterlockedIncrement(&pRef->m_uiRefCount);
        ++iSlot;
        break;
      }
      }
    }
  }
  va_end(argList);
  if (TaskQueueInterface_bActive) {
    unsigned int uiMainThread = TaskQueueInterface_ThreadID;
    if (uiMainThread != GetCurrentThreadId()) {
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
    bool bQueued = pActiveQueue->QueueTask(task);
    ActiveQueueLock_2.Unlock();
    if (bQueued)
      return;
    }
  }
  TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueScriptFunctionCall

// @f4 0x140d585d0
namespace ns_TaskQueueInterface_QueueWeaponFire {
// src: PC_PDB_2019 0x140d585d0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct RefStub {
    uint8_t u0[0x28];
    uint32_t formFlags;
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
    void* weapon;
    uint32_t refHandle;
    uint32_t u14;
    BGSEquipIndex equipIdx;
    uint32_t u1C;
    void* ammo;
    uint8_t u28[0x80 - 0x28];
};
}  // namespace

extern "C" {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, RefStub* ref);
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    void* pQueue;
    void* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueWeaponFire(void* apWeapon, RefStub* apRefObject, BGSEquipIndex aEquipIndex, void* apAmmo);
};

void TaskQueueInterface::QueueWeaponFire(void* apWeapon, RefStub* apRefObject, BGSEquipIndex aEquipIndex, void* apAmmo) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x1C;
    task.weapon = apWeapon;
    uint32_t handle;
    if (apRefObject && (apRefObject->formFlags & 0x3FFu) == 0) {
        handle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apRefObject);
    }
    task.refHandle = handle;
    task.ammo = apAmmo;
    task.equipIdx = aEquipIndex;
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
}   // namespace ns_TaskQueueInterface_QueueWeaponFire

// @f4 0x140d589f0
namespace ns_TaskQueueInterface_QueueNodeAttach {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Object
{
    char pad00[8];
    volatile long refCount;
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Object* first;
    Object* second;
    uint8_t flagA;
    char pad19[7];
    uint8_t flagB;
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

    void TaskQueueInterface_QueueNodeAttach(Object* a, Object* b, uint8_t flagA, uint8_t flagB);
};

void Owner::TaskQueueInterface_QueueNodeAttach(Object* a, Object* b, uint8_t flagA, uint8_t flagB)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 3;
    request.first = a;
    request.second = b;
    request.flagB = flagB;
    request.flagA = flagA;
    _InterlockedIncrement(&a->refCount);
    _InterlockedIncrement(&b->refCount);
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
}   // namespace ns_TaskQueueInterface_QueueNodeAttach

// @f4 0x140d58ae0
namespace ns_TaskQueueInterface_QueueNodeDetach {
extern "C" {
extern unsigned char TaskQueueInterface_bActive;
extern unsigned TaskQueueInterface_ThreadID;
extern unsigned ActiveQueueLock_2;
extern unsigned ActiveQueueLock_uiLockCount;
void memset_2(void*, int, int);
void BSSpinLock_Lock(BSSpinLock*, const char*);
void TaskQueueInterface_TaskUnpackFunc(void*);
extern __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
}

// NiAVObject ref-count header  // src: PDB 1.10.155
struct RefCountedObject
{
    void* vtable;
    long refCount;
};

// TaskQueueInterface  // src: PDB 1.10.155
struct TaskQueueInterface
{
    void* pQueue;
    void* pSecondaryQueue;
    void* pActiveQueue;
};

// BSPackedTask: 0x80 bytes; first TaskData holds an int type code, second holds a pointer.  // src: PDB 1.10.155
struct BSPackedTask
{
    union TaskData
    {
        int iData;
        void* pData;
    };
    TaskData data[16];
};

// TaskQueueInterface::QueueNodeDetach  // src: PDB 1.10.155
void TaskQueueInterface_QueueNodeDetach(TaskQueueInterface* self, void* apObject)
{
    if (apObject != nullptr)
    {
        BSPackedTask arTask;
        memset_2(&arTask, 0, 0x80);
        arTask.data[0].iData = 4;
        arTask.data[1].pData = apObject;
        _InterlockedIncrement(&((RefCountedObject*)apObject)->refCount);

        if (!TaskQueueInterface_bActive)
            goto LABEL_8;
        unsigned int threadId = TaskQueueInterface_ThreadID;
        if (threadId == GetCurrentThreadId())
            goto LABEL_8;

        BSSpinLock* lock = (BSSpinLock*)&ActiveQueueLock_2;
        BSSpinLock_Lock(lock, nullptr);

        void* queue = self->pActiveQueue;
        void** vtable = *(void***)queue;
        typedef bool (*PushFn)(void*, BSPackedTask*);
        bool pushed = ((PushFn)vtable[1])(queue, &arTask);

        unsigned int old = ActiveQueueLock_uiLockCount;
        unsigned int next = old - 1;
        if (next == 0)
        {
            ActiveQueueLock_2 = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, (long)next, (long)old);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }

        if (!pushed)
            goto LABEL_8;
        return;

    LABEL_8:
        TaskQueueInterface_TaskUnpackFunc(&arTask);
    }
}
}   // namespace ns_TaskQueueInterface_QueueNodeDetach

// @f4 0x140d58bb0
namespace ns_TaskQueueInterface_QueueNodeRemoveAllChildren {
struct Message;

struct Msg {
	uint32_t type;
	uint32_t unk04;
	void* payload;
	uint32_t unk10;
	uint32_t unk14;
	uint8_t rest[0x80 - 0x18];
};

struct RefCounted {
	uint64_t unk00;
	long refCount;
};

struct DispatchTarget {
	virtual void unk00();
	virtual bool unk08(Msg* msg);
};

struct Dispatcher {
	uint64_t unk00;
	uint64_t unk08;
	DispatchTarget* target;
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;
void TaskQueueInterface_TaskUnpackFunc(Message*);

void TaskQueueInterface_QueueNodeRemoveAllChildren(Dispatcher* dispatcher, RefCounted* payload)
{
	if (payload == 0)
		return;

	Msg msg;
	memset(&msg, 0, 0x80);
	msg.type = 0x33;
	msg.payload = payload;
	_InterlockedIncrement(&payload->refCount);

	if (TaskQueueInterface_bActive != 0) {
		uint32_t ownerThread = TaskQueueInterface_ThreadID;
		if (ownerThread != GetCurrentThreadId()) {
			ActiveQueueLock_2.Lock(0);
			bool handled = dispatcher->target->unk08(&msg);
			ActiveQueueLock_2.Unlock();
			if (handled)
				return;
		}
	}

	TaskQueueInterface_TaskUnpackFunc((Message*)&msg);
}
}   // namespace ns_TaskQueueInterface_QueueNodeRemoveAllChildren

// @f4 0x140d58c80
namespace ns_TaskQueueInterface_QueueBiped3DDetach {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class TESObjectREFR;

// The bits of a handle: an index into the handle table and an age.
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A typed handle to an object in the handle table.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    uint32_t uiPad04;
    BSUntypedPointerHandle<21, 5> hOwner;
    uint32_t uiPad0c;
    NiAVObject* pObject;
    bool bShouldRetarget3D;
    uint8_t ucData[0x67];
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
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* __restrict apObject,
                            bool abShouldRetarget3D);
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

// Queues the detachment of a biped object from its owner.
// src: PC_PDB_2019 0x140d58c80
void TaskQueueInterface::QueueBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* __restrict apObject,
                                            bool abShouldRetarget3D) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 0x2e;
        task.hOwner = ahOwner.hHandle;
        task.pObject = apObject;
        task.bShouldRetarget3D = abShouldRetarget3D;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueBiped3DDetach

// @f4 0x140d58d70
namespace ns_TaskQueueInterface_QueueSSNRemoveObject {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* pObject;
    int32_t iIndex;
    uint8_t ucData[0x6c];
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
    void QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex);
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

// Queues the removal of an object from its shadow scene node.
// src: PC_PDB_2019 0x140d58d70
void TaskQueueInterface::QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 5;
        task.pObject = apObject;
        task.iIndex = aiIndex;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueSSNRemoveObject

// @f4 0x140d5a190
namespace ns_TaskQueueInterface_QueueHavokRemove {
struct Message;

struct EventTarget
{
    virtual void unk00();
    virtual bool unk08(void* event);
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    EventTarget* target;
};

struct Event
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
    uint8_t rest[0x80 - 0x10];
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void memset_2(void* dest, int value, size_t count);
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message*);

void TaskQueueInterface_QueueHavokRemove(Object* source, void* payload)
{
    if (payload == 0)
        return;

    _InterlockedIncrement((long*)((uint8_t*)payload + 8));

    Event event;
    memset_2(&event, 0, 0x80);
    event.type = 0x11;
    event.payload = payload;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId())
        {
            ActiveQueueLock_2.Lock(0);
            EventTarget* target = source->target;
            bool handled = target->unk08(&event);
            ActiveQueueLock_2.Unlock();
            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc((Message*)&event);
}
}   // namespace ns_TaskQueueInterface_QueueHavokRemove

// @f4 0x140d5a350
namespace ns_TaskQueueInterface_QueueHavokCollisionLayerChange {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    uint32_t uiLayer;
    uint8_t ucData[0x6c];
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
    void QueueHavokCollisionLayerChange(NiAVObject* __restrict ap3D, uint32_t auiLayer);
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

// Queues a change of the collision layer of an object's physics.
// src: PC_PDB_2019 0x140d5a350
void TaskQueueInterface::QueueHavokCollisionLayerChange(NiAVObject* __restrict ap3D, uint32_t auiLayer) {
    if (ap3D) {
        ap3D->IncRefCount();
        BSPackedTask task;
        task.eType = 0x20;
        task.p3D = ap3D;
        task.uiLayer = auiLayer;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionLayerChange

// @f4 0x140d5a430
namespace ns_TaskQueueInterface_QueueHavokCollisionFilterChange {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};
class bhkNPCollisionObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    bhkNPCollisionObject* pColObj;
    uint32_t uiFilter;
    uint8_t ucData[0x6c];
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
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject* apColObj, uint32_t auiFilter);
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

// Queues a change of the collision filter of a physics object.
// src: PC_PDB_2019 0x140d5a430
void TaskQueueInterface::QueueHavokCollisionFilterChange(bhkNPCollisionObject* apColObj, uint32_t auiFilter) {
    if (apColObj) {
        apColObj->IncRefCount();
        BSPackedTask task;
        task.eType = 0x21;
        task.pColObj = apColObj;
        task.uiFilter = auiFilter;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionFilterChange

// @f4 0x140d5a510
namespace ns_TaskQueueInterface_QueueHavokCollisionLayerGroupChange {
enum COL_LAYER {
    COL_LAYER_UNIDENTIFIED = 0
};

class NiAVObject {
public:
    void* vftable;
    volatile long m_uiRefCount;
};

struct BSPackedTask {
    uint32_t eType;
    uint32_t pad04;
    NiAVObject* pObject;
    COL_LAYER eLayer;
    uint32_t pad14;
    uint32_t uiGroup;
    uint64_t rest[12];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& aTask);
};

extern bool TaskQueueInterface_bActive;
extern volatile uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    static void TaskUnpackFunc(const BSPackedTask& aTask);
    void QueueHavokCollisionLayerGroupChange(NiAVObject* ap3D, COL_LAYER aeLayer, unsigned int aiGroup);
};

// src: PC_PDB_2019 0x140d5a510
void TaskQueueInterface::QueueHavokCollisionLayerGroupChange(NiAVObject* ap3D, COL_LAYER aeLayer, unsigned int aiGroup) {
    if (!ap3D) {
        return;
    }

    _InterlockedIncrement(&ap3D->m_uiRefCount);

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = 0x22;
    task.pObject = ap3D;
    task.eLayer = aeLayer;
    task.uiGroup = aiGroup;

    if (TaskQueueInterface_bActive) {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool queued = pActiveQueue->QueueTask(task);
            ActiveQueueLock_2.Unlock();
            if (queued) {
                return;
            }
        }
    }

    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionLayerGroupChange

// @f4 0x140d5a600
namespace ns_TaskQueueInterface_QueueHavokScaleDynamicMass {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    float fScale;
    uint8_t ucData[0x6c];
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
    void QueueHavokScaleDynamicMass(NiAVObject* __restrict ap3D, float afScale);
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

// Queues a change of the dynamic mass scale of an object's physics.
// src: PC_PDB_2019 0x140d5a600
void TaskQueueInterface::QueueHavokScaleDynamicMass(NiAVObject* __restrict ap3D, float afScale) {
    if (ap3D) {
        ap3D->IncRefCount();
        BSPackedTask task;
        task.eType = 0x23;
        task.p3D = ap3D;
        task.fScale = afScale;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokScaleDynamicMass

// @f4 0x140d5a6e0
namespace ns_TaskQueueInterface_QueueHavokMove {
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

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pRef;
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
    void QueueHavokMove(TESObjectREFR* apRef);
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

// Queues the update of a reference's physics after it moved.
// src: PC_PDB_2019 0x140d5a6e0
void TaskQueueInterface::QueueHavokMove(TESObjectREFR* apRef) {
    if (apRef) {
        BSPackedTask task;
        task.eType = 0x28;
        task.pRef = apRef;
        apRef->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokMove

// @f4 0x140d5a7b0
namespace ns_TaskQueueInterface_QueueHavokDetach {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class TESWaterForm;
class TESFileArray;

// src: PDB 1.10.155
class NiAVObject {
public:
    const void* vtable;
    long m_uiRefCount;
};

struct LOADED_REF_DATA {
    const void* HandleList;
    NiAVObject* m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
};

enum LOADED_DATA_FLAGS {
    LOADED_DATA_HAVOK_INITED = 1
};

struct TESObjectREFRVTable {
    const void* precedingSlots[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

struct ActorValueChangedEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    unsigned char cNotifying;
};

struct OBJ_REFR {
    struct __declspec(align(16)) Point {
        float x;
        float y;
        float z;
    };

    Point Angle;
    Point Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR {
public:
    const TESObjectREFRVTable* vtable;
    const TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    unsigned char cFormType;

    const void* handleRefVTable;
    long m_uiRefCount;
    const void* activeGraphEventSinkVTable;
    const void* animationGraphEventSinkVTable;
    const void* inventoryEventSinkVTable;
    const void* animationGraphManagerVTable;
    const void* keywordFormVTable;
    const void* actorValueOwnerVTable;
    ActorValueChangedEventSource actorValueChangedEvents;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
};

struct BSPackedTask {
    union PackedTaskVariantData {
        int iData;
        void* pData;
    };

    PackedTaskVariantData pTaskDataA[16];
};

class BSPackedTaskQueue {
public:
    class MessageQueue {
    public:
        virtual ~MessageQueue();
        virtual bool Push(const BSPackedTask& task);
    };

    MessageQueue Queue;
};

class TaskQueueInterface {
public:
    enum PACKED_TASK_TYPES {
        TASK_HAVOKDETACH = 41
    };

    void QueueHavokDetach(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& task);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// src: PC_PDB_2019 0x140d5a7b0
void TaskQueueInterface::QueueHavokDetach(TESObjectREFR* apRef)
{
    if (!apRef) {
        return;
    }

    const bool havokInitialized = apRef->pLoadedData
        ? (apRef->pLoadedData->iFlags & LOADED_DATA_HAVOK_INITED) != 0
        : false;
    if (!havokInitialized) {
        return;
    }

    NiAVObject* node = apRef->vtable->Get3D(apRef);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.pTaskDataA[0].iData = TASK_HAVOKDETACH;
    task.pTaskDataA[1].pData = apRef;
    task.pTaskDataA[2].pData = node;
    _InterlockedIncrement(&apRef->m_uiRefCount);
    if (node) {
        _InterlockedIncrement(&node->m_uiRefCount);
    }
    bool queued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            queued = pActiveQueue->Queue.Push(task);
            ActiveQueueLock_2.Unlock();
        }
    }
    if (!queued) {
        TaskUnpackFunc(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokDetach

// @f4 0x140d5a9a0
namespace ns_TaskQueueInterface_QueueHavokConstrainObjectsAndAdd {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class TESObjectREFR {
public:
    void IncRef() {
        _InterlockedIncrement((long*)((char*)this + 0x28));
    }
};

class NiAVObject {
public:
    void IncRef() {
        _InterlockedIncrement((long*)((char*)this + 8));
    }
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    int32_t i08;
    uint32_t pad0C;
    TESObjectREFR* ref1;
    TESObjectREFR* ref2;
    NiAVObject* obj1;
    NiAVObject* obj2;
    float p1x;
    uint32_t pad34;
    float p1y;
    uint32_t pad3C;
    float p1z;
    uint32_t pad44;
    float p2x;
    uint32_t pad4C;
    float p2y;
    uint32_t pad54;
    float p2z;
    uint32_t pad5C;
    uint32_t u60;
    uint32_t pad64;
    float f68;
    uint32_t pad6C;
    bool b70;
    uint8_t pad71, pad72, pad73;
    uint32_t pad74;
    uint64_t pad78;
};

class TaskQueue {
public:
    virtual ~TaskQueue();
    virtual bool QueueTask(const BSPackedTask& task);
};

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

class TaskQueueInterface {
public:
    uint64_t m00, m08;
    TaskQueue* queue;

    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueHavokConstrainObjectsAndAdd(int32_t a, TESObjectREFR* r1, TESObjectREFR* r2, NiAVObject* o1, NiAVObject* o2, const NiPoint3& p1, const NiPoint3& p2, uint32_t u, float f, bool b);
};

void TaskQueueInterface::QueueHavokConstrainObjectsAndAdd(int32_t a, TESObjectREFR* r1, TESObjectREFR* r2, NiAVObject* o1, NiAVObject* o2, const NiPoint3& p1, const NiPoint3& p2, uint32_t u, float f, bool b) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x47;
    task.i08 = a;
    task.ref1 = r1;
    task.ref2 = r2;
    task.obj1 = o1;
    task.obj2 = o2;
    task.p1x = p1.x;
    task.p1y = p1.y;
    task.p1z = p1.z;
    task.p2x = p2.x;
    task.p2y = p2.y;
    task.p2z = p2.z;
    task.u60 = u;
    task.f68 = f;
    task.b70 = b;
    if (r1) r1->IncRef();
    if (r2) r2->IncRef();
    if (o1) o1->IncRef();
    if (o2) o2->IncRef();

    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            bool ok = queue->QueueTask(task);
            ActiveQueueLock_2.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokConstrainObjectsAndAdd

// @f4 0x140d5ac10
namespace ns_TaskQueueInterface_QueueKillHavok {
// Reference-counted base of the scene graph objects.
class NiRefObject {
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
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
    void QueueKillHavok(NiAVObject* ap3D);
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

// Queues the removal of an object's physics.
// src: PC_PDB_2019 0x140d5ac10
void TaskQueueInterface::QueueKillHavok(NiAVObject* ap3D) {
    BSPackedTask task;
    task.eType = 0x58;
    task.p3D = ap3D;
    if (ap3D) {
        ap3D->IncRefCount();
    }
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueKillHavok

// @f4 0x140d5adb0
namespace ns_TaskQueueInterface_QueueAttachEnchantmentVisuals {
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

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pRef;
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
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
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

// Queues the attachment of a reference's enchantment visuals.
// src: PC_PDB_2019 0x140d5adb0
void TaskQueueInterface::QueueAttachEnchantmentVisuals(TESObjectREFR* apRef) {
    BSPackedTask task;
    task.eType = 0x40;
    task.pRef = apRef;
    if (apRef) {
        apRef->IncRefCount();
    }
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachEnchantmentVisuals

// @f4 0x140d5af30
namespace ns_TaskQueueInterface_QueueAttachWeapon {
// An object with an atomic reference count at +0x28.  src: reasoned (lock inc at +0x28)
struct HandleRefObject28 {
    char unk00[0x28];
    volatile long refCount;
};

// An object with an atomic reference count at +8.  src: reasoned (NiRefObject layout)
struct RefObject08 {
    void* vtable;
    volatile long refCount;
};

// A 16-byte value: a key and a reference-counted object.  src: reasoned (copied as two qwords)
struct EventTarget {
    uint64_t key;
    RefObject08* object;
};

// A 128-byte queued event.  src: reasoned (memset 0x80, type 0x12)
struct QueuedEvent {
    uint32_t type;
    HandleRefObject28* source;
    EventTarget target;
    uint32_t value;
    char unk24[0x80 - 0x24];
};

// Receives events directly when the queue lock is free.  src: reasoned (vtable slot 1 takes the event)
struct EventSink {
    virtual void Unk00();
    virtual bool Handle(QueuedEvent* event);
};

// The dispatcher: a sink at +0x10.  src: reasoned
struct EventDispatcher {
    char unk00[0x10];
    EventSink* sink;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void TaskQueueInterface_TaskUnpackFunc(QueuedEvent* event);

// Builds an event of type 0x12 and hands it to the sink, or queues it.  src: reasoned
void TaskQueueInterface_QueueAttachWeapon(EventDispatcher* dispatcher, HandleRefObject28* source, const EventTarget& target, uint32_t value)
{
    QueuedEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x12;
    event.source = source;
    event.target.key = target.key;
    event.target.object = target.object;
    event.value = value;
    if (source)
        _InterlockedIncrement(&source->refCount);
    if (target.object)
        _InterlockedIncrement(&target.object->refCount);

    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            bool handled = dispatcher->sink->Handle(&event);
            uint32_t count = ActiveQueueLock_2.lockCount;
            uint32_t newCount = count - 1;
            if (newCount == 0) {
                ActiveQueueLock_2.owningThread = newCount;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_2.lockCount, newCount, count);
            } else {
                _InterlockedDecrement((long*)&ActiveQueueLock_2.lockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace ns_TaskQueueInterface_QueueAttachWeapon

// @f4 0x140d5e1f0
namespace ns_TaskQueueInterface_QueueVATSOcclusionQuery {
struct SharedTarget {
    volatile long refCount;
};

// A counted pointer; the count is at the start of the object.  src: modding community (BSTSmartPointer)
struct TargetPointer {
    SharedTarget* target;
};

// A queued engine message.
struct EngineMessage {
    uint32_t type;
    SharedTarget* target;
    uint8_t unk10[0x70];
};

class MessageHandler {
public:
    virtual void Unk00();
    virtual bool Handle(EngineMessage* message);
};

struct MessageDispatcher {
    uint8_t unk00[0x10];
    MessageHandler* handler;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void TaskQueueInterface_TaskUnpackFunc(EngineMessage* message);

inline void Unlock(BSSpinLock* lock) {
    lock->Unlock();
}

// Sends a type 0x5d message for target: off the main thread the handler may take it directly, otherwise it is queued.
void TaskQueueInterface_QueueVATSOcclusionQuery(MessageDispatcher* dispatcher, TargetPointer* target) {
    EngineMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x5d;
    if (target->target) {
        _InterlockedIncrement(&target->target->refCount);
    }
    message.target = target->target;
    if (TaskQueueInterface_bActive) {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock_2, 0);
            bool handled = dispatcher->handler->Handle(&message);
            Unlock(&ActiveQueueLock_2);
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueVATSOcclusionQuery

// @f4 0x140d5e2c0
namespace ns_TaskQueueInterface_QueueVATSEffectDisable {
// Stand-in for the packed task: first dword is the task type, the rest is payload.
struct BSPackedTask {
    uint32_t type;
    unsigned char payload[0x7c];
};

// Stand-in for the packed task queue: slot 1 pushes one task and reports whether it was queued.
struct PackedTaskQueueStub {
    virtual void Reserved0();
    virtual bool TryPush(const BSPackedTask& task);
};

// Stand-in for the owning object: only the queue pointer used here, at its real offset.
struct TaskQueueStub {
    PackedTaskQueueStub* pQueue;
    PackedTaskQueueStub* pSecondaryQueue;
    PackedTaskQueueStub* pActiveQueue;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern BSSpinLock ActiveQueueLock_2;
extern uint32_t TaskQueueInterface_ThreadID;
extern bool TaskQueueInterface_bActive;

void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* task);

// Queues a VATS-disable task on the active queue when the queue is in use by another thread,
// otherwise runs it directly.
void TaskQueueInterface_QueueVATSEffectDisable(TaskQueueStub* self) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5e;
    bool queued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            ActiveQueueLock_2.Lock();
            queued = self->pActiveQueue->TryPush(task);
            ActiveQueueLock_2.Unlock();
        }
    }
    if (!queued) {
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueVATSEffectDisable

// @f4 0x140d5e480
namespace ns_TaskQueueInterface_QueuePlayerPassTime {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct TaskMessage {
    uint32_t type;
    uint32_t unk04;
    uint32_t value;
    uint32_t unk0C;
    bool flag;
    uint8_t payload[0x6f];
};

class TaskMessageQueue {
public:
    virtual ~TaskMessageQueue();
    virtual bool TryPush(TaskMessage* message);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void TaskQueueInterface_TaskUnpackFunc(TaskMessage* message);

inline bool IsMainThread()
{
    uint32_t mainThread = TaskQueueInterface_ThreadID;
    return mainThread == GetCurrentThreadId();
}

inline void UnlockSpinLock(BSSpinLock& lock)
{
    lock.Unlock();
}

struct TaskDispatcher {
    void* unk00;
    void* unk08;
    TaskMessageQueue* queue;

    void TaskQueueInterface_QueuePlayerPassTime(uint32_t value, bool flag);
};

// Builds a type-100 message; off the main thread it is queued when possible, otherwise it is handled at once.
void TaskDispatcher::TaskQueueInterface_QueuePlayerPassTime(uint32_t value, bool flag)
{
    TaskMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 100;
    message.value = value;
    message.flag = flag;
    if (TaskQueueInterface_bActive && !IsMainThread()) {
        BSSpinLock_Lock(&ActiveQueueLock_2, 0);
        bool queued = queue->TryPush(&message);
        UnlockSpinLock(ActiveQueueLock_2);
        if (queued) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueuePlayerPassTime

// @f4 0x140d5e610
namespace ns_TaskQueueInterface_QueueClosePipboy {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A message for the handler: its type and an argument block.
struct HandlerMessage {
    uint32_t type;
    uint32_t arguments[31];
};

// Receives messages posted from other threads.
class MessageListener {
public:
    virtual ~MessageListener();
    virtual bool Post(HandlerMessage& message);
};

struct MessageOwner {
    void* unk00;
    void* unk08;
    MessageListener* listener;

    void TaskQueueInterface_QueueClosePipboy();
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(HandlerMessage& message);

// Whether the caller runs on the thread that handles messages.
inline bool IsOwningThread()
{
    uint32_t owningThread = TaskQueueInterface_ThreadID;
    return owningThread == GetCurrentThreadId();
}

// Sends message 0x66: posted to the listener when called off the owning thread, otherwise handled at once.
void MessageOwner::TaskQueueInterface_QueueClosePipboy()
{
    HandlerMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x66;
    if (TaskQueueInterface_bActive && !IsOwningThread()) {
        BSSpinLock_Lock(&ActiveQueueLock_2, 0);
        bool posted = listener->Post(message);
        ActiveQueueLock_2.Unlock();
        if (posted) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(message);
}
}   // namespace ns_TaskQueueInterface_QueueClosePipboy

// @f4 0x140d5e6d0
namespace ns_TaskQueueInterface_QueueTogglePipboyLight {
struct Message {
	uint32_t type;
	uint8_t unk04[0x7C];
};

struct MessageHandler {
	virtual void unk00();
	virtual bool unk08(Message* message);
};

struct MessageOwner {
	uint64_t unk00;
	uint64_t unk08;
	MessageHandler* handler;
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void memset_2(void* dest, int value, size_t size);
void TaskQueueInterface_TaskUnpackFunc(Message* message);

void TaskQueueInterface_QueueTogglePipboyLight(MessageOwner* owner)
{
	Message message;
	memset_2(&message, 0, 0x80);
	message.type = 0x67;

	if (TaskQueueInterface_bActive != 0) {
		uint32_t threadId = TaskQueueInterface_ThreadID;
		if (threadId != GetCurrentThreadId()) {
			ActiveQueueLock_2.Lock(0);
			bool handled = owner->handler->unk08(&message);
			ActiveQueueLock_2.Unlock();
			if (handled)
				return;
		}
	}

	TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueTogglePipboyLight

// @f4 0x140d5e870
namespace ns_TaskQueueInterface_QueueLooksMenuPick {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// 0x80-byte message block, zero-filled before use.
struct QueuedMessage {
    uint32_t type;   // 0x00
    uint32_t unk04;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

class MessageSink {
public:
    virtual ~MessageSink();
    virtual bool Post(QueuedMessage* message);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void TaskQueueInterface_TaskUnpackFunc(QueuedMessage* message);

inline bool IsOwningThread()
{
    uint32_t owningThread = TaskQueueInterface_ThreadID;
    return owningThread == GetCurrentThreadId();
}

struct MessageSource {
    void* unk00;
    void* unk08;
    MessageSink* sink;   // 0x10

    void TaskQueueInterface_QueueLooksMenuPick();
};

// Sends message 0x69: queued through the sink when called off the owning thread, else handled directly.
void MessageSource::TaskQueueInterface_QueueLooksMenuPick()
{
    QueuedMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x69;
    if (TaskQueueInterface_bActive && !IsOwningThread()) {
        ActiveQueueLock_2.Lock();
        bool posted = sink->Post(&message);
        ActiveQueueLock_2.Unlock();
        if (posted)
            return;
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueLooksMenuPick

// @f4 0x140d5eb10
namespace ns_TaskQueueInterface_QueueActorHeadPostLoad {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Target
{
    char pad[0x30];
    volatile long refCount;     // 0x30
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Target* target;   // 0x08
    char rest[0x80 - 0x10];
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

    void TaskQueueInterface_QueueActorHeadPostLoad(Target* target);
};

void Owner::TaskQueueInterface_QueueActorHeadPostLoad(Target* target)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.type = 0x6c;
    request.target = target;
    _InterlockedIncrement(&target->refCount);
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
}   // namespace ns_TaskQueueInterface_QueueActorHeadPostLoad

// @f4 0x140d5ee70
namespace ns_TaskQueueInterface_QueueTransferActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class TESObjectREFR;

template <uint32_t BITS, uint32_t FLAGS>
class BSUntypedPointerHandle
{
public:
    uint32_t m_Index;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle(const BSPointerHandle& other) { this->m_Index = other.m_Index; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ActiveEffect
{
public:
    bool IsQueued() const { return (uiFlags >> 30) & 1; }

    void* vtbl;                 // 0x00
    volatile long refCount;     // 0x08
    char pad0C[0x84 - 0x0C];
    uint32_t uiFlags;           // 0x84
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    uint32_t from;              // 0x08
    uint32_t pad0C;
    uint32_t to;                // 0x10
    uint32_t pad14;
    ActiveEffect* effect;       // 0x18
    char rest[0x80 - 0x20];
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
    void QueueTransferActiveEffect(RefHandle ahFromTarget, RefHandle ahToTarget, ActiveEffect& arEffect);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

// src: PC_PDB_2019 0x140d5ee70
void TaskQueueInterface::QueueTransferActiveEffect(RefHandle ahFromTarget, RefHandle ahToTarget, ActiveEffect& arEffect)
{
    if (arEffect.IsQueued())
        return;
    arEffect.uiFlags |= 0x40000000;
    BSPackedTask task;
    _InterlockedIncrement(&arEffect.refCount);
    memset(&task, 0, sizeof(task));
    task.type = 0x70;
    task.from = ahFromTarget.m_Index;
    task.to = ahToTarget.m_Index;
    task.effect = &arEffect;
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
}   // namespace ns_TaskQueueInterface_QueueTransferActiveEffect

// @f4 0x140d5ef70
namespace ns_TaskQueueInterface_QueueBreakableParticleFX {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Message {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;
    uint32_t pad0c;
    RefCounted* object;
    uint8_t rest[0x68];
};

struct Queue {
    virtual void Unknown0();
    virtual bool Post(Message* message);
};

struct Owner {
    uint8_t pad00[0x10];
    Queue* queue;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock_2;

void TaskQueueInterface_TaskUnpackFunc(Message* message);

// src: reasoned
void TaskQueueInterface_QueueBreakableParticleFX(Owner* self, uint32_t value, RefCounted* object) {
    Message message;
    memset(&message, 0, sizeof(message));
    message.type = 0x74;
    message.value = value;
    _InterlockedIncrement(&object->refCount);
    message.object = object;
    if (TaskQueueInterface_bActive) {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread == GetCurrentThreadId()) {
            TaskQueueInterface_TaskUnpackFunc(&message);
            return;
        }
        ActiveQueueLock_2.Lock();
        bool posted = self->queue->Post(&message);
        ActiveQueueLock_2.Unlock();
        if (posted) return;
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace ns_TaskQueueInterface_QueueBreakableParticleFX
