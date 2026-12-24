// Functions of bnet/DownloadFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <utility>

// @f4 0x14261b160
namespace ns_bnet_DownloadFlow_ctor {
// bnet_DownloadFlow_ctor: bnet::DownloadFlow constructor
// src: PDB 1.10.155

extern const unsigned char bnet_Callback_vftable_18[];
extern const unsigned char bnet_CallbackBind_vftable_29[];
extern void* (*bnet_impl_Memory_s_allocator)(unsigned int);
void bnet_impl_Mutex_ctor(void*);

void bnet_DownloadFlow_CompleteWithError(void*, __int64, void*);

void CryptLibrary_CompressorStream_ctor(void*);
void bnet_UserProvider_ctor_bnet_User(void*, void*);

void bnet_DownloadFlow_OnFileInfo();

struct CdpBranchIds { unsigned char data[0xb0]; };
struct Record { CdpBranchIds ids; Record(Record&&); ~Record(); };
struct CbBase {};
namespace bnet {
namespace ta { struct ThreadSafe; struct ErrorPropagation; }
class Job { public: virtual ~Job(); void* state[2]; };
class IJobCollection { public: virtual ~IJobCollection(); };
template<class T> class Composite : public Job, public IJobCollection
{
    unsigned char jobData[0x158];
public:
    Composite();
    virtual ~Composite();
};
template<class T, class E> class Sequence : public Composite<T>
{
public:
    Sequence() {}
    virtual ~Sequence();
};
enum BNetError : int;
namespace _impl {
class AsyncOperation;
template<class T, class E> class Observable
{
public:
    Observable();
    virtual ~Observable();
    void* operation;
    void* data[3];
};
}
class IDownloader { public: virtual ~IDownloader(); void* data; };
struct CallbackObject
{
    virtual ~CallbackObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void Copy(void*);
};
struct CallbackContext { void* data; void* operation; };

struct UserProviderMember
{
    unsigned char data[0x10];
    UserProviderMember(void* user);
    ~UserProviderMember();
};

struct CallbackTargetMember
{
    CallbackContext* data0;
    void* data8;
    CallbackTargetMember(CallbackObject* callback);
    ~CallbackTargetMember();
};

struct CompressorMember
{
    unsigned char data[0x40];
    CompressorMember()
    {
        CryptLibrary_CompressorStream_ctor(data);
    }
    ~CompressorMember();
};

struct Option { void* data; Option(void* arg) : data(arg) {} };
struct OwnedPointer
{
    void* pointer;
    void (*dispose)(void*);

