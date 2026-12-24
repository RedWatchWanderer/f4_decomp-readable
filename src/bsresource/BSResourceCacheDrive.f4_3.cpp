// Functions of bsresource/BSResourceCacheDrive in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141b89290
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_CacheDrive_Task_Cache {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

typedef unsigned __int64 ByteCount;
struct _FILETIME {
  unsigned long dwLowDateTime, dwHighDateTime;
};
extern const char string_2[], string_1931[], string_1932[], string_1933[];
inline const BSFixedString &BSShaderDataEmptyPath() {
  static BSFixedString empty(string_2);
  return empty;
}
extern void BSResource_MakeDirectoryTree(const BSFixedString &, BSFixedString &);
extern int BSSystemFile_SetTime(const char *, const _FILETIME *, const _FILETIME *, const _FILETIME *);

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !old->DecRef())
      old->DeleteThis(1);
  }
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
  void reset() {
    T *old = pPtr;
    if (old) {
      pPtr = 0;
      if (!old->DecRef())
        old->DeleteThis(1);
    }
  }
};

extern const char string_1925[], string_1927[];

extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
namespace BSResource {
enum ErrorCode { Success, CopyFailed = 3 };
struct Info {
  _FILETIME modifyTime, createTime;
  ByteCount size;
  Info() : modifyTime(), createTime(), size(0) {}
};
class StreamBase {
public:
  // Slot zero takes a deletion flag of one when the last stream reference drops.
  virtual void DeleteThis(unsigned flags) = 0;
  virtual ErrorCode DoOpen() = 0;
  virtual void DoClose() = 0;
  virtual ByteCount DoGetKey() const = 0;
  virtual ErrorCode DoGetInfo(Info &) = 0;
  unsigned totalSize;
  long flags;
  ErrorCode Open() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior | 8, prior) != prior);
    return DoOpen();
  }
  void Close() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior & ~14L, prior) != prior);
    DoClose();
  }
  void IncRef() {
    long prior, current = flags;
    do {
      prior = current;
      current = _InterlockedCompareExchange(&flags, prior + 0x1000, prior);
    } while (current != prior);
  }
  unsigned DecRef() {
    long prior, next, current = flags;
    do {
      prior = current;
      next = prior - 0x1000;
      current = _InterlockedCompareExchange(&flags, next, prior);
    } while (current != prior);
    return next & 0xfffff000;
  }
};
class Stream : public StreamBase {
public:
  virtual void DoClone(BSTSmartPointer<Stream> &) const = 0;
  virtual ErrorCode DoRead(void *, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoReadAt(void *, ByteCount, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoWrite(const void *, ByteCount, ByteCount &) = 0;
};
class AsyncStream : public StreamBase {};
class Location {
public:
  virtual ~Location();
  virtual ErrorCode DoMount() = 0;
  virtual void DoUnmount() = 0;
  virtual ErrorCode DoCreateStream(const char *, BSTSmartPointer<Stream> &, Location *&, bool,
                                   Location *) = 0;
  virtual ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<AsyncStream> &, Location *&, bool,
                                        Location *) = 0;
  virtual void DoTraversePrefix() = 0;
  virtual void DoGetInfo() = 0;
  virtual void DoGetInfoByID() = 0;
  virtual ErrorCode DoDelete(const char *) = 0;
  unsigned flags;
  bool CreateStream(const char *path, BSTSmartPointer<Stream> &dest) {
    Location *location = 0;
    return path && DoCreateStream(path, dest, location, true, 0) == Success;
  }
  bool CreateAsyncStream(const char *path, BSTSmartPointer<AsyncStream> &dest) {
    Location *location = 0;
    return path && DoCreateAsyncStream(path, dest, location, true, 0) == Success;
  }
};
class LooseFileLocation : public Location {
public:
  BSFixedString prefix;
};
// The copy functors reload their stream on final release. Destination handles retain the original
// pointer.
template <class T> struct StreamRef {
  T *pPtr;
  T *operator->() const { return pPtr; }
  StreamRef(const BSTSmartPointer<T> &src) : pPtr(src) {
    if (pPtr)
      pPtr->IncRef();
  }
  ~StreamRef() {
    if (pPtr && !pPtr->DecRef())
      pPtr->DeleteThis(1);
  }
};
struct AsyncFunctor {
  StreamRef<AsyncStream> spStream;
  ByteCount uiFileSize;
  mutable ByteCount uiStreamPos;
  AsyncFunctor(const BSTSmartPointer<AsyncStream> &src, ByteCount size)
      : spStream(src), uiFileSize(size), uiStreamPos(0) {}
};
struct StandardFunctor {
  StreamRef<Stream> spStream;
  ByteCount uiFileSize;
  // Successive synchronous functors occupy 24 bytes. Only the first 16 are written.
  ByteCount reserved;
  StandardFunctor(const BSTSmartPointer<Stream> &src, ByteCount size)
      : spStream(src), uiFileSize(size) {}
};
class CacheEvent {
public:
  enum Type { Finished = 4 };
  Type type;
  const BSFixedString &path;
  float progress;
  const BSFixedString &prefix;
  CacheEvent(Type eventType, const BSFixedString &name, float amount, const BSFixedString &base)
      : type(eventType), path(name), progress(amount), prefix(base) {}
};
extern BSTEventSource<CacheEvent> BSResource_CacheEventSource;
extern void BSTEventSource_BSResource_CacheEvent_Notify(BSTEventSource<CacheEvent> *, const CacheEvent &);
class CacheDrive : public Location {
public:
  void FlushCache();
  static void VMessage(const char *, ...);
  struct CacheContext {
    CacheDrive &rCacheDrive;
    void *pScrapHeap;
    char *pBuffer;
    unsigned uiBufferSize;
    void *spTask;
    unsigned uiInitialTargetPriority;
    unsigned &ruiCurrentPriority;
    void *PauseEvent, *BlockingMutex;
    volatile long &ruiPauseFlags;
    __forceinline void TestProgress() {
      if (ruiPauseFlags & 1) {
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior | 2, prior) != prior);
        }
        ReleaseMutex(BlockingMutex);
        do {
          WaitForSingleObject(PauseEvent, ~0u);
        } while (ruiPauseFlags & 1);
        WaitForSingleObject(BlockingMutex, ~0u);
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior & ~2L, prior) != prior);
        }
      }
    }
  };
  class Op {
  public:
    // The operation release also passes one to slot zero.
    virtual void DeleteThis(unsigned flags) = 0;
    virtual void Cancel() = 0;
    virtual void OnStart(CacheDrive &) = 0;
    virtual void OnProgress(CacheDrive &, ByteCount) = 0;
    virtual void OnComplete(CacheDrive &) = 0;
    virtual void OnError(CacheDrive &) = 0;

    long refCount;
    ByteCount uiFileSize;
    BSFixedString Path;
    BSTSmartPointer<AsyncStream> spAsyncSource;
    BSTSmartPointer<Stream> spSource;
    Location *pSourceLocation;
    LooseFileLocation *pDestLocation;
    unsigned uiPriority;
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
  };
  typedef BSTSmartPointer<Op> OpPtr;
  struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
  };
  struct OpIterator : BSTArrayIteratorBase {
    OpPtr *current;
    explicit OpIterator(OpPtr *value) : current(value) {}
    OpPtr &operator*() const { return *current; }
    OpIterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const OpIterator &other) const { return current != other.current; }
  };
  struct OpArray : BSTArray<OpPtr, BSTArrayHeapAllocator> {
    OpIterator begin() {
      OpPtr *first = 0;
      if (size)
        first = static_cast<OpPtr *>(data);
      return OpIterator(first);
    }
    OpIterator end() {
      OpPtr *last;
      if (!size)
        last = 0;
      else
        last = static_cast<OpPtr *>(data) + size;
      return OpIterator(last);
    }
  };
  class Task {
  public:
    virtual ~Task();
    virtual void Start() = 0;
    virtual void Cancel() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void ReportProgress(ByteCount) = 0;
    virtual void BeginInitialCaching() = 0;
    virtual void EndInitialCaching() = 0;
    unsigned refCount;
    OpArray Ops;
    const char *pCleanFilesList;
    unsigned uiMaximumPacketAlign, uiMaximumBufferSize;
    bool bCancel, bInitialCachingCompleted;
    void Cache(CacheContext &arCtx);
    void CompleteInitialCaching() {
      if (!bInitialCachingCompleted) {
        EndInitialCaching();
        bInitialCachingCompleted = true;
      }
    }
  };
};
typedef CacheDrive::OpPtr OpPtr;
// Cache calls the progress check out of line. The synchronous copy inlines the same check.
extern void BSResource_CacheDrive_CacheContext_TestProgress(CacheDrive::CacheContext *);
extern ErrorCode BSResource_CacheDrive_Task_CopyStreamASync(CacheDrive::Task *, CacheDrive::CacheContext &,
                               const BSTSmartPointer<AsyncStream> &, const AsyncFunctor &,
                               const OpPtr &);
