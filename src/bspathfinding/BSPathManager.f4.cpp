// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <limits.h>
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <cstdint>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1424a5090
namespace ns_BSPathManager_RequestPause {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::RequestPause  // src: modding community (Buffout 4 PDB)
    void RequestPause();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void RequestPause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::RequestPause()
{
    MemoryContextScope context(74);
    impl->RequestPause();
}
}   // namespace ns_BSPathManager_RequestPause

// @f4 0x1424a50e0
namespace ns_BSPathManager_Pause {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::Pause  // src: modding community (Buffout 4 PDB)
    void Pause();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void Pause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::Pause()
{
    MemoryContextScope context(74);
    impl->Pause();
}
}   // namespace ns_BSPathManager_Pause

// @f4 0x1424a5150
namespace ns_BSPathManager_Resume {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::Resume  // src: modding community (Buffout 4 PDB)
    void Resume();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void Resume();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::Resume()
{
    MemoryContextScope context(74);
    impl->Resume();
}
}   // namespace ns_BSPathManager_Resume

// @f4 0x1424a51c0
namespace ns_BSPathManager_CancelCurrentPathsAndPause {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::CancelCurrentPathsAndPause  // src: modding community (Buffout 4 PDB)
    void CancelCurrentPathsAndPause();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void CancelCurrentPathsAndPause();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::CancelCurrentPathsAndPause()
{
    MemoryContextScope context(74);
    impl->CancelCurrentPathsAndPause();
}
}   // namespace ns_BSPathManager_CancelCurrentPathsAndPause

// @f4 0x1424a5210
namespace ns_BSPathManager_CompleteAllBackgroundPaths {
// The path finder's implementation.  class key unknown (no RTTI)
class PathManagerImpl {
public:
    // PathManagerImpl::CompleteAllBackgroundPaths  // src: modding community (Buffout 4 PDB)
    void CompleteAllBackgroundPaths();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The path finder.  class key unknown (no RTTI)
class BSPathManager {
public:
    void CompleteAllBackgroundPaths();

    PathManagerImpl* impl;
};

// Forwards to the implementation.  src: modding community (Buffout 4 PDB)
void BSPathManager::CompleteAllBackgroundPaths()
{
    MemoryContextScope context(74);
    impl->CompleteAllBackgroundPaths();
}
}   // namespace ns_BSPathManager_CompleteAllBackgroundPaths

// @f4 0x1424a5820
namespace ns_PathingTaskData_Process {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 74; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
};

class BSPathingSolution {
public:
    long uiRefCount;
    unsigned char pathData[0xb0 - sizeof(long)];
    BSPathingSolution();
    ~BSPathingSolution();
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer(T *p) : pPtr(p) {
        if (p) _InterlockedIncrement(&p->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr) _InterlockedIncrement(&rhs.pPtr->uiRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->uiRefCount))
            delete pPtr;
    }
    const BSTSmartPointer &operator=(T *);
};
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;

class BSPathing {
public:
    bool BuildPath(const RequestPtr &, const SolutionPtr &);
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

enum PathResult { PathFound, PathFailed };
class BSActorPathingMessage {
public:
    PathResult msgType;
    RequestPtr spRequest;
    SolutionPtr spSolution;
    BSActorPathingMessage(PathResult type, const RequestPtr &request, const SolutionPtr &solution)
        : msgType(type), spRequest(request), spSolution(solution) {}
};

class BSActorPathingMessageQueue {
    typedef BSTSmallArrayHeapAllocator<24> Storage;
    // The high bit selects storage inside the array for a single message.
    struct MessageBuffer {
        unsigned capacity;
        union {
            BSActorPathingMessage *heap;
            unsigned char local[24];
        };
    };
    long uiRefCount;
    BSTArray<BSActorPathingMessage, Storage> messages;
    BSSpinLock lock;
public:
    __forceinline void Push(const BSActorPathingMessage &message) {
        BSAutoLock<BSSpinLock> guard(lock);
        Append(messages, message);
    }
    static __forceinline void Append(
        BSTArray<BSActorPathingMessage, Storage> &queue,
        const BSActorPathingMessage &message) {
        MessageBuffer &buffer = *reinterpret_cast<MessageBuffer *>(queue.ExtendedBuffer);
        BSTArrayAllocatorFunctor<Storage> allocator(&queue);
        unsigned index = queue.AddUninitialized(
            allocator, buffer.capacity & 0x7fffffff, sizeof(BSActorPathingMessage));
        if (index != ~0u) {
            BSActorPathingMessage *data = buffer.capacity & 0x80000000 ?
                reinterpret_cast<BSActorPathingMessage *>(buffer.local) : buffer.heap;
            new (data + index) BSActorPathingMessage(message);
        }
    }
};

class PathingTaskData;
typedef BSTSmartPointer<PathingTaskData> TaskPtr;
struct PathManagerMessage {
    TaskPtr task;
    PathResult type;
    PathManagerMessage(const TaskPtr &p, PathResult result) : task(p), type(result) {}
};
class PathManagerImpl {
    unsigned char Server[120];
    BSSpinLock TaskletsCompleteQueueLock;
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;
    unsigned eState, iPauseRetryCount;
    BSSpinLock TaskCountLock;
    unsigned iCurrentTaskCount;
public:
    bool bCancelPaths;
    bool TaskTryLock();
    void TaskUnlock();
    __forceinline void Push(const PathManagerMessage &message) {
        BSAutoLock<BSSpinLock> guard(TaskletsCompleteQueueLock);
        Append(TaskletsCompleteQueue, message);
    }
    static __forceinline void Append(
        BSTArray<PathManagerMessage, BSTArrayHeapAllocator> &queue,
        const PathManagerMessage &message) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&queue);
        unsigned index = queue.AddUninitialized(
            allocator, queue.capacity, sizeof(PathManagerMessage));
        if (index != ~0u)
            new (static_cast<PathManagerMessage *>(queue.data) + index) PathManagerMessage(message);
    }
};

class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();  // Registered at exit when the path manager initializes.
class BSPathManager {
public:
    PathManagerImpl *pImpl;
    unsigned __int64 updateStart, updateTarget;
    bool bPaused, bForceImmediate;
    static BSPathManager *QInstance();
    static __forceinline BSPathManager &Instance() {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_QInstance_instance.updateStart = 0;
            BSPathManager_QInstance_instance.updateTarget = 0;
            BSPathManager_QInstance_instance.bForceImmediate = false;
            BSPathManager_QInstance_instance.pImpl = 0;
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return BSPathManager_QInstance_instance;
    }
};

