// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "BSNonReentrantSpinLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1414a73b0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BShkbHkxDB_QueuedHandles_AddRequest_char_bool_BSFixedString {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

// Layouts from PC_PDB_2019. The helper and adapter names below are ours.
// EntryBase and REntryCache both declare Ctrl as BSTAtomicValue<volatile unsigned>.
template <class T> struct BSTAtomicValue {
  typedef volatile long InterlockedWord;
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange(reinterpret_cast<InterlockedWord *>(&value), desired,
                                       expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<InterlockedWord *>(&value), desired);
  }
  void decrement() { _InterlockedDecrement(reinterpret_cast<InterlockedWord *>(&value)); }
  void increment() { _InterlockedIncrement(reinterpret_cast<InterlockedWord *>(&value)); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
  ID() {}
  ID(const char *name);
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve_BSResourceArchive2(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResource_ID(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) { BSResource_EntryBase_ctor_BSResource_ID(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count> struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs {
    typename D::ArgsType UserArgs;
    BSFixedString NameText;
  };
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  __declspec(align(128)) BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count, ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
};
} // namespace BSResource
class BSAnimationDBData;
namespace BShkbHkxDB {
struct DBTraits {
  struct ArgsType {
    bool *pLoadedToken;
    BSFixedString DBDataType;
    ArgsType(const BSFixedString &kind) : pLoadedToken(0), DBDataType(kind) {
      if (pLoadedToken)
        *pLoadedToken = false;
    }
  };
};
} // namespace BShkbHkxDB
namespace BSResource {
typedef EntryCacheTraits<BSAnimationDBData *,
                         EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits>>::CArgs,
                         DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
// Our name for the callback that captures the reader by reference.
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  explicit CursorInitializer(SDirectory2::Cursor *&source) : cursor(source) {}
  void operator()(E &entry) const { SDirectory2::BSResource_SDirectory2_Retrieve_BSResourceArchive2(*cursor, entry.pStream); }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_3;
ResourceEntry **BSResource_REntryCache_Search_BShkbHkxDB(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BShkbHkxDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BShkbHkxDB(Cache *);
enum ErrorCode { Success, NotFound, Busy = 6 };
using SDirectory2::Cursor;
} // namespace BSResource
using namespace BSResource;

// Q14: Keep Acquire visible so its reader capture can expire before the next request.
// @f4-second-body 0x1414a8100
ResourceEntry *BSResource_REntryCache_Acquire_BSResource_ID_lambda_4bc9d576(Cache *cache, const ID &arID,
                             const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BShkbHkxDB(cache, arID, &BSResource_REntryCache_deadbeef_3);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_3;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_BShkbHkxDB(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 && cache->TombstoneCount > cache->TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BShkbHkxDB(cache);
        cache->insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots =
          static_cast<ResourceEntry **>(BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_3)
          cache->insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      cache->insert(slots, count, result);
      BSResource_DAP_Deallocate(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}

namespace BSResource {
template <class T> struct EntryQueue {
  BSNonReentrantSpinLock Lock;
  T *pHead;
  T **ppTail;
};
} // namespace BSResource
// The queue index selects a 24-byte queue. Its payload is passed as an entry pointer.
extern void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(EntryQueue<ResourceEntry> *, ResourceEntry *);
namespace BSResource {
template <class T, unsigned Count> struct EntryBucketQueue {
  EntryQueue<T> Buckets[Count];
  volatile unsigned uiStep;
  void Push(T *e, unsigned delay) {
    delay += uiStep;
    delay &= Count - 1;
    BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&Buckets[delay], e);
  }
};
} // namespace BSResource

typedef BShkbHkxDB::DBTraits::ArgsType RequestArgs;
struct Handle;
namespace BSTLocklessQueue {
// PC_PDB_2019 puts each queue index on its own 128-byte line.
template <class T, unsigned Capacity, unsigned Mode> class PtrMultiProdCons {
  T *QueueA[Capacity];
  __declspec(align(128)) volatile unsigned uiQueueStart;
  __declspec(align(128)) volatile unsigned uiQueueFetched;
  __declspec(align(128)) volatile unsigned uiQueueEnd;
  __declspec(align(128)) volatile unsigned uiQueueAlloced;
};
template <class Queue, class T, unsigned Count, unsigned Mode> class ObjQueueBase {
  T ObjectA[Count];
  Queue Queued;
  Queue Free;
};
template <class T, unsigned Count, unsigned Mode>
class ObjMultiProdCons
    : public ObjQueueBase<PtrMultiProdCons<T, Count * 2, Mode>, T, Count, Mode> {};
} // namespace BSTLocklessQueue
namespace BSResource {
class Location;
class IEntryDB {
public:
  class PostFlushNotify {
  public:
    virtual ~PostFlushNotify();
    unsigned State;
    PostFlushNotify *pNext;
  };
  virtual ~IEntryDB();
  EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;
};
struct EntryDBBaseUtil {
  Location *pRootLocation;
  unsigned ResourcePriorityBase;
  bool bAllowDeadLoadSkipping;
};
// StreamerTraits<...,1024>::StreamRequest and Streamer<...,1024> for this database.
struct StreamRequest {
  __declspec(align(64)) unsigned __int64 KeyHigh;
  unsigned __int64 KeyLow;
  StreamRequest *pLeft, *pRight, **ppRoot;
  unsigned __int64 ParentAndBlack;
  StreamRequest **ppTableSlot;
  ResourceEntry *pEntry;
};
struct Streamer {
  StreamRequest *pTableA[2048];
  BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
  EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits>>::CArgs CArgsA[1024];
  BSNonReentrantSpinLock SchedProtect;
  StreamRequest RescheduleSearchRequest;
  BSTAtomicValue<unsigned> IDGen;
  StreamRequest *pRoot, *pLowest, *pTombstone;
  unsigned TableActive;
};
} // namespace BSResource
// AnimationDB is our name for EntryDB<BShkbHkxDB::DBTraits>.
struct EntryDBBase : EntryDBBaseUtil, BShkbHkxDB::DBTraits {
  // Q14: Inline both request stages and forward the temporary ID by reference.
  template <bool initial>
  __forceinline ErrorCode request(const char *, const RequestArgs &, Handle &, unsigned, bool);
  template <bool initial>
  __forceinline ErrorCode requestID(const char *, const RequestArgs &, Handle &, unsigned, bool,
                                    const ID &);
  Cache ECache;
  Streamer EStreamer;
  EntryBucketQueue<ResourceEntry, 32> ReleaseQueue;
};
struct AnimationDB : IEntryDB, EntryDBBase {};
static_assert(sizeof(Cache) == 0x80, "REntryCache size");
static_assert(sizeof(StreamRequest) == 0x40, "StreamRequest size");
static_assert(offsetof(Streamer, Queue) == 0x4000, "Queue offset");
static_assert(offsetof(Streamer, CArgsA) == 0x1c400, "CArgsA offset");
static_assert(offsetof(Streamer, RescheduleSearchRequest) == 0x22440, "search request offset");
static_assert(offsetof(Streamer, TableActive) == 0x224a0, "TableActive offset");
static_assert(sizeof(Streamer) == 0x22500, "Streamer size");
static_assert(sizeof(IEntryDB) == 0xd0, "IEntryDB size");
static_assert(offsetof(EntryDBBase, ECache) == 0x80, "ECache offset");
static_assert(offsetof(EntryDBBase, EStreamer) == 0x100, "EStreamer offset");
static_assert(offsetof(EntryDBBase, ReleaseQueue) == 0x22600, "ReleaseQueue offset");
static_assert(sizeof(EntryDBBase) == 0x22980, "EntryDBBase size");
static_assert(offsetof(AnimationDB, ECache) == 0x180, "EntryDBBase follows IEntryDB at 0x100");
extern AnimationDB *BSTSingletonSDMBase_pinstanceS;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *);
struct Handle {
  ResourceEntry *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(ResourceEntry *entry) {
    if (entry) {
      AnimationDB *db = BSTSingletonSDMBase_pinstanceS;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->ReleaseQueue.Push(entry, 31);
    }
  }
  ~Handle() { Release(entry); }
  void reset(ResourceEntry *value) {
    if (value != entry) {
      ResourceEntry *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  BSFixedString Name;
  unsigned NextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n)
      : handle(static_cast<Handle &&>(h)), Name(static_cast<BSFixedString &&>(n)), NextBusy(~0u) {}
};

struct HandleArray {
  // The allocator stores the local-buffer flag in the high bit of capacity.
  struct Storage {
    unsigned capacity;
    union {
      char local[48];
      HandleEntry *heap;
    } storage;
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Storage buffer;
  };
  BSTArrayBase count;
  HandleEntry *data() {
    return buffer.capacity & 0x80000000 ? reinterpret_cast<HandleEntry *>(buffer.storage.local)
                                        : buffer.storage.heap;
  }
};
// The reader owns one cursor pointer and releases it on both lookup exits.
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *);
struct Reader {
  Cursor *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(Cursor &, const ID &);
enum RequestAction { NoAction, Load };
// Both calls use the adjusted database base. The action is a four-byte output.
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const EntryDBBase *, EntryBase *, RequestAction &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(EntryDBBase *, const char *, ResourceEntry *, unsigned,
                               const RequestArgs &);
extern const char *sHkxDBNameContextPrefixS_uValue_str;
extern const char *BSResource_PrepareName(char *, unsigned, const char *, const char *);
// The array takes a moved handle and name, followed by a busy-list link.
extern unsigned BSTArray_Add_BShkbHkxDB(HandleArray *, HandleEntry &&);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

// Both cache paths return an entry. Only the search path passes the no-op callback.
extern ResourceEntry *BSResource_REntryCache_Acquire_BShkbHkxDB(Cache *, const ID &, void (&)(const ResourceEntry &));
extern ResourceEntry *BSResource_REntryCache_AcquireIfExist_BShkbHkxDB(Cache *, const ID &);
extern void BSResource_REntryCache_NoOpFunctor_BShkbHkxDB(const ResourceEntry &);
extern __declspec(thread) unsigned etMemContextS_2;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x73; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
template <bool initial>
__forceinline ErrorCode EntryDBBase::request(const char *name, const RequestArgs &args, Handle &h,
                                             unsigned priority, bool search) {
  return requestID<initial>(name, args, h, priority, search, ID(name));
}
template <bool initial>
__forceinline ErrorCode EntryDBBase::requestID(const char *name, const RequestArgs &arArgs,
                                               Handle &h, unsigned requestPriority,
                                               bool allowSearch, const ID &aID) {
  ErrorCode result = NotFound;
  ResourceEntry *e;
  if (allowSearch)
    e = BSResource_REntryCache_Acquire_BShkbHkxDB(&ECache, aID, BSResource_REntryCache_NoOpFunctor_BShkbHkxDB);
  else if (!(e = BSResource_REntryCache_AcquireIfExist_BShkbHkxDB(&ECache, aID))) {
    Reader reader = BSResource_SDirectory2_GetReader();
    if (BSResource_SDirectory2_Exists(*reader.cursor, aID))
      e = BSResource_REntryCache_Acquire_BSResource_ID_lambda_4bc9d576(&ECache, aID, CursorInitializer<ResourceEntry>(reader.cursor));
  }
  if (e) {
    if (h.entry == e)
      h.reset(0);
    RequestAction action = NoAction;
    result = BSResource_EntryDBBaseUtil_RequestEntryAction(this, e, action, requestPriority);
    // Q14: Adopt directly into the empty handle. Only the retry may replace a live entry.
    if (initial)
      h.entry = e;
    else
      h.reset(e);
    if (action == Load)
      result = BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(this, name, e, requestPriority, arArgs);
    if (result == Busy)
      BSResource_IEntryDB_QRequestQueuedCB_instance();
  }
  return result;
}
enum BS_TASK_STATE : int;
enum MEM_CONTEXT : int;
enum IO_TASK_PRIORITY : int;
class QueuedChildren;
class IOTask {
public:
  virtual ~IOTask();
  unsigned __int64 iKey; // The task priority is the top byte.
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  volatile int iRefCount;
  BS_TASK_STATE eState;
  const bool bPausable;
};
class QueuedFile : public IOTask {
public:
  MEM_CONTEXT eContext;
  NiPointer<QueuedFile> spParent;
  QueuedChildren *pChildren;
  volatile unsigned uiState;
};
class BSQueuedResourceCollectionBase : public QueuedFile, public IEntryDB::PostFlushNotify {
public:
  unsigned uiBusyCount;
  IO_TASK_PRIORITY ePreviousPriority;
  bool bWarnOnError;
};
template <class DB, unsigned Count>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
  HandleArray HandlesA;
  unsigned BusyList;
};
typedef BSQueuedResourceCollection<EntryDB<BShkbHkxDB::DBTraits>, 2> HandleCollection;
static_assert(offsetof(IOTask, iKey) == 8, "iKey offset");
static_assert(sizeof(IOTask) == 0x40, "IOTask size");
static_assert(sizeof(QueuedFile) == 0x60, "QueuedFile size");
static_assert(offsetof(BSQueuedResourceCollectionBase, uiBusyCount) == 0x78, "uiBusyCount offset");
static_assert(offsetof(HandleCollection, HandlesA) == 0x88, "HandlesA offset");
static_assert(offsetof(HandleCollection, BusyList) == 0xc8, "BusyList offset");
namespace BShkbHkxDB {
class QueuedHandles : public HandleCollection {
  void *pArg;
  void (*pCallback)();
  // Q14: Inline both add paths with a separate moved entry and name for each.
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) {
    return BSTArray_Add_BShkbHkxDB(
        &HandlesA, HandleEntry(static_cast<Handle &&>(h), static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) {
    if (h.entry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) {
    if (h.entry) {
      unsigned index = addHandle(h, static_cast<BSFixedString &&>(name));
      ++uiBusyCount;
      HandlesA.data()[index].NextBusy = BusyList;
      BusyList = index;
    }
  }

  // Q14: One inline scope for both lookups keeps the first action live across the retry.
  __forceinline bool enqueue(const char *apNameText, bool abAllowSearch, const RequestArgs &args,
                             Handle &h) {
    // Q14: Share one return across the two successful cases and the failure path.
    bool accepted = true;
    unsigned requestPriority = unsigned(iKey >> 56);
    ErrorCode result = NotFound;
    if (apNameText && *apNameText) {
      // Our name for the prepared path and its backing buffer.
      struct NameContext {
        char buffer[260];
        const char *name;
      } ctx;
      ctx.name = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, sHkxDBNameContextPrefixS_uValue_str);
      result = BSTSingletonSDMBase_pinstanceS->request<true>(ctx.name, args, h, requestPriority, abAllowSearch);
      if (result == NotFound)
        result = BSTSingletonSDMBase_pinstanceS->request<false>(apNameText, args, h, requestPriority, abAllowSearch);
    }
    if (result != Success && result != Busy)
      h.reset(0);
    // Q14: Dispatch success before busy and construct each name at the call site.
    switch (result) {
    case Success:
      addReady(h, BSFixedString(apNameText));
      break;
    case Busy:
      addBusy(h, BSFixedString(apNameText));
      break;
    default:
      accepted = false;
    }
    return accepted;
  }

public:
  bool AddRequest(const char *apNameText, bool abAllowSearch, const BSFixedString &arDBDataType);
};

static_assert(sizeof(QueuedHandles) == 0xe0, "QueuedHandles size");

// src: PC_PDB_2019 0x1414a73b0
bool QueuedHandles::AddRequest(const char *apNameText, bool abAllowSearch,
                               const BSFixedString &arDBDataType) {
  MemoryContext context;
  Handle h;
  RequestArgs args(arDBDataType);
  return enqueue(apNameText, abAllowSearch, args, h);
}
} // namespace BShkbHkxDB
}   // namespace ns_BShkbHkxDB_QueuedHandles_AddRequest_char_bool_BSFixedString
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
