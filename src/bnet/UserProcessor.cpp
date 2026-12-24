// Functions of bnet/UserProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264a1d0
namespace ns_bnet_UserProcessor_ctor {
// src: PC_PDB_2019 0x14264a1d0

namespace bnet
{
	class Job
	{
	public:
		virtual ~Job();
		virtual void Run();
		unsigned long long unk08;
		unsigned long long unk10;
	};

	class IJobCollection
	{
	public:
		virtual void Add();
		virtual void Remove();
	};
}

namespace bnet_Composite_bnet_ta_ThreadSafe_ctor
{
	class Processor : public bnet::Job, public bnet::IJobCollection
	{
	public:
		Processor(void* apOwner, void* apSource);
		unsigned long long unk20;
		unsigned long long unk28;
		unsigned long long unk30;
		unsigned long long unk38;
		unsigned long long unk40;
		unsigned long long unk48;
		unsigned long long unk50;
		unsigned long long unk58;
		unsigned long long unk60;
		unsigned long long unk68;
		unsigned long long unk70;
		unsigned long long unk78;
		unsigned long long unk80;
		unsigned long long unk88;
		unsigned long long unk90;
		unsigned long long unk98;
		unsigned long long unka0;
		unsigned long long unka8;
		unsigned long long unkb0;
		unsigned long long unkb8;
		unsigned long long unkc0;
		unsigned long long unkc8;
		unsigned long long unkd0;
		unsigned long long unkd8;
		unsigned long long unke0;
		unsigned long long unke8;
		unsigned long long unkf0;
		unsigned long long unkf8;
		unsigned long long unk100;
		unsigned long long unk108;
		unsigned long long unk110;
		unsigned long long unk118;
		unsigned long long unk120;
		unsigned long long unk128;
		unsigned long long unk130;
		unsigned long long unk138;
		unsigned long long unk140;
		unsigned long long unk148;
		unsigned long long unk150;
		unsigned long long unk158;
		unsigned long long unk160;
		unsigned long long unk168;
		unsigned long long unk170;
	};
}

namespace bnet_UserProvider_ctor_bnet_User
{
	struct Member178
	{
		Member178(void* apOwner);
		~Member178();
		unsigned long long unk00;
		unsigned long long unk08;
	};
}

namespace bnet_impl_WinSRWMutex_ctor
{
	struct Member188
	{
		Member188();
		~Member188();
		unsigned long long unk00;
	};
}

namespace bnet
{
	class UserProcessor : public bnet_Composite_bnet_ta_ThreadSafe_ctor::Processor
	{
	public:
		UserProcessor(void* apOwner, void* const* apSource);
		virtual ~UserProcessor();
		virtual void Run();
		virtual void Add();
		virtual void Remove();

		bnet_UserProvider_ctor_bnet_User::Member178 kMember178;
		bnet_impl_WinSRWMutex_ctor::Member188 kMember188;
		unsigned long long unk190;
		unsigned char unk198;
		unsigned long long unk1a0;
		void* pSource;  // 1a8
		unsigned int unk1b0;
	};
}

// src: PC_PDB_2019 0x14264a1d0
bnet::UserProcessor::UserProcessor(void* apOwner, void* const* apSource)
	: bnet_Composite_bnet_ta_ThreadSafe_ctor::Processor(apOwner, (void*)apSource)
	, kMember178(apOwner)
	, kMember188()
	, unk190(0)
	, unk198(0)
	, unk1a0(0)
	, pSource(*apSource)
	, unk1b0(0)
{
}
}   // namespace ns_bnet_UserProcessor_ctor

// @f4 0x14264a2f0
namespace ns_bnet_UserProcessor_dtor {
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* apSlot);

namespace bnet {
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    virtual void Destroy();

    char unk08[0x0c - 0x08];
    volatile long lRefCount;
};

// A counted pointer behind one unused word.
template <class T>
class RefPtr {
public:
    ~RefPtr()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->lRefCount) == 0)
            pOld->Destroy();
    }

    void* unk00;
    T* pObject;
};

class Job;
class bnet_UserProcessor_dtor_;
void bnet_UserProcessor_ReleaseUser(bnet_UserProcessor_dtor_* apThis);
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08, field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20[25]; };
struct JobBase_bnet_detail_Composite_dtor : JobStorage, JobCollectionStorage { virtual ~JobBase_bnet_detail_Composite_dtor(); };
template <class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue() {} unsigned __int64 head; };
struct JobQueueSlot { char Storage[0x40]; };
struct JobQueue {
    IProducerConsumerQueue<Job> Interface;
    JobQueueSlot Slots[2];

    ~JobQueue() { eh_vector_destructor_iterator(Slots, sizeof(JobQueueSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor); }
};
// Never the final class, so it has no tables of its own.
struct __declspec(novtable) JobHolder : JobBase_bnet_detail_Composite_dtor { virtual ~JobHolder() {} };
struct __declspec(novtable) QueueJobBase : JobHolder {
    JobQueue Jobs;

