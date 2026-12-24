// Functions of bsmain/BSModelDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include <intrin.h>
#include <new>

// @f4 0x141c8e510
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSModelDB_QueuedHandles_AddRequest {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
template <class T> struct BSTAtomicValue {
  T value;
  long compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange(&value, desired, expected);
  }
  void decrement() { _InterlockedDecrement(&value); }
  void increment() { _InterlockedIncrement(&value); }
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
enum ErrorCode { Success, NotFound, Busy = 6 };
enum RequestAction { NoAction, Load };
struct ID {
  unsigned uiFile, uiExt, uiDir;
  ID(const char *name);
  unsigned __int64 fileKey() const {
    return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile;
  }
  bool operator==(const ID &other) const {
    return (fileKey() == other.fileKey()) & (uiDir == other.uiDir);
  }
};
struct EntryBase {
  ID id;
  BSTAtomicValue<volatile long> Ctrl;
};
struct Cursor;
} // namespace BSResource
namespace BSModelDB {
struct DBTraits {
  struct ArgsType {
    int eLODFadeMult;
    unsigned uiLoadLevel;
    unsigned char flags;
    void *spOwner;
  };
};
} // namespace BSModelDB
using namespace BSResource;
using BSModelDB::DBTraits;
struct EntryQueue {
  unsigned long long lock;
  EntryBase *head;
  EntryBase **tail;
};
extern void BSResource_EntryQueue_Push_BGSDeferredPathHelper(EntryQueue *, EntryBase *);
extern EntryBase BSResource_REntryCache_deadbeef_6;
struct Cache {
  BSTAtomicValue<volatile long> Ctrl;
  EntryBase **ppTable;
  unsigned TableSize;
  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    auto &lock = Ctrl;
    long prior = lock.value & 0x7fffffffu;
    long observed = lock.compareExchange(prior, prior + 1u);
    while (observed != prior) {
      if (observed < 0) {
        arSleeper.wait();
        prior = lock.value;
      } else
        prior = observed;
      prior &= 0x7fffffffu;
      observed = lock.compareExchange(prior, prior + 1u);
    }
  }

  __forceinline EntryBase **findSlot(const ID &id) {
    EntryBase **result = 0;
    unsigned mask = TableSize - 1, i = id.uiFile & mask, left = TableSize;
    do {
      EntryBase **slot = ppTable + i;
      if (!*slot) {
        if (!result)
          result = slot;
        left = 1;
      } else if (*slot == &BSResource_REntryCache_deadbeef_6) {
        if (!result)
          result = slot;
        i = (i * 5 + 1) & mask;
      } else if ((*slot)->id == id) {
        result = slot;
        left = 1;
      } else
        i = (i * 5 + 1) & mask;
    } while (--left);
    return result;
  }
  __forceinline EntryBase *find(const ID &id) {
    BSSafeSleep sleep;
    AcquireReadCtrl(sleep);
    EntryBase *e = 0;
    EntryBase **slot = findSlot(id);
    EntryBase *old = slot ? *slot : 0;
    if (old && old != &BSResource_REntryCache_deadbeef_6 && old->id == id) {
      old->Ctrl.increment();
      e = old;
      // Publish the entry reference before dropping the cache read lock.
      _mm_mfence();
    }
    Ctrl.decrement();
    return e;
  }
};
// The request sees the database base, with the cache following its utility.
struct EntryDBBase {
  char entryDB[0x80];
  Cache cache;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x88700 - 0x180 - sizeof(Cache)];
  struct {
    EntryQueue queues[512];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 511;
      BSResource_EntryQueue_Push_BGSDeferredPathHelper(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *BSTSingletonSDMBase_pinstanceS_4;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *);
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_4;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 511);
    }
  }
  void reset(EntryBase *value) {
    if (entry != value) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
  ~Handle() { Release(entry); }
};
struct HandleEntry {
  Handle handle;
  BSFixedString name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n)
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
  HandleEntry(HandleEntry &&other)
      : handle(static_cast<Handle &&>(other.handle)),
        name(static_cast<BSFixedString &&>(other.name)),
        nextBusy(other.nextBusy) {
    other.nextBusy = ~0u;
  }
};
extern void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HandleArray {
  // The high capacity bit selects the inline pair in the allocator buffer.
  struct Buffer {
    unsigned capacity;
    union {
      char local[48];
      HandleEntry *heap;
    } storage;
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Buffer buffer;
  };
  BSTArrayBase count;
  HandleEntry *data() {
    return buffer.capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(buffer.storage.local)
               : buffer.storage.heap;
  }
  __forceinline unsigned append(HandleEntry &&entry) {
    struct SmallArrayFunctor {
      void **vtable;
      BSTSmallArrayHeapAllocator<48> *allocator;
    } f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        buffer.capacity & 0x7fffffff, sizeof(HandleEntry));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + i) HandleEntry(static_cast<HandleEntry &&>(entry));
    return i;
  }
};
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *);
struct Reader {
  Cursor *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
// The reader returns through a single cursor slot and releases it on scope
// exit.
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(Cursor &, const ID &);
// The cache receives the address of a captured directory reader.
struct CursorInitializer {
  Reader &reader;
  explicit CursorInitializer(Reader &r) : reader(r) {}
};
extern EntryBase *BSResource_REntryCache_Acquire_BSResource_ID_lambda_5a6cca69(Cache *, const ID &, const CursorInitializer &);
// Both calls pass the embedded database first and the action occupies one word.
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const EntryDBBase *, EntryBase *,
                               RequestAction &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BGSGrassManager(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &);
extern const char string_52[];
extern const char *BSResource_PrepareName(char *, unsigned, const char *, const char *);
// The busy path passes the embedded handle array and a movable entry.
extern unsigned BSTArray_Add_BGSGrassManager(HandleArray *, HandleEntry &&);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
namespace BSModelDB {
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode request(EntryDBBase *db, const ID &aID,
                                         const DBTraits::ArgsType &arArgs,
                                         Handle &h, unsigned requestPriority) {
    ErrorCode result = NotFound;
    EntryBase *e = db->cache.find(aID);
    if (!e) {
      Reader reader = BSResource_SDirectory2_GetReader();
      if (BSResource_SDirectory2_Exists(*reader.cursor, aID))
        e = BSResource_REntryCache_Acquire_BSResource_ID_lambda_5a6cca69(&db->cache, aID, CursorInitializer(reader));
    }
    if (e) {
      RequestAction action = NoAction;
      result = BSResource_EntryDBBaseUtil_RequestEntryAction(db, e, action, requestPriority);
      h.reset(e);
      if (action == Load)
        result = BSResource_EntryDBBase_QueueToStreamer_BGSGrassManager(db, 0, e, requestPriority, arArgs);
      if (result == Busy)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
  }
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) {
    return HandlesA.append(HandleEntry(static_cast<Handle &&>(h),
                                       static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) {
    if (h.entry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) {
    if (h.entry) {
      unsigned index = BSTArray_Add_BGSGrassManager(
          &HandlesA, HandleEntry(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name)));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  ErrorCode AddRequest(const char *apNameText,
                       const DBTraits::ArgsType &arArgs);
};
// src: PC_PDB_2019 0x141c8e510
ErrorCode QueuedHandles::AddRequest(const char *apNameText,
                                    const DBTraits::ArgsType &arArgs) {
  ErrorCode result = Success;
  if (apNameText && *apNameText) {
    struct NameContext {
      char buffer[260];
      const char *name;
    } ctx;
    ctx.name = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText,
                             string_52);
    ID id(ctx.name);
    Handle h;
    result = request(&BSTSingletonSDMBase_pinstanceS_4->base, id, arArgs, h, priority);
    const size_t status = result;
    if (status == Success || result == Busy) {
      if (status != Success)
        addBusy(h, BSFixedString(ctx.name));
      else
        addReady(h, BSFixedString(ctx.name));
    }
  }
  return result;
}
} // namespace BSModelDB
}   // namespace ns_BSModelDB_QueuedHandles_AddRequest
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