extern ErrorCode BSResource_CacheDrive_Task_SetDestStreamSize(const BSTSmartPointer<Stream> &, ByteCount);
// The synchronous copy takes the task first and reads the functor by reference.
// @f4-second-body 0x141b8ac30
ErrorCode BSResource_CacheDrive_Task_CopyStream_BSResource_StandardFunctor(CacheDrive::Task *self, CacheDrive::CacheContext &arCtx,
                        const BSTSmartPointer<Stream> &arspDest, const StandardFunctor &arFunctor,
                        const OpPtr &arspOp) {
  ErrorCode result = arFunctor.spStream->Open();
  if (result == Success) {
    ByteCount remaining = arFunctor.uiFileSize;
    ByteCount bufferSize = arCtx.uiBufferSize;
    ByteCount uiread = 0, uiwrite = 0;
    arspOp->OnStart(arCtx.rCacheDrive);
    while (remaining && result == Success && !self->bCancel) {
      if (!(arFunctor.spStream->flags & 1) &&
          arFunctor.spStream->DoRead(arCtx.pBuffer, bufferSize, uiread) == Success &&
          (arspDest->flags & 1) && arspDest->DoWrite(arCtx.pBuffer, uiread, uiwrite) == Success &&
          uiwrite == uiread) {
        arspOp->OnProgress(arCtx.rCacheDrive, uiread);
        remaining -= uiread;
        if (!self->bInitialCachingCompleted)
          self->ReportProgress(uiread);
      } else {
        CacheDrive::VMessage(string_1925, arspOp->Path.QString());
        arspOp->OnError(arCtx.rCacheDrive);
        result = CopyFailed;
        if (!self->bInitialCachingCompleted)
          self->ReportProgress(remaining);
      }
      arCtx.TestProgress();
    }
    if (result == Success && !self->bCancel) {
      CacheDrive::VMessage(string_1927, arspOp->Path.QString());
      arCtx.rCacheDrive.FlushCache();
      arspOp->OnComplete(arCtx.rCacheDrive);
    }
    arspDest->Close();
    arFunctor.spStream->Close();
  }
  return result;
}
extern ErrorCode BSResource_CacheDrive_Task_CopyStream_BSResource_AsyncFunctor(CacheDrive::Task *, CacheDrive::CacheContext &,
                               const BSTSmartPointer<Stream> &, const AsyncFunctor &, const OpPtr &);