class PathingTaskData {
public:
    long uiRefCount;
    RequestPtr spRequest;
    SolutionPtr spSolution;
    struct IPathBuilder *pPathBuilder;
    PathingTaskData *pNext;
    BSSpinLock RayCastLock;
    BSTArray<struct BSRayCastPathRequest *, BSTArrayHeapAllocator> RayCastRequests;
    BSTArray<struct BSRayCastPath *, BSTArrayHeapAllocator> RayCastPaths;
    BSActorPathingMessageQueue *spMessageQueue;
    bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding, bAttachFailed, bFirstOfJobBatch;
    ~PathingTaskData();
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
    __forceinline void Complete(PathResult type) {
        TaskPtr task(this);
        PathManagerMessage message(task, type);
        BSPathManager::QInstance()->pImpl->Push(message);
    }
    __forceinline void Report(PathResult type) {
        {
            BSActorPathingMessage message(type, spRequest, spSolution);
            spMessageQueue->Push(message);
        }
        Complete(type);
    }
    void Process();
};

// src: PC_PDB_2019 0x1424a5820
void PathingTaskData::Process() {
    MemoryContext context;
    BSPathManager::Instance();
    if (!bRunning && !BSPathManager::Instance().pImpl->TaskTryLock()) {
        if (BSPathManager::Instance().pImpl->bCancelPaths) {
            {
                BSActorPathingMessage message(PathFailed, spRequest, spSolution);
                spMessageQueue->Push(message);
            }
            Complete(PathFailed);
        } else {
            bYielding = true;
        }
    } else {
        bRunning = true;
        spSolution = new BSPathingSolution;
        bool success = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildPath(spRequest, spSolution);
        if (!bWaitingForRayCasts && !bWaitingForHavokPath) {
            if (success) {
                if (bYielding)
                    bYielding = false;
                Report(PathFound);
            } else {
                Report(PathFailed);
            }
            BSPathManager::Instance().pImpl->TaskUnlock();
            bRunning = false;
        }
    }
    BSPathManager::Instance();
}
}   // namespace ns_PathingTaskData_Process

// @f4 0x1424a6420
namespace ns_PathingTaskData_GetRayCastPath {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
class BSPathingLocation {
public:
  char location[48];
  BSPathingLocation();
  bool IsCloseTo(const BSPathingLocation &, float) const;
  BSPathingLocation &operator=(const BSPathingLocation &);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
template <class T, class A = BSTArrayHeapAllocator> class BSTArray {
public:
  A allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
  T &operator[](unsigned i) const {
    return static_cast<T *>(allocator.data)[i];
  }
  void add(T p) {
    BSTArrayAllocatorFunctor<A> fun(&allocator);
    unsigned i = count.AddUninitialized(fun, allocator.capacity, sizeof(T));
    if (i != UINT_MAX) {
      T *slot = static_cast<T *>(allocator.data) + i;
      if (slot)
        *slot = p;
    }
  }
};
class BSPathingNode;
class BSScrapArrayAllocator;
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
struct BSRayCastPathRequest {
  int eType;
  BSPathingRequest *spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  BSTArray<class BSNavmeshEdgeLocation> Edges;
  BSRayCastPathRequest() : spInitialPathRequest(0) {}
};
enum RAYCASTPATH_RESULT { Pending, Success, Failure };
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  BSTArray<BSPathingNode> Nodes;
};
extern bool BSTArray_CopyTo_BSTArray_BSPathingNode_BSScrapArrayAllocator(void *, void *);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
template <class T> inline T *allocatePathObject() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *p = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                          sizeof(T), 0, false);
  return p ? new (p) T : 0;
}
class PathingTaskData {
public:
  unsigned refCount;
  BSPathingRequest *spRequest;
  void *spSolution, *pPathBuilder, *pNext;
  BSSpinLock RayCastLock;
  BSTArray<BSRayCastPathRequest *> RayCastRequests;
  BSTArray<BSRayCastPath *> RayCastPaths;
  void *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding;
  RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation &,
                                    const BSPathingLocation &,
                                    BSScrapArray<BSPathingNode> &);
};
// src: PC_PDB_2019 0x1424a6420
RAYCASTPATH_RESULT
PathingTaskData::GetRayCastPath(const BSPathingLocation &aStartLocation,
                                const BSPathingLocation &aGoalLocation,
                                BSScrapArray<BSPathingNode> &aRetPath) {
  MemoryContext mem(74);
  RayCastLock.Lock();
  for (unsigned i = 0; i < RayCastPaths.count.size; ++i) {
    if (RayCastPaths[i]->eType == 2 &&
        RayCastRequests[i]->StartLocation.IsCloseTo(aStartLocation, 0.1f) &&
        RayCastRequests[i]->GoalLocation.IsCloseTo(aGoalLocation, 0.1f)) {
      BSRayCastPath *p = RayCastPaths[i];
      RAYCASTPATH_RESULT result = p->eResult;
      switch (result) {
      case Pending:
        bYielding = true;
        break;
      case Success:
        BSTArray_CopyTo_BSTArray_BSPathingNode_BSScrapArrayAllocator(&p->Nodes, &aRetPath);
        break;
      case Failure:
        break;
      default:
        result = Failure;
        break;
      }
      RayCastLock.Unlock();
      return result;
    }
  }
  BSRayCastPathRequest *req = allocatePathObject<BSRayCastPathRequest>();
  BSPathingRequest *next = spRequest, *old = req->spInitialPathRequest;
  if (next != old) {
    if (next)
      _InterlockedIncrement(&next->refs);
    req->spInitialPathRequest = next;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
  req->StartLocation = aStartLocation;
  req->GoalLocation = aGoalLocation;
  req->eType = 2;
  BSRayCastPath *path = allocatePathObject<BSRayCastPath>();
  path->eType = req->eType;
  path->eResult = Pending;
  RayCastRequests.add(req);
  RayCastPaths.add(path);
  RayCastLock.Unlock();
  bWaitingForRayCasts = true;
  return Pending;
}
}   // namespace ns_PathingTaskData_GetRayCastPath