    OwnedPointer() {}
    OwnedPointer(OwnedPointer*& result, OwnedPointer& handle, Option option);
    OwnedPointer(OwnedPointer*& result, void* request);
    ~OwnedPointer()
    {
        if (dispose != 0)
            dispose(pointer);
        pointer = 0;
    }
};

struct JobHandle { void* ptr; void* deleter; };
void bnet_detail_Composite_Push(void*, JobHandle&);
JobHandle& bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(JobHandle&, OwnedPointer&);
OwnedPointer& bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(OwnedPointer&, void*);
OwnedPointer& bnet_TransportFactory_Create(OwnedPointer&, OwnedPointer&, Option);
inline OwnedPointer::OwnedPointer(OwnedPointer*& result, void* request) { result = &bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(*this, request); }
inline OwnedPointer::OwnedPointer(OwnedPointer*& result, OwnedPointer& handle, Option option) { result = &bnet_TransportFactory_Create(*this, handle, option); }
namespace _impl {
class RefCount
{
public:
    virtual ~RefCount();
    std::atomic<long> count;
    RefCount() : count(0) { count.store(1); }
};
class SharedMutex : public RefCount
{
    unsigned char mutexData[0x28];
public:
    SharedMutex() { bnet_impl_Mutex_ctor(mutexData); }
    virtual ~SharedMutex();
    static void* operator new(size_t,void* ptr) { return ptr; }
};
}

struct DownloadFlowFunctor
{
    void* function;
    unsigned int data;
    unsigned int pad;
};

struct CallbackBindLocal : CbBase
{
    void* vtable;
    __int64 data8;
    unsigned char data10;
    unsigned char pad11[7];
    void* innerPointer;
    void (*innerDispose)(void*);
    void* data28;
    __int64 data30;
    unsigned char pad38[8];
    void* data40;
    unsigned char data48;
    unsigned char reserved49[0x250 - 0x49];
    void* data250;
    unsigned char data258;
    unsigned char reserved259[0x458 - 0x259];
    void* target;
    DownloadFlowFunctor functor;
    CallbackBindLocal() : vtable(0), data8(0), data10(0), innerPointer(0), innerDispose(0), data28(0), data30(0), data40(0), data48(0), data250(0), data258(0), target(0) {}
    ~CallbackBindLocal()
    {
        vtable = (void*)bnet_Callback_vftable_18;
        if (innerDispose != 0)
            innerDispose(innerPointer);
    }
};

struct HttpResponseInfoLocal
{
    __int64 data0;
    __int64 data8;
    void* data10;
    unsigned char data18;
    unsigned char reserved19[0x220 - 0x19];
    void* extra;
    char text[0x208];
};

class CdpFileInfoRequest
{
public:
    unsigned char storage[0x22668];
    static void* operator new(size_t,void* ptr) { return ptr; }
    CdpFileInfoRequest(const void*, const void*, const CdpBranchIds&, unsigned int, const CbBase&);
};

struct Platform { unsigned int value; Platform() : value(0) {} };
class DownloadFlow : public Sequence<ta::ThreadSafe,ta::ErrorPropagation>,
                     public _impl::Observable<_impl::AsyncOperation,BNetError>, public IDownloader
{
public:
    virtual ~DownloadFlow();
    void* fixedWorkMemory;
    bool data1b8;
    bool data1b9;
    unsigned short pad1ba;
    void* httpConnectionProvider;
    UserProviderMember userProvider;
    Record cdpFileLocation;
    unsigned int platform;
    unsigned int pad28c;
    void* buffer;
    __int64 bufferSize;
    void* data2a0;
    void* onOperationCompletedData;
    CallbackTargetMember callbackTarget;
    unsigned int data2c0;
    unsigned int pad2c4;
    void* data2c8;
    void* data2d0;
    __int64 data2d8;
    void* data2e0;
    void* data2e8;
    unsigned char reserved2f0[0x14a8 - 0x2f0];
    void* data14a8;
    void* data14b0;
    void* data14b8;
    CompressorMember compressor;
    void* data1500;
    void* data1508;
    void* data1510;
    void* data1518;
    void* data1520;
    unsigned char reserved1528[0x101928 - 0x1528];
    void* dataAt101928;
    void* sharedMutex;
    unsigned char dataAt101938;

    DownloadFlow(void* globalInfo, void* fixedWorkMemoryValue, void* httpConnectionProviderValue, void* user, Record&& cdpFileLocationValue, Platform platformValue, void* bufferValue, __int64 bufferSizeValue, __int64 dataSizeValue, void* onOperationCompleted, CallbackObject* callback);
};

inline UserProviderMember::UserProviderMember(void* user)
{
    bnet_UserProvider_ctor_bnet_User(data, user);
}

inline CallbackTargetMember::CallbackTargetMember(CallbackObject* callback)
{
    callback->Copy(this);
}

DownloadFlow::DownloadFlow(void* globalInfo, void* fixedWorkMemoryValue, void* httpConnectionProviderValue, void* user, Record&& cdpFileLocationValue, Platform platformValue, void* bufferValue, __int64 bufferSizeValue, __int64 dataSizeValue, void* onOperationCompleted, CallbackObject* callback)
    : fixedWorkMemory(fixedWorkMemoryValue),
      data1b8(false), data1b9(false),
      httpConnectionProvider(httpConnectionProviderValue),
      userProvider(user),
      cdpFileLocation(static_cast<Record&&>(cdpFileLocationValue)),
      platform(platformValue.value),
      buffer(bufferValue),
      bufferSize(bufferSizeValue),
      data2a0(0),
      onOperationCompletedData(*(void**)onOperationCompleted),
      callbackTarget(callback),
      data2c0(0),
      data2c8(0),
      data2d0(0),
      data2d8(dataSizeValue),
      data2e0(0),
      data2e8(0),
      data14a8(0),
      data14b0(0),
      data14b8(0),
      data1500(0),
      data1508(0),
      data1510(0),
      data1518(0),
      data1520(0),
      dataAt101928(0)
{
    sharedMutex = new (bnet_impl_Memory_s_allocator(sizeof(_impl::SharedMutex))) _impl::SharedMutex;
    dataAt101938 = 0;
    void* currentOperation = operation;
    callbackTarget.data0->operation = currentOperation;

    if (!bufferSizeValue)
    {
        HttpResponseInfoLocal responseInfo;
        responseInfo.data0 = -1;
        responseInfo.data10 = 0;
        responseInfo.data18 = 0;
        responseInfo.extra = 0;
        responseInfo.text[0] = 0;
        bnet_DownloadFlow_CompleteWithError(this, 0x17000000000006LL, &responseInfo);
    }
    else
    {
        DownloadFlowFunctor functor;
        functor.function = (void*)&bnet_DownloadFlow_OnFileInfo;
        functor.data = 0;
        CallbackBindLocal callbackBind;

        callbackBind.data8 = -1;
        callbackBind.data10 = 0;
        callbackBind.innerPointer = 0;
        callbackBind.innerDispose = 0;
        callbackBind.data28 = 0;
        callbackBind.data30 = -1;
        callbackBind.data40 = 0;
        callbackBind.data48 = 0;
        callbackBind.data250 = 0;
        callbackBind.data258 = 0;
        callbackBind.vtable = (void*)bnet_CallbackBind_vftable_29;
        callbackBind.target = this;
        callbackBind.functor = functor;
        CdpFileInfoRequest* request = new (bnet_impl_Memory_s_allocator(sizeof(CdpFileInfoRequest))) CdpFileInfoRequest(globalInfo,user,cdpFileLocation.ids,platformValue.value,callbackBind);
        OwnedPointer* handlePtr;
        OwnedPointer requestPtr(handlePtr, request);
        OwnedPointer& handle = *handlePtr;
        OwnedPointer* connectionPtr;
        OwnedPointer transport(connectionPtr, handle, 0);
        OwnedPointer& connection = *connectionPtr;
        JobHandle job;
        bnet_detail_Composite_Push(static_cast<IJobCollection*>(this), bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(job, connection));
    }
}
}
}   // namespace ns_bnet_DownloadFlow_ctor

