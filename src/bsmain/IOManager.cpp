// Functions of bsmain/IOManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x141ca21b0
namespace ns_BSTaskThread_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern const void* BSTaskThread_vftable[];

struct BSThread {
    const void* const* vtable;  // 0x00
    uint8_t unk08[0x78];

    BSThread() { BSThread_ctor(); }
    BSThread* BSThread_ctor();
};

// src: RTTI (BSTaskThread vtable, base BSThread)
struct BSTaskThread : BSThread {
    void* unk80;                // 0x80
    void* event;                // 0x88
    bool stopRequested;         // 0x90

    BSTaskThread();
};

BSTaskThread::BSTaskThread()
{
    vtable = BSTaskThread_vftable;
    void** pending = &unk80;
    *pending = 0;
    event = CreateEventA(0, 0, 0, 0);
    bool* stop = &stopRequested;
    *stop = false;
}
}   // namespace ns_BSTaskThread_ctor

// @f4 0x141ca2200
namespace ns_BSTaskThread_dtor {
void BSThread_dtor(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        BSThread_dtor(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void BSTaskThread_dtor(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace ns_BSTaskThread_dtor

// @f4 0x141ca2240
namespace ns_BSTaskThread_SignalTask {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct Thread {
    char unk00[0x40];
    unsigned long threadId;  // 40
    char unk44[0x44];
    void* event;             // 88
};

// src: Windows imports (GetCurrentThreadId, SetEvent); wakes the thread unless called from it. Name unknown.
void BSTaskThread_SignalTask(Thread* thread)
{
    if (GetCurrentThreadId() != thread->threadId) {
        SetEvent(thread->event);
    }
}
}   // namespace ns_BSTaskThread_SignalTask

// @f4 0x141ca2280
namespace ns_BSTaskThread_Pause {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off for a contended interlocked update: yield first, then sleep.
struct SpinWait
{
    uint32_t count;

    SpinWait() : count(0) {}

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
struct BSTAtomicValue;

template <>
struct BSTAtomicValue<unsigned __int64>
{
    volatile long long value;

    long long CompareSwap(long long desired, long long expected)
    {
        return _InterlockedCompareExchange64(&value, desired, expected);
    }
};

class BSTaskThread
{
public:
    bool Pause();

    char pad00[0x80];                                    // 00 - BSThread
    BSTAtomicValue<unsigned __int64> PauseResumeRequest; // 80
};

// Low dword counts pause requests, high dword counts resumes; both wrap.
inline uint64_t Outstanding(uint32_t pauses, uint32_t resumes)
{
    return pauses > resumes ? (uint64_t)(pauses - resumes) : (uint64_t)pauses - resumes + 0x100000000ULL;
}

// src: PC_PDB_2019 0x141ca2280
bool BSTaskThread::Pause()
{
    SpinWait spin; // Q14: declared before the first read
    long long oldValue = PauseResumeRequest.value;
    uint32_t pauses = (uint32_t)oldValue + 1;
    uint32_t resumes = (uint32_t)((uint64_t)oldValue >> 32);
    long long current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    while (current != oldValue) {
        oldValue = current;
        pauses = (uint32_t)oldValue + 1;
        resumes = (uint32_t)((uint64_t)oldValue >> 32);
        spin.Wait();
        current = PauseResumeRequest.CompareSwap((oldValue & 0xffffffff00000000ULL) | pauses, oldValue);
    }
    return Outstanding(pauses, resumes) > 1;
}
}   // namespace ns_BSTaskThread_Pause

// @f4 0x141ca2380
namespace ns_BSTaskThread_Resume {
// src: PC_PDB_2019 0x141ca2380
typedef struct {
    char m_pad00[0x40];
    unsigned int m_ownerThread;      // 0x40
    char m_pad44[0x3c];
    volatile long long m_request;    // 0x80  (PauseResumeRequest) - atomic counter
    HANDLE m_taskEvent;              // 0x88  (TaskEvent)
    char m_pad90[0x30];
    bool Resume();
} BSTaskThread;

typedef struct { unsigned int n; } RetryCount;

bool BSTaskThread::Resume() {
    unsigned __int64 oldValue = (unsigned __int64)m_request;
    RetryCount retries = { 0 };
    unsigned int high = (unsigned int)(oldValue >> 32);
    unsigned int low = (unsigned int)oldValue;
    unsigned int newHigh = high + 1;
    unsigned __int64 desired = ((unsigned __int64)newHigh << 32) | low;
    unsigned __int64 actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
    if (actual != oldValue) {
        do {
            oldValue = actual;
            high = (unsigned int)(oldValue >> 32);
            low = (unsigned int)oldValue;
            newHigh = high + 1;
            if (retries.n < 10000) { ++retries.n; Sleep(0); } else { Sleep(1); }
            desired = ((unsigned __int64)newHigh << 32) | low;
            actual = (unsigned __int64)_InterlockedCompareExchange64(&m_request, desired, oldValue);
        } while (actual != oldValue);
    }
    bool result = (newHigh == low);
    if (result) {
        if (GetCurrentThreadId() != m_ownerThread)
            SetEvent(m_taskEvent);
    }
    return result;
}
}   // namespace ns_BSTaskThread_Resume

// @f4 0x141ca2460
namespace ns_BSTaskThread_WaitTask {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread {
    char unk00[0x88];
    void* handle;  // 88
};

// src: Windows import (WaitForSingleObjectEx); waits on the thread handle, not alertable. Name unknown.
unsigned long BSTaskThread_WaitTask(const Thread* thread, unsigned long milliseconds)
{
    return WaitForSingleObjectEx(thread->handle, milliseconds, 0);
}
}   // namespace ns_BSTaskThread_WaitTask

// @f4 0x141ca2480
namespace ns_IOManager_ProcessQueue_ctor {
class IOTask;
namespace BSTLocklessQueue {
template<class T,unsigned int Count,unsigned int Allocator>class PtrMultiProdCons {
public:
    T* QueueA[Count];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    PtrMultiProdCons() {
        memset(QueueA,0,sizeof(QueueA));
        uiQueueStart=0;uiQueueEnd=0;uiQueueFetched=0;uiQueueAlloced=0;
    }
};
}
class BSNonReentrantSpinLock {public:unsigned int uiLock;BSNonReentrantSpinLock():uiLock(0){}};
namespace IOManager {
class ProcessQueue {
public:
    BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void* pMemoryRoot;IOTask** TaskA;unsigned int* LinkA;BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize,uiTableAlloc;volatile unsigned int uiCount;
    ProcessQueue();
};
// src: PC_PDB_2019 0x141ca2480
ProcessQueue::ProcessQueue():pMemoryRoot(0),TaskA(0),LinkA(0),uiTableSize(0),uiTableAlloc(0),uiCount(0) {
    for(unsigned int i=0;i<7;++i){IndexQueueA[i][0]=~0u;IndexQueueA[i][1]=~0u;}
}
}
}   // namespace ns_IOManager_ProcessQueue_ctor

// @f4 0x141ca25e0
namespace ns_IOManager_ProcessQueue_dtor {
extern "C" void IOManager_ProcessQueue_RemoveAll(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x1238];
    void* ptr1238;
};

extern "C" void IOManager_ProcessQueue_dtor(Cls* self)
{
    IOManager_ProcessQueue_RemoveAll(self);
    void* p = self->ptr1238;
    if (p != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
}
}   // namespace ns_IOManager_ProcessQueue_dtor

// @f4 0x141ca2640
namespace ns_IOManager_ProcessQueue_Push {
extern "C" bool BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(void* self, void* arg);
extern "C" void IOManager_ProcessQueue_ConsumeAdds(void* self);

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Owner {
    uint8_t unk00[0x125C];
    volatile long counter;
};

extern "C" void IOManager_ProcessQueue_Push(Owner* self, RefCounted* arg)
{
    _InterlockedIncrement(&arg->refCount);
    _InterlockedIncrement(&self->counter);
    if (!BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(self, arg)) {
        do {
            IOManager_ProcessQueue_ConsumeAdds(self);
        } while (!BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(self, arg));
    }
}
}   // namespace ns_IOManager_ProcessQueue_Push

// @f4 0x141ca2690
namespace ns_IOManager_ProcessQueue_Pop {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca2690 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

// src: PDB 1.10.155 (class, member, Lock and Unlock with their bodies equal to the game's copies)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }

    unsigned int uiLock;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        void Pop(NiPointer<IOTask>& aspTask);

private:
        void ConsumeAdds();

        unsigned int PopIndexQueue(unsigned int auiQueueIndex)
        {
            unsigned int uiIndex = IndexQueueA[auiQueueIndex][0];
            if (uiIndex != 0xffffffff)
            {
                unsigned int uiNext = LinkA[uiIndex];
                if (uiNext == 0xffffffff)
                {
                    IndexQueueA[auiQueueIndex][1] = uiNext;
                }
                IndexQueueA[auiQueueIndex][0] = uiNext;
            }
            return uiIndex;
        }

        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex)
        {
            unsigned int uiTail = IndexQueueA[auiQueueIndex][1];
            if (uiTail == 0xffffffff)
            {
                IndexQueueA[auiQueueIndex][0] = auiIndex;
            }
            else
            {
                LinkA[uiTail] = auiIndex;
            }
            IndexQueueA[auiQueueIndex][1] = auiIndex;
            LinkA[auiIndex] = 0xffffffff;
        }

public:

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC = 6;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PDB 1.10.155 0x141ca2690
void IOManager::ProcessQueue::Pop(NiPointer<IOTask>& aspTask)
{
    IOTask* pTask = 0;
    ConsumeAdds();
    for (unsigned int uiQueue = 0; uiQueue < 6 && !pTask; ++uiQueue)
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(Lock);
        unsigned int uiIndex = PopIndexQueue(uiQueue);
        if (uiIndex != 0xffffffff)
        {
            PushIndexQueue(uiAvailQueueIndexC, uiIndex);
            pTask = TaskA[uiIndex];
            TaskA[uiIndex] = 0;
        }
    }
    if (pTask)
    {
        aspTask = pTask;
        pTask->DecRefCount();
        _InterlockedDecrement((long*)&uiCount);
    }
    else
    {
        aspTask = 0;
    }
}
}   // namespace ns_IOManager_ProcessQueue_Pop

// @f4 0x141ca2f60
namespace ns_IOManager_dtor {
class IOManager;
class MemoryManager;
void IOManager_dtor(uint8_t *self);
class IOManager {
public:
    class ProcessQueue;
    class ProcessQueue {
    public:
        void RemoveAll();
    };
public:
    void Shutdown();
};
class MemoryManager {
    friend void IOManager_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t IOManager_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern int uiIOManagerShutdown;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);

void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor(uint8_t *);
void BSTEventSource_BSTaskManagerWaitAction_dtor(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t *);

void IOManager_dtor(uint8_t *self)
{
    uint64_t *v1;
    struct { uint8_t *v; } w_v2;

    *(uint8_t ***)self = (uint8_t **)(&IOManager_vftable);
    if (uiIOManagerShutdown == 0) {
        ((IOManager *)(self))->Shutdown();
    }
    v1 = *(uint64_t **)(self + 0x13c0);
    if (v1 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v1)(v1,1);
    }
    w_v2.v = *(uint8_t **)(self + 0x13c8);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v2.v), false);
    DeleteCriticalSection((uint8_t *)(self + 0x1398));
    if (*(int64_t *)(self + 0x1380) != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x1380));
        *(uint32_t *)(self + 0x1390) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x1390));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x1380));
    ((IOManager::ProcessQueue *)((uint8_t *)(self + 0x100)))->RemoveAll();
    w_v2.v = *(uint8_t **)(self + 0x1338);
    if (w_v2.v != (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v2.v), false);
    }
    BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor ((uint8_t *)(self + 0x60));
    BSTEventSource_BSTaskManagerWaitAction_dtor((uint8_t *)(self + 8));
    return;
}
}   // namespace ns_IOManager_dtor

