// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <windows.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>

// @f4 0x1424a4660
namespace ns_BSActorPathingMessageQueue_Pop {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <uint32_t LocalBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[LocalBytes];
    };

    void* Data() {
        return (capacity & 0x80000000) ? static_cast<void*>(localData) : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t a_idx) {
        return static_cast<T*>(this->Data())[a_idx];
    }
    void Remove(uint32_t a_idx, uint32_t a_count);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* m_ptr;
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs);
};

class BSPathingSolution;

struct RefCountedObj {
    virtual ~RefCountedObj();
    long m_refCount;
};

template <class T>
class SmartPtr {
public:
    T* m_ptr;
    SmartPtr& operator=(const SmartPtr& a_rhs) {
        T* next = a_rhs.m_ptr;
        T* prev = m_ptr;
        if (next != prev) {
            if (next) {
                _InterlockedIncrement(&next->m_refCount);
            }
            m_ptr = next;
            if (prev && _InterlockedDecrement(&prev->m_refCount) == 0) {
                delete prev;
            }
        }
        return *this;
    }
};

class BSActorPathingMessage {
public:
    uint32_t m_unk00;
    uint32_t m_unk04;
    SmartPtr<RefCountedObj> m_unk08;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> m_solution;

    BSActorPathingMessage& operator=(const BSActorPathingMessage& a_rhs) {
        m_unk00 = a_rhs.m_unk00;
        m_unk08 = a_rhs.m_unk08;
        m_solution = a_rhs.m_solution;
        return *this;
    }
};

class Target {
public:
    uint64_t m_unk00;
    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > m_messages;
    BSSpinLock m_lock;

    bool PopMessage(BSActorPathingMessage& a_out);
};

bool Target::PopMessage(BSActorPathingMessage& a_out) {
    LockGuard guard(&m_lock);
    bool has = (m_messages.size != 0);
    if (has) {
        a_out = m_messages[0];
        m_messages.Remove(0, 1);
    }
    return has;
}
}   // namespace ns_BSActorPathingMessageQueue_Pop

// @f4 0x1424a48e0
namespace ns_BSPathManager_Initialize {
// Sets the thread's memory context for the life of the object.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSThread::Initialize, SetThreadPriority)
class BSThread
{
public:
    enum StackSize
    {
        STACK_SIZE_64K = 0x10000,
    };

    bool Initialize(StackSize aeStackSize, const char* apName);
    void SetThreadPriority(int aiPriority);
};

// The pathing server thread (0x5b80 bytes). src: PC_PDB_2019 for the class name and its constructor; the PDB block
// gives no layout, so the members used here have reasoned names.
class PathManagerImpl : public BSThread
{
public:
    PathManagerImpl();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    // Forgets the request being served and the request counters.
    void ClearRequests()
    {
        pCurrentRequest = 0;
        uiRequestCount = 0;
        bStopping = false;
        uiProcessedCount = 0;
    }

    // Makes the thread wait for its wake event (if it is not waiting already) and clears its request state.
    // Q14: the state is cleared on both paths, as in the game (its compiler keeps one zero register for these
    // stores, which a single shared tail does not give)
    void WaitForRequests()
    {
        if (bWaiting)
        {
            ClearRequests();
            return;
        }
        ResetEvent(hWakeEvent);
        bWaiting = true;
        ClearRequests();
    }

    char unknown_0000[0x68];
    HANDLE hWakeEvent;              // 0x68
    char unknown_0070[4];
    bool bWaiting;                  // 0x74
    char unknown_0075[0x23];
    void* pCurrentRequest;          // 0x98
    char unknown_00a0[8];
    unsigned int uiRequestCount;    // 0xa8
    bool bStopping;                 // 0xac
    char unknown_00ad[0xb];
    unsigned int uiProcessedCount;  // 0xb8
    char unknown_00bc[0x5b80 - 0xbc];
};

// A timer pair the path manager owns (sizes from the PDB layout of BSPathManager).
struct BSPrecisionTimer { char unknown_0000[0x10]; };
struct BSPerformanceTimer { char unknown_0000[1]; };

// src: PC_PDB_2019 (BSPathManager)
class BSPathManager
{
public:
    bool Initialize();