    virtual ~QueueJobBase() {}
};

class bnet_UserProcessor_dtor_ : public QueueJobBase {
public:
    virtual ~bnet_UserProcessor_dtor_();

    RefPtr<RefCountedObject> spObject;
};

// src: RTTI 0x14264a2f0 (vtables in the code)
// src: RTTI (a ref-counted object released through its second virtual)
// src: RTTI (an intrusive reference to it)
// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
// src: RTTI (the fixed two-slot producer/consumer job queue)
// src: RTTI (bnet::UserProcessor's base part, destroyed out of line)
// src: RTTI (bnet::UserProcessor)
bnet_UserProcessor_dtor_::~bnet_UserProcessor_dtor_()
{
    bnet_UserProcessor_ReleaseUser(this);
}
}
}   // namespace ns_bnet_UserProcessor_dtor

// @f4 0x14264a730
namespace ns_bnet_UserProcessor_DoAbort {
struct Holder
{
    void* p;
    Holder(void* self);
    ~Holder() { if (p) bnet_impl_WinSRWMutex_unlock(p); }
    static void bnet_impl_WinSRWMutex_unlock(void* p) throw();
};

void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(void* self, Holder* out);
inline Holder::Holder(void* self) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(self, this); }
void bnet_detail_Composite_DoAbort(void* self);
void bnet_UserProcessor_ReleaseUser(void* self);

void bnet_UserProcessor_DoAbort(void* self)
{
    {
        Holder h(self);
        bnet_detail_Composite_DoAbort(self);
    }
    bnet_UserProcessor_ReleaseUser(self);
}
}   // namespace ns_bnet_UserProcessor_DoAbort

// @f4 0x14264a780
namespace ns_bnet_UserProcessor_DoIsCompleted {
struct _RTL_SRWLOCK;

// ReleaseSRWLockShared thunk
void bnet_impl_WinSRWMutex_unlock_shared(_RTL_SRWLOCK* apLock);

namespace bnet
{
    // src: reasoned (a shared hold on an SRW lock, released when it goes out of scope)
    class ReadLockGuard
    {
    public:
        ~ReadLockGuard()
        {
            if (pLock)
                bnet_impl_WinSRWMutex_unlock_shared(pLock);
        }

        _RTL_SRWLOCK* pLock;
    };

    class User;

    // src: RTTI (bnet::UserProcessor, reduced)
    class UserProcessor
    {
    public:
        virtual bool DoIsCompleted();

        ReadLockGuard bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock();              // shared lock on the processor state
        bool bnet_detail_Composite_DoIsCompleted();                       // whether the processor is running
        std::shared_ptr<User> GetUser();      // the current user

        char unk08[0x1b0 - 0x08];
        int iPendingRequests;   // 1b0
    };

    // src: RTTI (vtable slot 5 of bnet::UserProcessor): true when the processor runs, has nothing pending and no
    // user yet
    bool UserProcessor::DoIsCompleted()
    {
        bool bRunning;
        {
            ReadLockGuard kLock = bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock();
            bRunning = bnet_detail_Composite_DoIsCompleted();
        }
        if (bRunning && iPendingRequests == 0)
            return GetUser().get() == 0;
        return false;
    }
}
}   // namespace ns_bnet_UserProcessor_DoIsCompleted

