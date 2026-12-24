// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414bc970
namespace ns_hknpWorld_getCinfo {
struct hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

struct hkSimdFloat32 {
    __m128 m_real;
};

struct hkReferencedObject {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void deleteThis() = 0;

    union RefCount {
        struct {
            unsigned int m_referenceCount : 16;
            unsigned int m_memSizeAndFlags : 16;
        };
        long m_atomic;
    };
    mutable RefCount m_ref;

    __forceinline void addReference() const {
        if (m_ref.m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_ref.m_atomic;
                long diff = (oldVal + 1) ^ oldVal;
                newVal = (diff & 0xffff) ^ oldVal;
            } while (_InterlockedCompareExchange(&m_ref.m_atomic, newVal, oldVal) != oldVal);
        }
    }

    __forceinline void removeReference() const {
        if (m_ref.m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_ref.m_atomic;
                long diff = (oldVal - 1) ^ oldVal;
                newVal = (diff & 0xffff) ^ oldVal;
            } while (_InterlockedCompareExchange(&m_ref.m_atomic, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0) {
                const_cast<hkReferencedObject*>(this)->deleteThis();
            }
        }
    }
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void operator=(const hkRefPtr<T>& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline void operator=(T* e) {
        if (e) {
            e->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadLock {
    hknpThreadSafetyCheck* m_check;
    __forceinline hknpReadLock(const hknpThreadSafetyCheck& c) : m_check(const_cast<hknpThreadSafetyCheck*>(&c)) {
        m_check->acquireReadAccess();
    }
    __forceinline ~hknpReadLock() {
        m_check->releaseReadAccess();
    }
};

struct hknpMaterialLibrary : public hkReferencedObject {};
struct hknpMotionPropertiesLibrary : public hkReferencedObject {};
struct hknpBodyQualityLibrary : public hkReferencedObject {};
struct hknpCollisionFilter : public hkReferencedObject {};
struct hknpBroadPhaseConfig : public hkReferencedObject {};

struct hknpSimulationContext {
    unsigned char m_fields[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

struct hknpSolverInfo {
    unsigned char m_fields[0x94];
    unsigned int m_solverIterations;
};

struct __declspec(align(16)) hknpWorldCinfo {
    int m_bodyBufferCapacity;
    unsigned int m_r0[3];
    int m_motionBufferCapacity;
    unsigned int m_r1[3];
    int m_constraintBufferCapacity;
    unsigned int m_r2[3];
    void* m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_bodyQualityLibrary;
    unsigned char m_simulationType;
    unsigned char m_r3[15];
    hkVector4f m_gravity;
    unsigned char m_enableDeactivation;
    unsigned char m_enableWelding;
    unsigned char m_enableContactCaching;
    unsigned char m_r4[13];
    hkVector4f m_broadPhaseAabbMin;
    hkVector4f m_broadPhaseAabbMax;
    unsigned char m_r5[8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    float m_collisionTolerance;
    unsigned int m_r6[2];
    int m_solverTau;
    float m_solverDamp;
    int m_solverMicrosteps;
    int m_solverIterations;
    int m_maxApproachVelocity;
    unsigned int m_r7;
    unsigned char m_enableSolverDynamicScheduling;
    unsigned char m_r8[3];
    int m_unitScale;
};

class hknpWorld {
public:
    unsigned char m_f0[0x2c];
    int m_bodyCapacityAndFlags;
    unsigned char m_f1[0xbc];
    int m_motionCapacityAndFlags;
    unsigned char m_f2[0x40];
    int m_constraintCapacity;
    unsigned char m_f3[0x1c];
    hknpSimulationContext* m_simContext;
    void* m_persistentStreamAllocator;
    unsigned char m_f4[0x60];
    hkVector4f m_broadPhaseAabbMin;
    hkVector4f m_broadPhaseAabbMax;
    hkSimdFloat32 m_collisionTolerance;
    unsigned char m_f5[0x18];
    unsigned char m_enableDeactivation;
    unsigned char m_f6[0x127];
    int m_solverTau;
    unsigned char m_f7[0xc];
    hkSimdFloat32 m_solverDamp;
    unsigned char m_f8[0x94];
    int m_solverMicrosteps;
    unsigned int m_f9;
    int m_solverIterations;
    unsigned int m_f10[2];
    int m_maxApproachVelocity;
    unsigned char m_f11[0x9c];
    unsigned char m_enableSolverDynamicScheduling;
    unsigned char m_f12[7];
    hknpSolverInfo* m_solverInfo;
    unsigned char m_f13[0x108];
    hkVector4f m_gravity;
    unsigned char m_f14[8];
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_bodyQualityLibrary;
    unsigned char m_f15[0x58];
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpBroadPhaseConfig> m_defaultBroadPhaseConfig;
    unsigned char m_f16[0x40];
    unsigned char m_simulationType;
    unsigned char m_enableWelding;
    unsigned char m_enableContactCaching;
    unsigned char m_f17[5];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void getCinfo(hknpWorldCinfo& cinfo) const;
};

// src: PC_PDB_2019 0x1414bc970
void hknpWorld::getCinfo(hknpWorldCinfo& cinfo) const {
    hknpReadLock lock(m_threadSafetyCheck);
    cinfo.m_bodyBufferCapacity = m_bodyCapacityAndFlags & 0x3fffffff;
    cinfo.m_motionBufferCapacity = m_motionCapacityAndFlags & 0x3fffffff;
    cinfo.m_constraintBufferCapacity = m_constraintCapacity;
    cinfo.m_persistentStreamAllocator = m_persistentStreamAllocator;
    cinfo.m_materialLibrary = m_materialLibrary;
    cinfo.m_motionPropertiesLibrary = m_motionPropertiesLibrary;
    cinfo.m_bodyQualityLibrary = m_bodyQualityLibrary;
    cinfo.m_enableWelding = m_enableWelding;
    cinfo.m_simulationType = m_simulationType;
    cinfo.m_broadPhaseAabbMin = m_broadPhaseAabbMin;
    cinfo.m_broadPhaseAabbMax = m_broadPhaseAabbMax;
    cinfo.m_collisionFilter = m_simContext->m_collisionFilter;
    cinfo.m_collisionTolerance = _mm_cvtss_f32(m_collisionTolerance.m_real);
    cinfo.m_enableDeactivation = m_enableDeactivation;
    cinfo.m_unitScale = m_solverInfo->m_solverIterations;
    cinfo.m_enableSolverDynamicScheduling = m_enableSolverDynamicScheduling;
    cinfo.m_gravity = m_gravity;
    cinfo.m_solverTau = m_solverTau;
    cinfo.m_solverDamp = _mm_cvtss_f32(m_solverDamp.m_real);
    cinfo.m_maxApproachVelocity = m_maxApproachVelocity;
    cinfo.m_solverMicrosteps = m_solverMicrosteps;
    cinfo.m_solverIterations = m_solverIterations;
    if (m_broadPhaseConfig.m_pntr == m_defaultBroadPhaseConfig.m_pntr) {
        cinfo.m_broadPhaseConfig = 0;
    } else {
        cinfo.m_broadPhaseConfig = m_broadPhaseConfig;
    }
    cinfo.m_enableContactCaching = m_enableContactCaching;

}
}   // namespace ns_hknpWorld_getCinfo

// @f4 0x1414bcd90
namespace ns_hknpWorld_generateCollideTasks {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PDB 1.10.155 (class, the write and release access calls; the size, 0x38)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x38];
};

class hknpWriteAccessGuard
{
public:
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }

    hknpThreadSafetyCheck& m_check;
};

// src: Havok 2014.1.0 SDK, hkTask.h
class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

// src: Havok 2014.1.0 SDK, hkTaskGraph.h (the task array and its entry; the dependency array is a gap named by its offset)
struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    unsigned char m_unknown010[0x10];
};

struct hknpStepInput;
class hknpSolverData;
class hknpWorld;

// src: PDB 1.10.155 (class, the base and the world and solver data pointers; the size, 0x20)
class hknpPostCollideTask : public hkTask
{
public:
    const hknpWorld* m_world;
    hknpSolverData* m_solverData;
};

// src: PDB 1.10.155 (class, the task graph pointer; the rest is a gap named by its offset; the size, 0x2fb0)
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
};

// src: PDB 1.10.155 (class, the simulation context pointer; the rest is a gap named by its offset; the size, 0x160)
class hknpSolverData
{
public:
    unsigned char m_unknown000[0x150];
    hknpSimulationContext* m_simulationContext;
};

// src: PDB 1.10.155 (class, the destructor and collide slots; the size, 0x8)
class hknpSimulation
{
public:
    virtual ~hknpSimulation();
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut) = 0;
};

// src: PDB 1.10.155 (class, the stage enumeration, the simulation, the post-collide task, the stage, the simulation context and the thread safety check; the size, 0x6d0; untouched ranges are gaps named by their offset)
class hknpWorld
{
public:
    enum SimulationStage
    {
        SIMULATION_DONE = 1,
        SIMULATION_PRE_COLLIDE = 2,
        SIMULATION_COLLIDE = 4,
        SIMULATION_POST_COLLIDE = 8,
        SIMULATION_PRE_SOLVE = 0x10,
        SIMULATION_SOLVE = 0x20,
        SIMULATION_POST_SOLVE = 0x40
    };

