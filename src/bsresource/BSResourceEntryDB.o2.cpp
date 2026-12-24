// Functions of bsresource/BSResourceEntryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141b6d030
namespace ns_BSResource_EntryBase_dtor {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void BSResource_EntryBase_dtor(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long value = refCounted->refCount;
        long newRef;
        long previous;
        do
        {
            previous = value;
            newRef = previous - 0x1000;
            value = _InterlockedCompareExchange(&refCounted->refCount, newRef, previous);
        } while (value != previous);
        if ((newRef & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
}
}   // namespace ns_BSResource_EntryBase_dtor

// @f4 0x141b6d070
namespace ns_BSResource_IEntryDB_PostFlushNotify_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};
extern void* BSResource_IEntryDB_PostFlushNotify_vftable[];

Object* BSResource_IEntryDB_PostFlushNotify_ctor(Object* apThis)
{
	apThis->pVtable = BSResource_IEntryDB_PostFlushNotify_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_ctor

// @f4 0x141b6d090
namespace ns_BSResource_IEntryDB_PostFlushNotify_dtor {
// The destructor of BSResource::IEntryDB::PostFlushNotify: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
namespace IEntryDB {
// src: RTTI
class PostFlushNotify {
public:
    virtual ~PostFlushNotify();
};
}
}

BSResource::IEntryDB::PostFlushNotify::~PostFlushNotify()
{
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_dtor

// @f4 0x141b6d0b0
namespace ns_BSResource_IEntryDB_PostFlushNotify_TryAbort {
// src: reasoned layout: a state word at +8
struct Notify {
    void* vtable;           // 00
    volatile long state;    // 08
};

// src: reasoned; claims the state (0 to 1) atomically; true when this call claimed it. Name unknown.
bool BSResource_IEntryDB_PostFlushNotify_TryAbort(Notify* notify)
{
    return _InterlockedCompareExchange(&notify->state, 1, 0) == 0;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_TryAbort

// @f4 0x141b6d0d0
namespace ns_BSResource_IEntryDB_PostFlushNotify_Aborted {
// src: reasoned layout: a state word at +8
struct Notify {
    void* vtable;           // 00
    volatile long state;    // 08
};

// src: reasoned; marks the state done (2) after a full fence. Name unknown.
void BSResource_IEntryDB_PostFlushNotify_Aborted(Notify* notify)
{
    _mm_mfence();
    notify->state = 2;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_Aborted

// @f4 0x141b6d0f0
namespace ns_BSResource_IEntryDB_ctor {
extern uint8_t BSResource_IEntryDB_vftable[];

uint64_t * BSResource_IEntryDB_ctor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(BSResource_IEntryDB_vftable);
  *(uint32_t *)(argument1 + 1) = 0;
  argument1[2] = 0;
  argument1[3] = (uint64_t)(argument1 + 2);
  *(uint32_t *)(argument1 + 4) = 0;
  argument1[5] = 0;
  argument1[6] = (uint64_t)(argument1 + 5);
  *(uint32_t *)(argument1 + 7) = 0;
  argument1[8] = 0;
  argument1[9] = (uint64_t)(argument1 + 8);
  *(uint32_t *)(argument1 + 10) = 0;
  argument1[0xb] = 0;
  argument1[0xc] = (uint64_t)(argument1 + 0xb);
  *(uint32_t *)(argument1 + 0xd) = 0;
  argument1[0xe] = 0;
  argument1[0xf] = (uint64_t)(argument1 + 0xe);
  *(uint32_t *)(argument1 + 0x10) = 0;
  argument1[0x11] = 0;
  argument1[0x12] = (uint64_t)(argument1 + 0x11);
  *(uint32_t *)(argument1 + 0x13) = 0;
  argument1[0x15] = (uint64_t)(argument1 + 0x14);
  argument1[0x14] = 0;
  *(uint32_t *)(argument1 + 0x16) = 0;
  argument1[0x17] = 0;
  argument1[0x18] = (uint64_t)(argument1 + 0x17);
  *(uint32_t *)(argument1 + 0x19) = 0;
  return argument1;
}
}   // namespace ns_BSResource_IEntryDB_ctor

// @f4 0x141b6d1a0
namespace ns_BSResource_IEntryDB_dtor {
// The destructor of BSResource::IEntryDB: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
// src: RTTI
class IEntryDB {
public:
    virtual ~IEntryDB();
};
}

BSResource::IEntryDB::~IEntryDB()
{
}
}   // namespace ns_BSResource_IEntryDB_dtor

// @f4 0x141b6d1c0
namespace ns_BSResource_IEntryDB_RegisterPostFlushNotify {
struct Slot
{
    uint8_t bytes[24];
};

struct Table
{
    uint8_t pad00[8];
    Slot slots[8];        // 0x08
};

struct Item
{
    uint8_t pad00[8];
    uint32_t field08;               // 0x08
};

void BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push(Slot* slot) throw();
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

void BSResource_IEntryDB_RegisterPostFlushNotify(Table* table, Item* item, uint32_t index)
{
    item->field08 = 0;
    BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push(&table->slots[index & 7]);
    BSResource_IEntryDB_QRequestQueuedCB_instance();
}
}   // namespace ns_BSResource_IEntryDB_RegisterPostFlushNotify

// @f4 0x141b6d300
namespace ns_BSResource_IEntryDB_ExistsIn {
struct TableOwner;
void ClearTables(TableOwner* owner);

// Holds a table owner for the duration of a lookup.
struct Tables
{
    TableOwner* owner;
};

Tables* BSResource_SDirectory2_GetReader(Tables* tables);
bool BSResource_SDirectory2_Exists(TableOwner* owner, void* key);

struct Object
{
    bool BSResource_IEntryDB_ExistsIn(void* key);
};

bool Object::BSResource_IEntryDB_ExistsIn(void* key)
{
    Tables tables;
    bool result = BSResource_SDirectory2_Exists(BSResource_SDirectory2_GetReader(&tables)->owner, key);
    ClearTables(tables.owner);
    return result;
}
}   // namespace ns_BSResource_IEntryDB_ExistsIn

// @f4 0x141b6d340
namespace ns_BSResource_IEntryDB_MergePrioritiesFromTo {
class Object;

struct Member8_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	Member8_Object k8;
};

void BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute(void*, unsigned int, unsigned int);

void BSResource_IEntryDB_MergePrioritiesFromTo(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->V4();
	BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute(&apThis->k8, (unsigned int)auiArg1, (unsigned int)auiArg2);
}
}   // namespace ns_BSResource_IEntryDB_MergePrioritiesFromTo

// @f4 0x141b6d380
namespace ns_BSResource_IEntryDB_FlushPostFlushNotify {
namespace BSResource {

template <class T>
class EntryQueue
{
public:
    void Join(T* apHead, T** appTail);

    void* head;
    void* tail;
    void* pad;
};

template <class T, unsigned N>
class EntryBucketQueue
{
public:
    EntryQueue<T> buckets[N];
};

class IEntryDB
{
public:
    class PostFlushNotify;

    virtual ~IEntryDB();
    void FlushPostFlushNotify(uint32_t aPriority);

    EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;     // 0x08
};

struct PostFlushLambda
{
    IEntryDB::PostFlushNotify** phead;
    IEntryDB::PostFlushNotify*** pptail;
    uint32_t* uicount;
};

void BSResource_EntryBucketQueue_LooseProcessAbsolute(void* queue, uint32_t aPriority, PostFlushLambda* functor);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

// src: PC_PDB_2019 0x141b6d380
void IEntryDB::FlushPostFlushNotify(uint32_t aPriority)
{
    PostFlushNotify* phead = 0;
    PostFlushNotify** pptail = &phead;
    uint32_t uicount = 0;
    PostFlushLambda process = { &phead, &pptail, &uicount };
    BSResource_EntryBucketQueue_LooseProcessAbsolute(&PostFlushNotifyQueue, aPriority, &process);
    if (uicount) {
        PostFlushNotifyQueue.buckets[aPriority & 7].Join(phead, pptail);
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
}

}
}   // namespace ns_BSResource_IEntryDB_FlushPostFlushNotify

// @f4 0x141b6d410
namespace ns_BSResource_IEntryDB_FlushLoads {
extern "C" __declspec(dllimport) void Sleep(unsigned long);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

struct BSSafeSleep {
    unsigned uiAttempts;
    BSSafeSleep() : uiAttempts(0) {}
    void Wait() {
        if (uiAttempts < 10000) {
            ++uiAttempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template<> struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& arLock) {
        BSSafeSleep sleep;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0))
            sleep.Wait();
        _mm_mfence();
    }
    static void Unlock(BSNonReentrantSpinLock& arLock) {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

namespace BSResource {

class IEntryDB {
public:
    struct NotifyLoadDone {
        virtual void Unk00();
        virtual void Notify();
    };
    struct PostFlushNotify;

    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool ProcessLoad(unsigned auiMaxPriority);
    virtual void Unk20();
    virtual unsigned Unk28();

    struct EntryQueue {
        BSNonReentrantSpinLock Lock;
        PostFlushNotify* pHead;
        PostFlushNotify** ppTail;

        void PushList(PostFlushNotify* apHead, PostFlushNotify** appTail) {
            if (apHead) {
                BSAutoLock<BSNonReentrantSpinLock> lock(Lock);
                *ppTail = apHead;
                ppTail = appTail;
            }
        }
    };
    struct EntryBucketQueue {
        EntryQueue Buckets[8];
        volatile unsigned uiStep;
    };
    EntryBucketQueue PostFlushNotifyQueue;

    unsigned FlushLoads(NotifyLoadDone* apNotify, unsigned auiMaxPriority);
};

}

struct CollectNotify {
    BSResource::IEntryDB::PostFlushNotify** ppHead;
    BSResource::IEntryDB::PostFlushNotify*** pppTail;
    unsigned* puiCount;
};
extern void BSResource_EntryBucketQueue_LooseProcessAbsolute(BSResource::IEntryDB::EntryBucketQueue* apQueue, unsigned auiBucket, const CollectNotify& aFunctor);

// src: PC_PDB_2019 0x141b6d410
unsigned BSResource::IEntryDB::FlushLoads(NotifyLoadDone* apNotify, unsigned auiMaxPriority)
{
    unsigned uiLoaded = Unk28();
    bool bLoaded = true;
    while (bLoaded) {
        bLoaded = ProcessLoad(auiMaxPriority);
        if (bLoaded) {
            if (apNotify)
                apNotify->Notify();
            ++uiLoaded;
        }
    }
    for (unsigned i = 0; i < 8; ++i) {
        PostFlushNotify* pHead = 0;
        PostFlushNotify** ppTail = &pHead;
        unsigned uiCount = 0;
        CollectNotify collect = { &pHead, &ppTail, &uiCount };
        BSResource_EntryBucketQueue_LooseProcessAbsolute(&PostFlushNotifyQueue, i, collect);
        if (uiCount) {
            PostFlushNotifyQueue.Buckets[i % 8].PushList(pHead, ppTail);
            BSResource_IEntryDB_QRequestQueuedCB_instance();
        }
    }
    return uiLoaded;
}
}   // namespace ns_BSResource_IEntryDB_FlushLoads

// @f4 0x141b6d580
namespace ns_BSResource_IEntryDB_LoadIfSameOrBetter {
// src: PC_PDB_2019 0x141b6d580 (BSResource/BSResourceEntryDB.cpp)

namespace BSResource
{
    class IEntryDB;

    // src: PC_PDB_2019 (BSResource::EntryQueue<T>, 0x18 bytes)
    template <class T>
    class EntryQueue
    {
    public:
        void Join(T* apHead, T** apTail);

        char unk00[0x18];
    };

    // The lambda handed to LooseProcessAbsolute: links each pending notification onto a local list.
    // (The real one is an anonymous lambda; it captures the list head, tail and count by reference.)
    template <class T>
    struct CollectEntries
    {
        T*& rpHead;
        T**& rppTail;
        uint32_t& ruiCount;
    };

    // src: PC_PDB_2019 (BSResource::EntryBucketQueue<T, N>)
    template <class T, int N>
    class EntryBucketQueue
    {
    public:
        EntryQueue<T>& GetBucket(uint64_t auiIndex) { return Buckets[auiIndex & (N - 1)]; }

        EntryQueue<T> Buckets[N];
    };

    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        // src: RTTI (BSResource::IEntryDB::PostFlushNotify)
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };

        virtual ~IEntryDB();
        virtual void Unk01();
        virtual void Unk02();
        virtual bool DoLoadIfSameOrBetter(unsigned int aPriority);

        bool LoadIfSameOrBetter(unsigned int aPriority, bool abSignalPostFlushIfEmpty);

        EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 08
    };

    // BSResource::EntryBucketQueue<PostFlushNotify, 8>::LooseProcessAbsolute<lambda>
    void BSResource_EntryBucketQueue_LooseProcessAbsolute(EntryBucketQueue<IEntryDB::PostFlushNotify, 8>* apQueue, uint32_t auiBucket,
                       const CollectEntries<IEntryDB::PostFlushNotify>& arFunc);

    // Raised after notifications were queued for a post-flush.
    extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

    // Loads what is pending at the given priority; when nothing was loaded and asked to, moves the post-flush
    // notifications of every bucket back onto the queue and signals it.
    bool IEntryDB::LoadIfSameOrBetter(unsigned int aPriority, bool abSignalPostFlushIfEmpty)
    {
        bool bLoaded = DoLoadIfSameOrBetter(aPriority);
        if (!bLoaded && abSignalPostFlushIfEmpty)
        {
            for (uint32_t i = 0; i < 8; ++i)
            {
                PostFlushNotify* pHead = 0;
                PostFlushNotify** ppTail = &pHead;
                uint32_t uiCount = 0;
                {
                    CollectEntries<PostFlushNotify> kFunc = { pHead, ppTail, uiCount };
                    BSResource_EntryBucketQueue_LooseProcessAbsolute(&PostFlushNotifyQueue, i, kFunc);
                }
                if (uiCount != 0)
                {
                    PostFlushNotifyQueue.GetBucket(i).Join(pHead, ppTail);
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
                }
            }
        }
        return bLoaded;
    }
}
}   // namespace ns_BSResource_IEntryDB_LoadIfSameOrBetter

// @f4 0x141b6d670
namespace ns_BSResource_IEntryDB_SetRequestQueuedCB {
extern void* BSResource_IEntryDB_QRequestQueuedCB_instance;

// src: reasoned; replaces the global pointer and returns the previous one. Name unknown.
void* BSResource_IEntryDB_SetRequestQueuedCB(void* value)
{
    void* previous = BSResource_IEntryDB_QRequestQueuedCB_instance;
    BSResource_IEntryDB_QRequestQueuedCB_instance = value;
    return previous;
}
}   // namespace ns_BSResource_IEntryDB_SetRequestQueuedCB

// @f4 0x141b6d690
namespace ns_BSResource_IEntryDB_SetThreadOnWaitHandleCB {
extern __declspec(thread) void* IEntryDBThreadData_pOnWaitHandleCB;

// src: reasoned; replaces the thread-local pointer and returns the previous one. Name unknown.
void* BSResource_IEntryDB_SetThreadOnWaitHandleCB(void* value)
{
    void* previous = IEntryDBThreadData_pOnWaitHandleCB;
    IEntryDBThreadData_pOnWaitHandleCB = value;
    return previous;
}
}   // namespace ns_BSResource_IEntryDB_SetThreadOnWaitHandleCB

// @f4 0x141b6d6c0
namespace ns_BSResource_IEntryDB_QIsPrimaryLoadingThread {
extern uint32_t BSResource_IEntryDB_PrimaryLoadingThreadID;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

bool BSResource_IEntryDB_QIsPrimaryLoadingThread()
{
    return GetCurrentThreadId() == BSResource_IEntryDB_PrimaryLoadingThreadID;
}
}   // namespace ns_BSResource_IEntryDB_QIsPrimaryLoadingThread

// @f4 0x141b6d6e0
namespace ns_BSResource_IEntryDB_SetPrimaryLoadingThreadID {
extern uint32_t BSResource_IEntryDB_PrimaryLoadingThreadID;

// Sets the global value.
void BSResource_IEntryDB_SetPrimaryLoadingThreadID(uint32_t value)
{
    BSResource_IEntryDB_PrimaryLoadingThreadID = value;
}
}   // namespace ns_BSResource_IEntryDB_SetPrimaryLoadingThreadID

// @f4 0x141b6d6f0
namespace ns_BSResource_IEntryDB_QCanRequestWait {
extern uint32_t BSResource_IEntryDB_PrimaryLoadingThreadID;
extern uint8_t BSResource_IEntryDB_bPrimaryLoadingThreadActive;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

bool BSResource_IEntryDB_QCanRequestWait()
{
    if (BSResource_IEntryDB_bPrimaryLoadingThreadActive != 0) {
        if (GetCurrentThreadId() != BSResource_IEntryDB_PrimaryLoadingThreadID) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSResource_IEntryDB_QCanRequestWait

// @f4 0x141b6da10
namespace ns_BSResource_EntryDBBaseUtil_DemandEntryAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template<class T> class BSTAtomicValue {
public:
    T Value;
    typedef volatile long InterlockedWord;
    T load() const { return Value; }
    T compareExchange(T expected, T desired) {
        return _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&Value), desired, expected);
    }
};

struct BSSafeSleep {
    unsigned retries;

    BSSafeSleep() : retries(0) {}
    void Wait() {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

namespace BSResource {
enum ErrorCode : unsigned { Success, NotExist };
class StreamBase {
public:
    virtual ~StreamBase();
    unsigned uiTotalSize;
    unsigned uiFlags;

    unsigned IncRef() {
        unsigned observed = uiFlags;
        unsigned previous, next;
        do {
            previous = observed;
            next = previous + 0x1000;
            observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, previous);
        } while (observed != previous);
        return next >> 12;
    }

    unsigned DecRef() {
        unsigned observed = uiFlags;
        unsigned previous, next;
        do {
            previous = observed;
            next = previous - 0x1000;
            observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), next, previous);
        } while (observed != previous);
        return next >> 12;
    }
};

class Stream : public StreamBase {};
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
    typedef BSResource::Stream Stream;
public:
    Stream* pPtr;
    void reset(Stream* next) {
        if (next != pPtr) {
            Stream* old = pPtr;
            if (next) next->IncRef();
            pPtr = next;
            if (old && old->DecRef() == 0)
                delete old;
        }
    }
};

namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
struct FileID { unsigned uiFile, uiExt; };
struct ID : FileID { unsigned uiDir; };
class Location;
struct EntryBase {
    enum : unsigned { stateMask = 0x70000000, payloadMask = 0x07ffffff };
    ID NameID;
    BSTAtomicValue<volatile unsigned> Ctrl;
    StreamPtr pStream;
};
struct EntryDBBaseUtil {
    enum RequestAction { NoAction, Load };
    ErrorCode DemandEntryAction(const char*, EntryBase*, StreamPtr&, RequestAction&, bool) const;
    static ErrorCode GetOrCreateEntryStream(EntryBase*, const char*, Location*, StreamPtr&);

    Location* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

// src: PC_PDB_2019 0x141b6da10
ErrorCode EntryDBBaseUtil::DemandEntryAction(const char* apNameText, EntryBase* apEntry,
    StreamPtr& arspStream, RequestAction& arResult, bool abSearchIfNoStream) const {
    BSSafeSleep wait;
    bool finished = false;
    ErrorCode result = NotExist;
    unsigned expected = apEntry->Ctrl.load();
    unsigned state = expected & EntryBase::stateMask;
    unsigned current = expected;
    do {
        if (state == 0 || state == 0x50000000 || state == 0x20000000 || state == 0x10000000) {
            auto& control = apEntry->Ctrl;
            expected &= 0x7fffffff;
            unsigned reserved = (expected & EntryBase::payloadMask) | 0xa0000000;
            current = control.compareExchange(expected, reserved);
            if (current == expected) {
                Stream* existing = apEntry->pStream.pPtr;
                if (existing) {
                    arspStream.reset(existing);
                    result = Success;
                    arResult = Load;
                    finished = true;
                } else if (abSearchIfNoStream && GetOrCreateEntryStream(apEntry, apNameText,
                        pRootLocation, arspStream) == Success) {
                    result = Success;
                    arResult = Load;
                    finished = true;
                } else {
                    unsigned previous = reserved;
                    for (;;) {
                        unsigned released = (previous & EntryBase::payloadMask) | 0x50000000;
                        current = control.compareExchange(previous, released);
                        if (current == previous)
                            break;
                        wait.Wait();
                        previous = current;
                    }
                    arResult = NoAction;
                    finished = true;
                }
            } else {
                wait.Wait();
            }
        } else if (state == 0x30000000 || state == 0x40000000) {
            result = Success;
            arResult = NoAction;
            finished = true;
        } else if (state == 0x70000000) {
            wait.Wait();
            current = apEntry->Ctrl.load();
        }
        expected = current;
        state = current & EntryBase::stateMask;
    } while (!finished);
    return result;
}

}
}   // namespace ns_BSResource_EntryDBBaseUtil_DemandEntryAction

// @f4 0x141b6dca0
namespace ns_BSResource_EntryDBBaseUtil_PostDemandEntryAction {
template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

struct EntryDBBaseUtil
{
    static void PostDemandEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6dca0
void EntryDBBaseUtil::PostDemandEntryAction(EntryBase* apEntry)
{
    unsigned int uiOld = apEntry->uiCtrl.value;
    for (;;)
    {
        unsigned int uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x30000000u);
        if (uiPrev == uiOld)
            break;
        uiOld = uiPrev;
    }
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_PostDemandEntryAction

// @f4 0x141b6dd10
namespace ns_BSResource_EntryDBBaseUtil_GetOrCreateEntryStream {
struct CallerContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct LookupResult
{
    void* unk00;
};

struct Handler
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18(void* value, void* state, void** context, bool flag, void* extra);
};

extern uint8_t BSResource_AllowRuntimeStreamCreation;

void BSTSmartPointer_operator_assign_TESDataHandler_3(void* context, void* state);
bool BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* callContext);
bool BSResource_SDirectory2_Retrieve_BSResourceArchive2_2(void* target, CallerContext* context, void* state);
LookupResult* BSResource_SDirectory2_GetReader(void** callContext);

int BSResource_EntryDBBaseUtil_GetOrCreateEntryStream(CallerContext* context, void* value, Handler* handler, void* state)
{
    int result = 1;
    void* callContext;

    LookupResult* lookup = BSResource_SDirectory2_GetReader(&callContext);
    bool found = BSResource_SDirectory2_Retrieve_BSResourceArchive2_2(lookup->unk00, context, state);
    BSResource_SDirectory2_HandlePolicy_ReleaseReader(callContext);

    if (found)
    {
        result = 0;
    }
    else if (BSResource_AllowRuntimeStreamCreation != 0 && handler != 0)
    {
        callContext = 0;
        if (value != 0)
            result = handler->unk18(value, state, &callContext, false, 0);
        else
            result = 2;
    }

    BSTSmartPointer_operator_assign_TESDataHandler_3(&context->unk10, state);
    return result;
}
}   // namespace ns_BSResource_EntryDBBaseUtil_GetOrCreateEntryStream

// @f4 0x141b6dde0
namespace ns_BSResource_EntryDBBaseUtil_LoadEntryFromQueueAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template<class T> class BSTAtomicValue {
public:
    T Value;
    typedef volatile long InterlockedWord;
    T load() const { return Value; }
    T compareExchange(T expected, T desired) {
        return _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&Value), desired, expected);
    }
};

struct BSSafeSleep {
    unsigned retries;

