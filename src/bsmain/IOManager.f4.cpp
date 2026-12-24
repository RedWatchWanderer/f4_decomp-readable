// Functions of bsmain/IOManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTEventSource.h"
#include "Setting.h"

// @f4 0x141ca2820
namespace ns_IOManager_ProcessQueue_RemoveAll {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

class IOTask {
public:
  virtual ~IOTask();
  char taskData[0x28];
  volatile long iRefCount;
  void DecRef() {
    unsigned int uiNewCount = _InterlockedDecrement(&iRefCount);
    if (uiNewCount == 0)
      delete this;
  }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons {
public:
  T *Next();
  char queueData[0x1200];
};
}  // namespace BSTLocklessQueue

class IOManager {
public:
  struct ProcessQueue {
    BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;
    unsigned int IndexQueueA[7][2];
    void *pMemoryRoot;
    IOTask **TaskA;
    unsigned int *LinkA;
    BSNonReentrantSpinLock Lock;
    unsigned int uiTableSize;
    unsigned int uiTableAlloc;
    volatile unsigned int uiCount;
    void RemoveAll();
  };
};

// src: PC_PDB_2019 0x141ca2820
void IOManager::ProcessQueue::RemoveAll() {
  while (uiCount) {
    {
      QueueGuard guard(Lock);
      for (unsigned int i = 0; i < 6; ++i) {
        unsigned int uiIndex = IndexQueueA[i][0];
        while (uiIndex != 0xffffffff) {
          unsigned int uiCurrent = uiIndex;
          uiIndex = LinkA[uiCurrent];
          IOTask *pTask = TaskA[uiCurrent];
          if (pTask) {
            TaskA[uiCurrent] = 0;
            pTask->DecRef();
          }
          _InterlockedDecrement((long *)&uiCount);
        }
        IndexQueueA[i][0] = 0xffffffff;
        IndexQueueA[i][1] = 0xffffffff;
      }
      IndexQueueA[6][0] = 0xffffffff;
      IndexQueueA[6][1] = 0xffffffff;
      uiTableAlloc = 0;
    }
    for (IOTask *pTask = AddQueue.Next(); pTask; pTask = AddQueue.Next()) {
      pTask->DecRef();
      _InterlockedDecrement((long *)&uiCount);
    }
  }
}
}   // namespace ns_IOManager_ProcessQueue_RemoveAll

// @f4 0x141ca74a0
namespace ns_IOManagerThread_ThreadProc {
enum BS_TASK_STATE : long { Queued = 1, Running = 3, Canceled = 5 };
enum IO_TASK_PRIORITY : int { IO_PRIORITY_DEFAULT = 0 };
class IOTask {
  public:
    virtual ~IOTask();
    virtual bool GetDescription(char *, unsigned) const;
    virtual bool Process();
    virtual void Reserved3();
    virtual void Cancel(BS_TASK_STATE, void *);
    virtual void PostProcess();
    virtual void Reserved6();
    virtual void Requeue(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

  private:
    friend class IOManagerThread;
    virtual bool TryCompleteTask();

  public:
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    IOTask();
    struct Transition {
        bool operator()(BS_TASK_STATE &state, BS_TASK_STATE from, BS_TASK_STATE next) const {
            return _InterlockedCompareExchange(reinterpret_cast<long *>(&state), next, from) == from;
        }
    };
    bool ChangeState(BS_TASK_STATE from, BS_TASK_STATE next) { return Transition()(eState, from, next); }
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }
};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) {
        if (other.ptr)
            other.ptr->IncRefCount();
        ptr = other.ptr;
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};
class BSTArrayIteratorBase {
  public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T *current;
    explicit BSTArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    BSTArrayIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template <class T> static inline BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? 0 : static_cast<T *>(array.data));
}
template <class T> static inline BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? 0 : static_cast<T *>(array.data) + array.size);
}
typedef NiPointer<IOTask> TaskPtr;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
namespace BSResource {
class IEntryDB;
}
class IOManager;
class IOManagerThread;
struct BSTaskManagerTaskCycleComleteEvent;
// Notify receives the task cycle event source as its first argument.
extern void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify(BSTEventSource<BSTaskManagerTaskCycleComleteEvent> *source,
                          const BSTaskManagerTaskCycleComleteEvent &event);