// @f4 0x141ca40a0
namespace ns_IOManager_Pause {
extern "C" void BSTEventSource_BSTaskManagerWaitAction_Notify(void* self, void* arg);
extern "C" bool BSTaskThread_Pause(void* self);
extern "C" uint8_t BSTaskThread_sDoPauseSleep;

struct Cls {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    void* ptr13c0;
    uint8_t unk13c8[0x48];
    void (*fn1410)();
    uint8_t unk1418[0x20];
    uint8_t flag1438;
};

extern "C" void IOManager_Pause(Cls* self)
{
    uint32_t local = 2;
    BSTEventSource_BSTaskManagerWaitAction_Notify(&self->unk08, &local);
    BSTaskThread_sDoPauseSleep = 0;
    if (!BSTaskThread_Pause(self->ptr13c0)) {
        void (*fn)() = self->fn1410;
        if (fn != nullptr) {
            fn();
        }
        self->flag1438 = 1;
    }
}
}   // namespace ns_IOManager_Pause

// @f4 0x141ca4100
namespace ns_IOManager_Resume {
extern "C" bool BSTaskThread_Resume(void* self);
extern "C" void BSTEventSource_BSTaskManagerWaitAction_Notify(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x8];
    uint8_t unk08[0x13b8];
    void* ptr13c0;
    uint8_t unk13c8[0x50];
    void (*fn1418)();
    uint8_t unk1420[0x18];
    uint8_t flag1438;
};