    PathManagerImpl* pImpl;                // 0x00
    BSPrecisionTimer UpdateTimer;          // 0x08
    BSPerformanceTimer PerformanceTimer;   // 0x18
    bool bForceImmediate;                  // 0x19
};

// Creates the pathing server thread ("Pathing Server", lowest priority) and leaves it waiting with no request.
// src: PC_PDB_2019 0x1424a48e0
bool BSPathManager::Initialize()
{
    ScopedMemoryContext kContext(0x4a);
    PathManagerImpl* pNewImpl = new PathManagerImpl;
    pImpl = pNewImpl;
    pNewImpl->Initialize(BSThread::STACK_SIZE_64K, "Pathing Server");
    pNewImpl->SetThreadPriority(-1);
    pNewImpl->WaitForRequests();
    return true;
}
}   // namespace ns_BSPathManager_Initialize

// @f4 0x1424a4ab0
namespace ns_BSPathManager_BuildPath {
extern __declspec(thread) unsigned etMemContextS_2;
extern bool bDisableUnloadedPathsSC_uValue_str, bBackgroundPathing_uValue_str;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 74; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

template <class T, template <class> class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  explicit BSTSmartPointer(T *p) : pPtr(p) {
    if (pPtr)
      pPtr->AddRef();
  }
  BSTSmartPointer(const BSTSmartPointer &s) : pPtr(s.pPtr) {
    if (pPtr)
      pPtr->AddRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (pPtr != rhs.pPtr) {
      if (pPtr)
        pPtr->Release();
      T *p = rhs.pPtr;
      if (p)
        p->AddRef();
      pPtr = p;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->Release();
  }
};

class BSPathingCell : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingCell();
  // The cell test calls slot 10. Slots 1 through 9 are unused here.
  virtual void CellOperation1() = 0;
  virtual void CellOperation2() = 0;
  virtual void CellOperation3() = 0;
  virtual void CellOperation4() = 0;
  virtual void CellOperation5() = 0;
  virtual void CellOperation6() = 0;
  virtual void CellOperation7() = 0;
  virtual void CellOperation8() = 0;
  virtual void CellOperation9() = 0;
  virtual bool IsExterior() = 0;
  void AddRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      delete this;
  }
};

// GetCell returns a reference. Each caller retains the cell it reads.
extern const BSTSmartPointer<BSPathingCell> &BSPathingLocation_GetCell(const BSPathingLocation *self);
struct CellRef {
  BSPathingCell *pPtr;
  explicit CellRef(const BSPathingLocation &location) : pPtr(BSPathingLocation_GetCell(&location).pPtr) {
    if (pPtr)
      pPtr->AddRef();
  }
  ~CellRef() {
    if (pPtr)
      pPtr->Release();
  }
};

struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
};

struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};

struct BSPathingSearchParameters {
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool Test(unsigned char bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestState[4];
  BSPathingStart Start;
  BSPathingGoal Goal;
  char Restrictions[0x18];
  BSPathingSearchParameters SearchParameters;
  void AddRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      delete this;
  }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  char nodesAndGoal[172];
  BSPathingSolution();
  static void *
  operator new(size_t size) throw() { // Q14: Allocation can return null before construction.
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void AddRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release();
};

extern void BSPathingSolution_dtor(BSPathingSolution *);
inline void BSPathingSolution::Release() {
  if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount))) {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
}
class BSActorPathingMessage {
public:
  unsigned type;
  BSTSmartPointer<BSPathingRequest> request;
  BSTSmartPointer<BSPathingSolution> solution;
  BSActorPathingMessage() : type(1) {}
};

extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
class BSActorPathingMessageQueue {
public:
  bool Push(const BSActorPathingMessage &);
  char refState[8];
  struct Messages {
    unsigned capacity;
    union {
      char local[24];
      BSActorPathingMessage *heap;
    } storage;
    BSTArrayBase count;
    void Add(const BSActorPathingMessage &m) {
      struct {
        void *table;
        Messages *allocator;
      } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};