// @f4 0x14261dbc0
namespace ns_bnet_DownloadFlow_OnFileInfo {
namespace bnet {
class CallbackBase { public: virtual ~CallbackBase() {} };
class CdpKeyResult;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CallbackBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
    if (destroy)
      destroy(job);
    job = 0;
  }
};

struct OwnedJob {
  void *job;
  void (*destroy)(void *);
  ~OwnedJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
};
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
  JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(OwnedJob &&);

private:
  JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);

public:
  ~JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void *job;
  void (*destroy)(void *);
};

struct Job { virtual ~Job(); char jobState[16]; };
struct IJobCollection { virtual void Add(JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport); };
struct Counts {
    virtual void Destroy() = 0;
    virtual void Free() = 0;
    long strong, weak;
};
struct Session;
struct SessionRef {
    Session* session;
    Counts* counts;
    ~SessionRef() {
        Counts* c = counts;
        if (c && !_InterlockedDecrement(&c->strong)) {
            c->Destroy();
            if (!_InterlockedDecrement(&c->weak)) c->Free();
        }
    }
};
struct DownloadMetadata { char manifest[0x1a8]; size_t keyLength; };
struct OwnedMetadata { DownloadMetadata* metadata; void (*release)(void*); };
struct DownloadConnection { SessionRef bnet_UserProvider_GetUser(); char weakHandle[0x10]; };
struct DownloadContext { char settings[0xb0]; };
class DownloadFlow : public Job, public IJobCollection {
public:
    char state[0x1a8 - 0x20];
    char service[0x20];
    DownloadConnection connection;
    DownloadContext context;
    unsigned keyIndex;
    char keyState[0x34];
    unsigned phase;
    OwnedMetadata response;
    char transfer[0x101938 - 0x2d8];
    bool cancelled;
    void bnet_DownloadFlow_OnKeyInfo();
    void OnFileInfo(void*, OwnedMetadata&, unsigned long long, const HttpResponseInfo&);
};
typedef CallbackBind<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>, DownloadFlow> KeyCallback;
extern void bnet_DownloadFlow_CompleteWithError(DownloadFlow*, unsigned long long, const HttpResponseInfo&);
extern OwnedMetadata* bnet_UniquePtr_bnet_CdpFileInfoResult_operator_assign(OwnedMetadata*, OwnedMetadata*);
extern void bnet_DownloadFlow_SetFileTransferCompleted(DownloadFlow*);
extern void bnet_DownloadFlow_SendChunk(DownloadFlow*);
extern void* bnet_impl_Memory_New_153(void*, Session*, DownloadContext&, const unsigned*, const KeyCallback&);
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);

