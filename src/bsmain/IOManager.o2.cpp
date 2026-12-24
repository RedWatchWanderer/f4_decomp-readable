// Functions of bsmain/IOManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "Setting.h"

// @f4 0x141ca31c0
namespace ns_IOManager_RemoveTask {
struct Item
{
    uint64_t pad00;
    uint64_t key;               // 0x08
};

struct Pool
{
    bool IOManager_RemoveTask(Item* item);

    char pad00[0x13c8];
    long* counts;               // 0x13c8
    char pad13d0[0x142c - 0x13d0];
    long total;                 // 0x142c
    long total2;                // 0x1430
};

bool IOManager_UnscheduleTask(Pool* pool, Item* item);

bool Pool::IOManager_RemoveTask(Item* item)
{
    bool removed = IOManager_UnscheduleTask(this, item);
    if (removed)
    {
        uint64_t key = item->key;
        uint32_t high = (uint32_t)(key >> 0x38);
        uint32_t low = (uint8_t)(key >> 0x30);
        uint32_t index = high * 5 + low;
        _InterlockedDecrement(&counts[index]);
        _InterlockedDecrement(&total);
        _InterlockedDecrement(&total2);
    }
    return removed;
}
}   // namespace ns_IOManager_RemoveTask

// @f4 0x141ca3220
namespace ns_IOManager_AddTask {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

typedef volatile long InterlockedWord;
extern InterlockedWord IOTask_iStaticCounter;

enum IO_TASK_PRIORITY {
    kImmediatePriority = 0,
    kNoLoadingPriority = 6
};

enum BS_TASK_STATE {
    kTaskQueued = 1,
    kTaskScheduling = 2,
    kTaskCancelled = 6
};

class IOTask {
    friend class IOManager;

public:
    virtual ~IOTask();
    virtual bool GetName(char* name, unsigned int length);
    virtual void OnTaskFinished();
    virtual void Run() = 0;
    virtual void OnTaskCancelled();
    virtual bool HasPostProcess();
    virtual void PostProcess();
    virtual bool SetPriority(IO_TASK_PRIORITY priority);
    virtual void GenerateKey();

private:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint8_t order[4];
            uint8_t category;
            uint8_t priority;
        } keyParts;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;

    const bool bPausable;

    BS_TASK_STATE ReadStateForUpdate() const volatile { return eState; }
};

class IOManagerThread {
public:
    unsigned char threadState[0x40];
    unsigned long iThreadID;
    unsigned char threadHandles[0x44];
    void* hWakeEvent;
};

class IOManager {
public:
    bool AddTask(IOTask* apTask);

private:
    bool ScheduleTask(IOTask* apTask);

    unsigned char managerState[0x13c0];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    unsigned char schedulingState[0x54];
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
};

// src: PC_PDB_2019 0x141ca3220
bool IOManager::AddTask(IOTask* apTask)
{
    if (eLoadingQueuedPriority != kNoLoadingPriority &&
        apTask->keyParts.priority <= eLoadingQueuedPriority) {
        apTask->keyParts.priority = kImmediatePriority;
    }
    apTask->GenerateKey();

    while (apTask->eState != kTaskCancelled) {
        const BS_TASK_STATE previousState = apTask->ReadStateForUpdate();
        if (previousState != kTaskCancelled &&
            _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&apTask->eState),
                                        kTaskScheduling, previousState) == previousState) {
            if (ScheduleTask(apTask)) {
                const uint64_t key = apTask->iKey;
                const unsigned int bucket = 5 * static_cast<unsigned int>(key >> 56) +
                                            static_cast<uint8_t>(key >> 48);
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&pBucketCounts[bucket]));
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&uiBucketCountTotal));
                _InterlockedIncrement(reinterpret_cast<InterlockedWord*>(&uiQueuedCount));
                apTask->eState = kTaskQueued;

                IOManagerThread* thread = pThread;
                if (GetCurrentThreadId() != thread->iThreadID) {
                    SetEvent(thread->hWakeEvent);
                }
                break;
            }
            apTask->eState = previousState;
        }

        const uint16_t sequence = static_cast<uint16_t>(_InterlockedIncrement(&IOTask_iStaticCounter));
        apTask->iKey = (apTask->iKey & ~uint64_t(0xffff)) + sequence;
    }
    return true;
}
}   // namespace ns_IOManager_AddTask

