// Functions of bssystem/BSSystemFileStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <windows.h>
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x141b4a560  bssystem/BSSystemFileStreamer.cpp:686
namespace ns_BSSystemFileStreamer_Streamer_dtor {
extern "C" {
__declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
__declspec(dllimport) int __stdcall CloseHandle(void*);
}

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_BSFixedString_uint(void*);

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
    void* hEvent;
};

struct RegisteredPathsType {
    void* reserved;
    unsigned char scatterTable[40];
    ~RegisteredPathsType() { BSTScatterTableBase_dtor_BSFixedString_uint(&scatterTable); }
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
    CloseHandle(ControlEndPhase.hEvent);
    CloseHandle(PhysicalHasWork.hEvent);
    CloseHandle(ControlHasWork.hEvent);
}

} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_dtor

// @f4 0x141b4af70  bssystem/BSSystemFileStreamer.cpp:699
namespace ns_BSSystemFileStreamer_Streamer_Enable {
extern "C" {
struct BSCriticalSection {
  char CriticalSection[40];
};
__declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) void *__stdcall VirtualAlloc(void *, size_t, unsigned long,
                                                  unsigned long);
__declspec(dllimport) int __stdcall VirtualFree(void *, size_t, unsigned long);
}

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
  void *hEvent;
};
struct ScatterEntry {
  BSFixedString key;
  unsigned value;
  ScatterEntry *next;
};
extern void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint(ScatterEntry *, unsigned *);
struct EntryCursor {
  ScatterEntry *entry;
  EntryCursor(ScatterEntry *e) : entry(e) {}
  ScatterEntry *operator->() const { return entry; }
  void operator++() { ++entry; }
};
struct BSTHashMap_BSFixedString_unsigned_int_BSTDefaultScatterTable {
  char pad[12];
  unsigned uiSize;
  void *freeEntry;
  char pad2[16];
  ScatterEntry *pTable;
  __forceinline void Clear() {
    if (pTable) {
      EntryCursor e(pTable);
      for (unsigned n = uiSize; n--; ++e) {
        if (e->next) {
          BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint(e.entry, &e->value);
          e->next = 0;
          e->key.~BSFixedString();
        }
      }
      Free(pTable);
      pTable = 0;
    }
    uiSize = 0;
    freeEntry = 0;
  }
};
struct PathArray {
  char pad[24];
};

namespace BSSystemFileStreamer {
struct ControlRequest;
struct Entry {
  void *pLeft, *pRight, *uiPageNo, *uiTotalBytes, *ppTableSlot, *pBuffer, *pWaiting;
  uint64_t uiFileVersion;
  void *pReloadRight;
  int uiID;
  int uiBusy;
  void *l;
  int IsHot;
  Entry()
      : pLeft(0), pRight(0), uiPageNo(0), uiTotalBytes(0), ppTableSlot(0), pBuffer(0), pWaiting(0), uiFileVersion(~0ULL), pReloadRight(0), uiID(-1), uiBusy(0),
        l(0), IsHot(0) {}
  ~Entry() {}
  static void *operator new[](size_t n) { return heap().Allocate(n, 0, false); }
  static void operator delete[](void *p) { Free(p); }
};
extern void BSTLocklessQueue_ObjQueueBase_ctor_ControlRequest(struct ControlQueue *);
extern void BSTLocklessQueue_ObjQueueBase_ctor_PtrSingleProdCons(struct PhysicalQueue *);
struct ControlQueue {
  char data[0x170400];
  ControlQueue() { BSTLocklessQueue_ObjQueueBase_ctor_ControlRequest(this); }
  static void *operator new(size_t n) { return heap().Allocate(n, 0x80, true); }
  static void operator delete(void *p) {
    if (p)
      heap().Deallocate(p, true);
  }
};
struct PhysicalQueue {
  char data[0x400];
  PhysicalQueue() { BSTLocklessQueue_ObjQueueBase_ctor_PtrSingleProdCons(this); }
  static void *operator new(size_t n) { return heap().Allocate(n, 0x80, true); }
  static void operator delete(void *p) {
    if (p)
      heap().Deallocate(p, true);
  }
};
struct CompletedQueue {
  char QueueA[0x10000];
  __declspec(align(128)) unsigned uiQueueStart;
  __declspec(align(128)) unsigned uiQueueEnd;
  CompletedQueue() {
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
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
  BSTHashMap_BSFixedString_unsigned_int_BSTDefaultScatterTable RegisteredPaths;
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
    SetEvent(ControlHasWork.hEvent);
    SetEvent(PhysicalHasWork.hEvent);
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

// @f4 0x141b4c6b0  bssystem/BSSystemFileStreamer.cpp:844
namespace ns_BSSystemFileStreamer_Streamer_RegisterPath {
// src: PC_PDB_2019 0x141b4c6b0

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};


// Holds a write lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BSCriticalSection {
public:
    CRITICAL_SECTION kSection;
};

// Holds a BSCriticalSection for the lifetime of the scope.
class BSAutoCriticalSection {
public:
    explicit BSAutoCriticalSection(BSCriticalSection* apSection) : pSection(apSection) {
        EnterCriticalSection(&pSection->kSection);
    }
    ~BSAutoCriticalSection() {
        if (pSection) {
            LeaveCriticalSection(&pSection->kSection);
        }
    }

private:
    BSCriticalSection* pSection;
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};



template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MIN_SIZE>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    template <class T>
    bool SetAtIfNotPresentImpl(const BSFixedString& arKey, const T& arValue, T& arFoundValue);

public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

typedef BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    PathTableTraits;

// The hash map of registered paths; its scatter table follows an 8-byte header.
class PathHashMap : public BSTScatterTableBase<PathTableTraits> {
public:
    bool SetAtIfNotPresent(const BSFixedString& arKey, unsigned int& arValue) {
        return SetAtIfNotPresentImpl(arKey, arValue, arValue);
    }
};

class BSTArrayUInt64 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void PushBack(const uint64_t& arValue) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(uint64_t));
        if (uiIndex != 0xFFFFFFFF) {
            new (&static_cast<uint64_t*>(data)[uiIndex]) uint64_t(arValue);
        }
    }
};