// src: RTTI bnet::DownloadFlow
void DownloadFlow::OnFileInfo(void*, OwnedMetadata& metadata, unsigned long long error, const HttpResponseInfo& info)
{
    if (error) {
        bnet_DownloadFlow_CompleteWithError(this, error, info);
        return;
    }
    if (cancelled) {
        bnet_DownloadFlow_CompleteWithError(this, 0x3000000000008ULL, HttpResponseInfo());
        return;
    }
    bnet_UniquePtr_bnet_CdpFileInfoResult_operator_assign(&response, &metadata);
    if (!response.metadata->keyLength) {
        phase = 3;
        bnet_DownloadFlow_SetFileTransferCompleted(this);
        bnet_DownloadFlow_SendChunk(this);
        return;
    }
    SessionRef session = connection.bnet_UserProvider_GetUser();
    if (session.session) {
        KeyCallback::Method method = &DownloadFlow::bnet_DownloadFlow_OnKeyInfo;
        Add(bnet_TransportFactory_Create(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            bnet_impl_Memory_New_153(service, session.session, context, &keyIndex, KeyCallback(this, method))),
            JobOptions()));
    } else {
        bnet_DownloadFlow_CompleteWithError(this, 0x2000000000003ULL, info);
    }
}
}
}   // namespace ns_bnet_DownloadFlow_OnFileInfo