    void generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut);

    unsigned char m_unknown000[0x168];
    hknpSimulation* m_simulation;
    unsigned char m_unknown170[0x4f0];
    hknpPostCollideTask* m_postCollideTask;
    unsigned char m_unknown668[8];
    hkEnum<SimulationStage, unsigned int> m_simulationStage;
    unsigned char m_unknown674[4];
    hknpSimulationContext* m_simulationContext;
    unsigned char m_unknown680[0x10];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (class, the base and the pre-collide member)
class hknpWorldEx : public hknpWorld
{
public:
    void preCollide(const hknpStepInput& stepInput);
};

// src: PC_PDB_2019 0x1414bcd90
void hknpWorld::generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut)
{
    hknpWriteAccessGuard access(m_threadSafetyCheck);

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 544 B without
    monitorStream->timerCommand("TtCollide");

    switch (m_simulationStage)
    {
    case SIMULATION_DONE:
        static_cast<hknpWorldEx*>(this)->preCollide(stepInput);
        m_simulationStage = SIMULATION_COLLIDE;
    case SIMULATION_COLLIDE:
        {
            hknpSolverData* solverData;
            m_simulationContext->m_taskGraph = taskGraph;
            m_simulation->collide(*m_simulationContext, solverData);
            if (taskGraph->m_tasks.getSize() != 0)
                break;
            solverData->m_simulationContext = m_simulationContext;
            m_postCollideTask->m_world = this;
            m_postCollideTask->m_solverData = solverData;
            hknpPostCollideTask* taskObject = m_postCollideTask;   // Q14: the post-collide task pointer, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 535 B without
            hkTaskGraph::TaskInfo& entry = taskGraph->m_tasks.expandOne();
            entry.m_task = taskObject;
            entry.m_multiplicity = 1;
            m_simulationStage = SIMULATION_POST_COLLIDE;
        }
        break;
    case SIMULATION_POST_COLLIDE:
        solverDataOut = m_postCollideTask->m_solverData;
        break;
    }

    monitorStream->timerCommand("EtCollide");
}
}   // namespace ns_hknpWorld_generateCollideTasks

// @f4 0x1414bd2b0
namespace ns_hknpWorld_stepCollide {
// src: PC_PDB_2019 0x1414bd2b0

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};
// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x38];
};

class hknpWriteAccessGuard
{
public:
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }

    hknpThreadSafetyCheck& m_check;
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
        int m_multiplicity;
    };

    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    ~hkTaskGraph();

    const hkArray<TaskInfo, hkContainerHeapAllocator>& getTasks() const
    {
        return m_tasks;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};
// src: Havok 2014.1.0 SDK, hkTaskGraph.h / hkTask.h

struct hkTaskGraph::TaskIdDiscriminant
{
};

class hkTaskScheduler
{
public:
    enum ExecutionPolicy
    {
        EXECUTION_POLICY_DEFAULT,
        EXECUTION_POLICY_BREADTH_FIRST,
        EXECUTION_POLICY_DEPTH_FIRST
    };
};

class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<unsigned char, 255, GraphIdDiscriminant> GraphId;

    enum WaitingMode
    {
        WAIT_UNTIL_ALL_TASKS_FINISHED,
        WAIT_UNTIL_NO_TASKS_REMAIN,
        WAIT_UNTIL_QUEUE_CLOSED,
        DONT_WAIT
    };

    GraphId addGraph(const hkTaskGraph* taskGraph, unsigned char leastNumTasksToRunOnMainThread, hkTaskScheduler::ExecutionPolicy executionPolicy);
    void processGraph(GraphId graphId, WaitingMode waitingMode);
    void removeGraph(GraphId graphId);
};

struct hkTaskQueue::GraphIdDiscriminant
{
};

struct hknpStepInput;
class hknpSolverData;

class hknpWorld
{
public:
    void stepCollide(const hknpStepInput& stepInput, hkTaskQueue* taskQueue, hknpSolverData*& solverDataOut);
    void generateCollideTasks(const hknpStepInput& stepInput, hkTaskGraph* taskGraph, hknpSolverData*& solverDataOut);

