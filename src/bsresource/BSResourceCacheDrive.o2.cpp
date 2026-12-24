// Functions of bsresource/BSResourceCacheDrive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x141b88680
namespace ns_BSResource_ICacheDriveOp_dtor {
// The destructor of BSResource::ICacheDriveOp: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
// src: RTTI
class ICacheDriveOp {
public:
    virtual ~ICacheDriveOp();
};
}

BSResource::ICacheDriveOp::~ICacheDriveOp()
{
}
}   // namespace ns_BSResource_ICacheDriveOp_dtor

// @f4 0x141b886a0
namespace ns_BSResource_QCacheEventSource {
extern char BSResource_CacheEventSource;

class BGSProcedureRangeExecState
{
public:
    const void* BSResource_QCacheEventSource() const;
};

const void* BGSProcedureRangeExecState::BSResource_QCacheEventSource() const
{
    return &BSResource_CacheEventSource;
}
}   // namespace ns_BSResource_QCacheEventSource

// @f4 0x141b886b0
namespace ns_BSResource_CacheDrive_Message {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Message()
{
}
}   // namespace ns_BSResource_CacheDrive_Message

// @f4 0x141b886c0
namespace ns_BSResource_CacheDrive_VMessage {
void BSResource_CacheDrive_VMessage(const char* apFormat, ...)
{
}
}   // namespace ns_BSResource_CacheDrive_VMessage

// @f4 0x141b886e0
namespace ns_BSResource_CacheDrive_ctor_bool {
bool BSResource_CacheDrive_SetupDrive(uint8_t driveIndex);

namespace BSResource
{
// src: RTTI
class CacheDrive
{
public:
    explicit CacheDrive(uint8_t driveIndex);
    virtual ~CacheDrive();

private:
    class Impl; // src: RTTI

    struct ImplHandle // src: reasoned name, handle for the cache implementation
    {
        Impl* impl;

        ImplHandle() : impl(nullptr) {}
    };

    bool mounted; // src: reasoned name, initially clear location state
    ImplHandle impl;
    uint32_t blockSize; // src: reasoned name, default cache block size
    uint64_t cacheSize; // src: reasoned name, initially empty cache
    uint32_t entryCount; // src: reasoned name, initially empty cache
    bool active; // src: reasoned name, initially clear cache state
    bool available; // src: reasoned name, state queried for the drive
};

// src: RTTI class name and constructor initialization
CacheDrive::CacheDrive(uint8_t driveIndex)
    : mounted(false), blockSize(64 * 1024), cacheSize(0), entryCount(0), active(false),
      available(BSResource_CacheDrive_SetupDrive(driveIndex))
{
}
}
}   // namespace ns_BSResource_CacheDrive_ctor_bool

// @f4 0x141b88730
namespace ns_BSResource_CacheDrive_ctor_u_int_bool_bool {
bool BSResource_CacheDrive_SetupDrive(bool enable);

namespace BSResource
{
    class Location
    {
    public:
        Location() : unk08(false) {}

        virtual void* DeleteThis(uint32_t flags);

        bool unk08;  // 08
    };

    class CacheDrive : public Location
    {
    public:
        CacheDrive(uint32_t maxSize, bool readOnly, bool enable);

        virtual void* DeleteThis(uint32_t flags);

        struct Pointer
        {
            Pointer() : object(0) {}

            void* object;
        };

        Pointer unk10;    // 10
        uint32_t unk18;   // 18

        void* unk20;      // 20
        uint32_t unk28;   // 28

        bool unk2C;       // 2C
        bool unk2D;       // 2D
    };

    CacheDrive::CacheDrive(uint32_t maxSize, bool readOnly, bool enable)  // src: RTTI
        : unk18(maxSize), unk20(0), unk28(0), unk2C(readOnly), unk2D(BSResource_CacheDrive_SetupDrive(enable))
    {
    }
}
}   // namespace ns_BSResource_CacheDrive_ctor_u_int_bool_bool

