// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1418f0010
namespace ns_hkJobQueue_getNextJob {
void hkJobQueue_finishJobAndGetNextJob(void*, int, void*, int);

void hkJobQueue_getNextJob(void* apArg1, void* apArg2, int apArg3)
{
    hkJobQueue_finishJobAndGetNextJob(apArg1, 0, apArg2, apArg3);
}
}   // namespace ns_hkJobQueue_getNextJob

// @f4 0x1418f0190
namespace ns_hkJobQueue_finishJobAndGetNextJob {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char string_92[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    hkUint8 m_jobSubType;    // 00
    hkUint8 m_jobType;       // 01
    hkUint16 m_size;         // 02
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: Windows SDK (winnt.h RTL_CRITICAL_SECTION)
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION;

// src: Havok (hkCriticalSection, Win32 build)
class hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;   // 00
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    enum JobCreationStatus
    {
        JOB_CREATED,
        NO_JOB_CREATED
    };

    struct JobQueueEntry : public hkJob
    {
        __declspec(align(16)) unsigned char m_data[240];   // 10
    };

    struct JobQueueEntryInput
    {
        JobPriority m_jobPriority;   // 00
        JobQueueEntry m_job;         // 10
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];     // 38
    };

    typedef JobCreationStatus (*FinishJobFunc)(hkJobQueue& queue, DynamicData* data, const JobQueueEntry& jobIn,
                                               JobQueueEntryInput& newJobCreated);
    typedef JobStatus (*PopJobFunc)(hkJobQueue& queue, DynamicData* data, JobQueueEntry& jobIn, JobQueueEntry& jobOut);

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut, WaitStatus waitStatus);

    hkCriticalSection m_criticalSection;   // 00
    DynamicData* m_data;                   // 28
    PopJobFunc m_popJobFunc;               // 30
    FinishJobFunc m_finishJobFunc;         // 38
};

// src: PC_PDB_2019 0x1418f0190 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Finishes the old job (queueing any job it creates) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishJobAndGetNextJob(const JobQueueEntry* oldJob, JobQueueEntry& jobOut,
                                                         WaitStatus waitStatus)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndexOfNewJob = -1;
        if (oldJob)
        {
            JobQueueEntryInput createdJob;
            JobCreationStatus status = m_finishJobFunc(*this, data, *oldJob, createdJob);
            if (status == JOB_CREATED)
            {
                queueIndexOfNewJob = getQueueIndexForJob(createdJob.m_job);
                hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndexOfNewJob];
                if (createdJob.m_jobPriority == JOB_HIGH_PRIORITY)
                    queue.enqueueInFront(createdJob.m_job);
                else
                    queue.enqueue(createdJob.m_job);
            }
            data->m_numActiveJobs[oldJob->m_jobType]--;
            oldJob = 0;
        }
        JobStatus result = findJobInternal(queueIndexOfNewJob, data, waitStatus, jobOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = string_92;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace ns_hkJobQueue_finishJobAndGetNextJob

// @f4 0x1418f02f0
namespace ns_hkJobQueue_finishAddAndGetNextJob {
// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char string_92[];   // "Et": the timer-end command

enum hkJobType
{
    HK_JOB_TYPE_MAX = 28
};

// src: Havok (hkJob)
struct hkJob
{
    unsigned short m_jobSubType;
    unsigned char m_jobType;
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
    void enqueueInFront(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 (hkJobQueue, the members this function needs)
class hkJobQueue
{
public:
    enum JobStatus
    {
        JOB_INVALID = -1
    };

    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };

    enum WaitStatus
    {
        WAIT_FOR_NEXT_JOB,
        DO_NOT_WAIT_FOR_NEXT_JOB
    };

    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };

    struct DynamicData
    {
        short m_numActiveJobs[HK_JOB_TYPE_MAX];   // 00
        hkQueue<JobQueueEntry> m_jobQueue[20];             // 38
    };

    DynamicData* lockQueue(char* dynamicDataStorage);
    int getQueueIndexForJob(const hkJob& job);
    JobStatus findJobInternal(int queueIndexOfNewJob, DynamicData* data, WaitStatus waitStatus, JobQueueEntry& jobOut);

    JobStatus finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority, JobQueueEntry& jobInOut,
                                     WaitStatus waitStatus);
};

// src: PC_PDB_2019 0x1418f02f0 (Havok/Common/Base/Thread/JobQueue/hkJobQueue.cpp)
// Puts the job back on its queue (it was split or continued) and fetches the next job to run.
hkJobQueue::JobStatus hkJobQueue::finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority,
                                                         JobQueueEntry& jobInOut, WaitStatus waitStatus)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = "TtGetNextJob";
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }

    __declspec(align(16)) char dynamicDataStorage[0x220];
    bool jobNeedsAdding = true;
    while (1)
    {
        DynamicData* data = lockQueue(dynamicDataStorage);
        int queueIndex = -1;
        if (jobNeedsAdding)
        {
            data->m_numActiveJobs[oldJobType]--;
            queueIndex = getQueueIndexForJob(jobInOut);
            hkQueue<JobQueueEntry>& queue = data->m_jobQueue[queueIndex];
            if (priority == JOB_HIGH_PRIORITY)
                queue.enqueueInFront(jobInOut);
            else
                queue.enqueue(jobInOut);
            jobNeedsAdding = false;
        }
        JobStatus result = findJobInternal(queueIndex, data, waitStatus, jobInOut);
        if (result != JOB_INVALID)
        {
            if (mStream->m_end < mStream->m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
                h->m_commandAndMonitor = string_92;
                h->setTime();
                mStream->m_end = reinterpret_cast<char*>(h + 1);
            }
            return result;
        }
    }
}
}   // namespace ns_hkJobQueue_finishAddAndGetNextJob