extern "C" void IOManager_Resume(Cls* self)
{
    if (BSTaskThread_Resume(self->ptr13c0)) {
        if (self->fn1418 != nullptr) {
            self->fn1418();
        }
        self->flag1438 = 0;
    }
    uint32_t local = 3;
    BSTEventSource_BSTaskManagerWaitAction_Notify(&self->unk08[0], &local);
}
}   // namespace ns_IOManager_Resume

// @f4 0x141ca4150
namespace ns_IOManager_GetThreadID {
struct Obj {
    char m_pad[0x1420];
    int m_value;
};

int IOManager_GetThreadID(Obj* self) { return self->m_value; }
}   // namespace ns_IOManager_GetThreadID

// @f4 0x141ca4160
namespace ns_IOManager_GetCumulativeBucketCount {
// src: PC_PDB_2019 0x141ca4160 (BSMain/IOManager.cpp)
class IOManager
{
public:
    virtual ~IOManager();
    unsigned int GetCumulativeBucketCount(unsigned int aiBucket) const;

private:
    char padAfterVtable[0x13c8 - 0x8];
    volatile int* pBucketCounts;
};

// src: PC_PDB_2019 0x141ca4160
unsigned int IOManager::GetCumulativeBucketCount(unsigned int aiBucket) const
{
    unsigned int uiTotal = 0;
    for (unsigned int i = 0; i <= aiBucket; ++i)
    {
        uiTotal += pBucketCounts[i];
    }
    return uiTotal;
}
}   // namespace ns_IOManager_GetCumulativeBucketCount

// @f4 0x141ca4190
namespace ns_IOManager_RegisterResourceDB {
struct Object;

struct Object
{
    uint8_t pad0[0x1380];
    unsigned char m1380; // +0x1380
};

void BSTArray_Add_BSResource_IEntryDB_u_int_u_int(void*);

void IOManager_RegisterResourceDB(Object* apArg1)
{
    BSTArray_Add_BSResource_IEntryDB_u_int_u_int(&apArg1->m1380);
}
}   // namespace ns_IOManager_RegisterResourceDB

// @f4 0x141ca41b0
namespace ns_IOManager_UnregisterAllResourceDB {
struct Object {
    char unk0000[0x1380];
    void* buffer;        // 1380
    char unk1388[8];
    unsigned int count;  // 1390
};

// src: reasoned; clears the count when there is a buffer. Name unknown.
void IOManager_UnregisterAllResourceDB(Object* object)
{
    if (object->buffer) {
        object->count = 0;
    }
}
}   // namespace ns_IOManager_UnregisterAllResourceDB

// @f4 0x141ca41d0
namespace ns_IOManager_Notify {
struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventCode
{
    uint32_t value;
};

struct EventOwner
{
    void* vtable;
    EventSource events;
};

void BSTEventSource_BSTaskManagerWaitAction_Notify(EventSource* source, const EventCode& event);

void IOManager_Notify(EventOwner* owner, EventCode event)
{
    BSTEventSource_BSTaskManagerWaitAction_Notify(&owner->events, event);
}
}   // namespace ns_IOManager_Notify

// @f4 0x141ca4230
namespace ns_IOManager_GetBestTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4230 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4230
unsigned __int64 IOManager::GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey)
{
    unsigned __int64 uiResultKey = 0x7ffffffffffffffULL;
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = uiResultKey;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aMinKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aMinKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aMinKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aMinKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    if (pBest)
        uiResultKey = pBest->iKey;
    _mm_mfence();
    Ctrl.Decrement();
    return uiResultKey;
}
}   // namespace ns_IOManager_GetBestTask

// @f4 0x141ca4340
namespace ns_IOManager_GetFirstGreaterEqual {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4340 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 aExpect, T0 aNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int aExpect, unsigned int aNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)aNew, (long)aExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int iResult = _InterlockedDecrement((long*)&iRefCount); // Q14: the decrement result, kept for the bytes (the PDB lists no such local)
        if (iResult == 0) delete this;
    }
    unsigned __int64 GetKey() const { return iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4340
void IOManager::GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    IOTask* pBest = 0;
    unsigned __int64 uiBestKey = 0x7ffffffffffffffULL;
    IOTask* pCurr = pSchedRoot;
    while (pCurr && uiBestKey != aiKey)
    {
        unsigned __int64 uiCurrKey = pCurr->iKey;
        if (uiCurrKey >= aiKey && uiCurrKey < uiBestKey)
        {
            pBest = pCurr;
            uiBestKey = uiCurrKey;
        }
        if (aiKey < uiCurrKey)
            pCurr = pCurr->pLeft;
        else if (aiKey > uiCurrKey)
            pCurr = pCurr->pRight;
    }

    arspTask = pBest;
    _mm_mfence();
    Ctrl.Decrement();
}
}   // namespace ns_IOManager_GetFirstGreaterEqual