// @f4 0x141b88780
namespace ns_BSResource_CacheDrive_dtor {
extern "C" void* BSResource_CacheDrive_vftable;
extern "C" void* BSResource_Location_vftable;
extern "C" void* lambda_b53adc36_operator_call_data;

struct RefCounted {
    void* vtable;
    uint8_t unk08[0x48];
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[7];
    RefCounted* unk10;
};

extern "C" void BSResource_CacheDrive_dtor(Cls* self)
{
    self->vtable = &BSResource_CacheDrive_vftable;
    RefCounted* p = self->unk10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    bool flag = self->unk08 != 0;
    self->vtable = &BSResource_Location_vftable;
    if (flag) {
        reinterpret_cast<void(__fastcall*)(void*)>(lambda_b53adc36_operator_call_data)(self);
    }
}
}   // namespace ns_BSResource_CacheDrive_dtor

// @f4 0x141b888e0
namespace ns_BSResource_CacheDrive_Pause {
// src: PC_PDB_2019 0x141b888e0
namespace BSResource {
class CacheDrive {
    struct Impl {
        virtual ~Impl();
        char cacheState[0x48];
        volatile long refCount;
        char workerState[0x1c];
        volatile unsigned status;
        void Pause(bool blocking);
        void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
    };
    char locationBase[16];
    Impl* spImpl;
public:
    void Pause(bool blocking);
};
void CacheDrive::Pause(bool blocking) {
    if (spImpl) {
        if (spImpl->status == 4) {
            Impl* old = spImpl;
            if (old) {
                spImpl = 0;
                old->Release();
            }
        } else
            spImpl->Pause(blocking);
    }
}
}
}   // namespace ns_BSResource_CacheDrive_Pause

// @f4 0x141b88930
namespace ns_BSResource_CacheDrive_Resume {
class Job {
public:
    virtual ~Job();

    void BSResource_CacheDrive_Impl_Resume();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    long refCount;
    uint32_t unk54;
    void* unk58;
    void* unk60;
    void* unk68;
    volatile uint32_t state;  // updated atomically by the job threads
};

// Counted pointer to a job.
struct JobPointer {
    void Clear()
    {
        Job* old = object;
        if (old) {
            object = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }

    Job* object;
};

struct JobHandle {
    void* unk00;
    void* unk08;
    JobPointer job;

    void BSResource_CacheDrive_Resume();
};

// Drops the job once it has finished (state 4); otherwise signals it.
void JobHandle::BSResource_CacheDrive_Resume()
{
    if (job.object) {
        if (job.object->state == 4)
            job.Clear();
        else
            job.object->BSResource_CacheDrive_Impl_Resume();
    }
}
}   // namespace ns_BSResource_CacheDrive_Resume

// @f4 0x141b88980
namespace ns_BSResource_CacheDrive_Exit {
typedef void* HANDLE;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE, DWORD);
// Object whose flag is raised when the thread is asked to quit.  src: reasoned name
struct Waiter {
    char    pad00[0x38];
    uint8_t flag;       // +0x38
};
struct Thread;
// Virtual table of the thread object (first slot releases it).  src: reasoned name
struct ThreadVtbl {
    void (*destroy)(Thread*, int);
};
// Worker thread.  src: reasoned name
struct Thread {
    ThreadVtbl*      vtbl;        // +0x00
    char             pad08[0x48];
    volatile long    refcount;    // +0x50
    char             pad54[0x0c];
    HANDLE           waitHandle;  // +0x60
    Waiter*          waiter;      // +0x68
    volatile uint32_t state;      // +0x70
};
// Owner of a thread reference.  src: reasoned name
struct Holder {
    char    pad00[0x10];
    Thread* thread;     // +0x10
};
void BSResource_CacheDrive_Impl_Resume(Thread*);
void BSThread_Close(Thread*);
// Drops one reference to the thread and clears the owner slot.
static __forceinline void ReleaseThread(Thread* t, Holder* h)
{
    if (!t)
        return;
    h->thread = NULL;
    if (_InterlockedDecrement(&t->refcount) == 0)
        return t->vtbl->destroy(t, 1);
    return;
}
// Releases the thread held by the owner, shutting it down when it is
// still running.  src: reasoned name
void BSResource_CacheDrive_Exit(Holder* self)
{
    if (!self->thread)
        return;
    if (self->thread->state == 4) {
        ReleaseThread(self->thread, self);
        return;
    }
    // Live thread: signal it, wait for it and shut it down.
    Thread* t = self->thread;
    BSResource_CacheDrive_Impl_Resume(t);
    if (t->waiter)
        t->waiter->flag = 1;
    WaitForSingleObject(t->waitHandle, 0xffffffff);
    return BSThread_Close(t);
}
}   // namespace ns_BSResource_CacheDrive_Exit