// @f4 0x1418f0470
namespace ns_hkJobQueue_releaseOneWaitingThread {
class hkSemaphore;
void hkSemaphore_release_hkSemaphore_int(hkSemaphore* semaphore, int count);   // hkSemaphore::release

struct hkJobQueueEntryQueue
{
    char pad00[0x14];
    int m_numElements;                  // 0x14
    bool isEmpty() const { return m_numElements == 0; }
};

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[0x2a];
        unsigned short m_numThreadsWaiting[7];      // 0x2a
        hkJobQueueEntryQueue m_jobQueue[20];        // 0x38
    };

    void releaseOneWaitingThread(DynamicData* data);

    char pad00[0x50];
    int m_numJobQueues;                 // 0x50
    char pad54[0x68 - 0x54];
    int m_cpuSemaphoreBegin;            // 0x68
    int m_directMapSemaphoreEnd;        // 0x6c
    char pad70[0xa0 - 0x70];
    hkSemaphore* m_queueSemaphores[5];  // 0xa0
    int m_numQueueSemaphores;           // 0xc8
};

// src: PC_PDB_2019 0x1418f0470
void hkJobQueue::releaseOneWaitingThread(DynamicData* data)
{
    int i = m_cpuSemaphoreBegin;
    bool jobsAvailable = false;

    for (; i < m_directMapSemaphoreEnd; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            if (data->m_numThreadsWaiting[i])
                goto release;
        }
    }
    for (; i < m_numJobQueues; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            break;
        }
    }
    if (!jobsAvailable)
        return;

    for (i = m_cpuSemaphoreBegin; i < m_numQueueSemaphores; ++i)
    {
        if (data->m_numThreadsWaiting[i])
            goto release;
    }
    return;

release:
    data->m_numThreadsWaiting[i]--;
    hkSemaphore_release_hkSemaphore_int(m_queueSemaphores[i], 1);
}
}   // namespace ns_hkJobQueue_releaseOneWaitingThread