    BSSafeSleep() : retries(0) {}
    void Wait() {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

namespace BSResource {
enum ErrorCode : unsigned { Success, NotExist };
class Stream;
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
    typedef BSResource::Stream Stream;
public:
    Stream* pPtr;
    const BSTSmartPointer& operator=(const BSTSmartPointer&);
};

namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
struct FileID { unsigned uiFile, uiExt; };
struct ID : FileID { unsigned uiDir; };
class Location;
struct EntryBase {
    enum : unsigned { stateMask = 0x70000000, payloadMask = 0x07ffffff };
    ID NameID;
    BSTAtomicValue<volatile unsigned> Ctrl;
    StreamPtr pStream;
};
struct EntryDBBaseUtil {
    enum LoadFromQueueAction { NoAction, Release, Load };
    LoadFromQueueAction LoadEntryFromQueueAction(const char*, EntryBase*, StreamPtr&, bool);
    static ErrorCode GetOrCreateEntryStream(EntryBase*, const char*, Location*, StreamPtr&);

    Location* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

// src: PC_PDB_2019 0x141b6dde0
EntryDBBaseUtil::LoadFromQueueAction EntryDBBaseUtil::LoadEntryFromQueueAction(
    const char* apNameText, EntryBase* apEntry, StreamPtr& arspStream, bool abSkipIfBusy) {
    unsigned expected = apEntry->Ctrl.load();
    BSSafeSleep wait;
    LoadFromQueueAction action = NoAction;
    bool finished = false;
    unsigned current = expected;
    unsigned state = expected & EntryBase::stateMask;
    while (!finished) {
        if (bAllowDeadLoadSkipping && (expected == 0x10000001 || expected == 0x20000001)) {
            current = apEntry->Ctrl.compareExchange(expected, 0);
            finished = current == expected;
        } else if (expected == 0x30000001) {
            current = apEntry->Ctrl.compareExchange(expected, 0x40000000);
            if (current == expected) {
                action = Release;
                finished = true;
            }
        } else if (state == 0x10000000 || state == 0x20000000) {
            auto& control = apEntry->Ctrl;
            expected &= 0x7fffffff;
            unsigned reserved = (expected & EntryBase::payloadMask) | 0xa0000000;
            current = control.compareExchange(expected, reserved);
            if (current == expected) {
                if (apEntry->pStream.pPtr) {
                    arspStream = apEntry->pStream;
                    action = Load;
                    finished = true;
                } else if (GetOrCreateEntryStream(apEntry, apNameText, pRootLocation, arspStream) == Success) {
                    action = Load;
                    finished = true;
                } else {
                    unsigned previous = reserved;
                    for (;;) {
                        unsigned released = ((previous & EntryBase::payloadMask) - 1) | 0x50000000;
                        current = control.compareExchange(previous, released);
                        if (current == previous)
                            break;
                        wait.Wait();
                        previous = current;
                    }
                    finished = true;
                }
            } else if (abSkipIfBusy && (current & 0x80000000)) {
                unsigned previous = current;
                current = control.compareExchange(previous, previous - 1);
                finished = current == previous;
            } else {
                wait.Wait();
            }
        } else if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
            unsigned released = ((expected & EntryBase::payloadMask) - 1) | state;
            current = apEntry->Ctrl.compareExchange(expected, released);
            finished = current == expected;
        }
        expected = current;
        state = current & EntryBase::stateMask;
    }
    return action;
}

}
}   // namespace ns_BSResource_EntryDBBaseUtil_LoadEntryFromQueueAction