// @f4 0x141b88ab0
namespace ns_BSResource_CacheDrive_Op_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned int m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, void*, void*, unsigned char, __int64);
    virtual int vf4(void*, void*, void*, unsigned char, __int64);
};

extern unsigned char BSResource_CacheDrive_Op_vftable[];
void* BSFixedString_ctor_BSFixedString(void*, void*, void*);
void* BSFixedString_QString(void*);

void* BSResource_CacheDrive_Op_ctor(Object* apArg1, void* apArg2, Object2* apArg3)
{
    void* tmp;
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = BSResource_CacheDrive_Op_vftable;
    apArg1->m10 = 0;
    BSFixedString_ctor_BSFixedString(&apArg1->m18, apArg2, apArg3);
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = apArg3;
    apArg1->m38 = 0;
    apArg1->m40 = 0xffffffff;
    void* result2 = BSFixedString_QString(apArg2);
    tmp = 0;
    if (result2 != 0)
    {
        int result3 = apArg3->vf4(result2, &apArg1->m20, &tmp, 0, 0);
        if (result3 == 0)
        {
            return apArg1;
        }
    }
    void* result4 = BSFixedString_QString(apArg2);
    tmp = 0;
    if (result4 != 0)
    {
        apArg3->vf3(result4, &apArg1->m28, &tmp, 0, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_CacheDrive_Op_ctor

// @f4 0x141b88b90
namespace ns_BSResource_CacheDrive_Task_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {
    Allocator allocator;
    BSTArrayBase base;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

namespace BSResource {
    namespace CacheDrive {
        class Op;

        class Task : public BSIntrusiveRefCounted {
        public:
            virtual ~Task();
            Task(char const* apCleanFilesList);

            BSTArray<BSTSmartPointer<Op, void>, BSTArrayHeapAllocator> Ops;
            const char* pCleanFilesList;
            unsigned int uiMaximumPacketAlign;
            unsigned int uiMaximumBufferSize;
            bool bCancel;
            bool bInitialCachingCompleted;
        };

        // src: PC_PDB_2019 0x141b88b90
        Task::Task(char const* apCleanFilesList)
            : BSIntrusiveRefCounted()
            , Ops()
            , pCleanFilesList(apCleanFilesList)
            , uiMaximumPacketAlign(0)
            , uiMaximumBufferSize(0)
            , bCancel(false)
            , bInitialCachingCompleted(false)
        {
        }
    }
}
}   // namespace ns_BSResource_CacheDrive_Task_ctor

// @f4 0x141b88c00
namespace ns_BSResource_CacheDrive_Task_AccumulateTotals {
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) {
        if (p) {
            p->IncRef();
        }
    }
    template <class T>
    static void Release(T* p) {
        if (p) {
            if (p->DecRef() == 0) {
                delete p;
            }
        }
    }
};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) { R::Acquire(ptr); }
    ~BSTSmartPointer() throw() { R::Release(ptr); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    iterator begin() const { if (!size) return 0; return (T*)data; }
    iterator end() const { if (!size) return 0; return (T*)data + size; }
};

namespace BSResource {

enum ErrorCode {
    kNone = 0
};

struct Info {
    Info() : uiSize(0) {
        memset(&modifyTime, 0, sizeof(modifyTime) + sizeof(createTime));
    }
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t uiSize;
};

class StreamBase {
public:
    virtual ~StreamBase() throw();
    virtual ErrorCode DoOpen() throw();
    virtual void DoClose() throw();
    virtual uint64_t DoGetKey() const throw();
    virtual ErrorCode DoGetInfo(Info& arInfo) throw();
};

class AsyncStream : public StreamBase {};
class Stream : public StreamBase {};

namespace CacheDrive {

class Op : public BSIntrusiveRefCounted {
public:
    virtual ~Op() throw();
    uint64_t uiSize;
    uint64_t name;
    BSTSmartPointer<AsyncStream> spAsync;
    BSTSmartPointer<Stream> spStream;
};

class Task : public BSIntrusiveRefCounted {
public:
    virtual ~Task() throw();
    virtual void VSlot1() throw();
    virtual void VSlot2() throw();
    void AccumulateTotals(unsigned __int64& arRunningTotal) throw();
private:
    void SortOps() throw();
public:
    BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
    const char* pCleanFilesList;
    unsigned int uiMaximumPacketAlign;
    unsigned int uiMaximumBufferSize;
    bool bCancel;
    bool bInitialCachingCompleted;
};

// src: PC_PDB_2019 0x141b88c00
void Task::AccumulateTotals(unsigned __int64& arRunningTotal) throw()
{
    SortOps();
    arRunningTotal = 0;
    Info sourceInfo;
    struct { BSTSmartPointer<Op>* p; } it = { Ops.begin() }, *pit = &it;
    BSTSmartPointer<Op>* itEnd = Ops.end();
    for (; pit->p != itEnd; ++pit->p) {
        BSTSmartPointer<Op> op(*pit->p);
        StreamBase* stream = op->spAsync.get();
        if (!stream) {
            stream = op->spStream.get();
        }
        if (stream && stream->DoGetInfo(sourceInfo) == kNone) {
            op->uiSize = sourceInfo.uiSize;
            arRunningTotal += sourceInfo.uiSize;
        }
    }
    VSlot2();
}

}
}
}   // namespace ns_BSResource_CacheDrive_Task_AccumulateTotals