// @f4 0x14261de20
namespace ns_bnet_DownloadFlow_OnKeyInfo {
// src: reasoned from PC PDB neighbourhood f4blk (bnet DownloadFlow callback plumbing).

struct CallbackOwnedPointer {
    void* pointer;
    void* release;
};

CallbackOwnedPointer* __cdecl MoveCallbackOwnedPointer(
    CallbackOwnedPointer* dst, CallbackOwnedPointer* src);

extern "C" void bnet_DownloadFlow_CompleteWithError(void* flow, void* constVal, void* descriptor);

// The default descriptor local.  Fields written at offsets 0x00, 0x10, 0x18,
// 0x220, 0x228.  The struct's real extent is 0x430 bytes.
struct DefaultDescriptor {
    unsigned __int64 first;       // +0x00 = 0xffffffffffffffff
    unsigned char   pad[0x8];     // +0x08..+0x0f
    unsigned __int64 zero1;       // +0x10 = 0
    unsigned char   zeroByte;     // +0x18 = 0
    unsigned char   pad2[0x207];  // +0x19..+0x21f
    unsigned __int64 zero2;       // +0x220 = 0
    unsigned char   zeroByte2;    // +0x228 = 0
    unsigned char   rest[0x207];  // +0x229..+0x42f
};

// bnet DownloadFlow-like object.  Fields touched by this function, at real offsets.
struct Flow {
    unsigned char pad[0x1a0];
    void* vtable;                 // +0x1a0, virtual call slot 0
    unsigned char pad2[0xe8];     // -> +0x290
    void* arg2;                   // +0x290
    void* arg3;                   // +0x298
    unsigned char pad3[0x101938 - 0x2a0];
    unsigned char flag;           // +0x101938
};

void bnet_DownloadFlow_OnKeyInfo(Flow* flow, void* arg2, CallbackOwnedPointer* arg3,
                   CallbackOwnedPointer* owned, void* param5)
{
    Flow* rbx = flow;
    if (owned)
    {
        bnet_DownloadFlow_CompleteWithError(flow, owned, param5);
        return;
    }
    if (flow->flag)
    {
        DefaultDescriptor d;
        d.first = 0xffffffffffffffffULL;
        d.zero1 = 0;
        d.zeroByte = 0;
        d.zero2 = 0;
        d.zeroByte2 = 0;
        bnet_DownloadFlow_CompleteWithError(flow, (void*)0x3000000000008ULL, &d);
        return;
    }
    MoveCallbackOwnedPointer(
        (CallbackOwnedPointer*)((char*)flow + 0x2e0), arg3);
    void* vtable = *(void**)flow->vtable;
    ((void (__cdecl*)(Flow*, void*, void*))vtable)(
        (Flow*)((char*)flow + 0x1a0), flow->arg2, flow->arg3);
}
}   // namespace ns_bnet_DownloadFlow_OnKeyInfo

// @f4 0x14261dfa0
namespace ns_bnet_DownloadFlow_SendChunk {
extern void* (__cdecl *bnet_impl_Memory_s_allocator)(unsigned __int64);


namespace bnet
{
enum class BNetError : unsigned __int64 {};

struct HttpResponseText
{
    HttpResponseText() : uiLength(0) { text[0] = '\0'; }
    unsigned __int64 uiLength;
    char text[0x208];
};

struct HttpResponseInfo
{
    HttpResponseInfo() : iStatus(-1), unknown004(-1) {}
    int iStatus;
    int unknown004;
    uint8_t unknown008[0x10 - 0x8];
    HttpResponseText message;
    HttpResponseText context;
};

struct IDownloader { uint8_t unknown000[0xf0]; };

namespace _impl
{
struct Mutex { uint8_t m_criticalSection[0x28]; };
struct SharedMutex { uint8_t unknown000[0x10]; Mutex mutex; };
}
}

// src: reasoned from the placement allocation and constructor failure cleanup
namespace operator_delete_void_void
{
struct PlacementAllocator
{
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void* apPtr, void* apMem);
};
}

namespace bnet_FileChunk_ctor
{
struct FileChunk : operator_delete_void_void::PlacementAllocator
{
    FileChunk(bnet::IDownloader* apDownloader, unsigned char* apBuffer, unsigned __int64 auiChunkSize, unsigned __int64 auiRemaining, bnet::_impl::SharedMutex* apSharedMutex);

    bnet::IDownloader* m_fileDownloader;
    bnet::_impl::SharedMutex* m_fileDownloaderMutex;
    unsigned char* m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;
};
}

namespace bnet
{
using bnet_FileChunk_ctor::FileChunk;

class BaseCallback;

template <class ObjectType>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(ObjectType* apPtr, void (*apDeleter)(ObjectType*)) : m_ptr(apPtr), m_deleter(apDeleter) {}
    ~UniquePtr() { if (m_deleter) m_deleter(m_ptr); }


    UniquePtr& operator=(UniquePtr&& arOther)
    {
        void (*pOldDeleter)(ObjectType*) = m_deleter;
        m_deleter = arOther.m_deleter;
        arOther.m_deleter = pOldDeleter;
        ObjectType* pOldObject = m_ptr;
        m_ptr = arOther.m_ptr;
        arOther.m_ptr = pOldObject;
        if (pOldDeleter)
            pOldDeleter(pOldObject);
        arOther.m_ptr = 0;
        return *this;
    }