// @f4 0x1424a6770
namespace ns_PathingTaskData_GetRayCastPathToNavmesh {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
class BSPathingLocation {
public:
  char location[48];
  BSPathingLocation();
  bool IsCloseTo(const BSPathingLocation &, float) const;
  BSPathingLocation &operator=(const BSPathingLocation &);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
template <class T, class A = BSTArrayHeapAllocator> class BSTArray {
public:
  A allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
  T &operator[](unsigned i) const {
    return static_cast<T *>(allocator.data)[i];
  }
  void add(T p) {
    BSTArrayAllocatorFunctor<A> fun(&allocator);
    unsigned i = count.AddUninitialized(fun, allocator.capacity, sizeof(T));
    if (i != UINT_MAX) {
      T *slot = static_cast<T *>(allocator.data) + i;
      if (slot)
        *slot = p;
    }
  }
};
class BSPathingNode;
class BSScrapArrayAllocator;
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
struct BSRayCastPathRequest {
  int eType;
  BSPathingRequest *spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  BSTArray<struct BSNavmeshEdgeLocation> Edges;
  BSRayCastPathRequest() : spInitialPathRequest(0) {}
};
enum RAYCASTPATH_RESULT : int { Pending, Success, Failure };
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  BSTArray<BSPathingNode> Nodes;
};
extern bool BSTArray_CopyTo_BSTArray_BSNavmeshEdgeLocation_BSTArrayHeapAllocator(const void *, void *);
extern bool BSTArray_CopyTo_BSTArray_BSPathingNode_BSScrapArrayAllocator(void *, void *);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
template <class T> inline T *allocatePathObject() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *p = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                          sizeof(T), 0, false);
  return p ? new (p) T : 0;
}
class PathingTaskData {
public:
  unsigned refCount;
  BSPathingRequest *spRequest;
  void *spSolution, *pPathBuilder, *pNext;
  BSSpinLock RayCastLock;
  BSTArray<BSRayCastPathRequest *> RayCastRequests;
  BSTArray<BSRayCastPath *> RayCastPaths;
  void *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding;
  RAYCASTPATH_RESULT
  GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation> &,
                          const BSPathingLocation &,
                          BSScrapArray<BSPathingNode> &, bool);
};
// src: PC_PDB_2019 0x1424a6770
RAYCASTPATH_RESULT
PathingTaskData::GetRayCastPathToNavmesh(
    const BSScrapArray<BSNavmeshEdgeLocation> &aEdges,
    const BSPathingLocation &aGoalLocation,
    BSScrapArray<BSPathingNode> &aRetPath, bool abStart) {
  MemoryContext mem(74);
  RayCastLock.Lock();
  for (unsigned i = 0; i < RayCastPaths.count.size; ++i) {
    if (RayCastPaths[i]->eType == (abStart ? 0 : 1) &&
        RayCastRequests[i]->GoalLocation.IsCloseTo(aGoalLocation, 0.1f)) {
      BSRayCastPath *p = RayCastPaths[i];
      RAYCASTPATH_RESULT result = p->eResult;
      switch (result) {
      case Pending:
        bYielding = true;
        break;
      case Success:
        BSTArray_CopyTo_BSTArray_BSPathingNode_BSScrapArrayAllocator(&p->Nodes, &aRetPath);
        break;
      case Failure:
        break;
      default:
        result = Failure;
        break;
      }
      RayCastLock.Unlock();
      return result;
    }
  }
  BSRayCastPathRequest *req = allocatePathObject<BSRayCastPathRequest>();
  BSPathingRequest *next = spRequest, *old = req->spInitialPathRequest;
  if (next != old) {
    if (next)
      _InterlockedIncrement(&next->refs);
    req->spInitialPathRequest = next;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
  req->GoalLocation = aGoalLocation;
  BSTArray_CopyTo_BSTArray_BSNavmeshEdgeLocation_BSTArrayHeapAllocator(&aEdges, &req->Edges);
  req->eType = abStart ? 0 : 1;
  BSRayCastPath *path = allocatePathObject<BSRayCastPath>();
  path->eType = req->eType;
  path->eResult = Pending;
  RayCastRequests.add(req);
  RayCastPaths.add(path);
  RayCastLock.Unlock();
  bWaitingForRayCasts = true;
  return Pending;
}
}   // namespace ns_PathingTaskData_GetRayCastPathToNavmesh

// @f4 0x1424a6ef0
namespace ns_PathManagerImpl_BuildPath {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
template <class T> struct UpdatePolicy : BSAutoLockDefaultPolicy<T> {
  static void Unlock(T &lock) {
    // Snapshot the recursion count once for both the test and the atomic release.
    struct LockState {
      unsigned count;
    } state = {lock.lockCount};
    const unsigned remaining = state.count - 1;
    if (!remaining) {
      lock.owningThread = remaining;
      _mm_mfence();
      _InterlockedCompareExchange((long *)&lock.lockCount, remaining, state.count);
    } else {
      _InterlockedDecrement((long *)&lock.lockCount);
    }
  }
};
template <class T> struct ReadPolicy {
  static void Lock(T &l) { l.LockForRead(); }
  static void Unlock(T &l) { l.UnlockRead(); }
};
template <class T> struct WritePolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};
struct BSPathingSearchParameters {
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool IsFlagSet(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class BSPathingRequest {
public:
  char requestData[0xb0];
  BSPathingSearchParameters SearchParameters;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      _InterlockedIncrement(&rhs.ptr->refCount);
  }
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = ptr;
    T *current = rhs.ptr;
    if (current != old) {
      if (current)
        _InterlockedIncrement(&current->refCount);
      ptr = current;
      if (old && !old->Release())
        delete old;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !old->Release())
      delete old;
  }
};
class BSActorPathingMessageQueue;
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue> QueuePtr;
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {};
class PathingTaskData {
public:
  long refCount;
  long Release() { return _InterlockedDecrement(&refCount); }
  BSPathingRequest *spRequest;
  class BSPathingSolution *spSolution;
  struct IPathBuilder *pPathBuilder;
  PathingTaskData *pNext;
  BSSpinLock RayCastLock;
  PathArray<struct BSRayCastPathRequest *> RayCastRequests;
  PathArray<struct BSRayCastPath *> RayCastPaths;
  BSActorPathingMessageQueue *spMessageQueue;
  bool bWaitingForRayCasts, bWaitingForHavokPath, bRunning, bYielding, bAttachFailed,
      bFirstOfJobBatch;
  PathingTaskData(const RequestPtr &, const QueuePtr &);
  ~PathingTaskData();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<PathingTaskData> TaskPtr;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
struct RequestTable;
struct TaskEntry {
  BSPathingRequest *key;
  TaskPtr value;
  TaskEntry *next;
  TaskEntry(BSPathingRequest *const &k, const TaskPtr &v, TaskEntry *n)
      : key(k), value(v), next(n) {}
};
struct NoOpPreviousValueFunctor {};
// Both table operations receive the kernel as their first argument.
extern TaskEntry *BSTScatterTableKernel_GetNewEntry_BSPathManager(RequestTable *, TaskEntry *);
extern void BSTScatterTableBase_Rehash_BSPathManager(RequestTable *);
struct RequestTable {
  unsigned policy, capacity, freeCount, lastFree;
  TaskEntry *sentinel;
  void *allocator;
  TaskEntry *entries;