// @f4 0x14264a8a0
namespace ns_bnet_UserProcessor_DoPump {
namespace bnet {
class InternalUser;
class BaseCallback;
class NetworkLoop;

template<class T> struct UniquePtr {
    T* object;
    void (*destroy)(void*);
};

class Job {
public:
    virtual ~Job();
    virtual void bnet_Job_DoStart(); // Called once before the first update.
    virtual void Tick(); // guessed name for Job slot 2
    // Field names are guesses from the Job dispatch at 0x142642890.
    std::atomic<uint64_t> error;
    std::atomic<uint32_t> started;
    std::atomic<uint32_t> errorReported;
};
class IJobCollection {
public:
    virtual void Submit(UniquePtr<Job> job); // guessed name
};

namespace ta { struct ThreadSafe; }
namespace _impl {
template<class T> class StdAllocator {};
template <class T, unsigned N, bool B, class A>
class FixedVector
{
public:
    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
template <unsigned N, bool B1, bool B2, class A>
class FixedString
{
public:
    uint64_t uiUnknown00; // meaning unknown
    size_t length;
    char text[N]; // inline character storage
};
}

template<class T, class Policy> class ProducerConsumerQueue {
    virtual void SwapBuffers(); // guessed name
    unsigned readIndex;
    struct Buffer {
        CRITICAL_SECTION lock;
        std::vector<T> items;
    };
    Buffer buffers[2]; // Producer and consumer each use one buffer.
};

template<class Policy> class Composite : public Job, public IJobCollection {
    typedef UniquePtr<Job> JobPtr;
    _impl::FixedVector<JobPtr, 10, true, _impl::StdAllocator<JobPtr> > jobs;
    SRWLOCK lock;
    ProducerConsumerQueue<JobPtr, Policy> pending;
};

// Field names in the network and session layouts are inferred.
struct SessionRefreshState {
    int64_t deadline;
    bool expired;
};
class UserProcessor : public Composite<ta::ThreadSafe> {
    std::weak_ptr<InternalUser> user;
    SRWLOCK userLock;
    SessionRefreshState refreshState;
public:
    void bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_DoPump();
    std::shared_ptr<InternalUser> GetUser();
    virtual void Tick() override;
};

}

template<class C, size_t N> struct InlineString { // guessed name
    C* first;
    C* last;
    C* limit;
    size_t length;
    C text[N]; // Character storage includes the terminator.
};

struct ServerConnectionInfo {
    InlineString<wchar_t, 128> host;
    InlineString<wchar_t, 128> uiUnknown120; // meaning unknown
    uint16_t port;
    bool secure;
    uint32_t uiUnknown244; // meaning unknown
    InlineString<char, 2048> path;
};
class ConnectionInfo {
    ServerConnectionInfo servers[20]; // Indexed by BNetServer in SetServer.
    uint64_t uiUnknownD020; // meaning unknown; the record copy at 0x142643d80 does not touch it
};

namespace bnet {
struct NetworkSettings {
    ConnectionInfo connections;
    std::bitset<20> enabledServers;
    int loopSleepMilliseconds;
    class Network* uiUnknownD030; // meaning unknown
    class Network* uiUnknownD038; // meaning unknown
    class Network* uiUnknownD040; // meaning unknown
};
struct NetworkLoops {
    NetworkSettings settings;
    size_t count;
    NetworkLoop* loops;
};

struct NetworkError { // guessed name for the queued code and message
    uint64_t code;
    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > message;
};
template<class T> class IDispenser { virtual UniquePtr<T> Dispense(); }; // guessed name
class IHttpConnectionProvider { virtual bool CanConnect(uint32_t id); }; // guessed name
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection {
    _impl::FixedVector<NetworkError, 3, true, _impl::StdAllocator<NetworkError> > errors;
    CRITICAL_SECTION errorLock;
    bool wsaInitialized;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
    uint64_t transportOption;
    bool hasTransportOption;
    ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe> jobs;
    size_t nextJob;
    CRITICAL_SECTION jobsLock;
    NetworkSettings settings;
    NetworkLoops loops;
    UniquePtr<BaseCallback> callback;
    uint64_t uiUnknown1A5C0; // meaning unknown
    long uiUnknown1A5C8; // meaning unknown
public:
    long uiUnknown1A5CC; // meaning unknown
};
class InternalBNet : public Network {};
}

extern bnet::InternalBNet* bnet_g_bnet;
void bnet_UserProcessor_SessionProcessor_OnPump(bnet::SessionRefreshState*, bnet::UserProcessor*, bnet::InternalUser*, int64_t);

// src: reasoned from the Job dispatch at 0x142642890 and the UserProcessor vtable, slot 2
void bnet::UserProcessor::Tick()
{
    bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_DoPump();
    std::shared_ptr<InternalUser> currentUser = GetUser();
    if (currentUser && _InterlockedOr(&bnet_g_bnet->uiUnknown1A5CC, 0) == 0)
    {
        const std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
        bnet_UserProcessor_SessionProcessor_OnPump(&refreshState, this, currentUser.get(), now.time_since_epoch().count());
    }
}
}   // namespace ns_bnet_UserProcessor_DoPump

// @f4 0x14264ab70
namespace ns_bnet_UserProcessor_ReleaseUser {
struct RefObject
{
    virtual void vf0();
    virtual void vf1();
    uint32_t pad8; // +0x8
    long refCount; // +0xc
};

struct Processor
{
    uint8_t pad0[0x178]; // +0x0
    void* previous; // +0x178
    RefObject* current; // +0x180
    void* lock; // +0x188
};

void bnet_impl_WinSRWMutex_lock(void*);
void bnet_impl_WinSRWMutex_unlock(void*);

struct ScopedLock
{
    void* lock; // +0x0
    ScopedLock(void* p) : lock(p) { if (p) bnet_impl_WinSRWMutex_lock(p); }
    ~ScopedLock() { if (lock) bnet_impl_WinSRWMutex_unlock(lock); }
};

void bnet_UserProcessor_ReleaseUser(Processor* self)
{
    ScopedLock guard((uint8_t*)self + 0x188);
    RefObject* user = self->current;
    if (user != nullptr)
    {
        if (_InterlockedDecrement(&user->refCount) == 0)
        {
            user->vf1();
        }
    }
    self->current = nullptr;
    self->previous = nullptr;
}
}   // namespace ns_bnet_UserProcessor_ReleaseUser