// @f4 0x1418f0580
namespace ns_hkJobQueue_checkQueueAndReleaseOneWaitingThread {
extern void hkSemaphore_release_hkSemaphore_int(uint64_t, uint64_t);
extern void hkJobQueue_releaseOneWaitingThread(uint64_t, uint64_t);

void hkJobQueue_checkQueueAndReleaseOneWaitingThread(int64_t argument1,int argument2,int64_t argument3)
{
  int64_t value1;
  short value2;

  if (argument2 < *(int *)(argument1 + 200)) {
    value1 = argument3 + (int64_t)argument2 * 2;
    value2 = *(short *)(value1 + 0x2a);
    if (value2 != 0) {
      *(short *)(value1 + 0x2a) = value2 + -1;
      hkSemaphore_release_hkSemaphore_int((uint64_t)(*(uint64_t *)(argument1 + 0xa0 + (int64_t)argument2 * 8)), (uint64_t)(1));
      return;
    }
  }
  hkJobQueue_releaseOneWaitingThread((uint64_t)(argument1), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkJobQueue_checkQueueAndReleaseOneWaitingThread

// @f4 0x1418f05c0
namespace ns_hkJobQueue_releaseWaitingThreads {
extern "C" void hkSemaphore_release_hkSemaphore_int(void*, int);

class hkJobQueue
{
public:
    struct DynamicData
    {
        char pad00[42];
        uint16_t m_numThreadsWaiting[10];
    };

    void releaseWaitingThreads(DynamicData* data);

private:
    char pad00[160];
    void* m_queueSemaphores[40];
    int m_numQueueSemaphores;
    char pad0cc[276];
};

// src: PC_PDB_2019 0x1418f05c0
void hkJobQueue::releaseWaitingThreads(DynamicData* data)
{
    int index = 0;
    if (*(int*)((uint8_t*)this + 0xc8) <= 0)
        return;

    uint16_t* counts = data->m_numThreadsWaiting;
    void** semaphores = m_queueSemaphores;
    do
    {
        int count = *counts;
        *counts = 0;
        if (count > 0)
        {
            do
            {
                hkSemaphore_release_hkSemaphore_int(*semaphores, 1);
                --count;
            } while (count > 0);
        }
        ++index;
        ++counts;
        ++semaphores;
    } while (index < *(int*)((uint8_t*)this + 0xc8));
}
}   // namespace ns_hkJobQueue_releaseWaitingThreads

// @f4 0x1418f0660
namespace ns_hkJobQueue_getQueueIndexForJob {
struct LookupTable {
    uint8_t unk00[0x4c];
    int32_t base;
    uint8_t unk50[0x08];
    uint8_t entries[0x0c];
    int32_t count;
};

int32_t hkJobQueue_getQueueIndexForJob(LookupTable* table, const uint8_t* key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        uint8_t* entry = table->entries;
        uint8_t key1 = key[1];
        do {
            if (key1 == entry[-4] && key[0] == entry[0])
                return table->entries[index * 8 + 1];
            ++i;
            ++index;
            entry += 8;
        } while (i < count);
    }
    return key[1] + table->base;
}
}   // namespace ns_hkJobQueue_getQueueIndexForJob

// @f4 0x1418f06c0
namespace ns_hkJobQueue_lockQueue {
// src: PC_PDB_2019 0x1418f06c0
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
void* hkJobQueue_lockQueue(void* self) {
    EnterCriticalSection(self);
    return *(void**)((char*)self + 0x28);
}
}   // namespace ns_hkJobQueue_lockQueue

// @f4 0x1418f06e0
namespace ns_hkJobQueue_unlockQueue {
extern void (*imp_LeaveCriticalSection)(void);

void hkJobQueue_unlockQueue(void)
{
    imp_LeaveCriticalSection();
    return;
}
}   // namespace ns_hkJobQueue_unlockQueue

// @f4 0x1418f06f0
namespace ns_defaultPopDispatchFunc {
// addr: 0x1418f06f0
// src: reasoned from table dispatch on the job type byte; handler entries are 32 bytes

enum JobPopFuncResult { POP_OK = 0 };
enum JobType { JOB_TYPE_MAX = 256 };

class JobQueue;
struct DynamicData;

struct JobQueueEntry
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
};

typedef JobPopFuncResult (*PopJobFunc)(JobQueue&, DynamicData*,
                                                          JobQueueEntry&, JobQueueEntry&);

struct JobTypeFuncs
{
    PopJobFunc m_popJobFunc;
    void* m_other[3];
};

class JobQueue
{
public:
    unsigned char m_prefix[0x158];
    JobTypeFuncs m_jobFuncs[JOB_TYPE_MAX];
};

JobPopFuncResult defaultPopDispatchFunc(JobQueue& queue, DynamicData* data,
                                         JobQueueEntry& jobIn, JobQueueEntry& jobOut)
{
    JobType type = (JobType)jobIn.m_jobType;
    return queue.m_jobFuncs[type].m_popJobFunc(queue, data, jobIn, jobOut);
}
}   // namespace ns_defaultPopDispatchFunc

// @f4 0x1418f0710
namespace ns_defaultFinishDispatchFunc {
// addr: 0x1418f0710
// src: REASONED (no name in the shared symbol map; table dispatch on the entry's sub type)

struct JobQueue;
struct DynamicData;
struct JobQueueEntryInput;

struct JobQueueEntry
{
    unsigned char m_jobType;      // 0x00
    unsigned char m_jobSubType;   // 0x01
};

typedef int (*FinishJobFunc)(JobQueue& queue, DynamicData* data,
                                       const JobQueueEntry& jobIn,
                                       JobQueueEntryInput* newJobCreatedOut,
                                       void* userData);

// One 32-byte handler record per job sub type.
struct JobHandlerSlot
{
    FinishJobFunc m_finishJobFunc;   // 0x00
    void* m_reserved[3];                       // 0x08
};

struct JobQueue
{
    JobHandlerSlot m_slots[32];   // 0x00
};

// Forwards the finished job to the handler registered for its sub type.
int defaultFinishDispatchFunc(JobQueue& queue, DynamicData* data,
                  const JobQueueEntry& jobIn,
                  JobQueueEntryInput* newJobCreatedOut, void* userData)
{
    unsigned __int64 slot = jobIn.m_jobSubType;
    return queue.m_slots[slot + 11].m_finishJobFunc(queue, data, jobIn, newJobCreatedOut, userData);
}
}   // namespace ns_defaultFinishDispatchFunc

// @f4 0x1418f0730
namespace ns_hkDefaultPopJobFunc {
int hkDefaultPopJobFunc()
{
    return 0;
}
}   // namespace ns_hkDefaultPopJobFunc

// @f4 0x1418f0740
namespace ns_hkDefaultFinishJobFunc {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkDefaultFinishJobFunc()
{
    return 1;
}
}   // namespace ns_hkDefaultFinishJobFunc

// @f4 0x1418f0750
namespace ns_hkArrayUtil_construct_hkJobQueue_CustomJobTypeSetup {
namespace hkJobQueue {
// src: PC_PDB_2019 (hkJobQueue::CustomJobTypeSetup), 12 bytes
struct CustomJobTypeSetup {
    uint8_t m_data[12];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418f0750
template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_hkJobQueue_CustomJobTypeSetup

// @f4 0x1418f0860
namespace ns_hkAllocateChunk_hkJobQueue_JobQueueEntry {
// src: PC_PDB_2019 0x1418f0860

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkJobQueue
{

struct JobQueueEntry
{
    unsigned char m_unk000[0x10];  // 0x000
    unsigned char m_data[240];     // 0x010
};

}  // namespace hkJobQueue

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkJobQueue::JobQueueEntry* hkAllocateChunk<hkJobQueue::JobQueueEntry>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace ns_hkAllocateChunk_hkJobQueue_JobQueueEntry

// @f4 0x1418f0890
namespace ns_hkDeallocateChunk_hkJobQueue_JobQueueEntry {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkJobQueue
{
public:
    struct JobQueueEntry;
};

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t size);
};

struct ThreadStorage
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkDeallocateChunk_hkJobQueue_JobQueueEntry(hkJobQueue::JobQueueEntry* ptr, int numberOfObjects, int cl)
{
    ThreadStorage* storage = (ThreadStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    storage->allocator->unknown010(ptr, numberOfObjects << 8);
}
}   // namespace ns_hkDeallocateChunk_hkJobQueue_JobQueueEntry

// @f4 0x1418f08d0
namespace ns_hkArray_int_hkContainerHeapAllocator_ctor_hkArray_int_hkContainerHeapAllocator {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkBool
{
public:
    char m_bool;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
protected:
    // Copies a: allocates exactly a's size (nothing for an empty array) and copies the elements.
    // src: PC_PDB_2019 0x1418f08d0
    hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }
};


template hkArray<int, hkContainerHeapAllocator>::hkArray(const hkArray<int, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_ctor_hkArray_int_hkContainerHeapAllocator

// @f4 0x1418f09f0
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* hkQueue_hkJobQueue_JobQueueEntry_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_ctor

// @f4 0x1418f0a10
namespace ns_hkThreadLocalData_int_ctor {
// src: PC_PDB_2019 0x1418f0a10
extern "C" __declspec(dllimport) unsigned long TlsAlloc();
void* hkThreadLocalData_int_ctor(void* self) {
    unsigned long slot = TlsAlloc();
    *(unsigned long*)self = slot;
    return self;
}
}   // namespace ns_hkThreadLocalData_int_ctor

// @f4 0x1418f0a30
namespace ns_hkJobQueue_DynamicData_ctor {
struct Element
{
    uint8_t unk00[0x18];
};

void hkQueue_hkJobQueue_JobQueueEntry_ctor(Element* element);

struct Object
{
    uint8_t unk00[0x38];
    Element elements[0x14];
};

Object* hkJobQueue_DynamicData_ctor(Object* self)
{
    Element* cursor = self->elements;

    for (int i = 0x13; i >= 0; --i)
    {
        hkQueue_hkJobQueue_JobQueueEntry_ctor(cursor);
        ++cursor;
    }

    return self;
}
}   // namespace ns_hkJobQueue_DynamicData_ctor

// @f4 0x1418f0ab0
namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f0ab0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_dtor

// @f4 0x1418f0b20
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void hkQueue_hkJobQueue_JobQueueEntry_dtor(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        uint32_t bytes = count << 8;
        Allocator* allocator = data->allocator;
        allocator->unknown010(entries, bytes);
    }
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dtor

// @f4 0x1418f0b70
namespace ns_hkJobQueue_DynamicData_dtor {
struct Handle {
    uint8_t unk00[0x18];
};

void hkQueue_hkJobQueue_JobQueueEntry_dtor(Handle* handle);

struct Owner {
    uint8_t unk00[0x218];
};

void hkJobQueue_DynamicData_dtor(Owner* owner)
{
    Handle* cursor = (Handle*)((char*)owner + 0x218);
    int index = 0x13;
    do {
        cursor -= 1;
        hkQueue_hkJobQueue_JobQueueEntry_dtor(cursor);
        --index;
    } while (index >= 0);
}
}   // namespace ns_hkJobQueue_DynamicData_dtor

// @f4 0x1418f0bb0
namespace ns_hkJobQueueHwSetup_dtor {
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct ListArray {
    uint64_t unk00;
    uint64_t unk08;
    ItemList* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkJobQueueHwSetup_dtor(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->unk20(entry.data, (capacity & 0x3fffffff) * 4);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->unk20(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkJobQueueHwSetup_dtor

// @f4 0x1418f0c70
namespace ns_hkJobQueue_DynamicData_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkJobQueue_DynamicData_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x220));
  return;
}
}   // namespace ns_hkJobQueue_DynamicData_operator_new

// @f4 0x1418f0ca0
namespace ns_hkSemaphore_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSemaphore_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace ns_hkSemaphore_operator_new

// @f4 0x1418f0cd0
namespace ns_hkJobQueue_DynamicData_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

struct hkSemaphore  // src: PDB 1.10.155
{
    void* m_semaphore;
    static void operator delete(void* p, unsigned __int64 size);
};

struct Alloc
{
    virtual ~Alloc();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned __int64 size);
};

void hkSemaphore::operator delete(void* p, unsigned __int64 size)  // src: PC_PDB_2019 0x1418f0cd0
{
    if (p != nullptr)
    {
        void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Alloc* allocator = (Alloc*)router[11];
        allocator->blockFree(p, 0x220);
    }
}
}   // namespace ns_hkJobQueue_DynamicData_operator_delete

// @f4 0x1418f0d10
namespace ns_hkSemaphore_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSemaphore_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkSemaphore_operator_delete