// @f4 0x141ca3340
namespace ns_IOManager_RequeueTask {
enum IO_TASK_PRIORITY
{
    kPriorityLow = 0,
    kPriorityNormal = 1,
    kPriorityHigh = 2,
};

class IOTask
{
public:
    void* vtbl;                       // 0x00
    unsigned __int64 iKey;            // 0x08
    char pad10[0x34 - 0x10];
    volatile long eState;             // 0x34
};

class IOManager
{
public:
    bool RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority);
    bool RemoveTask(IOTask* apTask);
    bool AddTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3340
bool IOManager::RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority)
{
    long eState = apTask->eState;
    bool result = false;

    if (eState == 0)
    {
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        result = true;
    }
    else if (eState <= 1 && _InterlockedCompareExchange(&apTask->eState, 2, eState) == eState)
    {
        RemoveTask(apTask);
        apTask->iKey = (apTask->iKey & 0x00ffffffffffffffULL) + ((unsigned __int64)(unsigned __int8)aeNewPriority << 56);
        if (_InterlockedCompareExchange(&apTask->eState, 0, 2) == 2)
            AddTask(apTask);
        result = true;
    }
    return result;
}
}   // namespace ns_IOManager_RequeueTask

// @f4 0x141ca3710
namespace ns_IOManager_WaitForTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

enum BSTaskManagerWaitAction
{
    BSTASKMANAGER_WAIT_ACTION_WAITING = 1
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_NONE = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVED = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_COMPLETED = 5
};

template <class T>
class BSTEventSource
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50;
    void Notify(const T& arEvent);
};

class IOTask
{
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
};

class IOManager : public BSTEventSource<BSTaskManagerWaitAction>
{
public:
    virtual ~IOManager();
    void WaitForTask(IOTask* apTask);
};

// src: PC_PDB_2019 0x141ca3710
void IOManager::WaitForTask(IOTask* apTask)
{
    unsigned int uiSpins = 0;
    while (apTask->eState == BS_TASK_STATE_RUNNING || apTask->eState == BS_TASK_STATE_FINISHING) {
        BSTaskManagerWaitAction eAction = BSTASKMANAGER_WAIT_ACTION_WAITING;
        Notify(eAction);
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
}
}   // namespace ns_IOManager_WaitForTask

// @f4 0x141ca3790
namespace ns_IOManager_ForceSignal {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct IOManager_ForceSignal_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct IOManager_ForceSignal_Outer {
    uint8_t unk00[0x13c0];
    IOManager_ForceSignal_Struct* unk13c0;
};

extern "C" void IOManager_ForceSignal(IOManager_ForceSignal_Outer* self)
{
    IOManager_ForceSignal_Struct* p = self->unk13c0;
    if (GetCurrentThreadId() != p->unk40) {
        SetEvent(p->unk88);
    }
}
}   // namespace ns_IOManager_ForceSignal

// @f4 0x141ca39b0
namespace ns_IOManager_AddPostProcessTask {
// A job: counted by reference (the count at +0x30).
struct Job
{
	void* vtable;           // 00
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	volatile long refCount; // 30
};

// A bounded queue of 512 job slots; its counters each sit on their own cache line.
struct JobQueue
{
	Job* slots[512];                                   // 0000
	__declspec(align(128)) volatile long unk1000;      // 1000
	__declspec(align(128)) volatile long tail;         // 1080
	__declspec(align(128)) volatile long head;         // 1100
	__declspec(align(128)) volatile long reserved;     // 1180
	__declspec(align(128)) void* unk1200;              // 1200
	void* unk1208;
	void* unk1210;
	void* unk1218;
	void* unk1220;
	void* unk1228;
	uint32_t unk1230;                                  // 1230
	uint32_t unk1234;
	void* unk1238;
	void* unk1240;
	uint32_t* unk1248;                                 // 1248
	volatile long lock;                                // 1250
	uint32_t unk1254;
	uint32_t unk1258;
	volatile long pending;                             // 125C

	bool BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(Job* a_job);
	void IOManager_ProcessQueue_ConsumeAdds();
};

// The owner of the queue (at +0x100).
struct JobManager
{
	void* vtable;                                      // 00
	__declspec(align(128)) uint32_t unk80;             // 80
	JobQueue queue;                                    // 100

	void IOManager_AddPostProcessTask(Job* a_job);
};

// Queues a job: takes a reference on it, counts it as pending, then offers it to the queue until it is taken,
// letting the queue do work between attempts.
void JobManager::IOManager_AddPostProcessTask(Job* a_job)
{
	JobQueue& jobs = queue;
	_InterlockedIncrement(&a_job->refCount);
	_InterlockedIncrement(&jobs.pending);
	while (!jobs.BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_TryAdd(a_job))
		jobs.IOManager_ProcessQueue_ConsumeAdds();
}
}   // namespace ns_IOManager_AddPostProcessTask

