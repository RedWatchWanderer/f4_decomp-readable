// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "Setting.h"

// @f4 0x141d75080
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkWorld(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

// src: PC_PDB_2019 0x141d75080
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkWorld(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld

// @f4 0x141d751d0
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkWorld {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_141d751d0
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_bhkWorld();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_bhkWorld(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_141d751d0::BSTScatterTableBase_SetAtIfNotPresentImpl_bhkWorld(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_bhkWorld();
        result = BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_bhkWorld

// @f4 0x141d75270
namespace ns_StepHelper_lambda_6bb8fd84 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_90;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_6bb8fd84(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_6bb8fd84

// @f4 0x141d75410
namespace ns_StepHelper_lambda_9506c988 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_90;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_9506c988(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_9506c988

// @f4 0x141d755b0
namespace ns_StepHelper_lambda_a931b903 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_90;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_a931b903(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_a931b903

// @f4 0x141d75750
namespace ns_StepHelper_lambda_b42a698c {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_90;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_b42a698c(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_b42a698c

// @f4 0x141d75ac0
namespace ns_StepHelper_lambda_e182d59b {

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

class hknpSolverData;
struct hkTaskGraph;

class hknpWorld {
public:
    void generateSolveTasks(hknpSolverData*& apSolverData, hkTaskGraph* apGraph);
};

class hkTask {
public:
    virtual ~hkTask();
    virtual void getClassType() const;
    virtual void calcContentStatistics() const;
    virtual void deleteThisReferencedObject() const;
    virtual void process();

    long m_memSizeAndRefCount;
};

struct hkTaskGraph {
    struct TaskInfo {
        hkTask* m_task;
        int32_t m_numSubtasks;
        int32_t m_pad0c;
    };

    TaskInfo* m_tasksData;
    int32_t m_tasksSize;
    int32_t m_tasksCapacity;
    void* m_dependenciesData;
    int32_t m_dependenciesSize;
    int32_t m_dependenciesCapacity;
};

namespace BSJobs {
    class JobList {
    public:
        void AddJob(void (*apJobFunc)(void*), void* apJobData, const char* apName);
        void Submit(JobList* apWaitList, bool abWait);
    };
}

struct bhkTaskSchedule {
    uint8_t pad00[0x20];
    uint32_t m_maxThreads;
    uint32_t m_signalCount;
    long m_releaseCount;
};

struct StepFunctor {
    hknpWorld* m_world;
    hknpSolverData** m_solverData;
};

struct ThreadWaitContext {
    uint8_t pad00[0x38];
    void* m_eventHandle;
};

void bhkTaskSchedule_ctor(bhkTaskSchedule* apSchedule, hkTaskGraph* apGraph);
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);
void ProcessTaskScheduleFn(void* apSchedule);

extern void* bhkTaskSchedule_TasksAvailSema;
extern ThreadWaitContext* BSTSingletonSDMBase_pinstanceS_90;

// src: PC_PDB_2019 0x141d75ac0
void StepHelper_lambda_e182d59b(
    hkTaskGraph& arGraph,
    BSJobs::JobList* apJobList,
    unsigned int aTotalThreads,
    bool abThread,
    const StepFunctor& aFunctor)
{
    bool done;
    do {
        aFunctor.m_world->generateSolveTasks(*aFunctor.m_solverData, &arGraph);
        done = (arGraph.m_tasksSize == 0);
        if (!done) {
            if (arGraph.m_tasksSize == 1 && arGraph.m_tasksData[0].m_numSubtasks == 1) {
                arGraph.m_tasksData[0].m_task->process();
            } else {
                bhkTaskSchedule schedule;
                bhkTaskSchedule_ctor(&schedule, &arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.m_maxThreads;
                if (aTotalThreads < count) {
                    count = aTotalThreads;
                }
                schedule.m_signalCount = abThread ? count : 0;
                if (schedule.m_signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102ul) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.m_releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        apJobList->AddJob(ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->m_eventHandle, 0xFFFFFFFFul, 0);
                MemoryManager::AutoScrapBuffer* scrapBuffer = static_cast<MemoryManager::AutoScrapBuffer*>(static_cast<void*>(&schedule));
                scrapBuffer->~AutoScrapBuffer();
            }
        }
        hkTaskGraph::TaskInfo* tasks = arGraph.m_tasksData;
        for (int i = arGraph.m_tasksSize - 1; i >= 0; --i) {
            hkTask* task = tasks[i].m_task;
            if (task != 0) {
                if (static_cast<uint16_t>(static_cast<uint32_t>(task->m_memSizeAndRefCount) >> 16) != 0) {
                    uint32_t oldValue;
                    uint32_t newValue;
                    do {
                        oldValue = static_cast<uint32_t>(task->m_memSizeAndRefCount);
                        newValue = (oldValue & 0xFFFF0000u) | (((oldValue & 0xFFFFu) - 1u) & 0xFFFFu);
                    } while (_InterlockedCompareExchange(&task->m_memSizeAndRefCount, static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
                    if ((newValue & 0xFFFFu) == 0) {
                        task->deleteThisReferencedObject();
                    }
                }
            }
            tasks[i].m_task = 0;
        }
        arGraph.m_tasksSize = 0;
        arGraph.m_dependenciesSize = 0;
    } while (!done);
}
}   // namespace ns_StepHelper_lambda_e182d59b

// @f4 0x141d75c90
namespace ns_StepHelper_lambda_eb280a05 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_90;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_eb280a05(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_eb280a05

// @f4 0x141d75e30
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9 {
struct SceneObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct AttachedObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void SetOwner(SceneObject* owner);

    SceneObject* owner;
};

struct SceneObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        AttachedObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->owner != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    AttachedObject* attached;
};

struct SceneNode : SceneObject
{
    uint8_t unknown108[0x20];
    SceneObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(SceneObject* object, void* context)
{
    int result = 0;
    if (object != NULL)
    {
        object->ClearAttached();

        SceneNode* node = object->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                SceneObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(child, context);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9

// @f4 0x141d75f20
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_298d2b16_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_298d2b16_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16

// @f4 0x141d780a0
namespace ns_BSTScatterTableBase_dtor_bhkWorld_2 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController_u_int(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_bhkWorld_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController_u_int(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkWorld_2

// @f4 0x141d78160
namespace ns_BSTScatterTableBase_dtor_bhkWorld_3 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_bhkWorld_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkWorld_3

// @f4 0x141d78370
namespace ns_DeferredPhysicsWorld_Command_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x20.  src: reasoned
struct HavokReferenceOwner {
    void ClearReference();

    uint8_t unk000[0x20];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace ns_DeferredPhysicsWorld_Command_dtor

// @f4 0x141d78460
namespace ns_bhkBlockStreamAllocator_2048_dtor {
// The stream allocator: a vtable, two heap blocks and a pad.  src: reasoned name
struct StreamAllocator {
    void** vtbl;     // +0x00
    char pad08[8];
    void* block10;   // +0x10
    void* block18;   // +0x18
};

// The allocator vtable and the base-object vtable.  src: RTTI
extern "C" void* bhkBlockStreamAllocator_2048_vftable[];
extern "C" void* hkBaseObject_vftable[];

// The per-thread allocator slot used to free the blocks.  src: reasoned name
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);

// Returns one block to the allocator.  src: reasoned name
extern "C" void hkMemoryRouter_alignedFree(void* context, void* block);

// Releases the two blocks and drops to the base vtable.  src: reasoned name
void bhkBlockStreamAllocator_2048_dtor(StreamAllocator* self)
{
    void* first = self->block10;
    self->vtbl = bhkBlockStreamAllocator_2048_vftable;

    void* thread = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(*reinterpret_cast<void**>(static_cast<char*>(thread) + 0x58), first);

    void* second = self->block18;
    thread = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(*reinterpret_cast<void**>(static_cast<char*>(thread) + 0x58), second);

    self->vtbl = hkBaseObject_vftable;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_dtor

// @f4 0x141d784d0
namespace ns_hkArray_dtor_bhkWorld {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_bhkWorld(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_bhkWorld

// @f4 0x141d78530
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclFullClothJob_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_dtor

// @f4 0x141d785e0
namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hclBSClothParameterizedWindAction_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_dtor

// @f4 0x141d78640
namespace ns_hkRefPtr_hclBSWorld_dtor {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. Intrusively reference-counted node: a 16-bit count packed next to a
// 16-bit flag word, destroyed through its fourth virtual function when the count reaches zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. Owner of one reference; clearing it drops the object it held.
class RefCountedHandle {
public:
    void hkRefPtr_hclBSWorld_dtor();

    RefCountedObject* m_ptr;
};

void RefCountedHandle::hkRefPtr_hclBSWorld_dtor()
{
    RefCountedObject* old = m_ptr;
    if (old != 0 && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = 0;
}
}   // namespace ns_hkRefPtr_hclBSWorld_dtor

// @f4 0x141d786a0
namespace ns_hkRefPtr_hknpScaledConvexShape_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpScaledConvexShape_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpScaledConvexShape_dtor

// @f4 0x141d78710
namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor

// @f4 0x141d787c0
namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor {
struct Object;

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	char pad38[0x8];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
	Member58_Object k58;
};

void BSTArray_Clear_bhkWorld_8(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);

void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Object* apThis)
{
	BSTArray_Clear_bhkWorld_8(&apThis->k48, 1);
	BSTArrayBase_dtor(&apThis->k58);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->k48);
	if (apThis->u30)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u30);
	apThis->u40 = 0;
	}
	BSTArrayBase_dtor(&apThis->u40);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u30);
	if (apThis->u18)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u18);
	apThis->u28 = 0;
	}
	BSTArrayBase_dtor(&apThis->u28);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u18);
	if (apThis->u0)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(apThis);
	apThis->u10 = 0;
	}
	BSTArrayBase_dtor(&apThis->u10);
	BSTAlignedHeapArrayAllocatorBase_dtor(apThis);
}
}   // namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor

// @f4 0x141d78900
namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_dtor {
// Stand-ins: allocator (Deallocate = BSTAlignedHeapArrayAllocatorBase_Deallocate, dtor = BSTAlignedHeapArrayAllocatorBase_dtor) and size base (dtor = BSTArrayBase_dtor).
class Allocator_BSTAlignedHeapArrayAllocatorBase_dtor
{
public:
    ~Allocator_BSTAlignedHeapArrayAllocatorBase_dtor() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
};

struct Base_BSTArrayBase_dtor : public BSTArrayBase
{
    ~Base_BSTArrayBase_dtor() throw();
};

template <class T>
class Array : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    ~Array() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// The array at +0x60 is cleared (BSTArray_Clear_bhkWorld) before its own destruction.
template <class T>
class ClearedArray : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    void BSTArray_Clear_bhkWorld(bool flag) throw();

    ~ClearedArray() throw() { BSTArray_Clear_bhkWorld(true); }
};

class Member_BSTScatterTableBase_dtor_bhkWorld_3
{
public:
    ~Member_BSTScatterTableBase_dtor_bhkWorld_3() throw();

    char pad[0x40];
};

class Owner
{
public:
    ~Owner() throw();

    Array<void*> a0;                 // 0x00
    Array<void*> a1;                 // 0x18
    Array<void*> a2;                 // 0x30
    Array<void*> a3;                 // 0x48
    ClearedArray<void*> a4;          // 0x60
    char pad78[8];
    Member_BSTScatterTableBase_dtor_bhkWorld_3 m;                    // 0x80
};

Owner::~Owner() throw()
{
}
}   // namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_dtor

// @f4 0x141d78a00
namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor {
// The vtable slots this function uses.  src: reasoned name
struct RefThing;

struct RefThingVtable
{
    void* m_pUnused[3];
    void (*m_pDeleteThis)(RefThing* aSelf);
};

// The reference-counted thing the owner holds.  src: reasoned name
struct RefThing
{
    RefThingVtable* m_pVtable;      // +0x00
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// The owner of the reference.  src: reasoned name
struct RefHolder
{
    char pad0[0x20];
    RefThing* m_pField20;  // +0x20
};

// Lowers the low 16-bit count and returns the new whole word.
// src: reasoned name
static __forceinline long DecRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue - 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
    return newValue;
}

// Drops the held reference, deleting the thing when its count reaches zero.
// src: reasoned name
void DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor(RefHolder* self)
{
    RefThing* thing = self->m_pField20;
    if (thing && *(unsigned short*)((char*)thing + 0x0A) != 0)
    {
        long value = DecRef16(&thing->m_uiRefAndFlags);
        if ((value & 0xFFFF) == 0)
            thing->m_pVtable->m_pDeleteThis(thing);
    }
    self->m_pField20 = NULL;
}
}   // namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor

// @f4 0x141d78a90
namespace ns_hknpBSWorld_dtor {
class AllocatorHeap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* data, int size);
};

extern AllocatorHeap hkContainerHeapAllocator_s_alloc;

class hknpBSWorldBase_hknpWorld_dtor
{
public:
    virtual ~hknpBSWorldBase_hknpWorld_dtor() throw();
    char pad08[0x6e8 - 8];
};

struct Member_BSTScatterTableBase_dtor_LoadedAreaBound
{
    ~Member_BSTScatterTableBase_dtor_LoadedAreaBound() throw();
    char data[0x30];
};

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct Array
{
    ~Array() throw()
    {
        if (!(flags & DONT_DEALLOCATE_FLAG))
        {
            AllocatorHeap& heap = hkContainerHeapAllocator_s_alloc;
            heap.Free(data, count * 8 + 8);
        }
    }
    void* data;         // 0x718
    int flags;          // 0x720
    int count;          // 0x724
};

class hknpBSWorld : public hknpBSWorldBase_hknpWorld_dtor
{
public:
    virtual ~hknpBSWorld() throw();

    Member_BSTScatterTableBase_dtor_LoadedAreaBound member;    // 0x6e8
    Array array;
};

hknpBSWorld::~hknpBSWorld() throw()
{
}
}   // namespace ns_hknpBSWorld_dtor

// @f4 0x141d78b60
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_operator_new

// @f4 0x141d78b90
namespace ns_hkSignal2_GlobalSlot_operator_new_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_operator_new_bhkWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_new_bhkWorld

// @f4 0x141d78bc0
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_operator_new

// @f4 0x141d78bf0
namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld

// @f4 0x141d78c20
namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld_2 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkWorld_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld_2

// @f4 0x141d78c50
namespace ns_hkSignal3_MemberSlot_operator_new_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal3_MemberSlot_operator_new_bhkWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal3_MemberSlot_operator_new_bhkWorld

// @f4 0x141d78c80
namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld_3 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkWorld_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld_3

// @f4 0x141d78cb0
namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld_4 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkWorld_4()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkWorld_4

// @f4 0x141d78cf0
namespace ns_hclSimpleWindAction_operator_new_u_int64 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclSimpleWindAction_operator_new_u_int64(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclSimpleWindAction_operator_new_u_int64

// @f4 0x141d78d20
namespace ns_hclWorld_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclWorld_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclWorld_operator_new

// @f4 0x141d78d50
namespace ns_hkBlockStreamAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkBlockStreamAllocator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkBlockStreamAllocator_operator_new

// @f4 0x141d78d90
namespace ns_hkTaskQueue_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkTaskQueue_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkTaskQueue_operator_new

// @f4 0x141d78dc0
namespace ns_hkbnpPhysicsInterface_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbnpPhysicsInterface_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbnpPhysicsInterface_operator_new

// @f4 0x141d78df0
namespace ns_hknpBSBroadPhaseConfig_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSBroadPhaseConfig_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSBroadPhaseConfig_operator_new

// @f4 0x141d78e30
namespace ns_hknpBSWorld_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSWorld_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSWorld_operator_new

// @f4 0x141d78e80
namespace ns_hknpPhysicsSystem_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpPhysicsSystem_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpPhysicsSystem_operator_new

// @f4 0x141d78eb0
namespace ns_DeferredPhysicsWorld_Command_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DeferredPhysicsWorld_Command_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_DeferredPhysicsWorld_Command_operator_delete

// @f4 0x141d78ef0
namespace ns_hkSignal2_GlobalSlot_operator_delete_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_operator_delete_bhkWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_bhkWorld

// @f4 0x141d78f30
namespace ns_hkSignal2_GlobalSlot_operator_delete_bhkWorld_2 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_operator_delete_bhkWorld_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_bhkWorld_2

// @f4 0x141d78f70
namespace ns_hkSignal2_GlobalSlot_operator_delete_bhkWorld_3 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_operator_delete_bhkWorld_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_bhkWorld_3

// @f4 0x141d78fb0
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld

// @f4 0x141d78ff0
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld_2 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkWorld_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld_2

// @f4 0x141d79030
namespace ns_hkSignal3_MemberSlot_operator_delete_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal3_MemberSlot_operator_delete_bhkWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal3_MemberSlot_operator_delete_bhkWorld

// @f4 0x141d79070
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld_3 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkWorld_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld_3

// @f4 0x141d790b0
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld_4 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkWorld_4(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWorld_4

// @f4 0x141d79100
namespace ns_hkSignal2_Slot_operator_delete_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_bhkWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_bhkWorld

// @f4 0x141d79140
namespace ns_hkSignal2_Slot_operator_delete_bhkWorld_2 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_bhkWorld_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_bhkWorld_2

// @f4 0x141d79180
namespace ns_hkSignal2_Slot_operator_delete_bhkWorld_3 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_bhkWorld_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_bhkWorld_3

// @f4 0x141d791c0
namespace ns_hkSignal3_Slot_operator_delete_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal3_Slot_operator_delete_bhkWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal3_Slot_operator_delete_bhkWorld

// @f4 0x141d79200
namespace ns_bhkWorld_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkWorld_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_bhkWorld_operator_delete

// @f4 0x141d79240
namespace ns_hclWorld_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclWorld_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclWorld_operator_delete

// @f4 0x141d79290
namespace ns_hknpBSShapeCodec_operator_delete {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The per-thread router; only its heap allocator is used here.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: PDB 1.10.155 hknpBSShapeCodec::operator delete
void __fastcall hknpBSShapeCodec_operator_delete(hkReferencedObject* p, unsigned __int64 nbytes)
{
    unsigned int size = (unsigned int)nbytes;
    if (p->m_memSizeAndFlags != (unsigned short)0xffff)
        size = p->m_memSizeAndFlags;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace ns_hknpBSShapeCodec_operator_delete

// @f4 0x141d792e0
namespace ns_hknpBSWorld_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// hknpBSWorld_operator_delete: frees a block through the current thread's allocator, using the block's
// recorded size unless it is unknown (0xFFFF), in which case the caller's size is used.

struct ThreadAllocator
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Free(void* a_block, unsigned int a_size);
};

struct ThreadMemoryContext
{
    unsigned char pad00[0x58];
    ThreadAllocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct SizedBlock
{
    void hknpBSWorld_operator_delete(unsigned long long a_size);

    unsigned char pad00[0xa];
    unsigned short recordedSize;
};

void SizedBlock::hknpBSWorld_operator_delete(unsigned long long a_size)
{
    if (recordedSize != 0xffff) {
        a_size = recordedSize;
    }
    ThreadMemoryContext* context = static_cast<ThreadMemoryContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->Free(this, static_cast<unsigned int>(a_size));
}
}   // namespace ns_hknpBSWorld_operator_delete

// @f4 0x141d79330
namespace ns_hknpBackfaceCollisionModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpBackfaceCollisionModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpBackfaceCollisionModifier_operator_delete

// @f4 0x141d79370
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_operator_assign {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct Cls {
    void* ptr;
};

extern "C" Cls* BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_operator_assign(Cls* self, void* value)
{
    if (value != self->ptr) {
        BSReadWriteLock_LockForRead(value);
        if (self->ptr != nullptr) {
            BSReadWriteLock_UnlockRead(self->ptr);
        }
        self->ptr = value;
    }
    return self;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_operator_assign

// @f4 0x141d79420
namespace ns_hknpBodyQuality_operator_eq {
int hkString_memCmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 16-byte values compare equal through hkString_memCmp. Name unknown.
bool hknpBodyQuality_operator_eq(const void* a, const void* b)
{
    return hkString_memCmp(a, b, 0x10) == 0;
}
}   // namespace ns_hknpBodyQuality_operator_eq

// @f4 0x141d79700
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_7f50d2d3_operator_call {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// A read/write lock.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void UnlockWrite();

    uint64_t unk00;
};

class LockedObject : public hkReferencedObject {
public:
    uint8_t unk10[0x6c8];
    BSReadWriteLock lock;
};

// Unlocks the object and drops a reference; always continues.
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_7f50d2d3_operator_call(void* unused, LockedObject** object) {
    LockedObject* locked = *object;
    locked->lock.UnlockWrite();
    locked->removeReference();
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_7f50d2d3_operator_call

// @f4 0x141d79750
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_dfcf8f7c_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSReadWriteLock_LockForWrite(unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_dfcf8f7c_operator_call(void*, Arg1* apArg1)
{
	BSReadWriteLock_LockForWrite(apArg1->u0 + 0x6d8);
	return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_dfcf8f7c_operator_call

// @f4 0x141d79770
namespace ns_BSTArray_scalar_deleting_dtor_bhkWorld {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_dtor_bhkWorld(void* apArg1, int apArg2)
{
    BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_bhkWorld

// @f4 0x141d797d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld

// @f4 0x141d79820
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld_2 {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld_2

// @f4 0x141d79870
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld_3(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkWorld_3

// @f4 0x141d798c0
namespace ns_DeferredPhysicsWorld_Command_scalar_deleting_dtor {
union PackedReferenceCounts
{
    long value;
    struct
    {
        unsigned int references : 16;
        unsigned int flags : 16;
    } parts;
};

struct PackedReferenceObject
{
    void** vtable;
    PackedReferenceCounts counts;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: reasoned name; releases a packed reference and optionally frees its aligned owner.
void* DestroyPackedReferenceOwner(void* owner, unsigned int flags)
{
    PackedReferenceObject** slot = reinterpret_cast<PackedReferenceObject**>(
        static_cast<char*>(owner) + 0x20);
    PackedReferenceObject* object = *slot;
    if (object && object->counts.parts.flags) {

        PackedReferenceCounts expected;
        PackedReferenceCounts desired;
        do {
            expected.value = object->counts.value;
            desired = expected;
            --desired.parts.references;
        } while (_InterlockedCompareExchange(&object->counts.value,
                    desired.value, expected.value) != expected.value);
        if (!desired.parts.references) {
            typedef void (*Release)(PackedReferenceObject*);
            ((Release)object->vtable[3])(object);
        }
    }
    *slot = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, true);
    }
    return owner;
}
}   // namespace ns_DeferredPhysicsWorld_Command_scalar_deleting_dtor

// @f4 0x141d79960
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_bhkWorld {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpBodyManagerGlobalSlotVoidCdeclHknpWorldHknpBodyManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpBodyManagerGlobalSlotVoidCdeclHknpWorldHknpBodyManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_bhkWorld

// @f4 0x141d799a0
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_bhkWorld_2 {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpConstraintManagerGlobalSlotVoidCdeclHknpWorldHknpConstraintManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpConstraintManagerGlobalSlotVoidCdeclHknpWorldHknpConstraintManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_bhkWorld_2

// @f4 0x141d799e0
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_bhkWorld_3 {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpMotionManagerGlobalSlotVoidCdeclHknpWorldHknpMotionManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpMotionManagerGlobalSlotVoidCdeclHknpWorldHknpMotionManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_bhkWorld_3

// @f4 0x141d79a20
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkTrapListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkTrapListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld

// @f4 0x141d79a60
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_2 {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpBSWorld(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_2

// @f4 0x141d79aa0
namespace ns_hkSignal3_MemberSlot_scalar_deleting_dtor_bhkWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal3_MemberSlot_scalar_deleting_dtor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal3_MemberSlot_scalar_deleting_dtor_bhkWorld

// @f4 0x141d79ae0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_3 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_3

// @f4 0x141d79b20
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_4 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_2(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWorld_4

// @f4 0x141d79b60
namespace ns_bhkBlockStreamAllocator_2048_scalar_deleting_dtor {
struct Object;
struct Result0;
struct Result2;
struct Result4;
class Type4_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Result0
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result2
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result4
{
	char pad00[0x58];
	Type4_58* p58;
};

class Type4_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* bhkBlockStreamAllocator_2048_vftable[];
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_alignedFree(unsigned __int64, unsigned __int64);

Object* bhkBlockStreamAllocator_2048_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	apThis->pVtable = bhkBlockStreamAllocator_2048_vftable;
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r0->u58, v0);
	unsigned __int64 v1 = apThis->u18;
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r2->u58, v1);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v2 = apThis->ua;
	unsigned int v3;
	v3 = 0x38;
	if ((unsigned short)v2 != 0xffff)
	{
	v3 = (unsigned short)v2;
	}
	Result4* r4 = (Result4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r4->p58->V2(apThis, v3);
	}
	return apThis;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_scalar_deleting_dtor

// @f4 0x141d79c10
namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d79c10 {
    hkRefPtr_141d79c10& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141d79c10& hkRefPtr_141d79c10::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_scalar_deleting_dtor

// @f4 0x141d79c80
namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor {
// Reference: saved FNV hkpcharacterproxy.cpp owned-array teardown; target stride48, global allocator, and independent outer MemoryManager release.
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->Free(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;
struct Object {void* field0;Array entries;Object* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor(unsigned);};
Object* Object::bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor(unsigned flags){entries.Clear(&hkContainerHeapAllocator_s_alloc);if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor

// @f4 0x141d79d10
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_bhkWorld {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpBodyManagerSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpBodyManagerSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_bhkWorld

// @f4 0x141d79d50
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_bhkWorld_2 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
};

class hkSlot
{
public:
    virtual ~hkSlot() throw() {}

    hkSlot* next;
    void* callbackOwner;
    hkSlot* hkSignal2_Slot_scalar_deleting_dtor_bhkWorld(uint32_t deleteFlags);
};

hkSlot* hkSlot::hkSignal2_Slot_scalar_deleting_dtor_bhkWorld(uint32_t deleteFlags)
{
    this->hkSlot::~hkSlot();
    if (deleteFlags & 1)
    {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, sizeof(hkSlot));
    }
    return this;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_bhkWorld_2

// @f4 0x141d79d90
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_bhkWorld_3 {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpMotionManagerSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpMotionManagerSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_bhkWorld_3

// @f4 0x141d79dd0
namespace ns_hkSignal3_Slot_scalar_deleting_dtor_bhkWorld {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal3HknpWorldHknpConstraintCinfoConstHkHandleUnsignedInt2_HknpConstraintIdDiscriminantSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal3HknpWorldHknpConstraintCinfoConstHkHandleUnsignedInt2_HknpConstraintIdDiscriminantSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal3_Slot_scalar_deleting_dtor_bhkWorld

// @f4 0x141d79e10
namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor

// @f4 0x141d79e70
namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor

// @f4 0x141d79ed0
namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void*, int);

void* DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DeferredPhysicsWorld_ThreadLocalCommands_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_dtor

// @f4 0x141d79f30
namespace ns_bhkCharProxyManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_dtor(void*, int);

void* bhkCharProxyManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharProxyManager_scalar_deleting_dtor

// @f4 0x141d79f90
namespace ns_bhkCharRigidBodyManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_dtor(void*, int);

void* bhkCharRigidBodyManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharRigidBodyManager_scalar_deleting_dtor

// @f4 0x141d79ff0
namespace ns_bhkMultithreadedSystem_scalar_deleting_dtor {
// Data and callees, by address.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void bhkMultithreadedSystem_dtor(void* self);
void MemoryManager_UpdateInitState(void* pool, void* initState);
void MemoryManager_Deallocate(void* pool, void* block, int zero);

// Runs the object's teardown; when bit 0 of flags is set, releases the block through the shared pool.
// Returns the object pointer.
void* bhkMultithreadedSystem_scalar_deleting_dtor(void* self, uint32_t flags) {
    bhkMultithreadedSystem_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_bhkMultithreadedSystem_scalar_deleting_dtor

// @f4 0x141d7b0d0
namespace ns_BSTArray_ConstructDefaultItems_bhkWorld_2 {
struct ArraySlot24 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray { ArraySlot24* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkWorld_2

// @f4 0x141d7b1f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkWorld {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkWorld(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkWorld

// @f4 0x141d7b230
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkWorld_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkWorld_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkWorld_2

// @f4 0x141d7b270
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkWorld_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkWorld_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkWorld_3

// @f4 0x141d7b370
namespace ns_BSTArray_DestructItems_bhkWorld {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_141d7b370 {
    // Drops the reference.
    ~hkRefPtr_141d7b370()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement {
    uint8_t unk00[0x20];
    hkRefPtr_141d7b370 object;
    uint8_t unk28[0x18];
};

// An hkArray of those elements: only its data pointer is used here.  src: reasoned
struct HavokReferenceElementArray {
    HavokReferenceElement* data;
};

// src: reasoned name (destroys count elements from start)
void DestructHavokElements(HavokReferenceElementArray* array, unsigned int start, unsigned int count)
{
    HavokReferenceElement* elements = array->data + start;
    for (unsigned int i = 0; i < count; i++)
        elements[i].~HavokReferenceElement();
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld

// @f4 0x141d7b450
namespace ns_BSTArray_DestructItems_bhkWorld_2 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Item48 { char data[0x30]; };

struct Entry18
{
    uint64_t id;
    Item48* data;
    int size;
    uint32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacityAndFlags & 0x3fffffff) * sizeof(Item48));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct Holder
{
    Entry18* entries;
    void BSTArray_DestructItems_bhkWorld(uint32_t start, uint32_t count);
};

void Holder::BSTArray_DestructItems_bhkWorld(uint32_t start, uint32_t count)
{
    Entry18* e = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        e[i].ClearAndDeallocate();
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld_2

// @f4 0x141d7b510
namespace ns_BSTArray_DestructItems_bhkWorld_3 {
struct Element96 { char bytes[0x60]; };
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Element96* e);
struct Element96Array { Element96* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array::DestroyRange(uint32_t index, uint32_t count) { Element96* p = data + index; for (uint32_t i = 0; i < count; i++) bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(&p[i]); }
}   // namespace ns_BSTArray_DestructItems_bhkWorld_3

// @f4 0x141d7b550
namespace ns_BSTArray_DestructItems_bhkWorld_4 {
// The same machine code as BSTArray<BSPathingNode,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1407a4250); the declarations below are named after that copy's types.

// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_bhkWorld_3(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::BSTArray_DestructItems_bhkWorld_3(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld_4

// @f4 0x141d7b590
namespace ns_BSTArray_DestructItems_bhkWorld_5 {
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* element);

struct ElementArrayOwner
{
    uint8_t* elements;
};

void BSTArray_DestructItems_bhkWorld_4(ElementArrayOwner* owner, uint32_t index, uint32_t count)
{
    uint8_t* element = owner->elements + (uint64_t)index * 0xa8;
    for (uint32_t i = 0; i < count; ++i)
    {
        DeferredPhysicsWorld_ThreadLocalCommands_dtor(element);
        element += 0xa8;
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld_5

// @f4 0x141d7b5e0
namespace ns_BSTArray_DestructItems_bhkWorld_6 {
struct bhkNPCollisionObject;

// src: PDB 1.10.155
template <class T>
struct NiPointer { T* ptr; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct bhkNPCollisionObject {
    virtual void unknownVirtual();
    virtual void decRef();
    volatile long refCount;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x141d7b5e0
void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> ItemArray;
    ItemArray* item = reinterpret_cast<ItemArray*>((char*)this->data + (size_t)aiStartIndex * 24);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)item->data;
            if (items != nullptr)
            {
                unsigned int count = item->size;
                if (count != 0)
                {
                    unsigned __int64 n = count;
                    do
                    {
                        bhkNPCollisionObject* object = items->ptr;
                        if (object != nullptr)
                        {
                            uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                            if (newRefCount == 0)
                                object->decRef();
                        }
                        ++items;
                    } while (--n != 0);
                }
                item->Deallocate();
                item->size = 0;
            }
            BSTArrayBase_dtor(static_cast<BSTArrayBase*>(item));
            BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(item));
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld_6

// @f4 0x141d7b690
namespace ns_BSTArray_DestructItems_bhkWorld_7 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld_7

// @f4 0x141d7b760
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkWorld {
struct hknpBSWorld; // src: PDB 1.10.155

// Scatter-table entry: the stored world pointer plus the link to the next
// entry in its bucket. src: PDB 1.10.155
// (BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    hknpBSWorld* Item;              // offset 0
    BSTScatterTableEntry* pNext;    // offset 8
};

// Scatter-table kernel: free-list state of the table.
// src: PDB 1.10.155
// (BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,...>,8>)
struct BSTScatterTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    BSTScatterTableEntry* pTerminator; // offset 0x10

    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is
// free. src: PDB 1.10.155 (BSTScatterTableKernel<...>::GetNewEntry)
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSTScatterTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            BSTScatterTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkWorld

// @f4 0x141d7b7b0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_bhkWorld {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_bhkWorld

// @f4 0x141d7b7e0
namespace ns_BSTScatterTableKernel_GetOccupied_bhkWorld {
// BSTScatterTableKernel_GetOccupied_bhkWorld: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_bhkWorld(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_bhkWorld

// @f4 0x141d7b800
namespace ns_bhkWorld_GetRTTI {
class NiRTTI;
class bhkWorld;
extern const NiRTTI bhkWorld_ms_RTTI;

// src: RTTI identifies the receiver of bhkWorld_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkWorld_GetRTTI(const bhkWorld*)
{
    return &bhkWorld_ms_RTTI;
}
}   // namespace ns_bhkWorld_GetRTTI

// @f4 0x141d7b810
namespace ns_bhkWorld_GetRecFunction {
extern void* bhkWorld_pRecFunctionA[];

void* bhkWorld_GetRecFunction(int32_t index)
{
    return bhkWorld_pRecFunctionA[index];
}
}   // namespace ns_bhkWorld_GetRecFunction

// @f4 0x141d7b820
namespace ns_bhkWorld_GethkOrigin {
// lea rax, [rcx + 0x50]. // src: reasoned name

void* bhkWorld_GethkOrigin(void* self)
{
    return (char*)self + 0x50;
}
}   // namespace ns_bhkWorld_GethkOrigin

// @f4 0x141d7b830
namespace ns_BSTScatterTableDefaultHashPolicy_hknpBSWorld_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_hknpBSWorld_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hknpBSWorld_Hash

// @f4 0x141d7b880
namespace ns_BSTSingletonSDM_InitSDM_bhkWorld {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_219[];
extern void* BSTSingletonSDMBase_pinstanceS_351;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDM_InitSDM_bhkWorld()
{
    if (BSTSingletonSDMBase_pinstanceS_351 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_351 = bhkBipedOrientationController_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_219);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_bhkWorld

// @f4 0x141d7b8b0
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_53;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_53 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_53 = bhkCollisionFilter_ctor(BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141d7b8e0
namespace ns_BSTSingletonSDM_InitSDM_bhkWorld_2 {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* bhkMultithreadedSystem_ctor();
};

extern Registry BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_90;  // cached entry

void BSTSingletonSDM_InitSDM_bhkWorld_2()
{
	if (!BSTSingletonSDMBase_pinstanceS_90)
		BSTSingletonSDMBase_pinstanceS_90 = BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer.bhkMultithreadedSystem_ctor();
}
}   // namespace ns_BSTSingletonSDM_InitSDM_bhkWorld_2

// @f4 0x141d7b980
namespace ns_BSTSingletonSDMBase_InitSDM_bhkWorld {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_219[];
extern void* BSTSingletonSDMBase_pinstanceS_351;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDMBase_InitSDM_bhkWorld()
{
    if (BSTSingletonSDMBase_pinstanceS_351 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_351 = bhkBipedOrientationController_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_219);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkWorld

// @f4 0x141d7b9b0
namespace ns_BSTSingletonSDMBase_InitSDM_bhkWorld_2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_53;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDMBase_InitSDM_bhkWorld_2()
{
    if (BSTSingletonSDMBase_pinstanceS_53 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_53 = bhkCollisionFilter_ctor(BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkWorld_2

// @f4 0x141d7b9e0
namespace ns_BSTSingletonSDMBase_InitSDM_bhkWorld_3 {
extern void* BSTSingletonSDMBase_pinstanceS_90;
extern uint8_t BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer[];
void* bhkMultithreadedSystem_ctor(void* source);

// src: reasoned name (creates the cached global object on first use)
void BSTSingletonSDMBase_InitSDM_bhkWorld_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_90)
        BSTSingletonSDMBase_pinstanceS_90 = bhkMultithreadedSystem_ctor(BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkWorld_3

// @f4 0x141d7baa0
namespace ns_BSTSingletonSDM_KillSDM_bhkWorld {
// Object held by the global pointer BSTSingletonSDMBase_pinstanceS_351; its first virtual slot releases it.
class ReleasableObject
{
public:
    virtual void Release(bool freeMemory);
};

extern ReleasableObject* BSTSingletonSDMBase_pinstanceS_351;

void BSTSingletonSDM_KillSDM_bhkWorld(void)
{
    ReleasableObject* object = BSTSingletonSDMBase_pinstanceS_351;
    if (object != NULL) {
        object->Release(false);
        BSTSingletonSDMBase_pinstanceS_351 = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_bhkWorld

// @f4 0x141d7bad0
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_KillSDM {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_53_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>
struct BhkCollisionFilterSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_53_global) {
        BSTSingletonSDMBase_pinstanceS_53_global->~BhkCollisionFilter();
        BSTSingletonSDMBase_pinstanceS_53_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141d7bb00
namespace ns_BSTSingletonSDM_KillSDM_bhkWorld_2 {
extern void* BSTSingletonSDMBase_pinstanceS_90;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDM_KillSDM_bhkWorld_2()
{
    if (BSTSingletonSDMBase_pinstanceS_90 != 0)
    {
        bhkMultithreadedSystem_dtor(BSTSingletonSDMBase_pinstanceS_90);
        BSTSingletonSDMBase_pinstanceS_90 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_bhkWorld_2

// @f4 0x141d7bb30
namespace ns_BSTSingletonSDM_hknpBSShapeCodec_BSTSingletonSDMOpStaticBuffer_KillSDM {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* BSTSingletonSDMBase_pinstanceS_352;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>
struct HknpBSShapeCodecSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_352) {
        BSTSingletonSDMBase_pinstanceS_352->~HknpBSShapeCodec();
        BSTSingletonSDMBase_pinstanceS_352 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_hknpBSShapeCodec_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141d7bb60
namespace ns_BSTSingletonSDM_KillSDM_bhkWorld_3 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* BSTSingletonSDMBase_pinstanceS_67;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>
struct HknpBackfaceCollisionModifierSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_67) {
        BSTSingletonSDMBase_pinstanceS_67->~HknpBackfaceCollisionModifier();
        BSTSingletonSDMBase_pinstanceS_67 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_bhkWorld_3

// @f4 0x141d7bb90
namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld {
// bhkBipedOrientationController: the singleton object (destroyed through its virtual destructor).
class BhkBipedOrientationController {
public:
    virtual ~BhkBipedOrientationController();
};

extern BhkBipedOrientationController* BSTSingletonSDMBase_pinstanceS_351_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>
struct BhkBipedOrientationControllerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkBipedOrientationControllerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_351_global) {
        BSTSingletonSDMBase_pinstanceS_351_global->~BhkBipedOrientationController();
        BSTSingletonSDMBase_pinstanceS_351_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld

// @f4 0x141d7bbc0
namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_2 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_53_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>
struct BhkCollisionFilterSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_53_global) {
        BSTSingletonSDMBase_pinstanceS_53_global->~BhkCollisionFilter();
        BSTSingletonSDMBase_pinstanceS_53_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_2

// @f4 0x141d7bbf0
namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_3 {
extern void* BSTSingletonSDMBase_pinstanceS_90;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDMBase_KillSDM_bhkWorld()
{
    if (BSTSingletonSDMBase_pinstanceS_90 != 0)
    {
        bhkMultithreadedSystem_dtor(BSTSingletonSDMBase_pinstanceS_90);
        BSTSingletonSDMBase_pinstanceS_90 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_3

// @f4 0x141d7bc20
namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_4 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* BSTSingletonSDMBase_pinstanceS_352;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>
struct HknpBSShapeCodecSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_352) {
        BSTSingletonSDMBase_pinstanceS_352->~HknpBSShapeCodec();
        BSTSingletonSDMBase_pinstanceS_352 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_4

// @f4 0x141d7bc50
namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_5 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* BSTSingletonSDMBase_pinstanceS_67;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>
struct HknpBackfaceCollisionModifierSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_67) {
        BSTSingletonSDMBase_pinstanceS_67->~HknpBackfaceCollisionModifier();
        BSTSingletonSDMBase_pinstanceS_67 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkWorld_5

// @f4 0x141d7bc80
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_MoveItems {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkIWorldStepListenerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BhkIWorldStepListener*));
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_MoveItems

// @f4 0x141d7bcb0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next

// @f4 0x141d7bd70
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController_u_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController_u_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController_u_int

// @f4 0x141d7bd80
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController_u_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController_u_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController_u_int

// @f4 0x141d7bd90
namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld

// @f4 0x141d7bda0
namespace ns_bhkTaskSchedule_OnTaskFinish {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern void* bhkTaskSchedule_TasksAvailSema;     // bhkTaskSchedule::TasksAvailSema

namespace {

class bhkTaskSchedule
{
public:
    struct TaskDesc
    {
        char pad00[0x14];
        uint16_t firstLink;     // 0x14
    };

    struct Node
    {
        char pad00[0xc];
        long pendingCount;              // 0x0c
        uint32_t readyCount;            // 0x10
        char pad14[0x18 - 0x14];
    };

    struct Link
    {
        uint16_t node;
        uint16_t next;
    };

    void OnTaskFinish(const TaskDesc& arTask);

    char pad00[8];
    Node* nodes;                // 0x08
    Link* links;                // 0x10
    char pad18[0x24 - 0x18];
    uint32_t workerCount;       // 0x24
};

// src: PC_PDB_2019 0x141d7bda0
void bhkTaskSchedule::OnTaskFinish(const TaskDesc& arTask)
{
    uint32_t released = 0;
    for (uint16_t link = arTask.firstLink; link != 0xffff; link = links[link].next)
    {
        Node& node = nodes[links[link].node];
        if (_InterlockedDecrement((long*)&node.pendingCount) == 0)
            released += node.readyCount;
    }
    if (workerCount != 0 && released != 0)
        ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, released, 0);
}

}
}   // namespace ns_bhkTaskSchedule_OnTaskFinish

// @f4 0x141d7be20
namespace ns_bhkTaskSchedule_Process {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* bhkTaskSchedule_TasksAvailSema;

struct JobTask
{
    virtual ~JobTask();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Run();
};

struct JobNode
{
    JobTask* task;
    volatile long remaining;
    volatile long dependencies;
    uint32_t unk10;
    uint16_t firstLink;
};

struct SavedContext
{
    uint32_t value;
};

struct JobGraph
{
    uint64_t unk00;
    JobNode* nodes;
    void* links;
    uint32_t count;
    volatile long pending;
    uint32_t unk20;
    uint32_t workers;

    void bhkTaskSchedule_OnTaskFinish(JobNode* node);
    void bhkTaskSchedule_Process();
};

// Runs ready nodes until every node has finished or nothing is pending.
void JobGraph::bhkTaskSchedule_Process()
{
    uint32_t done = 0;
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x33;
    while (done < count)
    {
        if (pending == 0)
            break;
        WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0xFFFFFFFF);
        for (uint32_t i = done; i < count && pending != 0; ++i)
        {
            JobNode* node = &nodes[i];
            if (node->remaining > 0)
            {
                if (node->dependencies == 0)
                {
                    long left = _InterlockedDecrement(&node->remaining);
                    if (left >= 0)
                    {
                        _mm_mfence();
                        node->task->Run();
                        if (left == 0)
                        {
                            if (_InterlockedDecrement(&pending) != 0)
                            {
                                bhkTaskSchedule_OnTaskFinish(node);
                                if (i == done)
                                    ++done;
                            }
                            else
                            {
                                done = count;
                                if (workers)
                                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, workers - 1, 0);
                            }
                        }
                        i = count;
                    }
                    else if (i == done)
                        ++done;
                }
            }
            else if (i == done)
                ++done;
        }
    }
    etMemContextS_2 = saved.value;
}
}   // namespace ns_bhkTaskSchedule_Process

// @f4 0x142bff9e0
namespace ns_atexit_bhkTaskSchedule_TaskArrayLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION bhkTaskSchedule_TaskArrayLock;

void atexit_bhkTaskSchedule_TaskArrayLock()
{
    DeleteCriticalSection(&bhkTaskSchedule_TaskArrayLock);
}
}   // namespace ns_atexit_bhkTaskSchedule_TaskArrayLock

// @f4 0x142bff9f0
namespace ns_atexit_bhkTaskSchedule_TasksAvailSema {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* bhkTaskSchedule_TasksAvailSema; // bhkTaskSchedule::TasksAvailSema

void atexit_bhkTaskSchedule_TasksAvailSema()
{
    CloseHandle(bhkTaskSchedule_TasksAvailSema);
}
}   // namespace ns_atexit_bhkTaskSchedule_TasksAvailSema

// @f4 0x142bffa00
namespace ns_atexit_bhkWorld_WindActionPoolA {
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

extern uint32_t bhkWorld_WindActionPoolA_iSize[];
extern uint64_t bhkWorld_WindActionPoolA[];

struct RefCounted
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    uint32_t m8;
};

static inline void release_ref(void* p)
{
    RefCounted* obj = (RefCounted*)p;
    if (((obj->m8 >> 16) & 0xffff) != 0)
    {
        long* addr = (long*)&obj->m8;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *addr;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(addr, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            obj->vf3();
        }
    }
}

void atexit_bhkWorld_WindActionPoolA(void)
{
    uint64_t* data = (uint64_t*)bhkWorld_WindActionPoolA[0];
    if (data != 0)
    {
        uint32_t count = (&bhkWorld_WindActionPoolA_iSize[0])[0];
        uint64_t* cur = data;
        uint64_t zero = 0;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* item = (void*)cur[0];
                if (item != 0)
                {
                    release_ref(item);
                }
                (&cur[0])[0] = zero;
                cur = (uint64_t*)((uint8_t*)cur + 8);
                remaining--;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate((void*)bhkWorld_WindActionPoolA);
        (&bhkWorld_WindActionPoolA_iSize[0])[0] = (uint32_t)zero;
    }
    BSTArrayBase_dtor((void*)bhkWorld_WindActionPoolA_iSize);
    BSTArrayHeapAllocator_dtor((void*)bhkWorld_WindActionPoolA);
}
}   // namespace ns_atexit_bhkWorld_WindActionPoolA

// @f4 0x142bffac0
namespace ns_atexit_bhkWorld_bFindContactPointsOnAddS {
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
extern void* bhkWorld_bFindContactPointsOnAddS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at bhkWorld_bFindContactPointsOnAddS)
void DestroyINISetting_bFindContactPointsOnAdd_HAVOK()
{
	bhkWorld_bFindContactPointsOnAddS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkWorld_bFindContactPointsOnAddS));
	Setting_dtor(&bhkWorld_bFindContactPointsOnAddS);
}
}   // namespace ns_atexit_bhkWorld_bFindContactPointsOnAddS

// @f4 0x142bffb00
namespace ns_atexit_BSClothJobs_ClothJobA {
class Heap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Free(void* block, uint32_t size);  // slot 4
};
struct Element {
    char data[0x40];
};
union Capacity {
    int32_t raw;
    struct {
        uint32_t count : 30;
        uint32_t flags : 2;
    } bits;
};
extern char hkContainerHeapAllocator_s_alloc[];
extern void* BSClothJobs_ClothJobA;
extern uint32_t BSClothJobs_ClothJobA_m_size;
extern Capacity BSClothJobs_ClothJobA_m_capacityAndFlags;

// Frees the block at 0x143851fa0 (when owned, through the heap at 0x14382a4d0) and resets the buffer.
void atexit_BSClothJobs_ClothJobA()
{
    Capacity capacity = BSClothJobs_ClothJobA_m_capacityAndFlags;
    BSClothJobs_ClothJobA_m_size = 0;
    if (capacity.raw >= 0) {
        reinterpret_cast<Heap*>(hkContainerHeapAllocator_s_alloc)->Free(BSClothJobs_ClothJobA, capacity.bits.count * sizeof(Element));
    }
    BSClothJobs_ClothJobA = 0;
    BSClothJobs_ClothJobA_m_capacityAndFlags.raw = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_atexit_BSClothJobs_ClothJobA

// @f4 0x142bffb60
namespace ns_atexit_DeferredPhysicsWorld_CommandA {
struct RegistryEntry;

struct EntryAllocation
{
    uint8_t* data;
    size_t capacity;
};

extern EntryAllocation DeferredPhysicsWorld_CommandA;
extern uint32_t DeferredPhysicsWorld_CommandA_iSize;

void DeferredPhysicsWorld_ThreadLocalCommands_dtor(RegistryEntry* entry);
void BSTArrayHeapAllocator_Deallocate(EntryAllocation* allocation);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(EntryAllocation* allocation);

void atexit_DeferredPhysicsWorld_CommandA()
{
    uint8_t* entry = DeferredPhysicsWorld_CommandA.data;
    if (entry)
    {
        uint32_t count = DeferredPhysicsWorld_CommandA_iSize;
        if (count)
        {
            size_t remaining = count;
            const size_t entrySize = 0xa8;
            do
            {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(reinterpret_cast<RegistryEntry*>(entry));
                entry += entrySize;
            }
            while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&DeferredPhysicsWorld_CommandA);
        DeferredPhysicsWorld_CommandA_iSize = 0;
    }
    BSTArrayBase_dtor(&DeferredPhysicsWorld_CommandA_iSize);
    return BSTArrayHeapAllocator_dtor(&DeferredPhysicsWorld_CommandA);
}
}   // namespace ns_atexit_DeferredPhysicsWorld_CommandA

// @f4 0x142bffbd0
namespace ns_atexit_TheadLocalColObjDeferredReleaseA {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int TheadLocalColObjDeferredReleaseA_iSize;
extern void* TheadLocalColObjDeferredReleaseA_2;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_TheadLocalColObjDeferredReleaseA()
{
    Object* value13 = (Object*)TheadLocalColObjDeferredReleaseA_2;
    if (TheadLocalColObjDeferredReleaseA_2 != 0)
    {
        Object* value12 = (Object*)TheadLocalColObjDeferredReleaseA_2;
        if (TheadLocalColObjDeferredReleaseA_iSize != 0)
        {
            void* value = TheadLocalColObjDeferredReleaseA_2;
            int value2 = TheadLocalColObjDeferredReleaseA_iSize;
            unsigned __int64 cur = (unsigned int)value2;
            Object* cur2 = (Object*)value;
            Object2* value11;
            do
            {
                value11 = (Object2*)cur2->m0;
                if (cur2->m0 != 0)
                {
                    Object2* value10 = (Object2*)cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value5 = cur2->m0;
                        int value6 = cur2->m10;
                        Object2* cur3 = (Object2*)value5;
                        unsigned __int64 cur4 = (unsigned int)value6;
                        do
                        {
                            if (cur3->m0 != 0)
                            {
                                Object3* value9 = cur3->m0;
                                long count0 = _InterlockedDecrement((long*)&cur3->m0->m8);
                                if (count0 == 0)
                                {
                                    value9->vf1();
                                }
                            }
                            cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value10 = cur3;
                    }
                    BSTArrayHeapAllocator_Deallocate(cur2);
                    cur2->m10 = 0;
                    value11 = value10;
                }
                BSTArrayBase_dtor((uint8_t*)cur2 + 0x10);
                BSTArrayHeapAllocator_dtor(cur2);
                cur = cur - 1;
                cur2 = (Object*)((uint8_t*)cur2 + 0x18);
            } while ((cur) != 0);
            value12 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(&TheadLocalColObjDeferredReleaseA_2);
        TheadLocalColObjDeferredReleaseA_iSize = 0;
        value13 = value12;
    }
    BSTArrayBase_dtor(&TheadLocalColObjDeferredReleaseA_iSize);
    BSTArrayHeapAllocator_dtor(&TheadLocalColObjDeferredReleaseA_2);
}
}   // namespace ns_atexit_TheadLocalColObjDeferredReleaseA

// @f4 0x142bffcb0
namespace ns_atexit_bDebugMultithreaded {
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
extern void* bDebugMultithreaded_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at bDebugMultithreaded_2)
void DestroyINISetting_bDebugMultithreaded_HAVOK()
{
	bDebugMultithreaded_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDebugMultithreaded_2));
	Setting_dtor(&bDebugMultithreaded_2);
}
}   // namespace ns_atexit_bDebugMultithreaded

// @f4 0x142bffcf0
namespace ns_atexit_bEnableContactCaching {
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
extern void* bEnableContactCaching_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at bEnableContactCaching_2)
void DestroyINISetting_bEnableContactCaching_HAVOK()
{
	bEnableContactCaching_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bEnableContactCaching_2));
	Setting_dtor(&bEnableContactCaching_2);
}
}   // namespace ns_atexit_bEnableContactCaching

// @f4 0x142bffd30
namespace ns_atexit_bEnableThreadSafetyChecks {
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
extern void* bEnableThreadSafetyChecks_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableThreadSafetyChecks:HAVOK" (the key of the setting at bEnableThreadSafetyChecks_2)
void DestroyINISetting_bEnableThreadSafetyChecks_HAVOK()
{
	bEnableThreadSafetyChecks_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bEnableThreadSafetyChecks_2));
	Setting_dtor(&bEnableThreadSafetyChecks_2);
}
}   // namespace ns_atexit_bEnableThreadSafetyChecks

// @f4 0x142bffd70
namespace ns_atexit_bUseWorldLockS {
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
extern void* bUseWorldLockS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at bUseWorldLockS)
void DestroyINISetting_bUseWorldLock_HAVOK()
{
	bUseWorldLockS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseWorldLockS));
	Setting_dtor(&bUseWorldLockS);
}
}   // namespace ns_atexit_bUseWorldLockS

// @f4 0x142bffe70
namespace ns_atexit_spBodyQualityLibrary {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* spBodyQualityLibrary_2;

// Releases the reference held at 0x146542c68 and clears it.
void atexit_spBodyQualityLibrary()
{
    if (spBodyQualityLibrary_2) {
        spBodyQualityLibrary_2->RemoveReference();
    }
    spBodyQualityLibrary_2 = 0;
}
}   // namespace ns_atexit_spBodyQualityLibrary

// @f4 0x142bffed0
namespace ns_atexit_BSClothJobs_uNumSimSettleSteps {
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
extern void* BSClothJobs_uNumSimSettleSteps;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at BSClothJobs_uNumSimSettleSteps)
void DestroyINISetting_uNumSimSettleSteps_Cloth()
{
	BSClothJobs_uNumSimSettleSteps = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothJobs_uNumSimSettleSteps));
	Setting_dtor(&BSClothJobs_uNumSimSettleSteps);
}
}   // namespace ns_atexit_BSClothJobs_uNumSimSettleSteps