    ObjectType* operator->() const { return m_ptr; }
    ObjectType* m_ptr;
    void (*m_deleter)(ObjectType*);
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call();
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual BNetError GetError() const;
};

template <class Stored, class Argument>
class Callback : public BaseCallback
{
public:
    void SetResult(Stored&& arVal)
    {
        bHasStored = true;
        stored = std::move(arVal);
    }
    uint8_t unknown008[0x10 - 0x8];
    bool bHasStored;
    uint8_t unknown011[0x18 - 0x11];
    Stored stored;
};

class CallbackProvider
{
public:
    virtual ~CallbackProvider();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>> unknownVirtual020();
};

class ChunkSender
{
public:
    virtual ~ChunkSender();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018(UniquePtr<BaseCallback>&&);
};

class DownloadFlow
{
    void SendChunk();

    uint8_t unknown000[0x1a0];
    IDownloader downloader;
    unsigned char* pBuffer;
    uint8_t unknown298[0x2a0 - 0x298];
    unsigned __int64 uiChunkSize;
    ChunkSender* pSender;
    CallbackProvider* pCallbackProvider;
    uint8_t unknown2b8[0x2d8 - 0x2b8];
    unsigned __int64 uiRemaining;
    uint8_t unknown2e0[0x1500 - 0x2e0];
    FileChunk* pCurrentChunk;
    uint8_t unknown1508[0x101930 - 0x1508];
    _impl::SharedMutex* pSharedMutex;
};
}

using namespace bnet;

void bnet_DownloadFlow_CompleteWithError(DownloadFlow* apFlow, BNetError aError, const HttpResponseInfo& arInfo);
void bnet_impl_Mutex_lock(_impl::Mutex* apMutex);
void bnet_impl_Mutex_unlock(_impl::Mutex* apMutex);
UniquePtr<BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_21(UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>>&& arCallback);
void DefaultDeleteFileChunk(FileChunk* apChunk);

struct ScopedLock
{
    _impl::SharedMutex* m_mutex;
    explicit ScopedLock(_impl::SharedMutex* apMutex) : m_mutex(apMutex) { if (m_mutex) bnet_impl_Mutex_lock(&m_mutex->mutex); }
    ~ScopedLock() { if (m_mutex) bnet_impl_Mutex_unlock(&m_mutex->mutex); }
};

static inline void DispatchCallback(ChunkSender* apSender, UniquePtr<BaseCallback>&& arCallback)
{
    if (apSender)
        apSender->unknownVirtual018(std::move(arCallback));
    else
        arCallback->Call();
}

UniquePtr<FileChunk> bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(FileChunk* apPtr)
{
    try
    {
        return UniquePtr<FileChunk>(apPtr, apPtr ? &DefaultDeleteFileChunk : 0);
    }
    catch (...)
    {
        if (apPtr)
            DefaultDeleteFileChunk(apPtr);
        throw;
    }
}

// src: PDB 1.10.155
void DownloadFlow::SendChunk()
{
    UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>> spCallback = pCallbackProvider->unknownVirtual020();
    if (uiRemaining < uiChunkSize)
    {
        HttpResponseInfo info;
        bnet_DownloadFlow_CompleteWithError(this, static_cast<BNetError>(0x17000000000005ULL), info);
        return;
    }

    uiRemaining -= uiChunkSize;
    {
        ScopedLock guard(pSharedMutex);
        if (pCurrentChunk)
            pCurrentChunk->m_fileDownloader = 0;
    }

    UniquePtr<FileChunk> spChunk = bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(new (bnet_impl_Memory_s_allocator(sizeof(FileChunk))) FileChunk(&downloader, pBuffer, uiChunkSize, uiRemaining, pSharedMutex));

    pCurrentChunk = spChunk.m_ptr;
    spCallback->SetResult(std::move(spChunk));
    DispatchCallback(pSender, bnet_impl_UniquePtrFactory_StaticCast_21(std::move(spCallback)));
}
}   // namespace ns_bnet_DownloadFlow_SendChunk