    unsigned char m_unknown000[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::stepCollide(const hknpStepInput& stepInput, hkTaskQueue* taskQueue, hknpSolverData*& solverDataOut)
{
    hknpWriteAccessGuard access(m_threadSafetyCheck);

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 571 B with it (exact), 684 B without
    monitorStream->timerCommand("TtPhysics");

    solverDataOut = 0;

    for (;;)
    {
        hkTaskGraph taskGraph;
        generateCollideTasks(stepInput, &taskGraph, solverDataOut);

        if (taskGraph.getTasks().getSize() == 0)
        {
            break;
        }

        if (taskGraph.getTasks().getSize() == 1 && taskGraph.getTasks()[0].m_multiplicity == 1)
        {
            const hkTaskGraph::TaskInfo& task = taskGraph.getTasks()[0];   // Q14: the single task entry, kept for the bytes (the PDB lists no such local); 571 B with it, 575 B without
            monitorStream->timerCommand("TtCollide");
            task.m_task->process();
            monitorStream->timerCommand("Et");
        }
        else
        {
            hkTaskQueue::GraphId graphId = taskQueue->addGraph(&taskGraph, 0, hkTaskScheduler::EXECUTION_POLICY_DEFAULT);
            monitorStream->timerCommand("TtCollide");
            taskQueue->processGraph(graphId, hkTaskQueue::WAIT_UNTIL_ALL_TASKS_FINISHED);
            monitorStream->timerCommand("Et");
            taskQueue->removeGraph(graphId);
        }
    }

    monitorStream->timerCommand("EtPhysics");
}
}   // namespace ns_hknpWorld_stepCollide

// @f4 0x1414bd500
namespace ns_hknpWorld_stepSolve {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned __int64 __rdtsc(void);

extern unsigned long hkMonitorStream_m_instance;

class hkTaskQueue;
class hknpSolverData;
class hknpWorld;
struct hknpThreadSafetyCheck {
    char m_pad[8];
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0;
    };
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    void timer(const char* name)
    {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hkTask {
    virtual ~hkTask();
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void process();
};

struct hkTaskGraphNode {
    hkTask* m_task;
    int m_numDependencies;
};

struct hkTaskGraph {
    hkTaskGraph()
        : m_nodes(0), m_numNodes(0), m_nodesCapacityAndFlags(0x80000000), m_deps(0), m_numDeps(0), m_depsCapacityAndFlags(0x80000000)
    {
    }
    ~hkTaskGraph();
    hkTaskGraphNode* m_nodes;
    int m_numNodes;
    int m_nodesCapacityAndFlags;
    void* m_deps;
    int m_numDeps;
    int m_depsCapacityAndFlags;
};

struct hkTaskGraphId {
    unsigned char m_value;
};

extern void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* self);
extern void hknpWorld_generateSolveTasks(hknpWorld* self, hknpSolverData*& solverData, hkTaskGraph* taskGraph);
extern void hkTaskQueue_addGraph(hkTaskQueue* self, hkTaskGraphId* result, const hkTaskGraph* taskGraph, unsigned char priority, int executionPolicy);
extern void hkTaskQueue_processGraph(hkTaskQueue* self, hkTaskGraphId graphId, int waitingMode);
extern void hkTaskQueue_removeGraph(hkTaskQueue* self, hkTaskGraphId graphId);
extern void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* self);

struct hknpWriteGuard {
    hknpWriteGuard(hknpThreadSafetyCheck* c) : m_check(c) { hknpThreadSafetyCheck_acquireWriteAccess(c); }
    ~hknpWriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(m_check); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld {
public:
    void stepSolve(hknpSolverData*& solverData, hkTaskQueue* taskQueue);
    char m_pad[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414bd500
void hknpWorld::stepSolve(hknpSolverData*& solverData, hkTaskQueue* taskQueue)
{
    hknpWriteGuard guard(&m_threadSafetyCheck);
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.timer("TtPhysics");

    for (;;) {
        hkTaskGraph taskGraph;
        hknpWorld_generateSolveTasks(this, solverData, &taskGraph);
        if (taskGraph.m_numNodes == 0)
            break;
        int numNodes = taskGraph.m_numNodes;
        if (numNodes == 1 && taskGraph.m_nodes->m_numDependencies == numNodes) {
            hkTaskGraphNode* node = taskGraph.m_nodes;
            stream.timer("TtSolve");
            node->m_task->process();
            stream.timer("Et");
        } else {
            hkTaskGraphId graphId;
            hkTaskQueue_addGraph(taskQueue, &graphId, &taskGraph, 0, 0);
            stream.timer("TtSolve");
            hkTaskQueue_processGraph(taskQueue, graphId, 0);
            stream.timer("Et");
            hkTaskQueue_removeGraph(taskQueue, graphId);
        }
    }
    stream.timer("EtPhysics");
}
}   // namespace ns_hknpWorld_stepSolve

// @f4 0x1414bd740
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_reserveBodyId {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1414bd740 (symbol map: hknpWorld::reserveBodyId(), hknpThreadSafetyCheck::acquire/release
//      Read/WriteAccess, hknpBodyManager::freeDestroyedBodyIds and allocateBody, hkSignal2<hknpWorld*,
//      hknpBodyManager*>::fire for the world's body-buffer-full signal)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk00[0x10];
};

class hknpBodyManager
{
public:
    int freeDestroyedBodyIds();
    hknpBodyId allocateBody();

    uint8_t unk00[0x24];
    hknpBodyId m_firstFreeBodyId;   // 24
};

// Holds read access to a world for its lifetime.
class hknpReadAccess
{
public:
    hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// Holds write access to a world for its lifetime.
class hknpWriteAccess
{
public:
    hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

template <typename P0, typename P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);

    void* m_slots;
};

class hknpWorld
{
public:
    hknpBodyId reserveBodyId();

    const hknpBodyManager* getBodyManager() const
    {
        hknpReadAccess access(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return &m_bodyManager;
    }

    uint8_t unk000[0x10];
    hknpBodyManager m_bodyManager;                                  // 10
    uint8_t unk038[0x4c0 - 0x38];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferFullSignal; // 4c0
    uint8_t unk4c8[0x690 - 0x4c8];
    hknpThreadSafetyCheck m_threadSafetyCheck;                      // 690
};

hknpBodyId hknpWorld::reserveBodyId()
{
    hknpWriteAccess access(m_threadSafetyCheck);

    if (!getBodyManager()->m_firstFreeBodyId.isValid()) {
        // No free body left: free the destroyed ones, and tell the listeners when that did not help
        if (m_bodyManager.freeDestroyedBodyIds() == 0) {
            m_bodyBufferFullSignal.fire(this, &m_bodyManager);
            m_bodyManager.freeDestroyedBodyIds();
        }
    }

    return m_bodyManager.allocateBody();
}
}   // namespace ns_hknpWorld_reserveBodyId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414bd9d0
namespace ns_hknpWorld_createBody {
struct hknpBodyIdBaseDiscriminant;
// src: PDB 1.10.155 (base class, the default constructor)
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

struct hknpMotionIdBaseDiscriminant;
// src: PDB 1.10.155 (base class, the default constructor)
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

class hknpShapeSignals;
// src: PDB 1.10.155 (base class, the virtual slots in slot order up to the mutation-signal getter)
class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape() {}
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals() const;
};

// src: PDB 1.10.155 (base class)
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155 (the size, 0x90; the static-motion sync)
class hknpBody
{
public:
    enum SpuFlagsEnum { SPU_FLAG_0 = 0 };
    unsigned char unk_0000_0090[0x90];

    void syncStaticMotionToBodyTransform();
};

// src: PDB 1.10.155 (members at their offsets; the size, 0x60)
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned short m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char unk_0051_0058[7];
    void* m_localFrame;
};

// src: PDB 1.10.155 (acquire and release of the read and write access; the size, 0x38)
class hknpThreadSafetyCheck
{
    unsigned int m_state;
    unsigned char unk_0004_0008[4];
    unsigned char unk_0008_0030[0x28];
    hkBool m_enabled;
    unsigned char unk_0031_0038[7];
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int ACCESS>
    struct Accessor;
};

// src: PDB 1.10.155 (the scoped accessor, access one is the write access, and its reference member)
template <>
struct hknpThreadSafetyCheck::Accessor<1>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
    ~Accessor() { m_owner.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

// src: PDB 1.10.155 (the scoped accessor, access zero is the read access, and its reference member)
template <>
struct hknpThreadSafetyCheck::Accessor<0>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

class hknpWorld;
class hknpMotionManager;
// src: PDB 1.10.155 (members m_world, m_motionManager, m_bodies and m_firstFreeBodyId and the methods used; the size, 0xc8)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    unsigned char unk_0021_0024[3];
    hknpBodyId m_firstFreeBodyId;
    unsigned char unk_0028_00c8[0xa0];

    int freeDestroyedBodyIds();
    hknpBodyId allocateBody();
    void initializeStaticBody(hknpBody* __restrict body, hknpBodyId bodyId, const hknpBodyCinfo& cInfo);
    void initializeDynamicBody(hknpBody* __restrict body, hknpBodyId bodyId, const hknpBodyCinfo& cInfo);
};

// src: PDB 1.10.155 (registerBodyWithMutableShape; the size, 0x28)
class hknpShapeManager
{
    unsigned char unk_0000_0028[0x28];
public:
    void registerBodyWithMutableShape(hknpBody& body);
};

// src: Havok 2014.1.0 SDK, hkPtrAndInt.h / hkPtrAndInt.inl, hkSignalSlots.h / hkSignalSlots.hxx
template <class PTYPE>
class hkPtrAndInt
{
    unsigned __int64 m_ptrAndInt;
public:
    PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~unsigned __int64(0x3)); }
    unsigned int getInt() const { return (unsigned int)m_ptrAndInt & 0x3u; }
    void setPtr(PTYPE* p) { m_ptrAndInt = reinterpret_cast<unsigned __int64>(p) | getInt(); }
    void setInt(unsigned int p) { m_ptrAndInt = reinterpret_cast<unsigned __int64>(getPtr()) | p; }
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the slot base: its next link and its subscription test)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;
    hkBool32 hasNoSubscription() const { return (hkBool32)m_next.getInt(); }
    hkSlot* getNext() const { return m_next.getPtr(); }