// @f4 0x141ca4470
namespace ns_IOManager_OnRequestQueuedCB {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* pIOManager_2;

struct IOManager_OnRequestQueuedCB_Struct {
    uint8_t unk00[0x40];
    uint32_t threadId;
    uint8_t unk44[0x44];
    void* event;
};

extern "C" void IOManager_OnRequestQueuedCB()
{
    IOManager_OnRequestQueuedCB_Struct* obj = *reinterpret_cast<IOManager_OnRequestQueuedCB_Struct**>(
        reinterpret_cast<uint8_t*>(pIOManager_2) + 0x13C0);
    if (GetCurrentThreadId() != obj->threadId) {
        SetEvent(obj->event);
    }
}
}   // namespace ns_IOManager_OnRequestQueuedCB

// @f4 0x141ca44b0
namespace ns_IOManager_InstallSystemTask {
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* semaphore;
    uintptr_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

struct LockScope
{
    CriticalSection* section;

    void Enter(CriticalSection* lock)
    {
        section = lock;
        EnterCriticalSection(section);
    }

    void Leave()
    {
        if (section)
            LeaveCriticalSection(section);
    }
};

struct PendingEntry
{
    const void* dispatch;
    volatile long references;
    PendingEntry* previous;
    PendingEntry* next;
};

struct PendingRegistry
{
    std::aligned_storage<0x1398, 8>::type registryState;
    CriticalSection lock;
    std::aligned_storage<0x20, 8>::type queueState;
    PendingEntry* head;
};

void IOManager_InstallSystemTask(PendingRegistry* registry, PendingEntry* entry)
{
    LockScope scope;
    scope.Enter(&registry->lock);
    _InterlockedIncrement(&entry->references);
    if (registry->head)
    {
        entry->next = registry->head;
        entry->previous = registry->head->next;
        registry->head->previous->next = entry;
        registry->head->previous = entry;
    }
    else
    {
        registry->head = entry;
        entry->previous = entry;
        entry->next = entry;
    }
    scope.Leave();
}
}   // namespace ns_IOManager_InstallSystemTask

// @f4 0x141ca45c0
namespace ns_IOManager_SetThreadAffinityEnabled {
// Does nothing (an empty override or callback).
void IOManager_SetThreadAffinityEnabled()
{
}
}   // namespace ns_IOManager_SetThreadAffinityEnabled

// @f4 0x141ca45d0
namespace ns_IOManager_OnTaskLoopExit {
void BSResource_IEntryDB_FlushPostFlushNotify(void* target, uint32_t index);

struct Entry_IOManager_OnTaskLoopExit {
    void* target;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryIterator_IOManager_OnTaskLoopExit {
    EntryIterator_IOManager_OnTaskLoopExit(Entry_IOManager_OnTaskLoopExit* entry) : entry(entry) {}
    bool operator!=(const EntryIterator_IOManager_OnTaskLoopExit& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    Entry_IOManager_OnTaskLoopExit* operator->() const { return entry; }

    Entry_IOManager_OnTaskLoopExit* entry;
};

struct EntryArray_IOManager_OnTaskLoopExit : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator_IOManager_OnTaskLoopExit begin() { return size == 0 ? 0 : (Entry_IOManager_OnTaskLoopExit*)data; }
    EntryIterator_IOManager_OnTaskLoopExit end() { return size == 0 ? 0 : (Entry_IOManager_OnTaskLoopExit*)data + size; }
};

struct Owner_IOManager_OnTaskLoopExit {
    uint8_t unk0000[0x1380];
    EntryArray_IOManager_OnTaskLoopExit entries;  // +0x1380
};

void IOManager_OnTaskLoopExit(Owner_IOManager_OnTaskLoopExit* owner)
{
    EntryIterator_IOManager_OnTaskLoopExit it = owner->entries.begin();
    EntryIterator_IOManager_OnTaskLoopExit last = owner->entries.end();
    for (; it != last; ++it) {
        void* target = it->target;
        for (uint32_t i = 0; i < 8; ++i) {
            BSResource_IEntryDB_FlushPostFlushNotify(target, i);
        }
    }
}
}   // namespace ns_IOManager_OnTaskLoopExit

// @f4 0x141ca4660
namespace ns_IOManager_OnProcessResources {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6d580
    class IEntryDB
    {
    public:
        bool LoadIfSameOrBetter(unsigned int priority, bool loaded);
        void FlushPostFlushNotify(unsigned int priority); // src: PC_PDB_2019 0x141b6d380
    };
}

// src: PC_PDB_2019 0x141ca4660
enum BSTaskManagerWaitAction : int;
struct BSTaskManagerTaskCycleComleteEvent;

// src: reasoned from the event source base sizes and listener arrays
template <class Event>
class BSTEventSource
{
    struct SinkList : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkList sinks;
    SinkList pendingRegisters;
    SinkList pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x141ca4660
class IOManager : public BSTEventSource<BSTaskManagerWaitAction>,
                  public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    virtual ~IOManager();

private:
    // src: reasoned from resource loading and notification use
    struct DBEntry
    {
        BSResource::IEntryDB* database;
        unsigned int flushInterval;
        unsigned int minimumBucket;
        unsigned int loadsUntilFlush;
        bool loaded;
    };

    // src: PC_PDB_2019 0x141ca4660 (queue storage bounded by the resource array)
    typedef std::aligned_storage<4736, 8>::type ProcessQueue;
    struct ResourceArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        DBEntry* begin()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data);
        }

        DBEntry* end()
        {
            return size == 0 ? nullptr : static_cast<DBEntry*>(data) + size;
        }
    };

    __declspec(align(128)) ProcessQueue PostProcessQueue;
    ResourceArray ResourceDBA;

    bool OnProcessResources(unsigned __int64 aiKey);
};

