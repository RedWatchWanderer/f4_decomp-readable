// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418ef250
namespace ns_hkJobQueue_registerJobWithCpuThread {
struct Object {
    int32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    int32_t unk08;
};

struct Object2 {
    Object* data;
    int32_t size;
    uint32_t capacityFlags;
};

struct Owner {
    uint8_t unk000[0x330];
    Object2 array;
    int32_t unk33c;
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* allocator, Object2* array, uint32_t itemSize);
void hkJobQueue_updateJobQueryRules(Owner* owner);

void hkJobQueue_registerJobWithCpuThread(Owner* owner, int32_t a, uint8_t b, int32_t c)
{
    int32_t count = owner->array.size;
    if (count >= 1) {
        for (int64_t i = 0; i < count; ++i) {
            Object* entry = &owner->array.data[i];
            if (entry->unk00 == a && entry->unk04 == b && entry->unk08 == c)
                return;
        }
    }

    Object2* array = &owner->array;
    if (array->size == (int32_t)(array->capacityFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0xc);

    int32_t index = array->size;
    Object* slot = &array->data[index];
    array->size = index + 1;
    slot->unk00 = a;
    slot->unk04 = b;
    slot->unk08 = c;
    hkJobQueue_updateJobQueryRules(owner);
}
}   // namespace ns_hkJobQueue_registerJobWithCpuThread

// @f4 0x1418ef330
namespace ns_hkJobQueue_addJobBatch {
// Job queue types are modelled privately.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];

extern const char string_1560[];
template <class T> struct hkQueue { uint8_t raw[24]; };

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}

struct hkJob {
    uint8_t pad[4];
    uint16_t m_size;
};


struct hkJobArray {
    hkJob** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkJobQueue {
public:
    enum JobPriority { JOB_HIGH_PRIORITY = 0, JOB_LOW_PRIORITY = 1 };
    union JobQueueEntry {
        hkJob m_job;
        uint8_t m_data[256];
    };
    struct DynamicData {
        uint16_t usCounts[28];
        hkQueue<JobQueueEntry> queues[16];
    };
    uint8_t pad[0x28];

    DynamicData* lockQueue(char* apStorage) throw();
    void unlockQueue(DynamicData* apData) throw();
    int getQueueIndexForJob(const hkJob& arJob) throw();
    void checkQueueAndReleaseOneWaitingThread(int aiQueue, DynamicData* apData) throw();
    void addJobBatch(const hkJobArray& jobs, JobPriority priority) throw();
};
void hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(hkQueue<hkJobQueue::JobQueueEntry>* apQueue, const hkJobQueue::JobQueueEntry& arEntry) throw();
void hkQueue_hkJobQueue_JobQueueEntry_enqueue(hkQueue<hkJobQueue::JobQueueEntry>* apQueue, const hkJobQueue::JobQueueEntry& arEntry) throw();
void hkString_memCpy(void* apDest, const void* apSrc, int aiSize) throw();

// src: PC_PDB_2019 0x1418ef330
void hkJobQueue::addJobBatch(const hkJobArray& jobs, JobPriority priority) throw()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    MonitorTimer(pStream, string_1560);
    char dynamicDataStorage[544];
    hkJobQueue::DynamicData* pData = lockQueue(dynamicDataStorage);
    for (int i = 0; i < jobs.m_size; i++) {
        hkJobQueue::JobQueueEntry entry;
        hkString_memCpy(&entry, jobs.m_data[i], jobs.m_data[i]->m_size);
        int iQueue = getQueueIndexForJob(entry.m_job);
        if (priority == JOB_HIGH_PRIORITY) {
            hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(&pData->queues[iQueue], entry);
        } else {
            hkQueue_hkJobQueue_JobQueueEntry_enqueue(&pData->queues[iQueue], entry);
        }
        checkQueueAndReleaseOneWaitingThread(iQueue, pData);
    }
    unlockQueue(pData);
    MonitorTimer(pStream, string_92);
}
}   // namespace ns_hkJobQueue_addJobBatch

// @f4 0x1418ef930
namespace ns_hkJobQueue_setWaitPolicy {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x24];
    int m24; // +0x24
};

void* hkJobQueue_releaseWaitingThreads(void*, void*, void*) throw();
void* hkJobQueue_lockQueue(void*, void*);
void hkJobQueue_unlockQueue(void*, void*);

void hkJobQueue_setWaitPolicy(Object* __restrict apArg1, int apArg2)
{
    void* __restrict result;
    {
        unsigned char tmp[544];
        result = hkJobQueue_lockQueue(apArg1, tmp);
    }
    void* __restrict value2;
    value2 = apArg1->m28;
    apArg1->m28->m24 = apArg2;
    if (0 == apArg2)
    {
        hkJobQueue_releaseWaitingThreads(apArg1, result, value2);
    }
    hkJobQueue_unlockQueue(apArg1, result);
}
}   // namespace ns_hkJobQueue_setWaitPolicy

// @f4 0x1418efc60
namespace ns_hkJobQueue_processAllJobs {
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
        unsigned time1;
    };
    TimerCommand *m_start, *m_end, *m_capacity, *m_capacityMinus16;
    void timer(const char* name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* entry = m_end;
            entry->command = name;
            entry->time = (unsigned)__rdtsc();
            m_end = entry + 1;
        }
    }
};

class hkExternalJobProfiler {
public:
    virtual ~hkExternalJobProfiler();
    virtual void onStartJob(int type, int subtype) = 0;
    virtual void onEndJob(int type) = 0;
};