  static unsigned Hash(BSPathingRequest *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(key), 0);
    return hash;
  }
  __forceinline TaskEntry *Find(BSPathingRequest *key) const {
    unsigned hash = Hash(key);
    TaskEntry *found = 0;
    if (entries) {
      TaskEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  void SetAt(BSPathingRequest *const &key, const TaskPtr &value);
};
// SetAt passes the kernel first and the storage pointer second.
// @f4-second-body 0x1424a9180
bool BSTScatterTableKernel_SetAt_BSPathManager(RequestTable *self, TaskEntry *apTable, unsigned auiHashValue,
                   BSPathingRequest *const &aKey, const TaskPtr &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    TaskEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) TaskEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      TaskEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        TaskEntry *available = BSTScatterTableKernel_GetNewEntry_BSPathManager(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          TaskEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) TaskEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(TaskEntry), slot, sizeof(TaskEntry));
            head->next = available;
            new (slot) TaskEntry(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
__forceinline void RequestTable::SetAt(BSPathingRequest *const &key, const TaskPtr &value) {
  unsigned hash = Hash(key);
  NoOpPreviousValueFunctor previous;
  while (!BSTScatterTableKernel_SetAt_BSPathManager(this, entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_BSPathManager(this);
}
struct PathManagerServer {
  char workerState[0x58];
  PathingTaskData **tail;
  void *wakeEvent;
  void *pausedEvent;
  volatile long queueLock;
  bool active;
  void Attach(PathingTaskData *task) {
    bool locked = false;
    if (active)
      locked = _InterlockedCompareExchange(&queueLock, 1, 0) == 0;
    if (locked) {
      _mm_mfence();
      _InterlockedIncrement(&task->refCount);
      task->pNext = 0;
      task->bYielding = false;
      *tail = task;
      tail = &task->pNext;
      task->bAttachFailed = false;
      _mm_mfence();
      _InterlockedExchange(&queueLock, 0);
      SetEvent(wakeEvent);
    } else
      task->bAttachFailed = true;
  }
};
extern Setting iMaxQueuedPathingRequests_2;
class PathManagerImpl {
  PathManagerServer Server;
  BSSpinLock TaskletsCompleteQueueLock;
  PathArray<struct PathManagerMessage> TaskletsCompleteQueue;
  unsigned eState, iPauseRetryCount;
  BSSpinLock TaskCountLock;
  unsigned iCurrentTaskCount;
  bool bCancelPaths;
  BSSpinLock UpdateSpinLock;
  unsigned uiRequestPauseCount;
  char queueAlignment[0x100 - 0xbc];
  char PathsToDraw[0x2d00];
  char PathsToRemove[0x2d00];
  BSReadWriteLock RequestDataMapLock;
  struct RequestMap {
    struct HashPolicy {
    } policy;
    RequestTable kernel;
  } RequestToTaskletDataMap;
  void ProcessTaskletMessages();

public:
  bool BuildPath(const RequestPtr &, const QueuePtr &);
};

// src: PC_PDB_2019 0x1424a6ef0
bool PathManagerImpl::BuildPath(const RequestPtr &aspRequest,
                                const QueuePtr &aspMessageQueue) {
  RequestTable &map = RequestToTaskletDataMap.kernel;
  if (map.capacity - map.freeCount >= iMaxQueuedPathingRequests_2.uValue.u &&
      !aspRequest.ptr->SearchParameters.IsFlagSet(6))
    return false;
  struct BuildResult {
    bool accepted;
  } result = {true};
  TaskPtr sptaskData(new PathingTaskData(aspRequest, aspMessageQueue));
  BSPathingRequest *prequest = aspRequest.ptr;
  bool exists;
  {
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(RequestDataMapLock);
    exists = map.Find(prequest) != nullptr;
  }
  if (exists) {
    {
      BSAutoLock<BSSpinLock, UpdatePolicy> update(UpdateSpinLock);
      ProcessTaskletMessages();
    }
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(RequestDataMapLock);
    result.accepted = map.Find(prequest) == 0;
  }
  if (result.accepted) {
    {
      BSAutoLock<BSReadWriteLock, WritePolicy> write(RequestDataMapLock);
      map.SetAt(prequest, sptaskData);
    }
    Server.Attach(sptaskData.ptr);
  }
  return result.accepted;
}
}   // namespace ns_PathManagerImpl_BuildPath

// @f4 0x1424a7260
namespace ns_PathManagerImpl_Update {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

static __forceinline bool TryLock(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&arLock.lockCount);
        return true;
    }
    bool bLocked = _InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) == 0;
    if (bLocked) {
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
    return bLocked;
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

extern float BSPrecisionTimer_fFrequencyMS;

class PathManagerImpl;

class BSPathManager {
public:
    BSPathManager() : iStartTime(0), iTimeLimit(0), bUnk19(false) { pImpl = 0; }
    static BSPathManager* QInstance();

    void StartTimeSlice(float afTime)
    {
        iStartTime = BSPrecisionTimer::GetTimer();
        iTimeLimit = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTime);
    }

    PathManagerImpl* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void atexit_BSPathManager_QInstance_instance();

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiCamera;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk14();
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
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();

    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void InsertChildAt(uint32_t auiIndex, NiAVObject* apChild);
    virtual void DetachChild(NiAVObject* apChild);
    virtual void DetachChild(NiAVObject* apChild, NiPointer<NiAVObject>& arResult);
};

class BSNavmeshRender {
public:
    void* unk00;
    NiNode* spRoot;
};

extern BSNavmeshRender* BSTSingletonSDMBase_pinstanceS_358;

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

struct Unk1000 {
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk200 unk800;
    Unk200 unkA00;
    Unk200 unkC00;
    Unk200 unkE00;
};

// Q14: stand-in for BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256> (0x2d00 bytes); only its size and the
// virtual functions of its base are used here
class NodeMessageQueue : public BSTMessageQueue<NiPointer<NiAVObject> > {
public:
    void* unk0008;
    void* unk0010;
    void* unk0018;
    void* unk0020;
    void* unk0028;
    void* unk0030;
    void* unk0038;
    Unk40 unk0040;
    Unk40 unk0080;
    Unk40 unk00C0;
    Unk40 unk0100;
    Unk40 unk0140;
    Unk40 unk0180;
    Unk40 unk01C0;
    Unk200 unk0200;
    Unk200 unk0400;
    Unk200 unk0600;
    Unk200 unk0800;
    Unk200 unk0A00;
    Unk200 unk0C00;
    Unk200 unk0E00;
    Unk1000 unk1000;
    Unk200 unk2000;
    Unk200 unk2200;
    Unk200 unk2400;
    Unk200 unk2600;
    Unk200 unk2800;
    Unk200 unk2A00;
    Unk40 unk2C00;
    Unk40 unk2C40;
    Unk40 unk2C80;
    Unk40 unk2CC0;
};

namespace BSJobs {
class JobListLocal;

class JobList {
public:
    JobListLocal* pJob;
};
}

// Q14: stand-ins for the three lambdas this function passes to BSTHashMap::ForEach, and for the scatter table whose
// ForEachImpl instances they are passed to (named by address)
struct SubmitJobsFunctor {
    uint32_t* pJobsSubmitted;
    BSJobs::JobList** ppJobList;
};

struct UpdateTasksFunctor {
};

struct FinishTasksFunctor {
    PathManagerImpl* pManager;
};

class RequestScatterTable {
public:
    void BSTScatterTableBase_ForEachImpl_lambda_86052b62(SubmitJobsFunctor& arFunctor);
    void BSTScatterTableBase_ForEachImpl_lambda_51e1baeb(UpdateTasksFunctor& arFunctor);
    void BSTScatterTableBase_ForEachImpl_lambda_0e022c9f(FinishTasksFunctor& arFunctor);
};

class RequestHashMap {
public:
    void* unk00;
    RequestScatterTable kTable;
};

class PathManagerImpl {
public:
    enum PATH_MANAGER_STATE {
        kRunning,
        kPauseRequested,
        kPaused,
        kResumeRequested
    };

    void Update(BSJobs::JobList* apPhysicsPathingJobList);

private:
    void ProcessTaskletMessages();

public:
    Unk40 Server;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    BSSpinLock TaskletsCompleteQueueLock;
    void* TaskletsCompleteQueue;
    void* unk88;
    void* unk90;
    PATH_MANAGER_STATE eState;
    uint32_t iPauseRetryCount;
    BSSpinLock TaskCountLock;
    uint32_t iCurrentTaskCount;
    bool bCancelPaths;
    BSSpinLock UpdateSpinLock;
    uint32_t uiRequestPauseCount;
    Unk40 unkC0;
    NodeMessageQueue PathsToDraw;
    NodeMessageQueue PathsToRemove;
    BSReadWriteLock RequestDataMapLock;
    RequestHashMap RequestToTaskletDataMap;
};

// src: PC_PDB_2019 0x1424a7260
void PathManagerImpl::Update(BSJobs::JobList* apPhysicsPathingJobList)
{
    BSAutoLock<BSSpinLock> lock(UpdateSpinLock);
    switch (eState) {
    case kPauseRequested:
        if (TryLock(TaskCountLock)) {
            if (iCurrentTaskCount == 0)
                eState = kPaused;
            else
                ++iPauseRetryCount;
            TaskCountLock.Unlock();
        } else {
            ++iPauseRetryCount;
        }
    case kRunning:
        if (eState != kPaused) {
            BSAutoReadLock readLock(RequestDataMapLock);
            if (apPhysicsPathingJobList) {
                uint32_t jobsSubmitted = 0;
                SubmitJobsFunctor submit = {&jobsSubmitted, &apPhysicsPathingJobList};
                RequestToTaskletDataMap.kTable.BSTScatterTableBase_ForEachImpl_lambda_86052b62(submit);
            } else {
                BSPathManager::QInstance()->StartTimeSlice(5.0f);
                UpdateTasksFunctor update;
                RequestToTaskletDataMap.kTable.BSTScatterTableBase_ForEachImpl_lambda_51e1baeb(update);
                BSPathManager::QInstance()->iTimeLimit = 0;
            }
            FinishTasksFunctor finish = {this};
            RequestToTaskletDataMap.kTable.BSTScatterTableBase_ForEachImpl_lambda_0e022c9f(finish);
            // Q14: BSPathManager::QInstance inlined here, with its function-local static "instance" written out by
            // hand, because the shared symbol map has no names for it or its guard yet
            if (!(BSPathManager_QInstance_local_static_guard & 1)) {
                BSPathManager_QInstance_local_static_guard |= 1;
                new (&BSPathManager_QInstance_instance) BSPathManager;
                atexit(atexit_BSPathManager_QInstance_instance);
            }
            BSPathManager_QInstance_instance.iTimeLimit = 0;
        }
        break;
    case kResumeRequested:
        eState = kRunning;
        iPauseRetryCount = 0;
        break;
    }
    ProcessTaskletMessages();
    bool bChanged = false;
    NiPointer<NiAVObject> spnode;
    BSTMessageQueue<NiPointer<NiAVObject> >& rRemove = PathsToRemove;
    while (rRemove.TryPop(spnode)) {
        bChanged = true;
        BSTSingletonSDMBase_pinstanceS_358->spRoot->DetachChild(spnode);
    }
    BSTMessageQueue<NiPointer<NiAVObject> >& rDraw = PathsToDraw;
    while (rDraw.TryPop(spnode)) {
        bChanged = true;
        BSTSingletonSDMBase_pinstanceS_358->spRoot->AttachChild(spnode, true);
    }
    if (bChanged) {
        NiUpdateData updateData;
        BSTSingletonSDMBase_pinstanceS_358->spRoot->Update(updateData);
    }
}
}   // namespace ns_PathManagerImpl_Update

// @f4 0x1424a75f0
namespace ns_PathManagerImpl_GetRayCastPath {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
template <class T> class BSScrapArray;

enum RAYCASTPATH_RESULT { kRayCastPathFailed = 2 };

class PathingTaskData {
public:
    ~PathingTaskData();
    RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation& start, const BSPathingLocation& goal,
        BSScrapArray<BSPathingNode>& path);

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    RAYCASTPATH_RESULT GetRayCastPath(const BSTSmartPointer<BSPathingRequest>& request,
        const BSPathingLocation& start, const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a75f0
RAYCASTPATH_RESULT PathManagerImpl::GetRayCastPath(const BSTSmartPointer<BSPathingRequest>& request,
    const BSPathingLocation& start, const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path)
{
    BSTSmartPointer<PathingTaskData> task;
    RAYCASTPATH_RESULT result = kRayCastPathFailed;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
        if (activeTasks.GetAt(request.get(), task))
            result = task->GetRayCastPath(start, goal, path);
    }
    return result;
}
}   // namespace ns_PathManagerImpl_GetRayCastPath

// @f4 0x1424a7730
namespace ns_PathManagerImpl_GetRayCastPathToNavmesh {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct BSNavmeshEdgeLocation;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
template <class T> class BSScrapArray;

enum RAYCASTPATH_RESULT { kRayCastPathFailed = 2 };

class PathingTaskData {
public:
    ~PathingTaskData();
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation>& edges,
        const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path, bool allowPartialPath);

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest>& request,
        const BSScrapArray<BSNavmeshEdgeLocation>& edges, const BSPathingLocation& goal,
        BSScrapArray<BSPathingNode>& path, bool allowPartialPath);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a7730
RAYCASTPATH_RESULT PathManagerImpl::GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest>& request,
    const BSScrapArray<BSNavmeshEdgeLocation>& edges, const BSPathingLocation& goal,
    BSScrapArray<BSPathingNode>& path, bool allowPartialPath)
{
    BSTSmartPointer<PathingTaskData> task;
    RAYCASTPATH_RESULT result = kRayCastPathFailed;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
        if (activeTasks.GetAt(request.get(), task))
            result = task->GetRayCastPathToNavmesh(edges, goal, path, allowPartialPath);
    }
    return result;
}
}   // namespace ns_PathManagerImpl_GetRayCastPathToNavmesh