// src: PC_PDB_2019 0x141ca4660
bool IOManager::OnProcessResources(unsigned __int64 aiKey)
{
    const uint8_t keyPriority = static_cast<uint8_t>(aiKey >> 56);
    const unsigned int priority = keyPriority < 7 ? keyPriority : 7;

    const unsigned int bucket = static_cast<uint8_t>(aiKey >> 48);
    bool loaded = false;
    DBEntry* entry = ResourceDBA.begin();
    DBEntry* const end = ResourceDBA.end();
    for (; entry != end; ++entry)
    {
        if (loaded)
            break;

        if (bucket >= entry->minimumBucket)
        {
            // Q14: Keep the assignment in the condition to preserve both counter reset paths.
            if ((loaded = entry->loaded = entry->database->LoadIfSameOrBetter(priority, entry->loaded)))
            {
                if (--entry->loadsUntilFlush == 0)
                {
                    unsigned int level = 0;
                    do
                    {
                        entry->database->FlushPostFlushNotify(level);
                    } while (++level < 8);
                    entry->loadsUntilFlush = entry->flushInterval;
                }
            }
            else
            {
                entry->loadsUntilFlush = entry->flushInterval;
            }
        }
    }
    return loaded;
}
}   // namespace ns_IOManager_OnProcessResources

// @f4 0x141ca4760
namespace ns_IOManager_ScheduleTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4760 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Increment()
{
    return _InterlockedIncrement((long*)&Value);
}

template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (apObject != pOldPtr)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (arPtr.m_pObject != pOldPtr)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TSortKey, class TAccess>
class BSTIntrusiveRBTree : protected TAccess
{
public:
    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca4760
bool IOManager::ScheduleTask(IOTask* apTask)
{
    unsigned int uiCtrl = Ctrl.Get();
    IOTask* pcurr = apTask;
    BSSafeSleep sleeper;
    for (;;)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        unsigned int uiActual = Ctrl.CAS(uiExpected, uiExpected + 1);
        uiCtrl = uiActual;
        if (uiActual == uiExpected)
        {
            if (apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = _InterlockedExchangeAdd((long*)&Ctrl.Value, -1);
            --uiCtrl;
        }
        sleeper.Sleep();
    }

    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Insert(pSchedRoot, apTask, pcurr);
    bool bInserted = (apTask == pcurr);
    if (bInserted)
    {
        apTask->IncRefCount();
        if (!pSchedLowest || apTask->iKey < pSchedLowest->iKey)
        {
            pSchedLowest = apTask;
        }
        _mm_mfence();
    }
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiExpectedRelease;
    do
    {
        uiExpectedRelease = uiRelease;
        uiRelease = Ctrl.CAS(uiExpectedRelease, uiExpectedRelease - 0x80000000);
    }
    while (uiRelease != uiExpectedRelease);
    return bInserted;
}
}   // namespace ns_IOManager_ScheduleTask

// @f4 0x141ca4880
namespace ns_IOManager_UnscheduleTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca4880 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (apObject != pOldPtr)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (arPtr.m_pObject != pOldPtr)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};


// src: PC_PDB_2019 0x141ca4880
bool IOManager::UnscheduleTask(IOTask* apTask)
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = Ctrl.Get();
    while (true)
    {
        unsigned int uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl == uiExpected)
        {
            if (!apTask->ppRoot)
            {
                Ctrl.Decrement();
                return false;
            }
            if (Ctrl.CAS(1, 0x80000000) == 1)
            {
                break;
            }
            uiCtrl = Ctrl.Decrement();
        }
        sleeper.Sleep();
    }

    if (apTask == pSchedLowest)
    {
        pSchedLowest = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(apTask);
    }
    BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Remove(apTask);
    apTask->ppRoot = 0;
    apTask->pLeft = 0;
    apTask->pRight = 0;
    apTask->DecRefCount();
    _mm_mfence();
    unsigned int uiRelease = Ctrl.Get();
    unsigned int uiActual = uiRelease;   // Q14: the value the last compare-and-swap returned, kept for the bytes (the PDB lists no such local)
    do
    {
        uiRelease = uiActual;
        uiActual = Ctrl.CAS(uiRelease, uiRelease - 0x80000000);
    } while (uiActual != uiRelease);
    return true;
}
}   // namespace ns_IOManager_UnscheduleTask

// @f4 0x141ca49c0
namespace ns_IOManager_FinishTask {
class Job {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Run();
    uint64_t handle;
    uint8_t unk10[0x24];
    uint32_t state;
};

class JobManager_IOManager_FinishTask {
public:
    void IOManager_FinishTask(Job* job);
    uint8_t unk00[0x13c8];
    int32_t* counters;
    uint8_t unk13d0[0x5c];
    int32_t total;
    int32_t pending;
};

bool IOManager_UnscheduleTask(JobManager_IOManager_FinishTask* manager, Job* job);

void JobManager_IOManager_FinishTask::IOManager_FinishTask(Job* job)
{
    job->state = 4;
    job->Run();
    job->state = 5;
    if (IOManager_UnscheduleTask(this, job)) {
        uint64_t key = job->handle;
        uint32_t index = (uint32_t)(key >> 0x38) * 5 + (uint8_t)(key >> 0x30);
        _InterlockedDecrement((long*)&counters[index]);
        _InterlockedDecrement((long*)&total);
        _InterlockedDecrement((long*)&pending);
    }
}
}   // namespace ns_IOManager_FinishTask

// @f4 0x141ca4bd0
namespace ns_IOTask_ctor {
enum IO_TASK_PRIORITY : unsigned char;
enum BS_TASK_STATE : int;

extern volatile long IOTask_iTotalIOTaskCount;

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    bool bPausable;
};

IOTask::IOTask(IO_TASK_PRIORITY aePriority, bool abPausable)