// @f4 0x14261e1c0
namespace ns_bnet_DownloadFlow_SetFileTransferCompleted {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t {};
}

namespace bnet {

// Length-prefixed string with inline storage.
template <int N>
struct FixedString {
    uint64_t length;                     // +0x00
    char text[N];                        // +0x08
    FixedString() : length(0) { text[0] = 0; }
};

// Status of an HTTP exchange handed to callbacks and error reports.
class HttpResponseInfo {
public:
    int32_t status;                      // +0x00
    int32_t error;                       // +0x04
    uint64_t unk08;                      // +0x08 not identified yet
    FixedString<0x208> message;          // +0x10
    FixedString<0x200> detail;           // +0x220
    HttpResponseInfo() : status(-1), error(-1) {}
};

// Reference-count block shared by the strong and weak pointers.
class RefCount {
public:
    virtual void Destroy();
    virtual void DeleteThis();
    long uses;                           // +0x08
    long weaks;                          // +0x0C
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&weaks, -1) - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&uses, -1) - 1 == 0)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

template <class T>
class SharedPtr {
public:
    T* object;                           // +0x00
    RefCount* count;                     // +0x08
    ~SharedPtr()
    {
        if (count)
            count->Release();
    }
};

template <class T>
class WeakPtr {
public:
    T* object;                           // +0x00
    RefCount* count;                     // +0x08
    SharedPtr<T> bnet_UserProvider_GetUser() const;  // lock
};

// Type-erased owner: an object and the function that destroys it.
struct OwnedRequest {
    void* object;                        // +0x00
    void (*destroy)(void*);              // +0x08
    ~OwnedRequest()
    {
        if (destroy)
            destroy(object);
    }
};

struct OwnedJob {
    void* object;                        // +0x00
    void (*destroy)(void*);              // +0x08
    ~OwnedJob()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

struct JobHandle {
    void* object;                        // +0x00
    void* owner;                         // +0x08
    JobHandle() {}
};

template <class R, class A>
class Callback {
public:
    int64_t id;                          // +0x08
    bool done;                           // +0x10
    uint64_t unk18;                      // +0x18 not identified yet
    A info;                              // +0x20
    Callback() : id(-1), done(false), unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(const A& info) = 0;
};

template <class C, class T>
class CallbackBind : public C {
public:
    typedef void (T::*Method)(const HttpResponseInfo&);
    T* target;                           // +0x448
    Method method;                       // +0x450
    CallbackBind(T* t, Method m) : target(t), method(m) {}
    virtual void Invoke(const HttpResponseInfo& info) { (target->*method)(info); }
};

class Session;
class RequestContext;

}

// HTTP request job. The shared symbol map binds its constructor with integer
// parameters: session, request context, host, path, method, callback.
class C_1426249a0 {
public:
    C_1426249a0(int64_t session, int64_t context, int64_t host, int64_t path, int method,
                int64_t callback);
    uint8_t unk00[0x22668];              // not identified yet
};

namespace bnet {


OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(C_1426249a0* request);
struct JobOwner {
    void* object;                        // +0x00
    JobOwner() : object(0) {}
};
OwnedJob bnet_TransportFactory_Create(const OwnedRequest& request, JobOwner owner);
JobHandle bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const OwnedJob& job);

class Job {
public:
    virtual void JobUnk0();
    uint64_t unk08[2];                   // +0x08 not identified yet
};

class IJobCollection {
public:
    virtual void Add(const JobHandle& job);
    void Queue(const JobHandle& job) { Add(job); }
    uint64_t unk08[0x31];                // +0x08 not identified yet
};

class RequestContext {
public:
    uint64_t unk00[4];                   // not identified yet
};