// @f4 0x1424a7880
namespace ns_PathManagerImpl_QueueHavokPathRequest {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSPathingRequest;

class PathingTaskData {
public:
    ~PathingTaskData();

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;

    unsigned char taskState[0x65];
    bool havokPathQueued;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest>& request);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a7880
bool PathManagerImpl::QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest>& request)
{
    BSTSmartPointer<PathingTaskData> task;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
    if (activeTasks.GetAt(request.get(), task))
        task->havokPathQueued = true;
    return task.get() != nullptr;
}
}   // namespace ns_PathManagerImpl_QueueHavokPathRequest

// @f4 0x1424a7ec0
namespace ns_PathManagerImpl_CompleteAllBackgroundPaths {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);

struct Cls {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    void* m_o60;
    void* m_o68;
    uint32_t m_o70;
    uint8_t m_o74;
    uint8_t m_o75;
    uint16_t m_o76;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint32_t m_o98;
    uint32_t m_o9c;
    uint64_t m_oa0;
    uint64_t m_oa8;
    BSSpinLock m_ob0;
};

void PathManagerServer_WaitForCompletion(Cls*, uint8_t);
void PathManagerImpl_ProcessTaskletMessages(Cls*);

struct LockGuard {
    BSSpinLock* target;
    LockGuard(BSSpinLock* lock) : target(lock) {
        target->Lock(0);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
};

void PathManagerImpl_CompleteAllBackgroundPaths(Cls* pThis) {
    LockGuard guard(&pThis->m_ob0);
    if (pThis->m_o98 == 0) {
        pThis->m_o74 = 0;
        SetEvent(pThis->m_o60);
        PathManagerServer_WaitForCompletion(pThis, 1);
        PathManagerImpl_ProcessTaskletMessages(pThis);
        if (pThis->m_o74 == 0) {
            ResetEvent(pThis->m_o68);
            pThis->m_o74 = 1;
        }
    }
}
}   // namespace ns_PathManagerImpl_CompleteAllBackgroundPaths