    mutable hkPtrAndInt<hkSlot> m_next;
    void* m_object;
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the signal base: its slot list)
struct hkSignal
{
    hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable hkPtrAndInt<hkSlot> m_slots;
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the two-argument signal and its slot)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1) = 0;
    };
    void fire(P0 p0, P1 p1);
};

// src: Havok 2014.1.0 SDK, hkSignalSlots.h (the three-argument signal, its slot and the firing walk)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };
    void fire(P0 p0, P1 p1, P2 p2);

    __forceinline void _fire(P0 p0, P1 p1, P2 p2)
    {
        m_slots.setInt(1);

        hkPtrAndInt<hkSlot>* pPrevLink = &m_slots;
        for (hkSlot* pSlot = getSlots(); pSlot;)
        {
            hkSlot* pNextSlot = pSlot->getNext();
            if (pSlot->hasNoSubscription())
            {
                delete pSlot;
                pPrevLink->setPtr(pNextSlot);
            }
            else
            {
                ((Slot*)pSlot)->call(p0, p1, p2);

                if (pSlot->hasNoSubscription())
                {
                    delete pSlot;
                    pPrevLink->setPtr(pNextSlot);
                }
                else
                {
                    pPrevLink = &pSlot->m_next;
                }
            }
            pSlot = pNextSlot;
        }

        m_slots.setInt(0);
    }
};

// src: PDB 1.10.155 (the buffer-full signal at 0x10 and the body-created signal at 0x20; the other signals stand as gaps)
struct hknpWorldSignals
{
    unsigned char unk_0000_0010[0x10];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferFull;
    unsigned char unk_0018_0020[8];
    hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId> m_bodyCreated;
};

// src: PDB 1.10.155 (members at their offsets, createBody and the callees used; the size, 0x6d0)
class hknpWorld
{
    unsigned char unk_0000_0010[0x10];
public:
    enum AdditionMode
    {
        DO_NOT_ADD_BODY = 0,
        ADD_BODY_NOW = 1,
        ADD_BODY_IN_NEXT_STEP = 2
    };
    enum AdditionFlagsEnum
    {
        NO_FLAGS = 0,
        START_INACTIVE = 1
    };

    hknpBodyManager m_bodyManager;
    unsigned char unk_00d8_04b0[0x3d8];
    hknpWorldSignals m_signals;
    unsigned char unk_04d8_0610[0x138];
    hknpShapeManager m_shapeManager;
    unsigned char unk_0638_0690[0x58];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpBodyId createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);
    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags);

protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* worldQbody);
};

// src: PC_PDB_2019 0x1414bd9d0
hknpBodyId hknpWorld::createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, unsigned char> additionFlags)
{
    hknpThreadSafetyCheck::Accessor<1> writeAccess(m_threadSafetyCheck); // Q14: scoped write access, kept for the bytes (the PDB lists no such local); with it and the read-access guard below 495 B (exact), with both as direct calls 491 B (either alone as a direct call is identical)
    {
        hknpThreadSafetyCheck::Accessor<0> readAccess(m_threadSafetyCheck); // Q14: scoped read access, kept for the bytes (the PDB lists no such local); the pair measured on the write-access line: 495 B with both guards (exact), 491 B with both as direct calls
    }

    hknpBodyId bodyId;
    if (!bodyCinfo.m_reservedBodyId.isValid())
    {
        if (!m_bodyManager.m_firstFreeBodyId.isValid())
        {
            if (m_bodyManager.freeDestroyedBodyIds() == 0)
            {
                m_signals.m_bodyBufferFull.fire(this, &m_bodyManager);
                m_bodyManager.freeDestroyedBodyIds();
            }
        }
        hknpBodyId allocatedBodyId = m_bodyManager.allocateBody(); // Q14: the newly allocated body id, kept for the bytes (the PDB lists no such local); 495 B with it (exact), 511 B without
        bodyId = allocatedBodyId;
    }
    else
    {
        bodyId = bodyCinfo.m_reservedBodyId;
    }

    hknpBody* body = &m_bodyManager.m_bodies[(int)bodyId.valueUnchecked()];
    if (bodyCinfo.m_motionId.valueUnchecked() == 0)
    {
        m_bodyManager.initializeStaticBody(body, bodyId, bodyCinfo);
        body->syncStaticMotionToBodyTransform();
    }
    else
    {
        m_bodyManager.initializeDynamicBody(body, bodyId, bodyCinfo);
        addBodyToMotion(bodyId, bodyCinfo.m_motionId, &bodyCinfo.m_orientation);
    }

    m_signals.m_bodyCreated._fire(this, &bodyCinfo, bodyId);

    if (additionMode)
        addBodies(&bodyId, 1, additionMode, additionFlags);

    if (bodyCinfo.m_shape->getMutationSignals() && !bodyCinfo.m_flags.anyIsSet(0x80000))
        m_shapeManager.registerBodyWithMutableShape(*body);

    return bodyId;
}
}   // namespace ns_hknpWorld_createBody

// @f4 0x1414c11b0
namespace ns_hknpWorld_garbageCollectInactiveCacheStreams {
class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
};

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hknpCollisionCacheStream;
class hknpWorld;