// @f4 0x141ca3a10
namespace ns_IOManager_LoadQueuedPriority {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern bool BSTaskThread_sDoUpdateSleep;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager {
public:
    static MemoryManager *GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
    }
};
extern void MemoryManager_CleanCompactingStore(MemoryManager *self, bool abAlwaysCompact);
extern void MemoryManager_CleanPools(MemoryManager *self);
class BSSystemUtility {
public:
    char state[0xbd];
    bool bQuitRequested;
};
extern BSSystemUtility &BSSystemUtility_QInstance();
struct IOManagerThread {
    char threadState[64];
    unsigned threadID;
    char eventState[0x44];
    void *workEvent;
};
enum IO_TASK_PRIORITY { IO_PRIORITY_HIGH, IO_PRIORITY_NONE = 6, IO_PRIORITY_DISABLED };
enum BSTaskManagerWaitAction { WAIT_BEGIN, WAIT_UPDATE };
extern void BSTEventSource_BSTaskManagerWaitAction_Notify(void *self, const BSTaskManagerWaitAction &arEvent);
class IOManager;
extern void IOManager_RequeuePrioritiesToNewPriority(IOManager *self, IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
extern bool IOManager_UpdateQueue(IOManager *self);
struct IOProcessQueue {
    char queueState[0x125c];
    volatile unsigned count;
    char tail[0x20];
};
class IOManager {
    char managerBase[8];
    char waitEventSource[88];
    char taskCycleSource[160];
    IOProcessQueue PostProcessQueue;
    char resourcesAndLock[64];
    IOManagerThread *pThread;
    volatile int *pBucketCounts;
    void *pSchedRoot, *pSchedLowest, *pSystemTasks;
    unsigned (*pGetExternalCountCallback)();
    void (*pUpdateQueueCallback)(), (*pUpdateSecondaryQueueCallback)();
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(), (*pPauseCallback)(), (*pResumeCallback)();
    unsigned iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    unsigned uiNumTaskBuckets;
    volatile unsigned uiBucketCountTotal, uiQueuedCount;
    unsigned GetBucketCount(IO_TASK_PRIORITY priority) const {
        unsigned count = 0;
        for (unsigned i = 0; i <= static_cast<unsigned>(priority) * 5 + 4; ++i)
            count += pBucketCounts[i];
        return count;
    }
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x141ca3a10
void IOManager::LoadQueuedPriority(IO_TASK_PRIORITY aePriority) {
    if (eLoadingQueuedPriority == IO_PRIORITY_DISABLED) return;
    MemoryManager_CleanCompactingStore(MemoryManager::GetSingleton(), false);
    MemoryManager_CleanPools(MemoryManager::GetSingleton());
    BSTaskThread_sDoUpdateSleep = false;
    if (!uiQueuedCount && !PostProcessQueue.count && (!pGetExternalCountCallback || !pGetExternalCountCallback())) {
        eLoadingQueuedPriority = IO_PRIORITY_NONE;
        BSTaskThread_sDoUpdateSleep = true;
        return;
    }
    if (pLoadQueuedPriorityStartedCallback) pLoadQueuedPriorityStartedCallback();
    eLoadingQueuedPriority = aePriority;
    IOManager_RequeuePrioritiesToNewPriority(this, aePriority, IO_PRIORITY_HIGH);
    unsigned iloadCount;
    {
        unsigned buckets = GetBucketCount(aePriority);
        unsigned post = PostProcessQueue.count;
        iloadCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
    }
    unsigned icurrentCount = iloadCount;
    bool bqueueResult = false;
    size_t waitTime = 0;
    while ((icurrentCount || !bqueueResult) && !BSSystemUtility_QInstance().bQuitRequested) {
        BSTEventSource_BSTaskManagerWaitAction_Notify(waitEventSource, WAIT_UPDATE);
        if (pLoadQueuedPriorityCallback)
            pLoadQueuedPriorityCallback(static_cast<float>(iloadCount - icurrentCount) / static_cast<float>(iloadCount) * 100.0f);
        size_t delay = uiQueuedCount > PostProcessQueue.count ? 50 : 1;
        waitTime += delay;
        Sleep(static_cast<unsigned long>(delay));
        if (waitTime > 500) {
            IOManagerThread *thread = pThread;
            if (GetCurrentThreadId() != thread->threadID) SetEvent(thread->workEvent);
        }
        bqueueResult = IOManager_UpdateQueue(this);
        {
            unsigned buckets = GetBucketCount(aePriority);
            unsigned post = PostProcessQueue.count;
            icurrentCount = buckets + (pGetExternalCountCallback ? pGetExternalCountCallback() : 0) + post;
        }
    }
    eLoadingQueuedPriority = IO_PRIORITY_NONE;
    if (pLoadQueuedPriorityCallback) pLoadQueuedPriorityCallback(100.0f);
    MemoryManager_CleanCompactingStore(MemoryManager::GetSingleton(), false);
    MemoryManager_CleanPools(MemoryManager::GetSingleton());
    BSTaskThread_sDoUpdateSleep = true;
}
}   // namespace ns_IOManager_LoadQueuedPriority

// @f4 0x141ca5080
namespace ns_lambda_c980855c_operator_call {
struct BSResource_Entry;

struct BSResource_RHandleType {
    unsigned int pEntry;
};

extern void *BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void *pStreamer, BSResource_Entry *pEntry, unsigned int pEntryInt);

// Lambda operator for IOManager texture rescheduling // src: PDB 1.10.155
bool lambda_c980855c_operator_call(BSResource_RHandleType *aHandle, BSResource_Entry **ppEntry)
{
    BSResource_Entry *pEntry = *ppEntry;
    if (pEntry != nullptr) {
        void *pStreamer = (void *)((char *)BSTSingletonSDMBase_pinstanceS_23 + 0x200);
        unsigned int entryId = aHandle->pEntry;
        BSResource_Streamer_RescheduleEntry_TES_2(pStreamer, pEntry, entryId);
    }
    return false;
}
}   // namespace ns_lambda_c980855c_operator_call