class IOManager {
  public:
    struct DBEntry {
        BSResource::IEntryDB *pDB;
        char resourceState[0x10];
    };
    char managerHeader[0x60];
    BSTEventSource<BSTaskManagerTaskCycleComleteEvent> taskCycleSource;
    char queueAlignment[0x48];
    char PostProcessQueue[0x1280];
    BSTArray<DBEntry, BSTArrayHeapAllocator> ResourceDBA;
    char SystemTaskProt[0x28];
    IOManagerThread *pThread;
    volatile long *pBucketCounts;
    IOTask *pSchedRoot;
    char scheduleState[0x38];
    void (*pPauseCallback)();
    void (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile long uiBucketCountTotal, uiQueuedCount;
    volatile long Ctrl;
    bool bTasksPaused;
    __forceinline void GetFirstGreaterEqual(TaskPtr &out, unsigned __int64 key, unsigned __int64 &result) {
        long prior = Ctrl;
        unsigned retries = 0;
        long expected;
        do {
            expected = prior & 0x7fffffff;
            prior = _InterlockedCompareExchange(&Ctrl, expected + 1, expected);
            if (prior != expected) {
                if (retries < 10000) {
                    ++retries;
                    Sleep(0);
                } else
                    Sleep(1);
            }
        } while (prior != expected);
        IOTask *best = 0;
        unsigned __int64 bestKey = 0x07ffffffffffffffULL;
        for (IOTask *node = pSchedRoot; node && bestKey != key;) {
            if (node->iKey >= key && node->iKey < bestKey) {
                best = node;
                bestKey = node->iKey;
            }
            if (key < node->iKey)
                node = node->pLeft;
            else if (key > node->iKey)
                node = node->pRight;
        }
        if (out.ptr != best) {
            IOTask *old = out.ptr;
            if (best)
                _InterlockedIncrement(&best->iRefCount);
            out.ptr = best;
            if (old)
                old->DecRefCount();
        }
        if (best)
            result = best->iKey;
        _mm_mfence();
        _InterlockedDecrement(&Ctrl);
    }

  private:
    friend class IOManagerThread;
    void OnProcessSystemTasks();
    bool OnProcessResources(unsigned __int64);
    bool UnscheduleTask(IOTask *);
    void FinishTask(IOTask *);
    void CancelTask(IOTask *task) {
        if (UnscheduleTask(task)) {
            unsigned bucket = unsigned(task->iKey >> 56) * 5 + static_cast<unsigned char>(task->iKey >> 48);
            _InterlockedDecrement(&pBucketCounts[bucket]);
            _InterlockedDecrement(&uiBucketCountTotal);
            _InterlockedDecrement(&uiQueuedCount);
        }
    }
};
class BSEventFlag {
  public:
    void *handle;
};
namespace BSSystemFileStreamer {
BSEventFlag *SetThreadEventFlag(BSEventFlag *);
}
extern bool BSGraphics_gRenderer_Data_bInitialized;
namespace BSGraphics {
class Context;
class Renderer {
  public:
    void SetContext(Context *);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
namespace BSSystemFileStreamer {
void WaitInactive(unsigned);
}
namespace BSResource {
class IEntryDB {
  public:
    void FlushPostFlushNotify(unsigned);
};
} // namespace BSResource
struct BSTaskManagerTaskCycleComleteEvent {
    unsigned threadID;
};
class IOManagerThread {
  public:
    virtual unsigned ThreadProc();
    char threadState[0x78];
    unsigned __int64 PauseResumeRequest;
    BSEventFlag TaskEvent;
    bool bExit;
    char taskThreadData[0x2f];
    IOManager *pOwner;
    volatile bool bExited;
    __forceinline unsigned __int64 NextTask(TaskPtr &task, unsigned __int64 lower) {
        for (;;) {
            pOwner->OnProcessSystemTasks();
            unsigned __int64 key = 0x07ffffffffffffffULL;
            pOwner->GetFirstGreaterEqual(task, lower, key);
            if (task.ptr || !pOwner->OnProcessResources(key))
                return key;
        }
    }
};
// src: PC_PDB_2019 0x141ca74a0
unsigned IOManagerThread::ThreadProc() {
    BSSystemFileStreamer::SetThreadEventFlag(&TaskEvent);
    if (BSGraphics_gRenderer_Data_bInitialized)
        BSGraphics_gRenderer.SetContext(0);
    BSTaskManagerTaskCycleComleteEvent tccEvent = {GetCurrentThreadId()};
    const unsigned __int64 maxKey = 0x07ffffffffffffffULL;
    unsigned timeout = ~0u;
    while (!bExit) {
        WaitForSingleObjectEx(TaskEvent.handle, timeout == ~0u ? 2000 : timeout, 0);
        TaskPtr task;
        unsigned __int64 lower = 0;
        timeout = ~0u;
        unsigned __int64 key = NextTask(task, 0);
        unsigned __int64 previous = maxKey;
        while (task.ptr && timeout == ~0u) {
            if (task.ptr->eState == Canceled) {
                pOwner->CancelTask(task.ptr);
            } else {
                unsigned __int64 limit = key;
                bool processResources = true;
                if (static_cast<unsigned char>(key >> 48) == 0) {
                    processResources = (key >> 56) > 0;
                    limit -= static_cast<unsigned __int64>(processResources) << 56;
                }
                if (previous == key)
                    limit |= 0xff000000000000ULL;
                if (!(processResources && pOwner->OnProcessResources(limit))) {
                    if (task.ptr->eState == Canceled) {
                        pOwner->CancelTask(task.ptr);
                    } else {
                        unsigned __int64 pause = PauseResumeRequest;
                        if (task.ptr->bPausable && unsigned(pause) != unsigned(pause >> 32)) {
                            lower = key + 1;
                        } else if (task.ptr->ChangeState(Queued, Running)) {
                            if (task.ptr->TryCompleteTask())
                                pOwner->FinishTask(task.ptr);
                            else {
                                task.ptr->ChangeState(Running, Queued);
                                if (!pOwner->OnProcessResources(maxKey))
                                    timeout = 8;
                                previous = key;
                            }
                        } else if (task.ptr->eState == Canceled) {
                            pOwner->CancelTask(task.ptr);
                        }
                    }
                }
            }
            key = NextTask(task, lower);
        }
        for (IOManager::DBEntry &entry : pOwner->ResourceDBA) {
            BSResource::IEntryDB *db = entry.pDB;
            for (unsigned priority = 0; priority < 8; ++priority)
                db->FlushPostFlushNotify(priority);
        }
        BSTEventSource_BSTaskManagerTaskCycleComleteEvent_Notify(&pOwner->taskCycleSource, tccEvent);
    }
    BSSystemFileStreamer::WaitInactive(~0u);
    bExited = true;
    return 0;
}
}   // namespace ns_IOManagerThread_ThreadProc

// @f4 0x142af4460
namespace ns_init_iPostProcessMilliseconds {
// src: PC_PDB_2019 0x142af4460: iPostProcessMilliseconds. One definition, two functions: its dynamic initializer 0x142af4460 and its atexit
// destructor 0x142bfe3e0.
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
}   // namespace ns_init_iPostProcessMilliseconds

// @f4 0x142af44c0
namespace ns_init_iPostProcessMillisecondsEditor {
// src: PC_PDB_2019 0x142af44c0: iPostProcessMillisecondsEditor. One definition, two functions: its dynamic initializer 0x142af44c0 and its atexit
// destructor 0x142bfe420.
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
}   // namespace ns_init_iPostProcessMillisecondsEditor

// @f4 0x142af4520
namespace ns_init_iPostProcessMillisecondsLoadingQueuedPriority {
// src: PC_PDB_2019 0x142af4520: iPostProcessMillisecondsLoadingQueuedPriority. One definition, two functions: its dynamic initializer 0x142af4520 and its atexit
// destructor 0x142bfe460.
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
}   // namespace ns_init_iPostProcessMillisecondsLoadingQueuedPriority

// @f4 0x142af4580
namespace ns_init_iPostProcessTaskWarningMilliseconds {
// src: PC_PDB_2019 0x142af4580: iPostProcessTaskWarningMilliseconds. One definition, two functions: its dynamic initializer 0x142af4580 and its atexit
// destructor 0x142bfe4a0.
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);
}   // namespace ns_init_iPostProcessTaskWarningMilliseconds

// @f4 0x142bfe3e0
namespace ns_atexit_iPostProcessMilliseconds {
// src: PC_PDB_2019 0x142af4460: iPostProcessMilliseconds. One definition, two functions: its dynamic initializer 0x142af4460 and its atexit
// destructor 0x142bfe3e0.
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
}   // namespace ns_atexit_iPostProcessMilliseconds

// @f4 0x142bfe420
namespace ns_atexit_iPostProcessMillisecondsEditor {
// src: PC_PDB_2019 0x142af44c0: iPostProcessMillisecondsEditor. One definition, two functions: its dynamic initializer 0x142af44c0 and its atexit
// destructor 0x142bfe420.
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
}   // namespace ns_atexit_iPostProcessMillisecondsEditor

// @f4 0x142bfe460
namespace ns_atexit_iPostProcessMillisecondsLoadingQueuedPriority {
// src: PC_PDB_2019 0x142af4520: iPostProcessMillisecondsLoadingQueuedPriority. One definition, two functions: its dynamic initializer 0x142af4520 and its atexit
// destructor 0x142bfe460.
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
}   // namespace ns_atexit_iPostProcessMillisecondsLoadingQueuedPriority

// @f4 0x142bfe4a0
namespace ns_atexit_iPostProcessTaskWarningMilliseconds {
// src: PC_PDB_2019 0x142af4580: iPostProcessTaskWarningMilliseconds. One definition, two functions: its dynamic initializer 0x142af4580 and its atexit
// destructor 0x142bfe4a0.
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);
}   // namespace ns_atexit_iPostProcessTaskWarningMilliseconds