{
    iKey = 0;
    pLeft = nullptr;
    pRight = nullptr;
    ppRoot = nullptr;
    uiParentAndBlack = 0;
    eState = static_cast<BS_TASK_STATE>(0);
    iRefCount = 0;
    bPausable = abPausable;
    _InterlockedIncrement(&IOTask_iTotalIOTaskCount);
    iKey = (iKey & 0x00ffffffffffffffULL) + (static_cast<unsigned __int64>(aePriority) << 56);
}
}   // namespace ns_IOTask_ctor

// @f4 0x141ca4c30
namespace ns_IOTask_dtor {
struct Obj {
    void* m_vt;
};
extern "C" char IOTask_vftable;
extern "C" long IOTask_iTotalIOTaskCount;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void IOTask_dtor(Obj* self) { self->m_vt = &IOTask_vftable; _InterlockedDecrement(&IOTask_iTotalIOTaskCount); }
}   // namespace ns_IOTask_dtor

// @f4 0x141ca4c50
namespace ns_IOTask_GetDescription {
// IOTask_GetDescription: AttachDistant3DTask virtual slot 1. Copies the default
// name "Unnamed" into the caller's buffer and reports failure.
// The receiver (rcx) is unused by the original routine.
bool IOTask_GetDescription(void* receiver, char* dest, unsigned int count)
{
    (void)receiver;
    strncpy_s(dest, (size_t)count + 1, "Unnamed", (size_t)count);
    return false;
}
}   // namespace ns_IOTask_GetDescription

// @f4 0x141ca4c80
namespace ns_IOTask_Run {
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void IOTask_Run(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}
}   // namespace ns_IOTask_Run

// @f4 0x141ca4c90
namespace ns_IOTask_Cancel {
class AttachDistant3DTask;

void IOTask_Cancel(AttachDistant3DTask*)
{
}
}   // namespace ns_IOTask_Cancel

// @f4 0x141ca4ca0
namespace ns_IOTask_Process {
class AddCellGrassTask;

bool IOTask_Process(const AddCellGrassTask*)
{
    return false;
}
}   // namespace ns_IOTask_Process

// @f4 0x141ca4cb0
namespace ns_IOTask_PostProcess {
class AudioLoadForPlaybackTask;

void IOTask_PostProcess(AudioLoadForPlaybackTask*)
{
}
}   // namespace ns_IOTask_PostProcess

// @f4 0x141ca4cc0
namespace ns_IOTask_Requeue {
extern void* pIOManager_2;
void IOManager_RequeueTask(void*, void*, int);

void IOTask_Requeue(void* apArg1, int apArg2)
{
    IOManager_RequeueTask(pIOManager_2, apArg1, apArg2);
}
}   // namespace ns_IOTask_Requeue

// @f4 0x141ca4ce0
namespace ns_IOTask_GenerateKey {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class IOTask {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca4ce0
void IOTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_IOTask_GenerateKey

// @f4 0x141ca4d30
namespace ns_IOTask_TryCompleteTask {
class Task {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
};

// src: reasoned; runs vtable slot 2 and returns true. Name unknown.
bool IOTask_TryCompleteTask(Task* task)
{
    task->Slot02();
    return true;
}
}   // namespace ns_IOTask_TryCompleteTask

// @f4 0x141ca4d50
namespace ns_IOSystemTask_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct B { unsigned int m8; B() : m8(0) {} };
// src: RTTI
struct IOSystemTask : B { virtual ~IOSystemTask(); char p10[4]; unsigned __int64 m10; unsigned __int64 m18; IOSystemTask(); };
// src: RTTI
IOSystemTask::IOSystemTask() : m10(0), m18(0) {}
}   // namespace ns_IOSystemTask_ctor

// @f4 0x141ca4d80
namespace ns_IOSystemTask_dtor {
// The destructor of IOSystemTask: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IOSystemTask {
public:
    virtual ~IOSystemTask();
};

IOSystemTask::~IOSystemTask()
{
}
}   // namespace ns_IOSystemTask_dtor

// @f4 0x141ca4da0
namespace ns_lambda_05ba3c6c_ctor {
void* lambda_05ba3c6c_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_05ba3c6c_ctor

// @f4 0x141ca4db0
namespace ns_lambda_05ba3c6c_operator_call {
struct Ctx;

struct Inner
{
	char pad[0xc0];
	Ctx* ctx;
};

struct Outer
{
	Inner* inner;
};

void IOManager_OnProcessSystemTasks(Ctx* ctx);
void* IOManager_GetBestTask(Ctx* ctx, int64_t* key, void* arg);
bool IOManager_OnProcessResources(Ctx* ctx, void* result);

void* lambda_05ba3c6c_operator_call(Outer* self, int64_t* key, void* arg)
{
	void* result;
	do {
		IOManager_OnProcessSystemTasks(self->inner->ctx);
		result = IOManager_GetBestTask(self->inner->ctx, key, arg);
		if (*key != 0)
			break;
	} while (IOManager_OnProcessResources(self->inner->ctx, result));
	return result;
}
}   // namespace ns_lambda_05ba3c6c_operator_call

// @f4 0x141ca4e50
namespace ns_lambda_ebe25101_operator_call {
struct JobWorker {
    uint8_t unk00[0x40];
    DWORD threadId;
    uint8_t unk44[0x44];
    HANDLE wakeEvent;
};

struct JobManager {
    uint8_t unk0000[0x13c0];
    JobWorker* worker;
    volatile long* queueCounts;
    uint8_t unk13d0[0x5c];
    volatile long pending;
    volatile long total;
};

struct Job {
    uint64_t unk00;
    uint64_t key;
    uint8_t unk10[0x24];
    volatile long state;
};

bool IOManager_ScheduleTask(JobManager* manager);

struct JobQueue {
    bool lambda_ebe25101_operator_call(Job* job);