// @f4 0x141ca5110
namespace ns_lambda_f470e759_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_f470e759_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_f470e759_operator_call

// @f4 0x141ca5130
namespace ns_lambda_f470e759_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_f470e759_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, item);
    return true;
}
}   // namespace ns_lambda_f470e759_helper_func_cdecl

// @f4 0x141ca5160
namespace ns_BSTArray_Add_BSResource_IEntryDB_u_int_u_int {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};

unsigned int BSTArray_Add_BSResource_IEntryDB_u_int_u_int(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned int)auiArg2;
	v1->uc = (unsigned int)auiArg3;
	v1->u10 = (unsigned int)auiArg2;
	v1->u14 = 0;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_BSResource_IEntryDB_u_int_u_int

// @f4 0x141ca52b0
namespace ns_Find_IOManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_IOManager(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IOManager

// @f4 0x141ca5300
namespace ns_Find_IOManager_2 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& array, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IOManager_2

// @f4 0x141ca5350
namespace ns_Find_IOManager_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_IOManager_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IOManager_3

// @f4 0x141ca53a0
namespace ns_Find_IOManager_4 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSTaskManagerWaitActionPtrArray& array, BSTEventSinkBSTaskManagerWaitAction*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerWaitAction**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IOManager_4

// @f4 0x141ca53f0
namespace ns_IsInArray_IOManager {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTaskManagerTaskCycleComleteEvent* a, const BSTEventSinkBSTaskManagerTaskCycleComleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& array, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& key, BSTEventSinkBSTaskManagerTaskCycleComleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_IOManager

// @f4 0x141ca5450
namespace ns_IsInArray_IOManager_2 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray& array, BSTEventSinkBSTaskManagerTaskCycleComleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerTaskCycleComleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_IOManager_2

// @f4 0x141ca54b0
namespace ns_IsInArray_IOManager_3 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTaskManagerWaitAction>*, BSTEventSink<BSTaskManagerWaitAction>*>: tells whether two items are the same.
struct BSTEventSinkBSTaskManagerWaitActionEqualFunctor {
    bool operator()(const BSTEventSinkBSTaskManagerWaitAction* a, const BSTEventSinkBSTaskManagerWaitAction* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTaskManagerWaitActionPtrArray& array, BSTEventSinkBSTaskManagerWaitAction*& key, BSTEventSinkBSTaskManagerWaitActionEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTaskManagerWaitAction**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_IOManager_3

// @f4 0x141ca5510
namespace ns_IsInArray_IOManager_4 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTaskManagerWaitActionPtrArray& array, BSTEventSinkBSTaskManagerWaitAction*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTaskManagerWaitAction**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_IOManager_4

// @f4 0x141ca5570
namespace ns_BSTIntrusiveRBTree_Iterate_IOTask {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_IOTask

// @f4 0x141ca55e0
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_IOManager_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_IOManager(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_IOManager_2(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_IOManager(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager

// @f4 0x141ca5720
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager_2 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_IOManager(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_IOManager_2(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_IOManager(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_IOManager_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_IOManager_2

// @f4 0x141ca5860
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_IOManager {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_IOManager(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_IOManager

// @f4 0x141ca59b0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_IOManager_2 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_IOManager_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_IOManager_2

// @f4 0x141ca5b00
namespace ns_BSTIntrusiveRBTree_Rotate_IOManager {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_IOManager

// @f4 0x141ca5b70
namespace ns_BSTIntrusiveRBTree_Rotate_IOManager_2 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_IOManager_2

// @f4 0x141ca5be0
namespace ns_std_move_IOTask {
void* std_move_IOTask(void* value)
{
    return value;
}
}   // namespace ns_std_move_IOTask

// @f4 0x141ca5bf0
namespace ns_BSTArray_ctor_IOManager {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_IOManager(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_IOManager

// @f4 0x141ca5c10
namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_ctor

// @f4 0x141ca5c30
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_ctor

// @f4 0x141ca5cb0
namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CA5CB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CA5CB0();
};

// Starts unlocked with empty lists.
LockedLists141CA5CB0::LockedLists141CA5CB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_ctor

// @f4 0x141ca5d20
namespace ns_BSTEventSource_BSTaskManagerWaitAction_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CA5D20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CA5D20();
};

// Starts unlocked with empty lists.
LockedLists141CA5D20::LockedLists141CA5D20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTaskManagerWaitAction_ctor

// @f4 0x141ca5dd0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_ctor()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_IOTask_512_1_ctor

// @f4 0x141ca5e10
namespace ns_BSTaskManagerTaskCycleComleteEvent_ctor {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Owner {
    unsigned long thread;  // 00
};

// src: Windows import (GetCurrentThreadId); records the calling thread and returns the object. Name unknown.
Owner* BSTaskManagerTaskCycleComleteEvent_ctor(Owner* owner)
{
    owner->thread = GetCurrentThreadId();
    return owner;
}
}   // namespace ns_BSTaskManagerTaskCycleComleteEvent_ctor

// @f4 0x141ca5e30
namespace ns_IOManagerThread_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x78];
    void* m80; // +0x80
    void* m88; // +0x88
    unsigned char m90; // +0x90
    uint8_t pad91[0x2f];
    void* mc0; // +0xc0
    unsigned char mc8; // +0xc8
};

extern unsigned char BSTaskThread_vftable[];
extern unsigned char IOManagerThread_vftable[];
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void BSThread_ctor(void*, void*);

void* IOManagerThread_ctor(Object* apArg1, void* apArg2)
{
    BSThread_ctor(apArg1, apArg2);
    apArg1->m0 = BSTaskThread_vftable;
    (&apArg1->m80)[0] = 0;
    apArg1->m88 = CreateEventA(0, 0, 0, 0);
    (&apArg1->mc0)[0] = apArg2;
    (&apArg1->m0)[0] = IOManagerThread_vftable;
    (&apArg1->m90)[0] = 0;
    apArg1->mc8 = 0;
    return apArg1;
}
}   // namespace ns_IOManagerThread_ctor

// @f4 0x141ca5ea0
namespace ns_BSTArray_dtor_IOManager {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_IOManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::BSTArray_dtor_IOManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_IOManager

// @f4 0x141ca5ee0
namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSTaskManagerWaitAction_BSTArrayHeapAllocator_dtor

// @f4 0x141ca5f20
namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor {
struct IOManager_DBEntry;  // IOManager::DBEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IOManager_DBEntryArray::BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IOManager_DBEntry_BSTArrayHeapAllocator_dtor

// @f4 0x141ca5fc0
namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTaskManagerTaskCycleComleteEvent_dtor

// @f4 0x142af43e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_IOManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_IOManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_IOManager

// @f4 0x142bfe390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_IOManager

// @f4 0x142bfe3a0
namespace ns_atexit_fBSTaskTime {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fBSTaskTime_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBSTaskTime:General" (the key of the setting at fBSTaskTime_2)
void DestroyINISetting_fBSTaskTime_General()
{
	fBSTaskTime_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fBSTaskTime_2));
	Setting_dtor(&fBSTaskTime_2);
}
}   // namespace ns_atexit_fBSTaskTime