// @f4 0x1424a8050
namespace ns_PathManagerImpl_SetRequestPathBuilder {
// PathManagerImpl::SetRequestPathBuilder (0x1424a8050): hands a path builder to the task data of a pathing request.

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove_BGSGameScriptQuestCallbackMgr_3(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class IPathBuilder
{
public:
    virtual ~IPathBuilder();
};

class BSPathingRequest;

class PathingTaskData
{
public:
    ~PathingTaskData();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetPathBuilder(IPathBuilder* apPathBuilder)
    {
        delete pPathBuilder;
        pPathBuilder = apPathBuilder;
    }

    volatile long iRefCount;        // 00
    char cPad04[0x14];
    IPathBuilder* pPathBuilder;     // 18
};

class PathManagerImpl
{
public:
    void SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest, IPathBuilder* apPathBuilder);

    char cPad0000[0x5b00];
    BSReadWriteLock RequestDataMapLock;                                                         // 5b00
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData> > RequestToTaskletDataMap;  // 5b08
};

// src: PC_PDB_2019 0x1424a8050
void PathManagerImpl::SetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& aspRequest, IPathBuilder* apPathBuilder)
{
    BSAutoReadLock kLock(&RequestDataMapLock);
    BSTSmartPointer<PathingTaskData> spData;
    BSPathingRequest* pRequest = aspRequest.pPtr;
    if (RequestToTaskletDataMap.GetValue(pRequest, spData))
        spData->SetPathBuilder(apPathBuilder);
}
}   // namespace ns_PathManagerImpl_SetRequestPathBuilder

// @f4 0x1424a8170
namespace ns_PathManagerImpl_GetRequestPathBuilder {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class IPathBuilder;
class BSPathingRequest;

class PathingTaskData {
public:
    ~PathingTaskData();

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
    unsigned char taskState[0x14];
    IPathBuilder* pathBuilder;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    IPathBuilder* GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& request);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a8170
IPathBuilder* PathManagerImpl::GetRequestPathBuilder(const BSTSmartPointer<BSPathingRequest>& request)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
    IPathBuilder* builder = 0;
    BSTSmartPointer<PathingTaskData> task;
    if (activeTasks.GetAt(request.get(), task))
        builder = task->pathBuilder;
    return builder;
}
}   // namespace ns_PathManagerImpl_GetRequestPathBuilder

// @f4 0x1424a8280
namespace ns_PathManagerImpl_ProcessTaskletMessages {
class BSPathingRequest;

// The reference-count policy of an intrusive smart pointer: the count lives in the object's first word.
// src: reasoned
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(T* pObject) { _InterlockedIncrement(reinterpret_cast<long*>(pObject)); }
    static void Release(T* pObject) throw();   // 0x1424abb20
};

// src: reasoned
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (aRhs.pPtr) RefCountPolicy<T>::AddRef(aRhs.pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// The reference count every intrusively counted object starts with.  src: reasoned
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;   // 0x00
};

// One background pathing job.  src: reasoned
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x08
};

// A completion message left by the pathing threads.  src: reasoned
class PathManagerMessage
{
public:
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;   // 0x00
    unsigned int msgType;                                                           // 0x08
};

// src: reasoned
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase() throw();            // 0x141b13830
    void* pScrapHeap;                                  // 0x00
};

// src: reasoned
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiBytes) const throw();   // 0x141b138a0
};

