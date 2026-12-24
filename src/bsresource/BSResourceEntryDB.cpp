// Functions of bsresource/BSResourceEntryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <ctype.h>

// @f4 0x141b6cfb0
namespace ns_BSResource_EntryBase_ctor_BSResource_ID {
struct Object;
struct EntryBase;
struct Spill;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Spill
{
    volatile uint32_t m_value;
};

struct EntryBase
{
    int m0;
    int m4;
    int m8;
    volatile int mc;
    void* m10;
};

EntryBase* BSResource_EntryBase_ctor_BSResource_ID(EntryBase* apThis, Object* arID)
{
    Spill auiInitialCtrl;
    int value = arID->m0;
    auiInitialCtrl.m_value = 1;
    apThis->m0 = value;
    apThis->m4 = arID->m4;
    apThis->m8 = arID->m8;
    apThis->mc = auiInitialCtrl.m_value;
    (void)apThis->mc;
    apThis->m10 = 0;
    return apThis;
}
}   // namespace ns_BSResource_EntryBase_ctor_BSResource_ID

// @f4 0x141b6cff0
namespace ns_BSResource_EntryBase_ctor_BSResource_ID_u_int {
struct AtomicValue {
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}

    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    AtomicValue index;
    uint64_t data;
};

Record* BSResource_EntryBase_ctor_BSResource_ID_u_int(Record* dest, const Record* src, uint32_t index)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->index = AtomicValue(index + 1);
    dest->data = 0;
    return dest;
}
}   // namespace ns_BSResource_EntryBase_ctor_BSResource_ID_u_int

// @f4 0x141b6e080
namespace ns_BSResource_EntryDBBaseUtil_PostLoadEntryFromQueueAction {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6e080 (BSResource/BSResourceEntryDB.cpp)
    template <class T>
    struct BSTAtomicValue
    {
        T CompareExchange(T aNew, T aOld)
        {
            return _InterlockedCompareExchange((long*)&value, aNew, aOld);
        }

        T value;
    };

    struct EntryBase
    {
        char NameID[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;   // 0c
    };

    struct EntryDBBaseUtil
    {
        enum LoadFromQueueAction
        {
            kKeep = 0,
            kRemove = 1
        };

        static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);
    };

    // src: PC_PDB_2019 0x141b6e080
    EntryDBBaseUtil::LoadFromQueueAction EntryDBBaseUtil::PostLoadEntryFromQueueAction(EntryBase* apEntry)
    {
        LoadFromQueueAction action = kKeep;
        bool done = false;
        unsigned int ctrl = apEntry->Ctrl.value;
        do
        {
            unsigned int previous;
            unsigned int count = ctrl & 0x7ffffff;
            if (count == 1)
            {
                previous = apEntry->Ctrl.CompareExchange(0x40000000, ctrl);
                if (previous == ctrl)
                {
                    action = kRemove;
                    done = true;
                }
            }
            else
            {
                previous = apEntry->Ctrl.CompareExchange((count - 1) | 0x30000000, ctrl);
                done = previous == ctrl;
            }
            ctrl = previous;
        } while (!done);
        return action;
    }
}
}   // namespace ns_BSResource_EntryDBBaseUtil_PostLoadEntryFromQueueAction

// @f4 0x141b6e100
namespace ns_BSResource_EntryDBBaseUtil_ReleaseEntryAction {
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
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e100
bool EntryDBBaseUtil::ReleaseEntryAction(EntryBase* apEntry)
{
    unsigned int uiOld = apEntry->uiCtrl.value;
    bool bDone = false;
    bool bResult = false;
    do
    {
        unsigned int uiPrev;
        if (uiOld == 0x30000001u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, 0x40000000u);
            if (uiPrev == uiOld)
            {
                bDone = true;
                bResult = true;
            }
        }
        else
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, uiOld - 1);
            bDone = (uiPrev == uiOld);
        }
        uiOld = uiPrev;
    } while (!bDone);
    return bResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_ReleaseEntryAction

