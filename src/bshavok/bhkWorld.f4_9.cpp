// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d758f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StepHelper_lambda_d99e8107 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct hknpStepInput;
class hknpSolverData;

class hknpWorld
{
public:
    void generateCollideTasks(const hknpStepInput& stepInput, struct hkTaskGraph* taskGraph, hknpSolverData*& solverData);
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_numSubTasks;
        int m_flags;
    };

    struct Dependency
    {
        int m_parent;
        int m_child;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void(__cdecl* apFunc)(void*), void* apData, const char* apName);
        void Submit(JobList* apNext, bool abWait);
        void Reset();
    };
}

struct bhkTaskSchedule;
void bhkTaskSchedule_ctor(bhkTaskSchedule* apThis, hkTaskGraph* apGraph);
void MemoryManager_AutoScrapBuffer_dtor(bhkTaskSchedule* apThis);
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);

struct bhkTaskSchedule
{
    uint64_t m_scrap[4];
    uint32_t m_maxThreads;
    uint32_t m_jobCount;
    uint32_t m_semaphoreCount;

    bhkTaskSchedule(hkTaskGraph& arGraph)
    {
        bhkTaskSchedule_ctor(this, &arGraph);
    }

    ~bhkTaskSchedule()
    {
        MemoryManager_AutoScrapBuffer_dtor(this);
    }
};

struct bhkMultithreadedSystem
{
    uint64_t m_unk[7];
    void* m_eventHandle;
};

extern void* bhkTaskSchedule_TasksAvailSema;
extern bhkMultithreadedSystem* BSTSingletonSDMBase_pinstanceS_90;
extern void ProcessTaskScheduleFn(void*);

struct StepFunctor
{
    hknpWorld* m_world;
    const hknpStepInput* m_stepInput;
    hknpSolverData** m_solverData;

    void operator()(hkTaskGraph& arGraph) const
    {
        m_world->generateCollideTasks(*m_stepInput, &arGraph, *m_solverData);
    }
};

// src: PC_PDB_2019 0x141d758f0
void StepHelper_lambda_d99e8107(hkTaskGraph& arGraph, BSJobs::JobList* apJobList, unsigned int aTotalThreads, bool abThread, const StepFunctor& aFunctor)
{
    bool bDone;
    do
    {
        aFunctor(arGraph);
        int taskCount = arGraph.m_tasks.getSize();
        bDone = (taskCount == 0);
        if (!bDone)
        {
            if (taskCount == 1 && arGraph.m_tasks[0].m_numSubTasks == 1)
            {
                arGraph.m_tasks[0].m_task->process();
            }
            else
            {
                bhkTaskSchedule schedule(arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t numThreads = schedule.m_maxThreads;
                if (aTotalThreads < numThreads)
                {
                    numThreads = aTotalThreads;
                }
                uint32_t numJobs = abThread ? numThreads : 0;
                schedule.m_jobCount = numJobs;
                if (numJobs != 0)
                {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102u)
                    {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, static_cast<long>(schedule.m_semaphoreCount), 0);
                }
                for (uint32_t i = 0; i < numThreads; ++i)
                {
                    apJobList->AddJob(ProcessTaskScheduleFn, &schedule, 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_90->m_eventHandle, 0xFFFFFFFFu, 0);
            }
        }
        arGraph.m_tasks.clear();
        arGraph.m_dependencies.clear();
    } while (!bDone);
}
}   // namespace ns_StepHelper_lambda_d99e8107
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
