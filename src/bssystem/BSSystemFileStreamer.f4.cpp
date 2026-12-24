// Functions of bssystem/BSSystemFileStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b4a560
namespace ns_BSSystemFileStreamer_Streamer_dtor {
extern "C" {
__declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
__declspec(dllimport) int __stdcall CloseHandle(void*);
}

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_BSSystemFileStreamer(void*);

class __declspec(novtable) BSThread {
public:
    virtual ~BSThread();
    virtual void threadEntry();
    unsigned char reserved[88];
};

struct BSCriticalSection {
    unsigned char reserved[40];
};

struct BSEventFlag {
    void* handle;
};

struct RegisteredPathsType {
    void* reserved;
    unsigned char scatterTable[40];
    ~RegisteredPathsType() { BSTScatterTableBase_dtor_BSSystemFileStreamer(&scatterTable); }
};

struct FileVersionArrayType {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~FileVersionArrayType() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

namespace BSSystemFileStreamer {

// src: PC_PDB_2019 0x141b4a560
class Streamer {
public:
    virtual ~Streamer();
    void Enable(bool enable);

    class StreamerThread : public BSThread {
    public:
        virtual ~StreamerThread() {}
        void threadEntry() {}
    };

private:
    RegisteredPathsType RegisteredPaths;
    FileVersionArrayType FileVersionA;
    unsigned char FileVersionProtect[8];
    StreamerThread Control;
    StreamerThread PhysicalRead;
    BSEventFlag ControlHasWork;
    BSEventFlag PhysicalHasWork;
    BSEventFlag ControlEndPhase;
    BSCriticalSection RegisterProtect;
    BSCriticalSection EnableProtect;
    BSCriticalSection SignalWaitLock;
    unsigned char trailing[632 - 424];
};

Streamer::~Streamer()
{
    Enable(false);
    DeleteCriticalSection(&SignalWaitLock);
    DeleteCriticalSection(&EnableProtect);
    DeleteCriticalSection(&RegisterProtect);
    CloseHandle(ControlEndPhase.handle);
    CloseHandle(PhysicalHasWork.handle);
    CloseHandle(ControlHasWork.handle);
}

} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_dtor

// @f4 0x141b4af70
namespace ns_BSSystemFileStreamer_Streamer_Enable {
extern "C" {
struct BSCriticalSection {
  char section[40];
};
__declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) void *__stdcall VirtualAlloc(void *, size_t, unsigned long,
                                                  unsigned long);
__declspec(dllimport) int __stdcall VirtualFree(void *, size_t, unsigned long);
}

class MemoryManager {
public:
  void *Allocate(size_t size, unsigned alignment, bool alignmentRequired);
  void Deallocate(void *memory, bool alignmentRequired);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
__forceinline MemoryManager &heap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer;
}

__forceinline void Free(void *memory) { heap().Deallocate(memory, false); }

struct BSFixedString {
  ~BSFixedString();
  const char *data;
};
struct LockedHandle {
  char state[0x58];
  volatile bool bRunning;
  char pad[7];
  void BSThread_Initialize(unsigned stackSize, const char *name);
  void BSThread_SetThreadPriority(int priority);
};
void LockedHandle_Close(LockedHandle *);

template <class T> struct BSTAtomicValue {
  volatile T value;
};
struct BSEventFlag {
  void *handle;
};
struct ScatterEntry {
  BSFixedString key;
  unsigned value;
  ScatterEntry *next;
};
extern void BSTScatterTableKernel_NoOpFunctor_BSSystemFileStreamer(ScatterEntry *, unsigned *);
struct EntryCursor {
  ScatterEntry *entry;
  EntryCursor(ScatterEntry *e) : entry(e) {}
  ScatterEntry *operator->() const { return entry; }
  void operator++() { ++entry; }
};
struct PathMap {
  char pad[12];
  unsigned capacity;
  void *freeEntry;
  char pad2[16];
  ScatterEntry *entries;
  __forceinline void Clear() {
    if (entries) {
      EntryCursor e(entries);
      for (unsigned n = capacity; n--; ++e) {
        if (e->next) {
          BSTScatterTableKernel_NoOpFunctor_BSSystemFileStreamer(e.entry, &e->value);
          e->next = 0;
          e->key.~BSFixedString();
        }
      }
      Free(entries);
      entries = 0;
    }
    capacity = 0;
    freeEntry = 0;
  }
};
struct PathArray {
  char pad[24];
};
struct BSReadWriteLock {
  char pad[8];
};

namespace BSSystemFileStreamer {
struct ControlRequest;
struct Entry {
  void *a, *b, *c, *d, *e, *f, *g;
  uint64_t h;
  void *i;
  int j;
  int k;
  void *l;
  int m;
  Entry()
      : a(0), b(0), c(0), d(0), e(0), f(0), g(0), h(~0ULL), i(0), j(-1), k(0),
        l(0), m(0) {}
  ~Entry() {}
  static void *operator new[](size_t n) { return heap().Allocate(n, 0, false); }
  static void operator delete[](void *p) { Free(p); }
};
extern void BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer(struct ControlQueue *);
extern void BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer_2(struct PhysicalQueue *);
struct ControlQueue {
  char data[0x170400];
  ControlQueue() { BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer(this); }
  static void *operator new(size_t n) { return heap().Allocate(n, 0x80, true); }
  static void operator delete(void *p) {
    if (p)
      heap().Deallocate(p, true);
  }
};
struct PhysicalQueue {
  char data[0x400];
  PhysicalQueue() { BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer_2(this); }
  static void *operator new(size_t n) { return heap().Allocate(n, 0x80, true); }
  static void operator delete(void *p) {
    if (p)
      heap().Deallocate(p, true);
  }
};
struct CompletedQueue {
  char slots[0x10000];
  __declspec(align(128)) unsigned head;
  __declspec(align(128)) unsigned tail;
  CompletedQueue() {
    memset(slots, 0, sizeof(slots));
    head = 0;
    tail = 0;
  }
  static void *operator new(size_t n) { return heap().Allocate(n, 0x80, true); }
  static void operator delete(void *p) {
    if (p)
      heap().Deallocate(p, true);
  }
};
} // namespace BSSystemFileStreamer

extern char AllocNameC_BSSystemFileStreamer;
extern void BSFixedString_QString(char *);

struct EnableLock {
  BSCriticalSection *section;
  EnableLock(BSCriticalSection *s) : section(s) { EnterCriticalSection(s); }
  ~EnableLock() {
    if (section)
      LeaveCriticalSection(section);
  }
};

namespace BSSystemFileStreamer {
struct Streamer {
  char pad0[8];
  PathMap RegisteredPaths;
  PathArray FileVersionA;
  BSReadWriteLock FileVersionProtect;
  LockedHandle Control;
  LockedHandle PhysicalRead;
  BSEventFlag ControlHasWork;
  BSEventFlag PhysicalHasWork;
  BSEventFlag ControlEndPhase;
  BSCriticalSection RegisterProtect;
  BSCriticalSection EnableProtect;
  BSCriticalSection SignalWaitLock;
  uint64_t ServicedFromCache;
  uint64_t Misses;
  BSTAtomicValue<uint64_t> PinHits;
  BSTAtomicValue<uint64_t> PinMisses;
  volatile uint64_t uiUncacheRequestID;
  volatile uint64_t uiUncachedHandledID;
  ControlQueue *pControlRequestQueue;
  PhysicalQueue *pPhysicalRequestQueue;
  CompletedQueue *pCompletedPhysicalQueue;
  Entry *Entries;
  Entry **CacheTable;
  Entry *pAlloc;
  Entry *pAllocEnd;
  Entry *pTombstone;
  Entry **ppTombstoneSlot;
  Entry *pOldestEntry;
  Entry *pOldestHot;
  void *pPageMemAddr;
  char *pPageMemAlloc;
  char *pPageMemEnd;
  ControlRequest *pActiveControl;
  ControlRequest *pPrioTree;
  ControlRequest *pLowestPrio;
  ControlRequest *pFileTree;
  unsigned uiCurrentID;
  unsigned ThreadEventTls;
  unsigned HotEntryCount;
  volatile bool bRun;
  volatile bool bEnabled;
  volatile bool bSignaledForWait;

