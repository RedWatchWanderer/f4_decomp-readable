// Functions of bnet/BaseFileDownloader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <atomic>
#include <vector>

// @f4 0x14261f860
namespace ns_bnet_BaseFileDownloader_Cancel {
// The record that holds this part at 0x120 (virtual 0x20).
class bnet_BaseFileDownloader_Cancel_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct bnet_BaseFileDownloader_Cancel_Inner
{
    void bnet_BaseFileDownloader_Cancel();
};

// Sends message 0x3000000000008 to the record.
void bnet_BaseFileDownloader_Cancel_Inner::bnet_BaseFileDownloader_Cancel()
{
    reinterpret_cast<bnet_BaseFileDownloader_Cancel_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace ns_bnet_BaseFileDownloader_Cancel

// @f4 0x14269e430
namespace ns_bnet_BaseFileDownloader_ctor {
// bnet::BaseFileDownloader constructor (named by its RTTI vtables; no PDB entry). Job, collection,
// observable and completion shapes follow the matched bnet flow constructors (submitted 0x14265b980, 0x14264e5f0) and
// the SharedMutex of tried 0x14261b160; field roles past the IDownloader base are read from the listing.
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_Mutex_ctor(void *);

// The heap part of the fixed string owns the buffer; the string adds the inline storage after it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  size_t length;
  WStringStorage() : first(0), last(0), limit(0), length(0) {}
  ~WStringStorage() {
    if (first)
      bnet_impl_detail_ToValue_ctor_helper_address(first);
  }
};
struct FixedWString {
  WStringStorage storage;
  wchar_t buffer[256];
  FixedWString(const char *text) {
    buffer[0] = 0;
    storage.last = storage.first;
    AssignChar(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
  }
  void AssignChar(const char *text, size_t count);
};

namespace bnet {
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void bnet_detail_Composite_Push(JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport);
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct bnet_Composite_bnet_ta_NonThreadSafe_ctor_ : Job, IJobCollection {
  bnet_Composite_bnet_ta_NonThreadSafe_ctor_();
  virtual ~bnet_Composite_bnet_ta_NonThreadSafe_ctor_();
};
template <class Threading, class Errors> class Parallel : public bnet_Composite_bnet_ta_NonThreadSafe_ctor_ {
public:
  virtual ~Parallel() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  void *GetObserver() const { return observer; }
  char state[0x18];
};
template <class T> class Atomic {
public:
  Atomic() { _InterlockedExchange(&value, 0); }
  void Store(T v) { _InterlockedExchange(&value, v); }
  T value;
};
class RefCount {
public:
  RefCount() { refs.Store(1); }
  virtual ~RefCount() {}
  Atomic<long> refs;
};
class SharedMutex : public RefCount {
public:
  SharedMutex() { bnet_impl_Mutex_ctor(lockState); }
  virtual ~SharedMutex() {}
  char lockState[0x28];
  static void *operator new(size_t, void *storage) { return storage; }
};
} // namespace _impl
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void CloneInto(ResultHolder &) const;
};
struct ResultHolder {
  Result *result;
  void (*destroy)(void *);
  ResultHolder(const Completion &c) { c.CloneInto(*this); }
  ~ResultHolder() {
    if (destroy)
      destroy(result);
  }
  Result *operator->() const { return result; }
};
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct DownloadOptions {
  void *value;
};

class BaseFileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                     const Completion &completion, const DownloadOptions &options);
  virtual ~BaseFileDownloader();
  void *m_request;
  _impl::SharedMutex *m_mutex;
  _impl::Atomic<long> m_state;
  FixedWString m_url;
  void *m_storage;
  void *m_context;
  unsigned __int64 m_size;
  unsigned __int64 m_remaining;
  ResultHolder m_output;
  DownloadOptions m_options;
};

// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                                       const Completion &completion, const DownloadOptions &options)
    : m_request(0), m_mutex(new (bnet_impl_Memory_s_allocator(sizeof(_impl::SharedMutex))) _impl::SharedMutex), m_url(url),
      m_storage(storage), m_context(context), m_size(size), m_remaining(size), m_output(completion),
      m_options(options) {
  m_output->observer = GetObserver();
}
} // namespace bnet
}   // namespace ns_bnet_BaseFileDownloader_ctor