// A container of N-slot pages, each page kept until the container dies.
// src: reasoned (member names Reserve, Add, begin and Iterator from the game's symbols)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : private Allocator
{
public:
    struct Page
    {
        // The slots stay raw until Add constructs them.
        Page() : pNext(nullptr) {}

        unsigned char Buffer[sizeof(T) * N];   // 0x000
        Page* pNext;     // 0x100
    };

    // Walks the slots of the live pages.  src: reasoned
    class Iterator
    {
    public:
        Iterator(Page* apProxy, T* apFirst) : pFirst(apProxy ? apFirst : nullptr), pProxy(apProxy) {}

        bool operator!=(const Iterator& aRhs) const { return pFirst != aRhs.pFirst; }
        T& operator*() const { return *pFirst; }

        void operator++()
        {
            ++pFirst;
            if (pFirst >= reinterpret_cast<T*>(pProxy->Buffer) + N)
            {
                pProxy = pProxy->pNext;
                if (pProxy)
                    pFirst = reinterpret_cast<T*>(pProxy->Buffer);
            }
        }

        explicit Iterator(T* apFirst) : pFirst(apFirst), pProxy(nullptr) {}

        T* pFirst;
        Page* pProxy;
    };

    BSTObjectArena()
        : pHead(nullptr), ppNext(&pHead), pTail(nullptr), pFree(nullptr), pEnd(nullptr), pBegin(nullptr), uiSize(0) {}

    ~BSTObjectArena() throw();   // 0x1424a9ac0

    Iterator begin()
    {
        return pBegin == pEnd ? end() : Iterator(pHead, pBegin);
    }

    // One slot past the last element; when the tail page is already full, the first slot of the next page.
    Iterator end()
    {
        T* pSlot = pEnd;
        if (pTail && pSlot >= reinterpret_cast<T*>(pTail->Buffer) + N)
        {
            Page* pNextPage = pTail->pNext;
            if (pNextPage)
                pSlot = reinterpret_cast<T*>(pNextPage->Buffer);
        }

        return Iterator(pSlot);
    }

    // Returns the next raw slot, opening a page when the tail page is full.
    void* Reserve()
    {
        if (!pTail || pEnd == reinterpret_cast<T*>(pTail->Buffer) + N)
        {
            void* pMemory = pFree;
            if (pFree)
                pFree = pFree->pNext;
            else
                pMemory = Allocate(sizeof(Page));

            Page* pPage = new (pMemory) Page;
            if (pPage)
            {
                *ppNext = pPage;
                ppNext = &pPage->pNext;
                pTail = pPage;
            }
            else
            {
                pTail = nullptr;
            }

            if (!pBegin)
                pBegin = reinterpret_cast<T*>(pTail->Buffer);
            pEnd = reinterpret_cast<T*>(pTail->Buffer);
        }

        ++uiSize;
        return pEnd++;
    }

    template <class A>
    unsigned int Add(const A& aArg)
    {
        new (Reserve()) T(aArg);
        return uiSize;
    }

    Page* pHead;      // 0x08
    Page** ppNext;    // 0x10
    Page* pTail;      // 0x18
    Page* pFree;      // 0x20
    T* pEnd;          // 0x28
    T* pBegin;        // 0x30
    unsigned int uiSize;   // 0x38

};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite

// src: reasoned
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { BSReadWriteLock_LockForWrite(&aLock); }
    static void Unlock(T& aLock) { BSReadWriteLock_UnlockWrite(&aLock); }
};

// src: PC_PDB_2019 callee name
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiResult, unsigned __int64 aulData, unsigned int auiSeed);   // 0x141b10830
}

// One scatter-table node: the key, its task data and the next node of the bucket chain.  src: reasoned
class PathTaskDataEntry
{
public:
    BSPathingRequest* pKey;                                                     // 0x00
    BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount> spTaskData;   // 0x08
    PathTaskDataEntry* pNext;                                                   // 0x10
};

// Request -> task data, keyed by the request's address.  src: reasoned
class PathTaskDataMap
{
public:
    unsigned char pad_0000[0x0C];   // 0x00  not modelled here
    unsigned int uiSize;            // 0x0C  bucket count
    unsigned int uiFree;            // 0x10  slots in use
    unsigned int uiLastFree;        // 0x14
    PathTaskDataEntry* pTerminator; // 0x18  chain end marker
    unsigned char pad_0020[8];      // 0x20
    PathTaskDataEntry* pTable;      // 0x28
};

// src: reasoned
class PathManagerServer
{
public:
    unsigned char pad_0000[0x78];
};

// src: PC_PDB_2019 layout
class __declspec(align(128)) PathManagerImpl
{
public:
    void ProcessTaskletMessages();

    PathManagerServer Server;                                                            // 0x0000
    BSSpinLock TaskletsCompleteQueueLock;                                                // 0x0078
    BSTArray<PathManagerMessage, BSTArrayHeapAllocator> TaskletsCompleteQueue;            // 0x0080
    unsigned int eState;                                                                 // 0x0098
    unsigned int iPauseRetryCount;                                                       // 0x009C
    BSSpinLock TaskCountLock;                                                            // 0x00A0
    unsigned int iCurrentTaskCount;                                                      // 0x00A8
    bool bCancelPaths;                                                                   // 0x00AC
    unsigned char pad_00ad[3];                                                           // 0x00AD
    BSSpinLock UpdateSpinLock;                                                           // 0x00B0
    unsigned int uiRequestPauseCount;                                                    // 0x00B8
    unsigned char pad_00bc[0x44];                                                        // 0x00BC
    unsigned char PathsToDraw[0x2D00];                                                   // 0x0100
    unsigned char PathsToRemove[0x2D00];                                                 // 0x2E00
    BSReadWriteLock RequestDataMapLock;                                                   // 0x5B00
    PathTaskDataMap RequestToTaskletDataMap;                                              // 0x5B08
};