class hkJobQueue {
public:
    enum JobStatus { GOT_NEXT_JOB };
    enum WaitStatus { WAIT_FOR_NEXT_JOB };
    struct __declspec(align(16)) JobQueueEntry {
        unsigned char m_jobSubType, m_jobType;
        unsigned char jobData[254];
    };
    struct hkJobHandlerFuncs {
        typedef JobStatus (*ProcessJob)(hkJobQueue&, JobQueueEntry&);
        ProcessJob* m_processJobFuncs;
        int m_numProcessJobFuncs;
        void *m_popJobFunc, *m_finishJobFunc;
    };
    char queueConfiguration[0x148];
    hkJobHandlerFuncs m_jobFuncs[15];
    void* m_threadPool;
    char m_customJobSetup[16];
    hkExternalJobProfiler* m_externalJobProfiler;
    JobStatus getNextJob(JobQueueEntry&, WaitStatus);
    JobStatus processAllJobs(bool addTimers);
};

// src: PC_PDB_2019 0x1418efc60
hkJobQueue::JobStatus hkJobQueue::processAllJobs(bool addTimers) {
    JobQueueEntry job;
    JobStatus status = getNextJob(job, WAIT_FOR_NEXT_JOB);
    while (status == GOT_NEXT_JOB) {
        int type = job.m_jobType;
        const char* name;
        switch (type) {
        case 0: case 1: case 13: name = "TtPhysics 2012"; break;
        case 2: name = "TtCollision Query"; break;
        case 3: name = "TtRayCast Query"; break;
        case 4: name = "TtAnimation Sample and Combine"; break;
        case 5: name = "TtAnimation Sample and Blend"; break;
        case 6: name = "TtAnimation Mapping"; break;
        case 7: name = "TtBehavior"; break;
        case 8: name = "TtCloth"; break;
        case 9: name = "TtDestruction"; break;
        case 11: name = "TtCharacter Proxy"; break;
        case 12: name = "TtVehicle"; break;
        case 14: name = "TtUserJob"; break;
        default: name = "TtOther"; break;
        }
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (addTimers) stream->timer(name);
        if (m_externalJobProfiler) m_externalJobProfiler->onStartJob(type, job.m_jobSubType);
        status = m_jobFuncs[type].m_processJobFuncs[job.m_jobSubType](*this, job);
        if (m_externalJobProfiler) m_externalJobProfiler->onEndJob(type);
        if (addTimers) stream->timer("Et");
    }
    return status;
}
}   // namespace ns_hkJobQueue_processAllJobs

// @f4 0x1418efe80
namespace ns_hkJobQueue_registerJobHandler {
struct Data
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table
{
    uint8_t unk00[0x148];
    Data rows[1];
};

void hkJobQueue_registerJobHandler(Table* table, int index, Data* source)
{
    table->rows[index] = *source;
}
}   // namespace ns_hkJobQueue_registerJobHandler

// @f4 0x1418efec0
namespace ns_hkJobQueue_addJob_hkJob_hkJobQueue_JobPriority {
struct SourceData
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

struct ScratchBuffer
{
    uint8_t data[0x100];
};

void hkString_memCpy(ScratchBuffer* output, SourceData* source, uint16_t arg);
void hkJobQueue_addJob_hkJobQueue_JobQueueEntry_hkJobQueue_JobPriority(void* target, ScratchBuffer* buffer, uint32_t value);

void hkJobQueue_addJob_hkJob_hkJobQueue_JobPriority(void* target, SourceData* source, uint32_t value)
{
    ScratchBuffer buffer;
    hkString_memCpy(&buffer, source, source->unk04);
    hkJobQueue_addJob_hkJobQueue_JobQueueEntry_hkJobQueue_JobPriority(target, &buffer, value);
}
}   // namespace ns_hkJobQueue_addJob_hkJob_hkJobQueue_JobPriority

// @f4 0x1418eff10
namespace ns_hkJobQueue_addJob_hkJobQueue_JobQueueEntry_hkJobQueue_JobPriority {
void* hkJobQueue_addJobQueueLocked(void*, void*, void*, unsigned int);
void* hkJobQueue_lockQueue(void*, void*, int);
void hkJobQueue_unlockQueue(void*, void*);

void hkJobQueue_addJob_hkJobQueue_JobQueueEntry_hkJobQueue_JobPriority(void* apArg1, void* apArg2, int apArg3)
{
    void* __restrict result;
    {
        unsigned char tmp[544];
        result = hkJobQueue_lockQueue(apArg1, tmp, apArg3);
        hkJobQueue_addJobQueueLocked(apArg1, result, apArg2, apArg3);
    }
    hkJobQueue_unlockQueue(apArg1, result);
}
}   // namespace ns_hkJobQueue_addJob_hkJobQueue_JobQueueEntry_hkJobQueue_JobPriority

// @f4 0x1418eff80
namespace ns_hkJobQueue_addJobQueueLocked {
int hkJobQueue_getQueueIndexForJob(void* self, void* key);
void hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(void* entry, void* key);
void hkQueue_hkJobQueue_JobQueueEntry_enqueue(void* entry, void* key);
void hkJobQueue_checkQueueAndReleaseOneWaitingThread(void* self, int index, void* base);

void hkJobQueue_addJobQueueLocked(void* self, void* base, void* key, int flag)
{
    int index = hkJobQueue_getQueueIndexForJob(self, key);
    int64_t i = index;

    void* entry = (uint8_t*)base + (i * 2 + 7 + i) * 8;

    if (flag == 0)
        hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(entry, key);
    else
        hkQueue_hkJobQueue_JobQueueEntry_enqueue(entry, key);

    hkJobQueue_checkQueueAndReleaseOneWaitingThread(self, index, base);
}
}   // namespace ns_hkJobQueue_addJobQueueLocked