  void Enable(bool abEnable);
};

// src: PC_PDB_2019 0x141b4af70
void Streamer::Enable(bool abEnable) {
  EnableLock lock(&EnableProtect);
  if (abEnable == bEnabled)
    return;
  if (abEnable) {
    BSFixedString_QString(&AllocNameC_BSSystemFileStreamer);
    pPageMemAddr = VirtualAlloc(0, 0x20000000, 0x2000, 4);
    if (!pPageMemAddr)
      return;
    pPageMemAlloc = (char *)pPageMemAddr;
    pPageMemEnd = (char *)pPageMemAddr + 0x20000000;
    Entry *entries = new Entry[0x2000];
    Entries = entries;
    pAlloc = entries;
    pOldestEntry = 0;
    pOldestHot = 0;
    HotEntryCount = 0;
    pAllocEnd = entries + 0x2000;
    pTombstone = pAllocEnd;
    CacheTable = (Entry **)heap().Allocate(0x20000, 0, false);
    memset(CacheTable, 0, 0x20000);
    pControlRequestQueue = new ControlQueue;
    pPhysicalRequestQueue = new PhysicalQueue;
    pCompletedPhysicalQueue = new CompletedQueue;
    ServicedFromCache = 0;
    Misses = 0;
    uiUncacheRequestID = 0;
    uiUncachedHandledID = 0;
    PinHits.value = 0;
    PinMisses.value = 0;
    bRun = true;
    Control.BSThread_Initialize(0x4000, "FileStreamerControl");
    PhysicalRead.BSThread_Initialize(0x4000, "FileStreamerPhysicalRead");
    PhysicalRead.BSThread_SetThreadPriority(2);
    bEnabled = abEnable;
  } else {
    unsigned spins = 0;
    bRun = false;
    SetEvent(ControlHasWork.handle);
    SetEvent(PhysicalHasWork.handle);
    while (Control.bRunning || PhysicalRead.bRunning) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    LockedHandle_Close(&Control);
    LockedHandle_Close(&PhysicalRead);
    delete pControlRequestQueue;
    delete pPhysicalRequestQueue;
    delete pCompletedPhysicalQueue;
    pTombstone = 0;
    pAllocEnd = 0;
    pAlloc = 0;
    pOldestEntry = 0;
    pOldestHot = 0;
    HotEntryCount = 0;
    delete[] Entries;
    Entries = 0;
    Free(CacheTable);
    CacheTable = 0;
    VirtualFree(pPageMemAddr, 0, 0x8000);
    pPageMemAddr = 0;
    pPageMemEnd = 0;
    pPageMemAlloc = 0;
    pActiveControl = 0;
    pFileTree = 0;
    pLowestPrio = 0;
    pPrioTree = 0;
    RegisteredPaths.Clear();
    bEnabled = false;
  }
}
} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_Enable