      unsigned i =
          count.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                 capacity & 0x7fffffff, sizeof(m));
      if (i != ~0u) {
        BSActorPathingMessage *data = (capacity & 0x80000000u)
                                          ? reinterpret_cast<BSActorPathingMessage *>(storage.local)
                                          : storage.heap;
        new (data + i) BSActorPathingMessage(m);
      }
    }
  } MessagesA;
  BSSpinLock MessagesALock;
};

class PathManagerImpl {
public:
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue> &);
};

class BSPathing {
public:
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSPathingSolution> &);
};

extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
struct PathingDefaults {
  char state[48];
  BSTSmartPointer<BSPathingSolution> failedSolution;
};

extern PathingDefaults *BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;
// The queued failure path calls the out-of-line assignment operator.
extern const SolutionPtr &BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(SolutionPtr *self, const SolutionPtr &aRhs);

struct BSPrecisionTimer {
  long long iStartTime, iTargetTime;
};

struct BSPerformanceTimer {};

class BSPathManager {
public:
  PathManagerImpl *pImpl;
  BSPrecisionTimer UpdateTimer;
  BSPerformanceTimer PerformanceTimer;
  bool bForceImmediate;
  bool BuildPath(const BSTSmartPointer<BSPathingRequest> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue> &, bool);
};

// src: PC_PDB_2019 0x1424a4ab0
bool BSPathManager::BuildPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSActorPathingMessageQueue> &aspMessageQueue,
                              bool abQueueIfPossible) {
  MemoryContext context;
  bool success = true;
  if (bDisableUnloadedPathsSC_uValue_str) {
    CellRef start(aspRequest.pPtr->Start.Location);
    BSPathingCell *goal = BSPathingLocation_GetCell(&aspRequest.pPtr->Goal.Location).pPtr;
    if (goal)
      goal->AddRef();
    success = start.pPtr &&
              (start.pPtr->IsExterior() ||
               (!start.pPtr->IsExterior() && goal && goal->IsExterior()) || start.pPtr == goal);
    if (goal)
      goal->Release();
  }

  if (success) {
    if (bBackgroundPathing_uValue_str && abQueueIfPossible && !bForceImmediate &&
        !aspRequest.pPtr->SearchParameters.Test(9)) {
      success = pImpl->BuildPath(aspRequest, aspMessageQueue);
      if (!success) {
        BSActorPathingMessage message;
        message.request = aspRequest;
        BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(&message.solution, BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->failedSolution);
        aspMessageQueue.pPtr->Push(message);
      }
    } else {
      BSTSmartPointer<BSPathingSolution> spsolution(new BSPathingSolution);
      BSActorPathingMessage message;
      message.request = aspRequest;
      message.solution = spsolution;
      message.type = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildPath(aspRequest, spsolution) ? 0 : 1;
      {
        BSActorPathingMessageQueue *queue = aspMessageQueue.pPtr;
        BSAutoLock<BSSpinLock> guard(queue->MessagesALock);
        queue->MessagesA.Add(message);
      }
      success = true;
    }
  }
  return success;
}
}   // namespace ns_BSPathManager_BuildPath