extern void BSResource_CacheDrive_Task_OnValid(const OpPtr &, CacheDrive &);

// src: PC_PDB_2019 0x141b89290
void CacheDrive::Task::Cache(CacheContext &arCtx) {
  BSTSmartPointer<AsyncStream> spAsyncDest;
  BSTSmartPointer<Stream> spDest;
  ErrorCode result = CopyFailed;
  if (!bInitialCachingCompleted)
    BeginInitialCaching();
  for (OpPtr &op : Ops) {
    if (bCancel)
      break;
    unsigned priority = op->uiPriority;
    arCtx.ruiCurrentPriority = priority;
    if (priority >= arCtx.uiInitialTargetPriority)
      CompleteInitialCaching();
    BSResource_CacheDrive_CacheContext_TestProgress(&arCtx);
    BSResource_MakeDirectoryTree(op->pDestLocation->prefix, op->Path);
    const char *name = op->Path.QString();
    if (op->pDestLocation->CreateAsyncStream(name, spAsyncDest)) {
      if (op->spAsyncSource) {
        spAsyncDest->Open();
        VMessage(string_1931, op->Path.QString());
        result =
            BSResource_CacheDrive_Task_CopyStreamASync(this, arCtx, spAsyncDest, AsyncFunctor(op->spAsyncSource, op->uiFileSize), op);
      } else if (op->spSource) {
        name = op->Path.QString();
        if (op->pDestLocation->CreateStream(name, spDest)) {
          result = BSResource_CacheDrive_Task_SetDestStreamSize(spDest, op->uiFileSize);
          if (result == Success) {
            VMessage(string_1932, op->Path.QString());
            result =
                BSResource_CacheDrive_Task_CopyStream_BSResource_StandardFunctor(this, arCtx, spDest, StandardFunctor(op->spSource, op->uiFileSize), op);
          }
        }
      }
    } else {
      name = op->Path.QString();
      if (op->pDestLocation->CreateStream(name, spDest)) {
        result = BSResource_CacheDrive_Task_SetDestStreamSize(spDest, op->uiFileSize);
        if (op->spAsyncSource && result == Success) {
          VMessage(string_1932, op->Path.QString());
          result =
              BSResource_CacheDrive_Task_CopyStream_BSResource_AsyncFunctor(this, arCtx, spDest, AsyncFunctor(op->spAsyncSource, op->uiFileSize), op);
        }
        if (op->spSource && result == Success) {
          VMessage(string_1932, op->Path.QString());
          result = BSResource_CacheDrive_Task_CopyStream_BSResource_StandardFunctor(this, arCtx, spDest, StandardFunctor(op->spSource, op->uiFileSize), op);
        }
      }
    }
    if (result == Success) {
      Info info;
      StreamBase *src = op->spAsyncSource;
      if (!src)
        src = op->spSource;
      if (src && src->DoGetInfo(info) == Success) {
        char path[260];
        strcpy_s(path, sizeof path, op->pDestLocation->prefix.QString());
        strcat_s(path, sizeof path, op->Path.QString());
        BSSystemFile_SetTime(path, &info.createTime, &info.modifyTime, &info.modifyTime);
      }
      BSResource_CacheDrive_Task_OnValid(op, arCtx.rCacheDrive);
    } else {
      VMessage(string_1933, op->Path.QString());
      const char *path = op->Path.QString();
      arCtx.rCacheDrive.DoDelete(path);
    }
    op.reset();
  }
  CompleteInitialCaching();
  CacheEvent event(CacheEvent::Finished, BSShaderDataEmptyPath(), 0.0f, BSShaderDataEmptyPath());
  BSTEventSource_BSResource_CacheEvent_Notify(&BSResource_CacheEventSource, event);
}
}
}   // namespace ns_BSResource_CacheDrive_Task_Cache
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