struct hknpCommandGridCell {
    void* m_0;
    int m_8;
    int m_c;
    void* m_10;
    void* m_18;

    hknpCommandGridCell() : m_c(0), m_10(0) {}
};

class hknpCommandGrid {
public:
    hkArray<hknpCommandGridCell> m_cells;

    void init(int numCells) {
        m_cells.setSize(numCells);
        for (int i = 0; i < m_cells.getSize(); ++i) {
            hknpCommandGridCell& c = m_cells[i];
            c.m_0 = 0;
            c.m_c = 0;
            c.m_10 = 0;
        }
    }
};

class hknpSimulationThreadContext {
public:
    hkUint8 m_pad0[0x270];
    hkThreadLocalBlockStreamAllocator* m_alloc1; // +0x270
    hkThreadLocalBlockStreamAllocator* m_alloc2; // +0x278
    hkUint8 m_pad1[0x40];
    hkArray<void*> m_arr;                      // +0x2c0
    hkUint8 m_pad2[0x110];

    hknpSimulationThreadContext();
    void init(hknpWorld* world, hknpCommandGrid* grid, hkBlockStreamAllocator* alloc, int threadId, bool b1, bool b2);
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* a1, hkThreadLocalBlockStreamAllocator* a2);
};

class hknpDeactivationManager {
public:
    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* s1, hknpCollisionCacheStream* s2);
};

class hknpWorld {
public:
    hkUint8 m_pad0[0x158];
    hkBlockStreamAllocator* m_blockStreamAllocator; // +0x158
    hkUint8 m_pad1[0x90];
    hkUint8* m_cacheBase;                           // +0x1f0
    hkUint8 m_pad2[0x10];
    hkUint8 m_flag;                                 // +0x208
    hkUint8 m_pad3[0x297];
    hknpDeactivationManager* m_deactivationManager; // +0x4a0
    hkUint8 m_pad4[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690

    void garbageCollectAllInactiveCaches();
};

struct hknpWriteAccessGuard {
    hknpThreadSafetyCheck* m_check;
    hknpWriteAccessGuard(hknpThreadSafetyCheck* c) : m_check(c) { m_check->acquireWriteAccess(); }
    ~hknpWriteAccessGuard() { m_check->releaseWriteAccess(); }
};

void hknpWorld::garbageCollectAllInactiveCaches() {
    hknpWriteAccessGuard guard(&m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    hknpSimulationThreadContext ctx;
    hknpCommandGrid grid;
    grid.init(1);
    ctx.init(this, &grid, m_blockStreamAllocator, -1, true, m_flag != 0);
    m_deactivationManager->garbageCollectAllInactiveCaches(
        ctx,
        (hknpCollisionCacheStream*)(m_cacheBase + 0x600),
        (hknpCollisionCacheStream*)(m_cacheBase + 0x700));
    ctx.dispatchCommands(0);
    ctx.shutdownThreadContext(ctx.m_alloc1, ctx.m_alloc2);
}
}   // namespace ns_hknpWorld_garbageCollectInactiveCacheStreams

// @f4 0x1414c13e0
namespace ns_hknpWorld_deleteAllCaches {
// src: PC_PDB_2019 0x1414c13e0
// PDB signature: hknpWorld::deleteAllCaches
// Bound symbol: ?deleteAllCaches@hknpWorld@@QEAAXXZ
// src: Havok 2014.1.0 hkBlockStreamBaseBlock.h/.inl, hkBlockStreamBaseStream.h/.inl,
//      hkBlockStreamBaseIterators.h/.inl, hkBlockStreamBaseRange.h/.inl,
//      hkBlockStream.h/.inl, hkThreadLocalBlockStreamAllocator.h, hkAabb16.h/.inl

class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hknpSpaceSplitter;

// src: Havok 2014.1.0 hkThreadLocalBlockStreamAllocator.h
class hkThreadLocalBlockStreamAllocator
{
public:
	__forceinline hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator* bsAllocator, int threadId)
		: m_blockStreamAllocator(bsAllocator), m_numFreeBlocks(0)
	{
		m_threadId = threadId;
	}

	__forceinline ~hkThreadLocalBlockStreamAllocator()
	{
		clear();
	}

	void clear();

	int m_threadId;
	int m_pad4;
	hkPadSpu<hkBlockStreamAllocator*> m_blockStreamAllocator;
	hkPadSpu<int> m_numFreeBlocks;
	int m_pad14;
	void* m_freeBlocks[8];
};

namespace hkBlockStreamBase
{
	class Stream;

	// src: Havok 2014.1.0 hkBlockStreamBaseBlock.h/.inl
	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024 * 4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

		typedef hkUint16 CountType;

		__forceinline void* begin() { return m_data; }
		__forceinline const void* begin() const { return m_data; }

		uint8_t m_header[BLOCK_HEADER_SIZE];
		uint8_t m_data[BLOCK_DATA_SIZE];
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseStream.h/.inl
	class Stream
	{
	public:
		typedef hkThreadLocalBlockStreamAllocator Allocator;

		__forceinline Stream(Allocator* tlAllocator, bool zeroNewBlocks = false)
		{
			initBlockStream(tlAllocator, zeroNewBlocks);
		}

		__forceinline Stream() {}
		__forceinline ~Stream() {}

		void initBlockStream(Allocator* tlAllocator, bool zeroNewBlocks = false);
		void reset(Allocator* __restrict tlAllocator);
		void clear(Allocator* __restrict tlAllocator);

		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<Block*, 24> m_blocks;
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseIterators.h/.inl
	class Writer
	{
	public:
		__forceinline void* reserveBytes(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			if (nextLocation <= Block::BLOCK_DATA_SIZE)
			{
				return static_cast<char*>(m_currentBlock->begin()) + m_currentByteLocation;
			}
			else
			{
				return allocateAndAccessNewBlock();
			}
		}

		__forceinline void advance(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			int numElements = m_currentBlockNumElems + 1;

			m_currentByteLocation = nextLocation;
			m_currentBlockNumElems = numElements;
		}

		hkPadSpu<Stream*> m_blockStream;
		hkPadSpu<Block*> m_currentBlock;
		hkPadSpu<int> m_currentByteLocation;
		hkPadSpu<int> m_currentBlockNumElems;

	protected:
		void* allocateAndAccessNewBlock();
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseRange.h / hkBlockStreamBaseRange.inl
	class Range
	{
	public:
		__forceinline Range()
			: m_numElements(0)
		{
		}

		__forceinline void clearRange()
		{
			m_startBlock = 0;
			m_numElements = 0;
		}

		__forceinline bool isEmpty() const
		{
			return m_numElements == 0;
		}

		__forceinline void setStartPoint(const Writer* __restrict writer)
		{
			Block* currentBlock = writer->m_currentBlock;
			Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
			Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
			int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

			m_startBlock = currentBlock;
			m_startByteLocation = startByteLocation;
			m_startBlockNumElements = startBlockNumElements;
			m_numElements = numElements;
		}

		void setEndPoint(const Writer* __restrict writer);

		Block* m_startBlock;
		Block::CountType m_startByteLocation;
		Block::CountType m_startBlockNumElements;
		hkInt32 m_numElements;
	};