class DownloadFlow : public Job, public IJobCollection {
public:
    RequestContext context;              // +0x1A8
    WeakPtr<Session> session;            // +0x1C8
    const char* hostBegin;               // +0x1D8
    uint64_t unk1E0;                     // +0x1E0 not identified yet
    const char* hostEnd;                 // +0x1E8
    uint64_t unk1F0;                     // +0x1F0 not identified yet
    char hostEmpty[8];                   // +0x1F8

    const char* Host() const { return hostEnd == hostBegin ? hostEmpty : hostBegin; }
    void CompleteWithError(uint64_t code, HttpResponseInfo* info);
    void OnDownloadStatIncremented(const HttpResponseInfo& info);
    void SetFileTransferCompleted();
};

// Tells the server that the content was downloaded: posts
// /ugc-content/increment-downloads on the session and queues the request as a
// job of this flow; without a live session the flow fails with an error.
// src: SetFileTransferCompleted (class from RTTI bnet::DownloadFlow)
void DownloadFlow::SetFileTransferCompleted()
{
    SharedPtr<Session> live = session.bnet_UserProvider_GetUser();
    Session* active = live.object;
    if (active)
    {
        void (DownloadFlow::*method)(const HttpResponseInfo&) = &DownloadFlow::OnDownloadStatIncremented;
        const char* host = Host();
        CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, DownloadFlow> callback(this, method);
        void* memory = bnet_impl_Memory_s_allocator(sizeof(C_1426249a0));
        Queue(bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (memory) C_1426249a0(
                reinterpret_cast<int64_t>(active), reinterpret_cast<int64_t>(&context),
                reinterpret_cast<int64_t>(host),
                reinterpret_cast<int64_t>("/ugc-content/increment-downloads"), 2,
                reinterpret_cast<int64_t>(&callback))), JobOwner())));
    }
    else
    {
        HttpResponseInfo info;
        CompleteWithError(0x2000000000003ULL, &info);
    }
}

}
}   // namespace ns_bnet_DownloadFlow_SetFileTransferCompleted

// @f4 0x14261e470
namespace ns_bnet_DownloadFlow_StartDecrypt {
// src: PC_PDB_2019 0x14261e470

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* data);

struct SSOString
{
    uint8_t* data;
    uint8_t* end;
    uint64_t unk10;
    uint64_t size;
    uint8_t buffer[0x20];

    ~SSOString()
    {
        if (data != end)
            end = data;
        size = 0;
        if (data != 0)
            bnet_impl_detail_ToValue_ctor_helper(data);
    }
};

struct State
{
    SSOString first;
    SSOString second;
};

struct Owner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    State* state;
    uint64_t unk2e8;
    uint64_t output;
    uint64_t unk2f8;
};

void std_vector_operator_assign_vector_u_char_bnet_impl_StdAllocator_u_char(SSOString* destination, SSOString* source);
int CryptLibrary_Encryptor_StartDecrypt(const uint8_t* first, uint64_t firstSize, const uint8_t* second, void* result);

uint64_t bnet_DownloadFlow_StartDecrypt(Owner* owner)
{
    State* state = owner->state;

    SSOString local;
    local.data = 0;
    local.end = 0;
    local.unk10 = 0;
    local.size = 0;

    SSOString& source = state->second;
    std_vector_operator_assign_vector_u_char_bnet_impl_StdAllocator_u_char(&local, &source);

    if (source.data == source.end) {
        for (uint64_t i = 0; i < source.size; ++i) {
            uint8_t* destination = &local.buffer[0] + i;
            uint8_t* src = source.buffer;
            if (destination != 0)
                *destination = src[i];
        }
    }
    local.size = source.size;

    uint8_t* secondData = local.data != local.end ? local.data : local.buffer;

    SSOString& first = owner->state->first;
    uint64_t firstSize = first.size;
    uint8_t* firstData = first.data != first.end ? first.data : first.buffer;
    uint64_t result = CryptLibrary_Encryptor_StartDecrypt(firstData, firstSize, secondData, &owner->output) != 0 ? 0x15000000000000ull : 0;

    return result;
}
}   // namespace ns_bnet_DownloadFlow_StartDecrypt