    JobManager* manager;
};

// Moves the job from its current state to queued.
bool JobQueue::lambda_ebe25101_operator_call(Job* job) {
    long state = job->state;
    if (state != 6 && _InterlockedCompareExchange(&job->state, 2, state) == state) {
        if (IOManager_ScheduleTask(manager)) {
    uint64_t key = job->key;
    _InterlockedIncrement(&manager->queueCounts[static_cast<uint8_t>(key >> 48) + static_cast<uint32_t>(key >> 56) * 5]);
    _InterlockedIncrement(&manager->pending);
    _InterlockedIncrement(&manager->total);
    job->state = 1;
    JobWorker* worker = manager->worker;
    if (GetCurrentThreadId() != worker->threadId) {
        SetEvent(worker->wakeEvent);
    }
    return true;
        }
        job->state = state;
    }
    return false;
}
}   // namespace ns_lambda_ebe25101_operator_call

// @f4 0x141ca4f30
namespace ns_lambda_15ebfcc2_operator_call {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 0x141ca4f30 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// parameter names, members at their offsets, the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    unsigned int Increment();
    unsigned int Decrement();
    T0 CAS(T0 auiExpect, T0 auiNew);

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<IOTask>, the destructor, the constructors,
// the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer<T0>& operator=(T0* apObject)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr)
    {
        T0* pOldPtr = m_pObject;
        if (pOldPtr != arPtr.m_pObject)
        {
            if (arPtr.m_pObject) arPtr.m_pObject->IncRefCount();
            m_pObject = arPtr.m_pObject;
            if (pOldPtr) pOldPtr->DecRefCount();
        }
        return *this;
    }

    T0* m_pObject;
};

// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};

// src: PDB 1.10.155 (struct BSTaskManagerTaskCycleComleteEvent, the size, 0x4 [sic: the PDB's spelling])
struct BSTaskManagerTaskCycleComleteEvent
{
    unsigned int NotifyThread;
};

class lambda_15ebfcc2adbc6197d977024eab38e4a6;

// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;
    friend class lambda_15ebfcc2adbc6197d977024eab38e4a6;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    __forceinline static IOTask* Iterate(IOTask* apNode)
    {
        IOTask* pResult = 0;
        IOTask* pCurr = apNode;
        if (apNode)
        {
            IOTask* pRight = apNode->pRight;
            if (pRight)
            {
                pResult = pRight;
                while (pResult->pLeft)
                {
                    pResult = pResult->pLeft;
                }
            }
            else
            {
                IOTask* pParent = reinterpret_cast<IOTask*>(apNode->uiParentAndBlack & ~1ULL);
                while (pParent && !pResult)
                {
                    if (pParent->pLeft == pCurr)
                    {
                        pResult = pParent;
                    }
                    else
                    {
                        pCurr = pParent;
                        pParent = reinterpret_cast<IOTask*>(pCurr->uiParentAndBlack & ~1ULL);
                    }
                }
            }
        }
        return pResult;
    }
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC;

        unsigned char unknown000[0x1200];
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        unsigned int Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned char unknown13e8[0x38];
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is IOManager::CancelAllTasks.
// src: PDB 1.10.155 (the closure type: its capture member and its call operator)
class lambda_15ebfcc2adbc6197d977024eab38e4a6
{
public:
    IOManager* __this;

    void operator()(NiPointer<IOTask>& arspPtr) const;
};

// src: PDB 1.10.155 0x141ca4f30
void lambda_15ebfcc2adbc6197d977024eab38e4a6::operator()(NiPointer<IOTask>& arspPtr) const
{
    BSSafeSleep sleeper;
    unsigned int uiCtrl = __this->Ctrl.Get();
    unsigned int uiExpected;
    do
    {
        uiExpected = uiCtrl & 0x7fffffff;
        uiCtrl = __this->Ctrl.CAS(uiExpected, uiExpected + 1);
        if (uiCtrl != uiExpected)
        {
            sleeper.Sleep();
        }
    } while (uiCtrl != uiExpected);

    if (__this->pSchedLowest == arspPtr.m_pObject)
    {
        arspPtr = BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::Iterate<BSTIntrusiveRBTree<IOTask, unsigned __int64, IOManagerScheduleAccess>::LeftRight>(arspPtr.m_pObject);
    }
    else
    {
        arspPtr = __this->pSchedLowest;
    }
    _mm_mfence();
    __this->Ctrl.Decrement();
}
}   // namespace ns_lambda_15ebfcc2_operator_call

// @f4 0x141ca6060
namespace ns_BSTEventSource_BSTaskManagerWaitAction_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTaskManagerWaitAction_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTaskManagerWaitAction_dtor