// @f4 0x1424ac150
namespace ns_PathManagerServer_ThreadProc {
typedef void *HANDLE;
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(HANDLE, unsigned long, int);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(HANDLE, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
class PathingTaskData;
extern void PathingTaskData_dtor(PathingTaskData *);
extern void PathingTaskData_Process(PathingTaskData *);
class PathingTaskData {
public:
  long references;
  char pathState[0x1c];
  PathingTaskData *pNext;
  char requestState[0x43];
  bool bYielding;
  void release() {
    if (!_InterlockedDecrement(&references)) {
      PathingTaskData_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};
class TaskPointer {
public:
  PathingTaskData *ptr;
  TaskPointer() : ptr(0) {}
  ~TaskPointer() {
    if (ptr)
      ptr->release();
  }
  void assign(PathingTaskData *next) {
    if (next != ptr) {
      PathingTaskData *old = ptr;
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old)
        old->release();
    }
  }
};
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct AutoLock {
  Mutex *held;
  AutoLock(Mutex &m) : held(&m) { held->acquire(); }
  ~AutoLock() {
    if (held)
      held->release();
  }
};
namespace {
class PathManagerServer {
  char threadState[0x48];
  PathingTaskData *head;
  PathingTaskData **tail;
  HANDLE workReady, idle;
  QueueLock queueLock;
  bool paused;
  bool stopping;
  bool pop(TaskPointer &current) {
    PathingTaskData *item = head;
    bool found = item != 0;
    current.assign(item);
    if (found) {
      _InterlockedDecrement(&item->references);
      if (item->pNext)
        head = item->pNext;
      else {
        head = 0;
        tail = &head;
      }
    }
    return found;
  }

public:
  virtual unsigned ThreadProc();
};

// src: PC_PDB_2019 0x1424ac150
unsigned PathManagerServer::ThreadProc() {
  while (!stopping) {
    WaitForSingleObjectEx(workReady, ~0ul, 0);
    TaskPointer current;
    bool found;
    {
      AutoLock<QueueLock> guard(queueLock);
      found = pop(current);
    }
    while (!stopping && found) {
      PathingTaskData_Process(current.ptr);
      if (current.ptr->bYielding) {
        AutoLock<QueueLock> guard(queueLock);
        _InterlockedIncrement(&current.ptr->references);
        current.ptr->pNext = 0;
        current.ptr->bYielding = false;
        *tail = current.ptr;
        tail = &current.ptr->pNext;
      }
      {
        AutoLock<QueueLock> guard(queueLock);
        found = pop(current);
      }
      if (found == true)
        Sleep(1);
    }
    if (!paused) {
      if (WaitForSingleObject(workReady, 0) == 0)
        SetEvent(workReady);
      else
        SetEvent(idle);
    }
  }
  SetEvent(idle);
  return 0;
}
} // namespace
}   // namespace ns_PathManagerServer_ThreadProc

// @f4 0x1424ac560
namespace ns_PathManagerServer_WaitForCompletion {
// The spin-then-sleep wait of the engine's spin locks (as in the verified 0x1427af460, which locks this lock type).
// Q14: the counter in this object, not a plain local in Lock(): with a plain local the spin counter, the lock pointer
// and the task pointer rotate through rbx/rsi/rdi.
struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes; Lock/Unlock as in the verified 0x1427af460)
struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted {
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (BSTSmartPointer over an intrusive count)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        // Q14: the new pointer is compared first (cmp new, old), as in the verified 0x140f41740's operator=
        if (apObject != pPtr) {
            T* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (PathingTaskData : BSIntrusiveRefCounted; the queue link at +0x20)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    ~PathingTaskData();
    void Process();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned char unk04[0x1c];
    PathingTaskData* pNext;   // 0x20
};

// src: PC_PDB_2019 (BSEventFlag: an event handle)
class BSEventFlag {
public:
    void Wait() { WaitForSingleObjectEx(hEvent, INFINITE, FALSE); }

    HANDLE hEvent;
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::PathManagerServer : BSThread)
class PathManagerServer {
public:
    void WaitForCompletion(bool abPoll);

    unsigned char unk00[0x50];              // BSThread
    PathingTaskData* pHead;                 // 0x50
    PathingTaskData** ppTail;               // 0x58
    BSEventFlag HaveWork;                   // 0x60
    BSEventFlag WorkComplete;               // 0x68
    BSNonReentrantSpinLock QueueProtect;    // 0x70
};

// src: PC_PDB_2019 0x1424ac560
void PathManagerServer::WaitForCompletion(bool abPoll)
{
    if (abPoll) {
        BSTSmartPointer<PathingTaskData> spTask;
        for (;;) {
            bool bFound;
            {
                BSAutoLock<BSNonReentrantSpinLock> kLock(QueueProtect);
                PathingTaskData* pTask = pHead;
                bFound = pTask != 0;
                spTask = pTask;
                if (bFound) {
                    _InterlockedDecrement(&pTask->uiRefCount);   // the queue's reference
                    if (pTask->pNext) {
                        pHead = pTask->pNext;
                    } else {
                        pHead = 0;
                        ppTail = &pHead;
                    }
                }
            }
            if (!bFound)
                break;
            spTask->Process();
        }
    } else {
        WorkComplete.Wait();
    }
}
}
}   // namespace ns_PathManagerServer_WaitForCompletion