	class __declspec(align(16)) LinkedRange : public Range
	{
	public:
		__forceinline LinkedRange()
			: Range(), m_next(0)
		{
		}

		__forceinline void clearRange()
		{
			Range::clearRange();
			m_next = 0;
		}

		template <typename T>
		__forceinline void appendPersistentRange(T* range)
		{
			if (m_numElements == 0)
			{
				*((T*)this) = *range;
				return;
			}
			range->m_next = m_next;
			m_next = range;
		}

		LinkedRange* m_next;
	};
}

// src: Havok 2014.1.0 hkBlockStream.h/.inl
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	__forceinline hkBlockStream(Allocator* tlAllocator, bool zeroNewBlocks = false)
		: hkBlockStreamBase::Stream(tlAllocator, zeroNewBlocks)
	{
	}

	__forceinline hkBlockStream()
		: hkBlockStreamBase::Stream()
	{
	}

	__forceinline ~hkBlockStream()
	{
	}

	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <typename T2>
		__forceinline T2* reserve()
		{
			return (T2*)hkBlockStreamBase::Writer::reserveBytes(sizeof(T2));
		}
	};
};

struct hknpBodyIdPair
{
	uint32_t m_a;
	uint32_t m_b;
};

struct hkCommand {};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
public:
	__forceinline hknpCollisionCacheStream(hkThreadLocalBlockStreamAllocator* alloc)
		: hkBlockStreamBase::Stream(alloc)
	{
	}
};

// src: PC_PDB_2019 hknpCommandGrid : hknpGrid<hkBlockStreamBase::LinkedRange>
template <typename T>
class hknpGrid
{
public:
	__forceinline void setSize(int numCells)
	{
		m_entries.setSize(numCells);
		clearGrid();
	}

	__forceinline void clearGrid()
	{
		for (int i = 0; i < m_entries.getSize(); ++i)
		{
			m_entries[i].clearRange();
		}
	}

	hkArray<T> m_entries;
};

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
};

// src: PC_PDB_2019 hkBlockStreamCommandWriter
struct hkBlockStreamCommandWriter
{
	uint8_t m_pad00[0x10];
	hkBlockStream<hkCommand>::Writer m_writer;
};

class hknpWorld;

// src: PC_PDB_2019 hknpSimulationThreadContext
class hknpSimulationThreadContext
{
public:
	hknpSimulationThreadContext();

	void init(hknpWorld* world, hknpCommandGrid* grid, hkBlockStreamAllocator* alloc, int threadId, bool flag1, bool flag2);
	void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
	void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* alloc1, hkThreadLocalBlockStreamAllocator* alloc2);

	__forceinline void openCommandRange()
	{
		m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
	}

	__forceinline void flushCommands()
	{
		m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
		hkBlockStream<hkCommand>::Writer& writer = m_commandWriter->m_writer;
		if (!m_currentGridEntryRange.isEmpty())
		{
			hkBlockStreamBase::LinkedRange* head = &m_commandGrid->m_entries[0];
			if (head->isEmpty())
			{
				*head = m_currentGridEntryRange;
			}
			else
			{
				hkBlockStreamBase::LinkedRange* dst = writer.reserve<hkBlockStreamBase::LinkedRange>();
				*dst = m_currentGridEntryRange;
				head->appendPersistentRange(dst);
				writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
			}
		}
		m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
	}

	uint8_t m_pad000[0x270];
	hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
	uint8_t m_pad280[0x20];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
	hkPadSpu<hknpCommandGrid*> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	uint8_t m_pad3D0[0x10];
};

class hknpThreadSafetyCheck
{
public:
	struct WriteLock
	{
		__forceinline WriteLock(hknpThreadSafetyCheck* check)
			: m_check(check)
		{
			m_check->acquireWriteAccess();
		}

		__forceinline ~WriteLock()
		{
			m_check->releaseWriteAccess();
		}

		hknpThreadSafetyCheck* m_check;
	};

	void acquireWriteAccess();
	void releaseWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
};

class hknpDeactivatedIsland
{
public:
	void deleteAllCaches();

	uint8_t m_pad00[0x59];
	hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
	void activateMarkedIslands(bool flag);
	void moveActivatedCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* stream1, hknpCollisionCacheStream* stream2, hkBlockStream<hknpBodyIdPair>* bodyPairs, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>* ranges);

	uint8_t m_pad00[0x18];
	hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;
	uint8_t m_pad28[0x30];
	hkArray<hkUint16> m_islandsMarkedForActivation;
	uint8_t m_pad68[0x40];
	hkArray<hknpBodyIdPair> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;
};

// src: PC_PDB_2019 hknpCollisionCacheManager
struct hknpCollisionCacheManager
{
	hknpCollisionCacheStream m_cacheStream;
	hknpCollisionCacheStream m_childCacheStream;
	hknpCollisionCacheStream m_mergeCacheStream;
	hknpCollisionCacheStream m_mergeChildCacheStream;
	hknpCollisionCacheStream m_newCacheStream;
	hknpCollisionCacheStream m_newChildCacheStream;
	hknpCollisionCacheStream m_inactiveCacheStream;
	hknpCollisionCacheStream m_inactiveChildCacheStream;
	uint8_t m_pad800[0x410];
	hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
};

// src: PC_PDB_2019 hknpBody (m_flags is hknpCollisionFlags, a 32-bit hkFlags)
class hknpBody
{
public:
	enum FlagsEnum
	{
		IS_STATIC = 1 << 0
	};

	__forceinline bool isStatic() const { return m_flags.anyIsSet(IS_STATIC) != 0; }

	uint8_t m_transform[0x40];
	hkFlags<FlagsEnum, hkUint32> m_flags;
	uint8_t m_pad44[0x4c];
};

// src: Havok 2014.1.0 hkAabb16.h / hkAabb16.inl
struct hkAabb16
{
	__forceinline void setEmptyKeyUnchanged()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
	}

	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

class hknpBodyManager
{
public:
	void rebuildActiveBodyArray();
	void rebuildBodyIdToCellIndexMap();

	uint8_t m_pad00[0x10];
	hkArray<hknpBody> m_bodies;
	uint8_t m_pad20[0x08];
	hkArray<hkAabb16> m_previousAabbs;
};

class hknpMotionManager
{
public:
	void rebuildMotionHistogram(const hknpSpaceSplitter& splitter);
};

class hknpWorld
{
public:
	void deleteAllCaches();