// @f4 0x141ca6110
namespace ns_IOManagerThread_dtor {
void BSThread_dtor(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        BSThread_dtor(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void IOManagerThread_dtor(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace ns_IOManagerThread_dtor

// @f4 0x141ca6140
namespace ns_NiPointer_IOTask_operator_assign {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_IOTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_IOTask_operator_assign

// @f4 0x141ca6280
namespace ns_BSTaskThread_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTaskThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BSTaskThread_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSTaskThread_vftable;
    CloseHandle(apArg1->m88);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSTaskThread_scalar_deleting_dtor

// @f4 0x141ca62f0
namespace ns_IOManager_DBEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IOManager_DBEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_IOManager_DBEntry_scalar_deleting_dtor

// @f4 0x141ca6340
namespace ns_IOManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IOManager_dtor(void*, int);

void* IOManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IOManager_dtor(apArg1, apArg2);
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
}   // namespace ns_IOManager_scalar_deleting_dtor

// @f4 0x141ca63a0
namespace ns_IOManagerThread_scalar_deleting_dtor {
extern const unsigned char BSTaskThread_vftable[];  // BSTaskThread vtable  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];         // MemoryManager initialization buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                // MemoryManager initialization fence  // src: PDB 1.10.155

extern "C" __declspec(dllimport) int CloseHandle(void* hObject);  // src: PDB 1.10.155

void BSThread_dtor(void* thread);  // BSThread::~BSThread  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* memory, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// src: PDB 1.10.155 (IOManagerThread : BSTaskThread; only the members this function touches).
struct IOManagerThread
{
    const void* vftable;  // 0x00
    char pad08[0x80];     // 0x08
    void* taskEvent;      // 0x88, TaskEvent.hEvent
};

// IOManagerThread::`scalar deleting destructor'  // src: PDB 1.10.155
IOManagerThread* IOManagerThread_scalar_deleting_dtor(IOManagerThread* self, int flags)
{
    self->vftable = BSTaskThread_vftable;
    CloseHandle(self->taskEvent);
    BSThread_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_IOManagerThread_scalar_deleting_dtor

// @f4 0x141ca6410
namespace ns_IOSystemTask_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IOSystemTask, vtable slot 0 is its scalar deleting destructor)
class IOSystemTask
{
public:
	virtual ~IOSystemTask() {}

	void* IOSystemTask_scalar_deleting_dtor(unsigned int flags);
};

void* IOSystemTask::IOSystemTask_scalar_deleting_dtor(unsigned int flags)
{
	this->IOSystemTask::~IOSystemTask();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IOSystemTask_scalar_deleting_dtor

// @f4 0x141ca6460
namespace ns_IOTask_scalar_deleting_dtor {
extern volatile long IOTask_iTotalIOTaskCount;
extern const void* const IOTask_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI IOTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteIOTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = IOTask_vftable;
    _InterlockedDecrement(&IOTask_iTotalIOTaskCount);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IOTask_scalar_deleting_dtor

// @f4 0x141ca64d0
namespace ns_BSTArray_Add_BSTEventSink_BSTaskManagerTaskCycleComleteEvent {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_BSTaskManagerTaskCycleComleteEvent(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_BSTEventSink_BSTaskManagerTaskCycleComleteEvent(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSTaskManagerTaskCycleComleteEvent

// @f4 0x141ca6530
namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTaskManagerWaitAction* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::Add(BSTEventSinkBSTaskManagerWaitAction* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTaskManagerWaitAction**>(data)[index]) BSTEventSinkBSTaskManagerWaitAction*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_Add

// @f4 0x141ca6590
namespace ns_BSTArray_AddUninitialized_IOManager {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_IOManager

// @f4 0x141ca65d0
namespace ns_BSTArray_AddUninitialized_IOManager_2 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
}
}   // namespace ns_BSTArray_AddUninitialized_IOManager_2

// @f4 0x141ca6610
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_AddUninitialized {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IOManager_DBEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(IOManager::DBEntry) */);
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141ca6660
namespace ns_BSTArray_Clear_IOManager {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_IOManager

// @f4 0x141ca6690
namespace ns_BSTArray_Clear_IOManager_2 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_IOManager_2

// @f4 0x141ca66c0
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_Clear {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IOManager_DBEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_Clear

// @f4 0x141ca66f0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear {
// BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear();

    uint64_t       table[0x200];  // 0
    Bucket buckets[4];    // 1000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Clear

// @f4 0x141ca67d0
namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Insert {
class IOTask {
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
};

struct IOManagerScheduleAccess {
    static uint64_t GetKey(const IOTask* n) { return n->iKey; }
};

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141ca67d0
template <>
void BSTIntrusiveRBTree<IOTask, uint64_t, IOManagerScheduleAccess>::Insert(
    IOTask*& arpTreeRoot,
    IOTask* apInsertNode,
    IOTask*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    IOTask* pparent;
    IOTask* pcurrent = arpTreeRoot;
    uint64_t insertKey = IOManagerScheduleAccess::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t curKey = IOManagerScheduleAccess::GetKey(pcurrent);

        pparent = pcurrent;
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        IOTask* cur = apInsertNode;
        IOTask* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < IOManagerScheduleAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                IOTask* grandParent = reinterpret_cast<IOTask*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_IOTask_unsigned_int64_IOManagerScheduleAccess_Insert

// @f4 0x141ca6910
namespace ns_BSTArray_MoveItems_IOManager {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace ns_BSTArray_MoveItems_IOManager

// @f4 0x141ca6940
namespace ns_BSTArray_MoveItems_IOManager_2 {
struct ArrayEntry;

int BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry** entries,
    uint32_t destination, uint32_t source, uint32_t moveCount, uint32_t entrySize);

struct PointerArray {
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int BSTArray_MoveItems_IOManager(uint32_t destination, uint32_t source, uint32_t moveCount);
};

int PointerArray::BSTArray_MoveItems_IOManager(uint32_t destination, uint32_t source, uint32_t moveCount)
{
    return BSTArrayBase_MoveItems(&count, entries, destination, source, moveCount, sizeof(*entries));
}
}   // namespace ns_BSTArray_MoveItems_IOManager_2

// @f4 0x141ca6970
namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Next {
struct Queue
{
    void* slots[512];      // 0x0000
    volatile long readIndex;    // 0x1000
    uint8_t pad1004[0x7c];
    volatile long cleanIndex;   // 0x1080
    uint8_t pad1084[0x7c];
    volatile long writeIndex;   // 0x1100

    void* BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Next();
};

void* Queue::BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Next()
{
    long read = readIndex;
    while (read != writeIndex)
    {
        if (_InterlockedCompareExchange(&readIndex, read + 1, read) == read)
        {
            void* item = slots[read & 0x1ff];
            slots[read & 0x1ff] = 0;
            _mm_mfence();
            long clean = cleanIndex;
            while (slots[cleanIndex & 0x1ff] == 0)
            {
                if (cleanIndex == readIndex)
                    break;
                if (_InterlockedCompareExchange(&cleanIndex, clean + 1, clean) != clean)
                    break;
                clean = cleanIndex;
            }
            return item;
        }
        read = readIndex;
    }
    return 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_Next

// @f4 0x141ca6a30
namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify

// @f4 0x141ca6d30
namespace ns_BSTEventSource_BSTaskManagerWaitAction_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTaskManagerWaitAction_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTaskManagerWaitAction_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTaskManagerWaitAction_Notify
