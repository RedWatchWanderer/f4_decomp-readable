// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141d75ac0  bshavok/bhkWorld.cpp:482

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
        int32_t m_multiplicity;
        int32_t m_pad0c;
    };

    TaskInfo* m_tasks_m_data;
    int32_t m_tasks_m_size;
    int32_t m_tasks_m_capacityAndFlags;
    void* m_dependencies_m_data;
    int32_t m_dependencies_m_size;
    int32_t m_dependencies_m_capacityAndFlags;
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
    uint32_t TotalRuns;
    uint32_t ThreadCount;
    long InitialRunnable;
};

struct StepFunctor {
    hknpWorld* pnpWorld;
    hknpSolverData** pcollideData;
};

struct ThreadWaitContext {
    uint8_t pad00[0x38];
    void* m_eventHandle;
};

void bhkTaskSchedule_ctor(bhkTaskSchedule* apSchedule, hkTaskGraph* apGraph);
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);
void ProcessTaskScheduleFn(void* apSchedule);

extern void* bhkTaskSchedule_TasksAvailSema;
extern ThreadWaitContext* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;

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
        aFunctor.pnpWorld->generateSolveTasks(*aFunctor.pcollideData, &arGraph);
        done = (arGraph.m_tasks_m_size == 0);
        if (!done) {
            if (arGraph.m_tasks_m_size == 1 && arGraph.m_tasks_m_data[0].m_multiplicity == 1) {
                arGraph.m_tasks_m_data[0].m_task->process();
            } else {
                bhkTaskSchedule schedule;
                bhkTaskSchedule_ctor(&schedule, &arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.TotalRuns;
                if (aTotalThreads < count) {
                    count = aTotalThreads;
                }
                schedule.ThreadCount = abThread ? count : 0;
                if (schedule.ThreadCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102ul) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.InitialRunnable, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        apJobList->AddJob(ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->m_eventHandle, 0xFFFFFFFFul, 0);
                MemoryManager::AutoScrapBuffer* scrapBuffer = static_cast<MemoryManager::AutoScrapBuffer*>(static_cast<void*>(&schedule));
                scrapBuffer->~AutoScrapBuffer();
            }
        }
        hkTaskGraph::TaskInfo* tasks = arGraph.m_tasks_m_data;
        for (int i = arGraph.m_tasks_m_size - 1; i >= 0; --i) {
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
        arGraph.m_tasks_m_size = 0;
        arGraph.m_dependencies_m_size = 0;
    } while (!done);
}