	uint8_t m_pad000[0x10];
	hknpBodyManager m_bodyManager;
	uint8_t m_pad048[0x90];
	hknpMotionManager m_motionManager;
	uint8_t m_pad0D9[0x7f];
	hkBlockStreamAllocator* m_blockStreamAllocator;
	uint8_t m_pad160[0x10];
	hknpSpaceSplitter* m_spaceSplitter;
	uint8_t m_pad178[0x78];
	hknpCollisionCacheManager* m_collisionCacheManager;
	uint8_t m_pad1F8[0x10];
	hkBool m_enableDeactivation;
	uint8_t m_pad209[0x297];
	hknpDeactivationManager* m_deactivationManager;
	uint8_t m_pad4A8[0x1e8];
	hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::deleteAllCaches()
{
	hknpThreadSafetyCheck::WriteLock writeLock(&m_threadSafetyCheck);
	m_threadSafetyCheck.acquireReadAccess();
	m_threadSafetyCheck.releaseReadAccess();

	for (int i = 0; i < m_deactivationManager->m_deactivatedIslands.getSize(); ++i)
	{
		hknpDeactivatedIsland* island = m_deactivationManager->m_deactivatedIslands[i];
		if (island)
		{
			island->deleteAllCaches();
			if (!island->m_isMarkedForActivation)
			{
				island->m_isMarkedForActivation = true;
				m_deactivationManager->m_islandsMarkedForActivation.pushBack(static_cast<hkUint16>(i));
			}
		}
	}

	m_deactivationManager->m_newActivatedCacheRanges.clear();
	m_deactivationManager->m_activatedBodyPairsWithoutCache.clear();

	hkThreadLocalBlockStreamAllocator tlAllocator(m_blockStreamAllocator, -1);

	m_collisionCacheManager->m_cacheGrid.clearGrid();

	m_collisionCacheManager->m_cacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_childCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_inactiveCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_inactiveChildCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_newCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_newChildCacheStream.reset(&tlAllocator);

	m_collisionCacheManager->m_mergeCacheGrid.clearGrid();

	m_collisionCacheManager->m_mergeCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_mergeChildCacheStream.reset(&tlAllocator);

	for (int i = 0; i < m_bodyManager.m_bodies.getSize(); ++i)
	{
		const hknpBody& body = m_bodyManager.m_bodies[i];
		if (!body.isStatic())
		{
			m_bodyManager.m_previousAabbs[i].setEmptyKeyUnchanged();
		}
	}

	{
		hknpSimulationThreadContext threadContext;
		hknpCommandGrid commandGrid;
		commandGrid.setSize(1);
		threadContext.init(this, &commandGrid, m_blockStreamAllocator, -1, true, m_enableDeactivation);

		hknpCollisionCacheStream stream1(threadContext.m_heapAllocator);
		hknpCollisionCacheStream stream2(threadContext.m_heapAllocator);
		hkBlockStream<hknpBodyIdPair> bodyPairs(threadContext.m_heapAllocator);

		threadContext.openCommandRange();
		m_deactivationManager->activateMarkedIslands(true);
		m_deactivationManager->moveActivatedCaches(threadContext, &stream1, &stream2, &bodyPairs, 0);
		threadContext.flushCommands();

		bodyPairs.clear(threadContext.m_heapAllocator);
		stream1.clear(threadContext.m_heapAllocator);
		stream2.clear(threadContext.m_heapAllocator);

		threadContext.dispatchCommands(0);
		threadContext.shutdownThreadContext(threadContext.m_tempAllocator, threadContext.m_heapAllocator);
	}

	m_bodyManager.rebuildActiveBodyArray();
	m_bodyManager.rebuildBodyIdToCellIndexMap();
	m_motionManager.rebuildMotionHistogram(*m_spaceSplitter);

	m_threadSafetyCheck.acquireReadAccess();
	m_threadSafetyCheck.releaseReadAccess();
}
}   // namespace ns_hknpWorld_deleteAllCaches

// @f4 0x1414c1b50
namespace ns_hknpWorld_getEventSignal_hknpEventType_Enum {
struct hknpEventType
{
    enum Enum : int;
};

struct hknpEventSignal;

class hknpEventDispatcher : public hkReferencedObject
{
public:
    hknpEventSignal& getSignal(hknpEventType::Enum eventType);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedWriteAccess
    {
    public:
        __forceinline explicit ScopedWriteAccess(hknpThreadSafetyCheck* check) : m_check(check)
        {
            m_check->acquireWriteAccess();
        }

        __forceinline ~ScopedWriteAccess() { m_check->releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck* m_check;
    };

private:
    unsigned char m_storage[0x40];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType);

private:
    unsigned char m_worldState[0x648 - 0x10];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    unsigned char m_simulationState[0x690 - 0x650];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1b50
hknpEventSignal& hknpWorld::getEventSignal(hknpEventType::Enum eventType)
{
    hknpThreadSafetyCheck::ScopedWriteAccess access(&m_threadSafetyCheck);
    return m_eventDispatcher->getSignal(eventType);
}
}   // namespace ns_hknpWorld_getEventSignal_hknpEventType_Enum

// @f4 0x1414c1bb0
namespace ns_hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId {
// src: PC_PDB_2019 0x1414c1bb0  hknpWorld::getEventSignal (Havok 2014.1, hknpWorld.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpEventType
{
    enum Enum { DUMMY };
};

struct hknpEventSignal;

class hknpEventDispatcher
{
public:
    hknpEventSignal& getSignal(hknpEventType::Enum type, hknpBodyId id);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
    __forceinline hknpEventDispatcher* getEventDispatcher() const { return m_eventDispatcher; }

    hkUint8 m_pad0[0x648];
    hknpEventDispatcher* m_eventDispatcher;
    hkUint8 m_pad1[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hknpEventSignal& hknpWorld::getEventSignal(hknpEventType::Enum eventType, hknpBodyId id)
{
    hknpWriteScope scope(m_threadSafetyCheck);
    return getEventDispatcher()->getSignal(eventType, id);
}
}   // namespace ns_hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId

// @f4 0x1414c1c10
namespace ns_hknpWorld_getActionManager {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void* BlockAlloc(int bytes);
};

struct hkMemoryRouter {
    char pad00[0x58];
    hkMemoryAllocator* heap;
};

struct Lock {
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
    char pad[8];
};

struct Owner;

struct Guard {
    explicit Guard(Lock* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~Guard() throw() { lock->hknpThreadSafetyCheck_releaseWriteAccess(); }
    Lock* lock;
};

struct Created {
    void* hknpActionManager_ctor(Owner* owner) throw();
    char pad[0x50];
};

struct Owner {
    char pad00[0x680];
    Created* created;     // 0x680
    char pad688[8];
    Lock lock;            // 0x690