// @f4 0x141b88cf0
namespace ns_BSResource_CacheDrive_Task_CleanFilesFromDrive {
uint64_t BSResource_TraverseNameTextList_BSResource_CleanFilesFunctor(uint64_t, uint64_t);

void BSResource_CacheDrive_Task_CleanFilesFromDrive(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    outputValue1 = value2;
    BSResource_TraverseNameTextList_BSResource_CleanFilesFunctor(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace ns_BSResource_CacheDrive_Task_CleanFilesFromDrive

// @f4 0x142aee5b0
namespace ns_init_BSResource_AllocNameC {
class BSFixedString;

extern BSFixedString AllocNameC_BSResourceCacheDrive;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSResource_AllocNameC();

// src: The initializer's string literal supplies the name.
void InitializeCacheBufferFixedString()
{
    BSFixedString_ctor_char(&AllocNameC_BSResourceCacheDrive, "CacheBuffer");
    atexit_atonexit(atexit_BSResource_AllocNameC);
}
}   // namespace ns_init_BSResource_AllocNameC

// @f4 0x142aee5e0
namespace ns_init_BSResource_CacheEventSource {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

struct ArrayPair
{
    BSTArrayHeapAllocator_ctor_ allocator;
    BSTArrayBase_ctor_ base;
};

struct Container
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair a;      // 0x08
    ArrayPair b;      // 0x20
    ArrayPair c;      // 0x38
    bool flag;                  // 0x50
};

extern Container BSResource_CacheEventSource;
void atexit_BSResource_CacheEventSource();
int atexit_atonexit(void (*function)());

void init_BSResource_CacheEventSource()
{
    Container* p = &BSResource_CacheEventSource;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair();
    new (&p->b) ArrayPair();
    new (&p->c) ArrayPair();
    p->flag = false;
    atexit_atonexit(atexit_BSResource_CacheEventSource);
}
}   // namespace ns_init_BSResource_CacheEventSource