// @f4 0x141b6e170
namespace ns_BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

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

enum ErrorCode
{
    ERROR_NONE = 0,
    ERROR_ONE = 1,
    ERROR_SIX = 6
};

struct EntryDBBaseUtil
{
    static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e170
ErrorCode EntryDBBaseUtil::RequestUserCreateAction(EntryBase* apEntry)
{
    ErrorCode eResult = ERROR_SIX;
    unsigned int uiSpins = 0;
    bool bDone = false;
    unsigned int uiOld = apEntry->uiCtrl.value;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    while (!bDone)
    {
        if (uiState == 0 || uiState == 0x50000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x20000000u);
            if (uiPrev == uiOld)
            {
                eResult = ERROR_ONE;
                bDone = true;
            }
        }
        else
        {
            switch (uiState)
            {
            case 0x30000000u:
            case 0x40000000u:
                eResult = ERROR_NONE;
            default:
                bDone = true;
                break;
            case 0x70000000u:
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiPrev = apEntry->uiCtrl.value;
                break;
            }
        }
        uiOld = uiPrev;
        uiState = uiOld & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase

// @f4 0x141b6e240
namespace ns_BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB {
extern "C" int BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(void* self);
extern "C" void BSTSmartPointer_operator_assign_TESDataHandler_3(void* self, void* arg);

extern "C" int BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(void* self, void* arg)
{
    int result = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(self);
    if (result == 1) {
        BSTSmartPointer_operator_assign_TESDataHandler_3(reinterpret_cast<uint8_t*>(self) + 0x10, arg);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB

// @f4 0x141b6e290
namespace ns_BSResource_EntryDBBaseUtil_DemandUserCreateAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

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

enum RequestAction
{
    REQUEST_NONE = 0,
    REQUEST_ONE = 1
};

struct EntryDBBaseUtil
{
    static RequestAction DemandUserCreateAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e290
RequestAction EntryDBBaseUtil::DemandUserCreateAction(EntryBase* apEntry)
{
    RequestAction eResult = REQUEST_NONE;
    unsigned int uiSpins = 0;
    bool bDone = false;
    unsigned int uiOld = apEntry->uiCtrl.value;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    {
        if (uiState == 0 || uiState == 0x50000000u || uiState == 0x20000000u || uiState == 0x10000000u)
        {
            unsigned int uiExpected = uiOld & 0x7FFFFFFFu;
            uiPrev = apEntry->uiCtrl.CompareExchange(uiExpected, (uiExpected & 0x7FFFFFFu) | 0xA0000000u);
            if (uiPrev == uiExpected)
            {
                eResult = REQUEST_ONE;
                bDone = true;
            }
        }
        else
        {
            switch (uiState)
            {
            case 0x30000000u:
            case 0x40000000u:
                eResult = REQUEST_NONE;
                bDone = true;
                break;
            case 0x70000000u:
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiPrev = apEntry->uiCtrl.value;
                break;
            }
        }
        uiOld = uiPrev;
        uiState = uiOld & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_DemandUserCreateAction

// @f4 0x141b6e370
namespace ns_BSResource_EntryDBBaseUtil_TryFailEntryAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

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
enum TryFailAction
{
    TRYFAIL_NONE = 0,
    TRYFAIL_ONE = 1
};

struct EntryDBBaseUtil
{
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e370
TryFailAction EntryDBBaseUtil::TryFailEntryAction(EntryBase* apEntry)
{
    BSSafeSleep kSleeper;
    bool bDone = false;
    TryFailAction eResult = TRYFAIL_NONE;
    unsigned int uiOld = apEntry->uiCtrl.value & 0x7FFFFFFFu;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    {
        if (uiOld == 0x30000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, 0x40000000u);
            if (uiPrev == uiOld)
            {
                eResult = TRYFAIL_ONE;
                bDone = true;
            }
        }
        else if (uiState == 0 || uiState == 0x10000000u || uiState == 0x20000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x50000000u);
            bDone = (uiPrev == uiOld);
            if (!bDone)
            {
                kSleeper.DoSleep();
            }
        }
        else if (uiState == 0x30000000u || uiState == 0x40000000u || uiState == 0x50000000u)
        {
            if (uiState != 0x60000000u)
                bDone = true;
        }
        uiOld = uiPrev & 0x7FFFFFFFu;
        uiState = uiPrev & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_TryFailEntryAction

// @f4 0x141b6e480
namespace ns_BSResource_EntryDBBaseUtil_ForceWaitAction {
extern bool BSResource_IEntryDB_bPrimaryLoadingThreadActive;
extern DWORD BSResource_IEntryDB_PrimaryLoadingThreadID;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

template <class T>
struct BSTAtomicValue
{
    T value;

    unsigned int CompareExchange(T desired, T expected)
    {
        // vccorlib.h:202 declares the destination as long volatile *.
        return _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&value), desired, expected);
    }
};

namespace BSResource
{
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    struct ID : FileID
    {
        unsigned int dir;
    };

    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
    };

    class IEntryDB
    {
    public:
        struct NotifyLoadDone;
        unsigned int FlushLoads(NotifyLoadDone*, unsigned int);
    };

    struct EntryDBBaseUtil
    {
        enum TryFailAction { kDefaultAction, kTransitionAction }; // names inferred
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    // src: PC_PDB_2019 0x141b6e480
    EntryDBBaseUtil::TryFailAction EntryDBBaseUtil::ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB)
    {
        unsigned int retries = 0;
        bool done = false;
        unsigned int expected = apEntry->Ctrl.value & 0x7FFFFFFF;
        unsigned int state = expected & 0x70000000;
        TryFailAction action = kDefaultAction;
        unsigned int observed = expected;
        do {
            if (expected == 0x30000000) {
                observed = apEntry->Ctrl.CompareExchange(0x40000000, expected);
                if (observed == expected) {
                    action = kTransitionAction;
                    done = true;
                }
            } else if (state == 0x10000000 || state == 0x20000000) {
                if (BSResource_IEntryDB_bPrimaryLoadingThreadActive && GetCurrentThreadId() != BSResource_IEntryDB_PrimaryLoadingThreadID) {
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
                    if (retries < 10000) {
                        ++retries;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } else {
                    arIEntryDB.FlushLoads(0, 7);
                }
                observed = apEntry->Ctrl.value;
            } else if (state == 0) {
                observed = apEntry->Ctrl.CompareExchange((expected & 0x07FFFFFF) | 0x50000000, expected);
                done = observed == expected;
                if (!done) {
                    if (retries < 10000) {
                        ++retries;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                }
            } else if (state == 0x30000000 || state == 0x40000000 ||
                       state == 0x50000000 || state == 0x60000000) {
                if (state != 0x60000000)
                    done = true;
            }
            expected = observed & 0x7FFFFFFF;
            state = observed & 0x70000000;
        } while (!done);
        return action;
    }
}
}   // namespace ns_BSResource_EntryDBBaseUtil_ForceWaitAction

// @f4 0x141b6e600
namespace ns_BSResource_EntryDBBaseUtil_WaitForEntry {
typedef unsigned __int64 ULONGLONG;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) ULONGLONG __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD);

extern bool BSResource_IEntryDB_bPrimaryLoadingThreadActive;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
extern __declspec(thread) bool (*IEntryDBThreadData_pOnWaitHandleCB)();

template <class T>
struct BSTAtomicValue
{
    T value;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    // src: PC_PDB_2019 BSResource::EntryBase::Ctrl
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
    };

    class IEntryDB
    {
    public:
        struct NotifyLoadDone;
        unsigned int FlushLoads(NotifyLoadDone*, unsigned int);
    };

    struct EntryDBBaseUtil
    {
        static bool WaitForEntry(EntryBase* apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB& arIEntryDB);
    };

    typedef BSTAtomicValue<volatile unsigned int> EstateValue;

    struct RetryBox
    {
        unsigned int count;
    };

    // src: PC_PDB_2019 0x141b6e600
    bool EntryDBBaseUtil::WaitForEntry(EntryBase* apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB& arIEntryDB)
    {
        EstateValue estate;
        estate.value = apEntry->Ctrl.value & 0x70000000;
        RetryBox retryBox;
        retryBox.count = 0;
        ULONGLONG lastTick = GetTickCount64();
        bool keepWaiting = true;
        bool pending = true;
        bool flushed = false;
        do {
            switch (estate.value) {
            case 0:
            case 0x30000000:
            case 0x40000000:
            case 0x50000000:
                pending = false;
                break;
            default:
                if (flushed) {
                    keepWaiting = false;
                } else if (!abFlush && BSResource_IEntryDB_bPrimaryLoadingThreadActive) {
                    ULONGLONG now = GetTickCount64();
                    if (now - lastTick > 10) {
                        BSResource_IEntryDB_QRequestQueuedCB_instance();
                        lastTick = now;
                    }
                    if (!IEntryDBThreadData_pOnWaitHandleCB()) {
                        if (retryBox.count < 10000) {
                            ++retryBox.count;
                            Sleep(0);
                        } else {
                            Sleep(1);
                        }
                    }
                } else {
                    arIEntryDB.FlushLoads(0, auiMaxPriority);
                    flushed = true;
                }
                estate.value = apEntry->Ctrl.value & 0x70000000;
                break;
            }
        } while (keepWaiting && pending);
        return !pending;
    }
}
}   // namespace ns_BSResource_EntryDBBaseUtil_WaitForEntry

// @f4 0x141b6e780
namespace ns_IEntryDBThreadData_DefaultWaitHandleCB {
// Always false (a trivial override).
bool IEntryDBThreadData_DefaultWaitHandleCB()
{
    return false;
}
}   // namespace ns_IEntryDBThreadData_DefaultWaitHandleCB

// @f4 0x141b6e790
namespace ns_lambda_11bd7638_ctor {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* lambda_11bd7638_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace ns_lambda_11bd7638_ctor

// @f4 0x141b6e7b0
namespace ns_lambda_11bd7638_operator_call {
struct Item
{
    virtual void Unknown00();
    virtual bool Accept();              // 0x08
    virtual void Release();             // 0x10
    volatile long state;                // 0x08
    char pad0c[4];
    void* next;                         // 0x10
};

struct List
{
    void** tail;
};

struct Collector
{
    void* pad00;
    List* list;               // 0x08
    uint32_t* count;                    // 0x10

    void lambda_11bd7638_operator_call(Item* item);
};

void Collector::lambda_11bd7638_operator_call(Item* item)
{
    long previous = _InterlockedCompareExchange(&item->state, 1, 0);
    if (previous == 0)
    {
        _mm_mfence();
        if (item->Accept())
        {
            *list->tail = item;
            list->tail = &item->next;
            ++*count;
            _mm_mfence();
            item->state = 0;
        }
        else
        {
            item->state = 0;
            item->Release();
        }
    }
    else if (previous == 2)
    {
        item->Release();
    }
}
}   // namespace ns_lambda_11bd7638_operator_call

// @f4 0x141b6e850
namespace ns_BSResource_EntryBucketQueue_LooseProcessAbsolute {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueuedTask
{
    void* vtable;
    long state;
    QueuedTask* next;
};

struct TaskQueue
{
    long lock;
    QueuedTask* head;
    QueuedTask** tailLink;

    void Acquire()
    {
        uint32_t yields = 0;
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
        {
            if (yields < 10000)
            {
                ++yields;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }

    bool TryPop(QueuedTask*& task)
    {
        Acquire();
        QueuedTask* first = head;
        bool found;
        if (first)
        {
            task = first;
            head = first->next;
            first->next = 0;
            found = true;
            if (!head)
            {
                tailLink = &head;
            }
        }
        else
        {
            found = false;
        }
        Release();
        return found;
    }
};

struct TaskDispatcher;
void lambda_11bd7638_operator_call(TaskDispatcher* dispatcher, QueuedTask* task);

void BSResource_EntryBucketQueue_LooseProcessAbsolute(TaskQueue* queues, uint32_t queueIndex, TaskDispatcher* dispatcher)
{
    TaskQueue& queue = queues[queueIndex];
    if (queue.head)
    {
        QueuedTask* task = 0;
        while (queue.TryPop(task))
        {
            lambda_11bd7638_operator_call(dispatcher, task);
        }
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_LooseProcessAbsolute

// @f4 0x141b6ea30
namespace ns_BSResource_IEntryDB_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIEntryDB@BSResource@@)
namespace BSResource {
    class IEntryDB {
    public:
        virtual ~IEntryDB() {}
    };
}

// src: RTTI (slot 0 of BSResource::IEntryDB's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::IEntryDB* object, unsigned int flags)
{
    object->BSResource::IEntryDB::~IEntryDB();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_IEntryDB_scalar_deleting_dtor

// @f4 0x141b6ea80
namespace ns_BSResource_IEntryDB_PostFlushNotify_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVPostFlushNotify@IEntryDB@BSResource@@)
namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify() {}
        };
    };
}

// src: RTTI (slot 0 of BSResource::IEntryDB::PostFlushNotify's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::IEntryDB::PostFlushNotify* object, unsigned int flags)
{
    object->BSResource::IEntryDB::PostFlushNotify::~PostFlushNotify();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_scalar_deleting_dtor

// @f4 0x141b6ead0
namespace ns_BSResource_Location_CreateStream {
// Resource entry database interface; only the queried virtual slot is modelled.
class BSResourceEntryDB {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual int Query(void* key, unsigned int mode, long long* found, char flag, long long value);
};

int BSResource_Location_CreateStream(BSResourceEntryDB* db, void* key, unsigned int mode, char flag, long long value)
{
    long long found = 0;
    if (key)
        return db->Query(key, mode, &found, flag, value);
    return 2;
}
}   // namespace ns_BSResource_Location_CreateStream

// @f4 0x141b6eb10
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word that is 1 while held.
struct SimpleLock {
    // Takes the lock, giving up the processor between tries: without sleeping for the first 10000 tries, then
    // one millisecond at a time.
    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }

    long state;
};

// A node of the list; the link to the next node comes first.
struct ListNode {
    ListNode* next;
};

// A locked list that nodes are appended to.
struct LockedList {
    void BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join(ListNode* first, ListNode** lastLink);

    SimpleLock lock;
    uint64_t unk08;
    ListNode** tailLink;
};

// Appends a chain of nodes: first is its first node and lastLink the link field of its last one.
void LockedList::BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join(ListNode* first, ListNode** lastLink)
{
    if (first) {
        lock.Lock();
        *tailLink = first;
        tailLink = lastLink;
        lock.Unlock();
    }
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join

// @f4 0x141b6ebd0
namespace ns_BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute {
// src: PC_PDB_2019 0x141b6ebd0 (BSResource/BSResourceEntryDB.cpp)
// EntryBucketQueue::MergeBucketsFromToAbsolute: for each of the auiFrom - auiTo buckets after the first, takes its whole
// entry list under the bucket's lock and joins it onto the queue of bucket auiTo.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;   // 00
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        class PostFlushNotify;
    };

    // src: PC_PDB_2019 (BSResource::EntryQueue<T>): a locked singly linked list with a tail pointer
    template <class T>
    class EntryQueue
    {
    public:
        void Join(T* apHead, T** appTail);

        BSNonReentrantSpinLock QueueLock;   // 00
        T* pHead;                           // 08
        T** ppTail;                         // 10
    };

    // src: PC_PDB_2019 (BSResource::EntryBucketQueue<T, N>)
    template <class T, unsigned int N>
    struct EntryBucketQueue
    {
        void MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);

        EntryQueue<T> Buckets[N];      // 00
        volatile unsigned int uiStep;  // c0
    };

    // src: PC_PDB_2019 0x141b6ebd0
    template <class T, unsigned int N>
    void EntryBucketQueue<T, N>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo)
    {
        if (auiFrom > auiTo)
        {
            unsigned int uiCount = auiFrom - auiTo;
            EntryQueue<T>& kDest = Buckets[auiTo];
            unsigned int uiIndex = 0;
            while (uiCount)
            {
                ++uiIndex;
                --uiCount;
                T* pHead = 0;
                T** ppTail = 0;
                bool bTaken = false;
                {
                    BSNonReentrantSpinLock* pLock = &Buckets[uiIndex].QueueLock;
                    pLock->Lock();
                    if (Buckets[uiIndex].pHead)
                    {
                        ppTail = Buckets[uiIndex].ppTail;
                        pHead = Buckets[uiIndex].pHead;
                        Buckets[uiIndex].pHead = 0;
                        Buckets[uiIndex].ppTail = &Buckets[uiIndex].pHead;
                        bTaken = true;
                    }
                    if (pLock)
                        pLock->Unlock();
                }
                if (bTaken)
                    kDest.Join(pHead, ppTail);
            }
        }
    }

    template void EntryBucketQueue<IEntryDB::PostFlushNotify, 8>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);
}
}   // namespace ns_BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute

// @f4 0x141b6ed00
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
};

struct Queue
{
    bool BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop(Node** out);

    volatile long lock;         // 0x00
    char pad04[4];
    Node* head;       // 0x08
    Node** tail;      // 0x10
};

bool Queue::BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop(Node** out)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool result;
    Node* node = head;
    if (node)
    {
        *out = node;
        head = node->next;
        node->next = 0;
        result = true;
        if (!head)
            tail = &head;
    }
    else
    {
        result = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lock, 0);
    return result;
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop

// @f4 0x141b6eda0
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_PopAll {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct PostFlushNotify;  // src: PDB 1.10.155

// One lock-protected queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    uint32_t reserved;
    PostFlushNotify* pHead;
    PostFlushNotify** ppTail;
};

// src: PDB 1.10.155 BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::PopAll
__int64 __fastcall BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_PopAll(EntryQueue* queue, PostFlushNotify** arpHead, PostFlushNotify*** arppTail)
{
    unsigned int spin = 0;
    unsigned char tookEntry = 0;

    while (_InterlockedCompareExchange(&queue->lock, 1L, 0L) != 0L)
    {
        if (spin < 10000)
        {
            ++spin;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    PostFlushNotify* head = queue->pHead;
    PostFlushNotify** headSlot = &queue->pHead;
    if (head != nullptr)
    {
        *arpHead = head;
        tookEntry = 1;
        *arppTail = queue->ppTail;
        *headSlot = nullptr;
        queue->ppTail = headSlot;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0L);
    return tookEntry;
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_PopAll

// @f4 0x141b6ee80
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push {
struct FreeNode {
    FreeNode* next;
};

struct FreeList {
    BSSpinLock lock;
    uint32_t unk08;
    uint32_t unk0c;
    void** tail;
};

void BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push(FreeList* list, void* item)
{
    if (item == 0)
        return;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&list->lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    *(void**)list->tail = item;
    list->tail = (void**)((char*)item + 0x10);

    _mm_mfence();
    _InterlockedExchange((long*)&list->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push