namespace BSSystemFileStreamer {
struct ID {
    unsigned int uiID;
};

class Streamer {
public:
    void RegisterPath(ID& arID, const BSFixedString& arPath);

    void* pUnknown00;
    void* pUnknown08;          // 0x08 RegisteredPaths header
    PathHashMap RegisteredPaths;   // 0x10 scatter table
    BSTArrayUInt64 FileVersionA;  // 0x38
    BSReadWriteLock FileVersionProtect;  // 0x50
    void* pUnknown58;
    void* Control_CriticalSection_CriticalSection_DebugInfo;
    void* pUnknown68;
    void* Control_CriticalSection_CriticalSection_OwningThread;
    void* Control_CriticalSection_CriticalSection_LockSemaphore;
    void* Control_CriticalSection_CriticalSection_SpinCount;
    void* Control_m_ThreadHandle;
    void* Control_m_ParentHandle;
    void* pUnknown98;
    void* pUnknownA0;
    void* Control_pThis;
    void* pUnknownB0;
    void* pUnknownB8;
    void* PhysicalRead_CriticalSection_CriticalSection_DebugInfo;
    void* pUnknownC8;
    void* PhysicalRead_CriticalSection_CriticalSection_OwningThread;
    void* PhysicalRead_CriticalSection_CriticalSection_LockSemaphore;
    void* PhysicalRead_CriticalSection_CriticalSection_SpinCount;
    void* PhysicalRead_m_ThreadHandle;
    void* PhysicalRead_m_ParentHandle;
    void* pUnknownF8;
    void* pUnknown100;
    void* PhysicalRead_pThis;
    void* pUnknown110;
    void* ControlHasWork;
    void* PhysicalHasWork;
    void* ControlEndPhase;
    BSCriticalSection RegisterProtect;  // 0x130
    void* EnableProtect_CriticalSection_DebugInfo;
    void* pUnknown160;
    void* EnableProtect_CriticalSection_OwningThread;
    void* EnableProtect_CriticalSection_LockSemaphore;
    void* EnableProtect_CriticalSection_SpinCount;
    void* SignalWaitLock_CriticalSection_DebugInfo;
    void* pUnknown188;
    void* SignalWaitLock_CriticalSection_OwningThread;
    void* SignalWaitLock_CriticalSection_LockSemaphore;
    void* SignalWaitLock_CriticalSection_SpinCount;
    void* ServicedFromCache;
    void* Misses;
    void* PinHits;
    void* PinMisses;
    void* uiUncacheRequestID;
    void* uiUncachedHandledID;
    void* pControlRequestQueue;
    void* pPhysicalRequestQueue;
    void* pCompletedPhysicalQueue;
    void* Entries;
    void* CacheTable;
    void* pAlloc;
    void* pAllocEnd;
    void* pTombstone;
    void* ppTombstoneSlot;
    void* pOldestEntry;
    void* pOldestHot;
    void* pPageMemAddr;
    void* pPageMemAlloc;
    void* pPageMemEnd;
    void* pActiveControl;
    void* pPrioTree;
    void* pLowestPrio;
    void* pFileTree;
    unsigned int uiCurrentID;  // 0x268
    unsigned int ThreadEventTls;
    unsigned int HotEntryCount;
    volatile bool bRun;  // 0x274
    volatile bool bEnabled;  // 0x275
    volatile bool bSignaledForWait;
};
}  // namespace BSSystemFileStreamer

static_assert(sizeof(BSSystemFileStreamer::Streamer) == 0x278, "Streamer size");

// Gives arPath the next file ID (up to 0x8000) and a fresh version slot, unless it is already registered.
void BSSystemFileStreamer::Streamer::RegisterPath(ID& arID, const BSFixedString& arPath) {
    if (bEnabled) {
        BSAutoCriticalSection kLock(&RegisterProtect);
        const unsigned int uiID = uiCurrentID;
        if (uiID < 0x8000) {
            arID.uiID = uiID;
            if (RegisteredPaths.SetAtIfNotPresent(arPath, arID.uiID)) {
                ScopedMemoryContext kContext(0xa);
                BSAutoWriteLock kWriteLock(&FileVersionProtect);
                FileVersionA.PushBack(0xFFFFFFFFFFFFFFFF);
                ++uiCurrentID;
            }
        }
    }
}
}   // namespace ns_BSSystemFileStreamer_Streamer_RegisterPath