// Drains the queue the pathing threads fill and drops the map entries of the finished jobs.
// src: PC_PDB_2019 0x1424a8280
void PathManagerImpl::ProcessTaskletMessages()
{
    BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> removesA;

    {
        BSAutoLock<BSSpinLock> queueLock(this->TaskletsCompleteQueueLock);

        for (unsigned int i = 0; i < this->TaskletsCompleteQueue.size; ++i)
        {
            PathManagerMessage* pMessage = &((PathManagerMessage*)this->TaskletsCompleteQueue.data)[i];
            if (pMessage->msgType <= 1 && pMessage->spTaskData.pPtr)
                removesA.Add(pMessage->spTaskData);
        }

        if (this->TaskletsCompleteQueue.data)
        {
            PathManagerMessage* pMessages = (PathManagerMessage*)this->TaskletsCompleteQueue.data;
            unsigned int uiCount = this->TaskletsCompleteQueue.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pMessages[i].spTaskData.pPtr);

            this->TaskletsCompleteQueue.size = 0;
        }
    }

    if (removesA.uiSize)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> mapLock(this->RequestDataMapLock);

        typedef BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> RemoveArena;
        RemoveArena::Iterator itEnd = removesA.end();
        for (RemoveArena::Iterator it = removesA.begin(); it != itEnd; ++it)
        {
            PathingTaskData* pTaskData = (*it).pPtr;
            BSPathingRequest* pRequest = pTaskData->spRequest.pPtr;
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pRequest, 0);

            // Drop the finished request's task data: walk its bucket chain and unlink the node, or pull the
            // next node of the chain into the hole.
            PathTaskDataEntry* pTable = this->RequestToTaskletDataMap.pTable;
            if (pTable)
            {
                PathTaskDataEntry* pEntry = &pTable[uiHash & (this->RequestToTaskletDataMap.uiSize - 1)];
                if (pEntry->pNext)
                {
                    PathTaskDataEntry* pPrev = nullptr;
                    do
                    {
                        if (pEntry->pKey == pRequest)
                        {
                            PathTaskDataEntry* pNext = pEntry->pNext;
                            if (pNext == this->RequestToTaskletDataMap.pTerminator)
                            {
                                if (pPrev)
                                    pPrev->pNext = this->RequestToTaskletDataMap.pTerminator;
                                PathingTaskData* pOldData = pEntry->spTaskData.pPtr;
                                pEntry->pNext = nullptr;
                                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pOldData);
                            }
                            else
                            {
                                PathingTaskData* pOldData = pEntry->spTaskData.pPtr;
                                pEntry->pNext = nullptr;
                                BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release(pOldData);
                                memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pEntry));
                                pNext->pNext = nullptr;
                            }

                            ++this->RequestToTaskletDataMap.uiFree;
                            break;
                        }

                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    } while (pEntry != this->RequestToTaskletDataMap.pTerminator);
                }
            }
        }
    }
}
}   // namespace ns_PathManagerImpl_ProcessTaskletMessages

// @f4 0x1424a9ac0
namespace ns_BSTObjectArena_dtor_BSPathManager {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
// Its base: holds the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The data of one pathing task.  src: PC_PDB_2019 (class name)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    // PathingTaskData::~PathingTaskData  // src: PC_PDB_2019 0x1424a53b0
    ~PathingTaskData();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x1424a9ac0
template <>
BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_BSPathManager

// @f4 0x1424aa0b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ClearDataMapFunctor_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T>
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        RefManager::Release(pPtr);
    }

    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();

    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

class BSActorPathingMessage
{
public:
    BSActorPathingMessage(unsigned int messageType, const BSTSmartPointer<BSPathingRequest>& pathRequest,
                          const BSTSmartPointer<BSPathingSolution>& pathSolution)
        : type(messageType), request(pathRequest), solution(pathSolution) {}

    // Field names are inferred from their use.
    unsigned int type;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char localBuffer[N];  // Inline element storage.
    };
    void* GetData() { return (capacity & 0x80000000u) ? localBuffer : heapBuffer; }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, this->capacity & 0x7fffffffu, sizeof(T));
        if (index != uint32_t(-1))
            new (static_cast<T*>(this->GetData()) + index) T(item);
        return index;
    }
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    bool Push(const BSActorPathingMessage& message)
    {
        BSAutoLock<BSSpinLock> lock(queueLock);
        messages.Add(message);
        return true;
    }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<sizeof(BSActorPathingMessage)> > messages;
    BSSpinLock queueLock;
};

class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    // Member names are guessed from their use and the destructor.
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<void*> rayCastRequests;  // guessed name
    BSTArray<void*> rayCastResults;   // guessed name
    BSTSmartPointer<BSActorPathingMessageQueue> queue;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 1 };
}

namespace
{
    class ClearDataMapFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BSPathingRequest*, const BSTSmartPointer<PathingTaskData>& aspTaskData);
    };

    // src: PC_PDB_2019 0x1424aa0b0
    BSContainer::ForEachResult ClearDataMapFunctor::operator()(BSPathingRequest*, const BSTSmartPointer<PathingTaskData>& aspTaskData)
    {
        BSActorPathingMessage message(1, aspTaskData->request, aspTaskData->solution);
        aspTaskData->queue->Push(message);
        return BSContainer::kContinue;
    }
}
}   // namespace ns_ClearDataMapFunctor_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142b38d80
namespace ns_init_bBackgroundPathing {
// src: PC_PDB_2019 0x142b38d80: bBackgroundPathing. One definition, two functions: its dynamic initializer 0x142b38d80 and its atexit
// destructor 0x142c020a0.
SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
}   // namespace ns_init_bBackgroundPathing

// @f4 0x142b38de0
namespace ns_init_bDisableUnloadedPathsSC {
// src: PC_PDB_2019 0x142b38de0: bDisableUnloadedPathsSC. One definition, two functions: its dynamic initializer 0x142b38de0 and its atexit
// destructor 0x142c020e0.
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
}   // namespace ns_init_bDisableUnloadedPathsSC

// @f4 0x142b38f10
namespace ns_init_iMaxQueuedPathingRequests {
// src: PC_PDB_2019 0x142b38f10: iMaxQueuedPathingRequests. One definition, two functions: its dynamic initializer 0x142b38f10 and its atexit
// destructor 0x142c02160.
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
}   // namespace ns_init_iMaxQueuedPathingRequests

// @f4 0x142c020a0
namespace ns_atexit_bBackgroundPathing {
// src: PC_PDB_2019 0x142b38d80: bBackgroundPathing. One definition, two functions: its dynamic initializer 0x142b38d80 and its atexit
// destructor 0x142c020a0.
SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
}   // namespace ns_atexit_bBackgroundPathing

// @f4 0x142c020e0
namespace ns_atexit_bDisableUnloadedPathsSC {
// src: PC_PDB_2019 0x142b38de0: bDisableUnloadedPathsSC. One definition, two functions: its dynamic initializer 0x142b38de0 and its atexit
// destructor 0x142c020e0.
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
}   // namespace ns_atexit_bDisableUnloadedPathsSC

// @f4 0x142c02120
namespace ns_atexit_fPathManagerDebugInfoWindowSC {
// src: PC_PDB_2019 0x142b38e60: fPathManagerDebugInfoWindowSC. One definition, two functions: its dynamic initializer 0x142b38e60 and its atexit
// destructor 0x142c02120.
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);
}   // namespace ns_atexit_fPathManagerDebugInfoWindowSC

// @f4 0x142c02160
namespace ns_atexit_iMaxQueuedPathingRequests {
// src: PC_PDB_2019 0x142b38f10: iMaxQueuedPathingRequests. One definition, two functions: its dynamic initializer 0x142b38f10 and its atexit
// destructor 0x142c02160.
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
}   // namespace ns_atexit_iMaxQueuedPathingRequests