    Created* hknpWorld_getActionManager();
};

Created* Owner::hknpWorld_getActionManager()
{
    Guard guard(&lock);
    if (!created)
    {
        Created* obj = (Created*)static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockAlloc(0x50);
        if (obj)
            obj = (Created*)obj->hknpActionManager_ctor(this);
        created = obj;
    }
    return created;
}
}   // namespace ns_hknpWorld_getActionManager

// @f4 0x1414c1c90
namespace ns_hknpWorld_shiftWorld {
// src: PC_PDB_2019 hkVector4f
class hkVector4f;
// src: RTTI
class hknpWorld;

// src: PC_PDB_2019 hknpThreadSafetyCheck
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();  // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();  // src: PC_PDB_2019 0x1414b2640
    void acquireWriteAccess();  // src: PC_PDB_2019 0x1414b2700
    void releaseWriteAccess();  // src: PC_PDB_2019 0x1414b28c0
};

// src: PC_PDB_2019 hknpWorldShiftUtil
class hknpWorldShiftUtil
{
public:
    static void shiftWorld(hknpWorld* world, const hkVector4f& offset);  // src: PC_PDB_2019 0x141789330
};

struct WriteScope
{
    explicit WriteScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~WriteScope() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct ReadScope
{
    explicit ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

// src: RTTI
class hknpWorld
{
public:
    void shiftWorld(const hkVector4f& offset);

    char pad_0[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1c90
void hknpWorld::shiftWorld(const hkVector4f& offset)
{
    WriteScope writeScope(m_threadSafetyCheck);
    {
        ReadScope readScope(m_threadSafetyCheck);
    }
    hknpWorldShiftUtil::shiftWorld(this, offset);
}
}   // namespace ns_hknpWorld_shiftWorld

// @f4 0x1414c1d00
namespace ns_hknpWorld_shiftBroadPhase {
class hkVector4f;
struct hknpBodyId;
struct hkContainerHeapAllocator;
template <typename T, typename Allocator> class hkArray;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    char m_data[8];
};

class hknpWorld;

class hknpWorldShiftUtil
{
public:
    static void shiftBroadPhase(hknpWorld* world, const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                                hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase);
};

struct hknpWriteScope
{
    hknpWriteScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireWriteAccess(); }
    ~hknpWriteScope() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};
struct hknpReadScope
{
    hknpReadScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    ~hknpReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};
// src: PC_PDB_2019 (layout: m_threadSafetyCheck at 0x690)
class hknpWorld
{
public:
    void shiftBroadPhase(const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                         hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase);

    char m_pad0[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1d00
void hknpWorld::shiftBroadPhase(const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                                hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase)
{
    hknpWriteScope ws(m_threadSafetyCheck);
    { hknpReadScope rs(m_threadSafetyCheck); }
    hknpWorldShiftUtil::shiftBroadPhase(this, requestedCenterPos, effectiveCenterPosOut, bodiesOutsideTheBroadPhase);
}
}   // namespace ns_hknpWorld_shiftBroadPhase

// @f4 0x1414c1d90
namespace ns_hknpWorld_updateBroadPhase {
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    virtual void op1();
    virtual void op2();
    virtual void op3();
    virtual void update(void* bodies, int flag);
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    void* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_padding28_178[0x178 - 0x28];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_padding180_690[0x690 - 0x180];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void updateBroadPhase();
};

// src: PC_PDB_2019 0x1414c1d90
void hknpWorld::updateBroadPhase()
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    m_broadPhase->update(m_bodyManager.m_bodies, 1);
}
}   // namespace ns_hknpWorld_updateBroadPhase

// @f4 0x1414c1e00
namespace ns_hknpWorld_optimizeBroadPhase {
struct hknpBodyId;
struct hknpBody;

class hknpBroadPhase {
public:
    enum UpdateMode : int;

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int count, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int count, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* ids, int count) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_state[0x40];
};

class hknpBodyManager {
public:
    hknpBody* accessBodyBuffer() { return m_bodies; }

private:
    unsigned char m_bodySlots[0x10];
    hknpBody* m_bodies;
    unsigned char m_remainingState[0xb0];
};

class hknpWorld : public hkReferencedObject {
public:
    void optimizeBroadPhase();

private:
    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager& accessBodyManager()
    {
        ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager;
    }

    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeBroadPhase[0xa0];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_stateBeforeThreadCheck[0x510];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1e00
void hknpWorld::optimizeBroadPhase()
{
    ScopedWriteAccess access(m_threadSafetyCheck);
    m_broadPhase->optimize(accessBodyManager().accessBodyBuffer());
}
}   // namespace ns_hknpWorld_optimizeBroadPhase

// @f4 0x1414c1e60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_freeDestroyedObjects {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1414c1e60 (symbol map: hknpWorld::freeDestroyedObjects(), hknpThreadSafetyCheck::acquire/release
//      Read/WriteAccess, hknpDeactivationManager::removeInvalidBodiesScheduledForDeactivation and
//      activateMarkedIslands, hknpBodyManager::freeDestroyedBodyIds, hknpMotionManager::deleteMarkedMotions,
//      hknpConstraintManager::freeDestroyedConstraintIds, static hknpCollisionCacheManager::filterBodyPairs)

struct hknpBodyIdPair;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk00[0x10];
};

// Holds read access to a world for its lifetime.
class hknpReadAccess
{
public:
    hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// Holds write access to a world for its lifetime.
class hknpWriteAccess
{
public:
    hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBodyManager
{
public:
    int freeDestroyedBodyIds();

    uint8_t unk00[0xc8];
};

class hknpMotionManager
{
public:
    int deleteMarkedMotions();

    uint8_t unk00[0x48];
};

class hknpConstraintManager
{
public:
    int freeDestroyedConstraintIds();

    uint8_t unk00[0x10];
};

class hknpDeactivationManager
{
public:
    void removeInvalidBodiesScheduledForDeactivation();
    void activateMarkedIslands(bool b);
};

class hknpWorld;

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair>& pairs);

    uint8_t unk000[0xc00];
    hkArray<hknpBodyIdPair> m_newPairs;   // c00
};

class hknpWorld
{
public:
    void freeDestroyedObjects();

    hknpBodyManager* getBodyManager()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return &m_bodyManager;
    }

    uint8_t unk000[0x10];
    hknpBodyManager m_bodyManager;                        // 10
    hknpMotionManager m_motionManager;                    // d8
    hknpConstraintManager m_constraintManager;            // 120
    uint8_t unk130[0x1f0 - 0x130];
    hknpCollisionCacheManager* m_collisionCacheManager;   // 1f0
    uint8_t unk1f8[0x4a0 - 0x1f8];
    hknpDeactivationManager* m_deactivationManager;       // 4a0
    uint8_t unk4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;            // 690
};

void hknpWorld::freeDestroyedObjects()
{
    hknpWriteAccess access(m_threadSafetyCheck);

    hknpBodyManager* bodyManager = getBodyManager();
    m_deactivationManager->removeInvalidBodiesScheduledForDeactivation();
    m_deactivationManager->activateMarkedIslands(true);
    bodyManager->freeDestroyedBodyIds();
    m_motionManager.deleteMarkedMotions();
    m_constraintManager.freeDestroyedConstraintIds();
    hknpCollisionCacheManager::filterBodyPairs(this, m_collisionCacheManager->m_newPairs);
}
}   // namespace ns_hknpWorld_freeDestroyedObjects
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c1f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_setTraceDispatcher {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setTraceDispatcher@hknpWorld@@QEAAPEAVhkSecondaryCommandDispatcher@@PEAV2@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> class hkRelArray;
template<int V0> struct hknpMxContactJacobianBase;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
	struct Cache;
}
struct hkcdRay;
class hkcdVertex;
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpCdBody;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpManifold;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireWriteAccess();
	void releaseWriteAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hkSecondaryCommandDispatcher * setTraceDispatcher(hkSecondaryCommandDispatcher * dispatcher);
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
struct hknpConstraintIdDiscriminant
{
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
struct hknpStepInput
{
	float m_deltaTime;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	int m_numCpuThreads;
	int m_numSpuThreads;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct SimpleMaterial;
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() { m_check->releaseWriteAccess(); }
};

hkSecondaryCommandDispatcher * hknpWorld::setTraceDispatcher(hkSecondaryCommandDispatcher * dispatcher)
{
    hkl_WriteCheck check(&m_threadSafetyCheck);
    m_traceDispatcher = dispatcher;
    return dispatcher;
}
}   // namespace ns_hknpWorld_setTraceDispatcher
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