// @f4 0x14269e660
namespace ns_bnet_BaseFileDownloader_dtor {
// bnet::BaseFileDownloader destructor (named by its RTTI vtables; no PDB entry). Layouts follow the matched
// bnet::ChunkedUploadFlow destructor (submitted/0x142616c70) and the matched bnet::BaseFileDownloader constructor
// (submitted/0x14269e430); only the members this destructor touches are named.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  long long jobId;
  void *parent;
};
class IJobCollection {
public:
  virtual ~IJobCollection();
};
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
  char compositeState[0xe0 - 0x20];
  virtual ~Composite();
};
} // namespace _detail
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*release)(T *);
  ~UniquePtr() {
    if (release)
      release(ptr);
    ptr = 0;
  }
};
template <class T> class IProducerConsumerQueue {
public:
  virtual ~IProducerConsumerQueue() {}
};
// Queue element with an out-of-line destructor at 0x1425fc150 (destroyed through the eh vector destructor iterator).
class QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_dtor {
  char elements[0x18];

public:
  ~QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_dtor();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_dtor buffers[2];
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  char operationState[0x18];
  long long operationId;
};
template <class T, class E> class Observable : public T {
public:
  void notify() { Destroy(); }
  void Destroy();
  virtual ~Observable() { notify(); }
};
} // namespace _impl
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void bnet_impl_Mutex_lock(void *);
extern void bnet_impl_Mutex_unlock(void *);
// The wide fixed string's heap part; the inline buffer follows it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  ~WStringStorage() {
    if (first) {
      bnet_impl_detail_ToValue_ctor_helper_address(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
struct FixedWString {
  WStringStorage storage;
  size_t length;
  wchar_t buffer[256];
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class BaseFileDownloader : public QueuedComposite,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  virtual ~BaseFileDownloader();
  void **m_request;             // +0x150
  OwnerLock *m_mutex;           // +0x158
  long m_state;                 // +0x160
  FixedWString m_url;           // +0x168
  void *m_storage;              // +0x388
  void *m_context;              // +0x390
  unsigned __int64 m_size;      // +0x398
  unsigned __int64 m_remaining; // +0x3a0
  UniquePtr<void> m_output;     // +0x3a8
  void *m_options;              // +0x3b8
};
// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::~BaseFileDownloader() {
  OwnerLock *lock = m_mutex;
  if (lock)
    bnet_impl_Mutex_lock(lock->mutex);
  if (m_request)
    *m_request = 0;
  if (lock)
    bnet_impl_Mutex_unlock(lock->mutex);
  lock = m_mutex;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    bnet_impl_detail_ToValue_ctor_helper_address(lock);
  }
}
} // namespace bnet
}   // namespace ns_bnet_BaseFileDownloader_dtor

// @f4 0x14269e8d0
namespace ns_bnet_BaseFileDownloader_GetNextChunk {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

extern "C" uint64_t bnet_BaseFileDownloader_GetNextChunk(void* self, void* a, void* b)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    void* rsi = b;
    void* rbp = a;

    if (rbx != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    void* unk08 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (unk08 != nullptr) {
        *reinterpret_cast<void**>(unk08) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8) = nullptr;
    }

    if (rbx != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x148;
    void** vtbl = *reinterpret_cast<void***>(base);
    int eax = reinterpret_cast<int(*)(uint8_t*)>(vtbl[0x0a])(base);

    if (eax != 0) {
        void** vtbl2 = *reinterpret_cast<void***>(base);
        uint64_t constant = 0x17000000000002ULL;
        reinterpret_cast<void(*)(uint8_t*, uint64_t)>(vtbl2[4])(base, constant);
        return constant;
    }

    void** vtbl3 = *reinterpret_cast<void***>(base);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x240) = rbp;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x248) = rsi;
    return reinterpret_cast<uint64_t(*)(uint8_t*)>(vtbl3[9])(base);
}
}   // namespace ns_bnet_BaseFileDownloader_GetNextChunk

// @f4 0x14269e980
namespace ns_bnet_BaseFileDownloader_GetProgress {
// bnet::FileDownloader, virtual function slot 1: fraction of the download still outstanding.
// src: RTTI
float bnet_BaseFileDownloader_GetProgress(void* object)
{
    uint64_t* fields = (uint64_t*)object;
    uint64_t received = fields[0x280 / 8];   // bytes received

    if (received == ~0ull && fields[0x278 / 8] != 0)
        return 0.0f;

    uint64_t totalBytes = fields[0x278 / 8];
    if (totalBytes == 0)
        return 1.0f;

    float totalRate = (float)totalBytes;
    float receivedRate = (float)received;
    return 1.0f - totalRate / receivedRate;
}
}   // namespace ns_bnet_BaseFileDownloader_GetProgress

// @f4 0x14269ea00
namespace ns_bnet_BaseFileDownloader_OnChunkDestruction {
class Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int Busy();  // slot 10
};
struct Part {
    char pad00[8];
    void* current;  // 08
};
void bnet_Job_Abort(Owner* owner);

// When item is the current one: clears it and, unless the owner (0x148 before this part) is busy, runs bnet_Job_Abort.
void bnet_BaseFileDownloader_OnChunkDestruction(Part* part, void* item)
{
    if (item == part->current) {
        part->current = 0;
        Owner* owner = reinterpret_cast<Owner*>(reinterpret_cast<char*>(part) - 0x148);
        if (!owner->Busy()) {
            bnet_Job_Abort(owner);
        }
    }
}
}   // namespace ns_bnet_BaseFileDownloader_OnChunkDestruction

// @f4 0x14269ec30
namespace ns_bnet_BaseFileDownloader_UnsetFromChunk {
struct Lock {
    char pad00[0x10];
    char mutex[8];  // 10
};
struct Object {
    char pad00[0x150];
    void** target;          // 150
    Lock* lock;   // 158
};
void bnet_impl_Mutex_lock(void* mutex);
void bnet_impl_Mutex_unlock(void* mutex);

// Clears the target pointer under the object's lock (when it has one).
void bnet_BaseFileDownloader_UnsetFromChunk(Object* object)
{
    Lock* lock = object->lock;
    if (lock) {
        bnet_impl_Mutex_lock(lock->mutex);
    }
    if (object->target) {
        *object->target = 0;
    }
    if (lock) {
        bnet_impl_Mutex_unlock(lock->mutex);
    }
}
}   // namespace ns_bnet_BaseFileDownloader_UnsetFromChunk
