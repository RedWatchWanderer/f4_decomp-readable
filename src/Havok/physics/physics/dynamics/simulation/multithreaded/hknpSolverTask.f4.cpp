// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x1418fdc10
namespace ns_hknpSolverTask_ctor {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_lt[];    // end-of-list timer command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    __forceinline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkTaskGraph
{
    struct TaskIdDiscriminant;
};

typedef hkHandle<hkUint16, 0xffff, hkTaskGraph::TaskIdDiscriminant> hkTaskId;

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hknpIdxRange
{
    __forceinline void setEmpty() { m_start = -1; m_size = 0; }

    int m_start;
    int m_size;
};

template <typename T>
class hknpGrid
{
public:
    __forceinline void init(int numEntries)
    {
        m_entries.setSize(numEntries);
        for (int i = 0; i < m_entries.getSize(); i++)
        {
            m_entries[i].setEmpty();
        }
    }

    hkArray<T> m_entries;
};

struct hknpMotionId
{
    hkUint32 m_value;
};

struct hknpBodyId
{
    hkUint32 m_value;
};

class __declspec(align(16)) hknpSolverVelocity
{
public:
    hkUint8 m_data[0x20];
};

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    hkUint8 m_data[0x20];
};

class hknpWorld;
class hknpSimulationThreadContext;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverStepInfo;
class hknpSpaceSplitter;
class hkThreadLocalBlockStreamAllocator;

template <typename T>
class hkBlockStream
{
public:
    hkUint8 m_data[0x100];
};

class hknpMotionManager
{
public:
    void buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverId, hkArray<hknpMotionId>& globalSolverIdToMotion);
};

class hknpMotionUtil
{
public:
    static void gatherSolverVelocities(hknpSimulationThreadContext* threadContext, hknpWorld* world, const hknpMotionId* motionIds, int numMotions,
        hknpSolverVelocity* __restrict velocities, hknpSolverSumVelocity* __restrict sumVelocities);
};

class hknpBodyManager
{
public:
    const hkArray<hknpBodyId>& getActiveBodies();
};

template <typename Storage>
class hkBitFieldBase
{
public:
    void setSizeAndFill(int start, int numBits, int value);

    Storage m_storage;
};

template <typename Array>
struct hkBitFieldStorage
{
    Array m_words;
};

struct hknpDeactivationThreadData
{
    hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int> > > m_solverVelOkToDeactivate;
};

class hknpDeactivationStepInfo
{
public:
    hknpDeactivationStepInfo(int numSolverVelocities, int numThreads);
    void addAllBodyLinks(const hknpWorld& world, const hkPointerMap<unsigned __int64, int>& bodyLinks, const hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverId);
    hknpDeactivationThreadData& getThreadData(int threadIdx);

    __forceinline void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(numBytes)); }

    hkUint8 m_data[0x1a0];
};

class hknpDeactivationManager
{
public:
    void* m_data0;
    void* m_solverVelOkToDeactivate;
    hkUint8 m_data1[0x38 - 0x10];
    hkUint8 m_bodyLinks[0x10];
};

class hknpSpaceSplitter
{
public:
    hkUint8 m_data[0x1c];
    int m_numCells;
};

class hknpSolverInfo
{
public:
    hkUint8 m_data0[0xb4];
    int m_numSteps;
    hkUint8 m_data1[0xbc - 0xb8];
    int m_numMicroSteps;
    hkUint8 m_data2[0x140 - 0xc0];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint64 m_data;
};

class hknpThreadSafetyReadScope
{
public:
    __forceinline hknpThreadSafetyReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpThreadSafetyReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpThreadSafetyWriteScope
{
public:
    __forceinline hknpThreadSafetyWriteScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpThreadSafetyWriteScope() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpPointerHolder
{
    hkUint8 m_data0[0x20];
    hkUint8 m_data20[8];
};

struct hknpShapeManagerInfo
{
    hkUint8 m_data0[0x28];
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpWorld
{
public:
    __forceinline void setNumSolverVelocities(int n) { m_solverVelocities.setSize(n); m_solverSumVelocities.setSize(n); }
    __forceinline hknpSpaceSplitter* getSpaceSplitter() { hknpThreadSafetyReadScope scope(m_threadSafetyCheck); return m_spaceSplitter; }
    __forceinline hkBool32 isDeactivationEnabled() { hknpThreadSafetyReadScope scope(m_threadSafetyCheck); return m_deactivationEnabled ? 1 : 0; }
    __forceinline hknpPointerHolder* getEventDispatcher() { hknpThreadSafetyReadScope scope(m_threadSafetyCheck); return m_eventDispatcher; }
    __forceinline hknpShapeManagerInfo* getShapeInfo() { hknpThreadSafetyReadScope scope(m_threadSafetyCheck); return m_shapeInfo; }
    __forceinline const hkArray<hknpBodyId>& getActiveBodies() { hknpThreadSafetyWriteScope scope(m_threadSafetyCheck); return m_bodyManager.getActiveBodies(); }

    hkUint8 m_data0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_data1[0x20 - 0x11];
    void* m_bodies;
    hkUint8 m_data2[0xd8 - 0x28];
    hknpMotionManager m_motionManager;
    hkUint8 m_data3[0xe0 - 0xd9];
    void* m_motions;
    hkUint8 m_data4[0x128 - 0xe8];
    void* m_constraints;
    hkUint8 m_data5[0x170 - 0x130];
    hknpSpaceSplitter* m_spaceSplitter;
    hkUint8 m_data6[0x180 - 0x178];
    hkUint8 m_intSpaceUtil[0x330 - 0x180];
    hknpSolverInfo m_solverInfo;
    hkBool m_solveInOrder;
    hkUint8 m_data7[0x478 - 0x471];
    hkArray<hknpSolverVelocity> m_solverVelocities;
    hkArray<hknpSolverSumVelocity> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_data8[0x5d0 - 0x4a8];
    hknpShapeManagerInfo* m_shapeInfo;
    hknpPointerHolder* m_eventDispatcher;
    hkUint8 m_data9[0x690 - 0x5e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpBlockStreamAllocatorHolder
{
    void* m_data;
    void* m_allocator;
};

class hknpCsAbstractJacGrid
{
public:
    __forceinline hknpCsAbstractJacGrid() : m_size(0) {}

    int m_data;
    int m_size;
    void* m_entries;
};

class hknpCsJacGridSchedulerInfo
{
public:
    void* m_data;
};

struct hknpSolverSchedulerTaskData
{
    enum ProcessType
    {
        PROCESS_JACOBIANS,
        PROCESS_SUBSTEP,
        PROCESS_DEACTIVATION_SUBSTEP,
        PROCESS_DEACTIVATION_STEP,
    };
};

struct hknpSolverSchedulerTask
{
    hkUint8 m_data[0x30];
};

class hknpSolverStepInfo
{
public:
    __forceinline void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(numBytes)); }

    void* m_tempAllocator;
    void* m_heapAllocator;
    hknpSimulationContext* m_simulationContext;
    hknpSolverData* m_solverData;
    hkBool m_ready;
    hknpSolverInfo* m_solverInfo;
    hknpSpaceSplitter* m_spaceSplitter;
    void* m_intSpaceUtil;
    hknpIdxRange* m_cellIdxToGlobalSolverId;
    void* m_bodies;
    void* m_motions;
    void* m_eventDispatcher;
    hknpSolverVelocity* m_solverVelocities;
    void* m_constraints;
    hknpCsAbstractJacGrid* m_movingJacGrid;
    hknpCsAbstractJacGrid* m_fixedJacGrid;
    hknpCsAbstractJacGrid* m_constraintJacGrid;
    hknpSolverSumVelocity* m_solverSumVelocities;
    void* m_solverVelOkToDeactivate;
    void* m_shapeData;
    int m_shapeCapacity;
    const hknpBodyId* m_activeBodyIds;
    int m_numActiveBodyIds;
    int* m_nextTaskIndexPtr;
    int m_nextTaskIndex;
    hkUint8 m_padding[0xd0 - 0xc4];
};

class hknpSolverScheduler
{
public:
    enum ScheduleType
    {
        SCHEDULE_DEFAULT,
        SCHEDULE_IN_ORDER,
    };

    static void addNonSolverTasks(hkTaskGraph* taskGraph, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
        const hknpSolverSchedulerTaskData::ProcessType* types, hknpSolverStepInfo* stepInfo);
    static void addSolverTasks(hkArray<hkTaskId>& lastTaskInCell, hkTaskGraph* taskGraph, hkArray<hknpSolverSchedulerTask>& tasks,
        int numSteps, int numMicroSteps, hknpSpaceSplitter* spaceSplitter, const hknpCsJacGridSchedulerInfo* gridInfos,
        hknpCsAbstractJacGrid* grids, unsigned char numGrids, hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId, ScheduleType scheduleType,
        hknpSolverStepInfo* stepInfo);
};

class __declspec(align(16)) hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_data0[0x240 - 0x8];
    hknpDeactivationThreadData* m_deactivationData;
    hknpSolverStepInfo* m_solverStepInfo;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    hknpGrid<hknpIdxRange>* m_cellIdxToGlobalSolverId;
    void* m_spaceSplitterData;
    hkUint8 m_data1[0x270 - 0x268];
    hknpBlockStreamAllocatorHolder* m_tempAllocator;
    hknpBlockStreamAllocatorHolder* m_heapAllocator;
    hkUint8 m_data2[0x3e0 - 0x280];
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
    __forceinline int getNumCpuThreads() const { return m_numCpuThreads; }
    __forceinline int getNumSpuThreads() const { return m_numSpuThreads; }
    __forceinline int getNumThreads() const { return getNumCpuThreads() + getNumSpuThreads(); }

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};

class hknpSolverData
{
public:
    struct ThreadData
    {
        hkUint8 m_data0[0x400];
        hkBlockStream<unsigned char> m_solverTempsStream;
    };

    hkUint8 m_data0[0x40];
    hkBlockStream<unsigned char> m_contactSolverTempsStream;
    ThreadData* m_threadData;
};

class hknpSolverUtil
{
public:
    static void initSolverJacGrids(hknpSolverData* solverData, hknpCsAbstractJacGrid* grids, hknpCsJacGridSchedulerInfo* gridInfos);
    static void allocateSolverTemps(const hknpSimulationThreadContext& threadContext, const hknpCsJacGridSchedulerInfo* gridInfos,
        hknpCsAbstractJacGrid* grids, int numGrids, hkBlockStream<unsigned char>* __restrict tempsStream,
        hkBlockStream<unsigned char>* __restrict contactTempsStream);
};

struct hknpSpaceSplitterData
{
    __forceinline void clear()
    {
        for (int i = 0; i < 16; i++)
        {
            m_cells[i].m_a = 0;
            m_cells[i].m_b = 0;
            m_cells[i].m_c = 0;
            m_cells[i].m_d = 0;
        }
    }

    struct Cell
    {
        hkUint64 m_a;
        hkUint64 m_b;
        hkUint64 m_c;
        hkUint64 m_d;
    };

    Cell m_cells[16];
};

class hknpSolverTask : public hkTask
{
public:
    hknpSolverTask(hknpSimulationContext& simulationContext, hknpSolverData* solverData);
    virtual void process();

    unsigned int m_numThreadsToRun;
    unsigned int m_orgNumThreadsToRun;
    unsigned int* m_syncBuffer;
    int m_syncBufferSize;
    int m_padding[3];
    hknpGrid<hknpIdxRange> m_cellIdxToGlobalSolverId;
    hknpDeactivationStepInfo* m_deactivationStepInfo;
    hknpSpaceSplitterData* m_spaceSplitterData;
    hknpCsAbstractJacGrid m_jacobianGrids[3];
    hknpCsJacGridSchedulerInfo m_jacobianGridInfos[3];
    void* m_taskBuilder;
    hkUint8 m_graphId;
    hkArray<hknpSolverSchedulerTask> m_subTasks;
    hknpSolverStepInfo* m_solverStepInfo;
};

// src: PC_PDB_2019 0x1418fdc10
hknpSolverTask::hknpSolverTask(hknpSimulationContext& simulationContext, hknpSolverData* solverData)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtCreateSolverTask";
        h->m_nameOfFirstSplit = "StSetupSolverIdTable";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const int threadIdx = hknpSimulationContext::getCurrentThreadNumber();
    hknpSimulationThreadContext* threadContext = &simulationContext.m_threadContexts[threadIdx];
    hknpWorld* world = threadContext->m_world;
    hknpSpaceSplitter* spaceSplitter = world->m_spaceSplitter;
    {
    hkArray<hknpMotionId> globalSolverIdToMotion;

    m_cellIdxToGlobalSolverId.init(spaceSplitter->m_numCells);
    world->m_motionManager.buildSolverIdToMotionIdMap(m_cellIdxToGlobalSolverId, globalSolverIdToMotion);

    hkMonitorStream::getInstance().timerCommand("StSetupSolverVelocities");

    world->setNumSolverVelocities(globalSolverIdToMotion.getSize());
    hknpMotionUtil::gatherSolverVelocities(threadContext, world, globalSolverIdToMotion.begin(), globalSolverIdToMotion.getSize(),
        world->m_solverVelocities.begin(), world->m_solverSumVelocities.begin());
    }

    world->getSpaceSplitter();
    m_deactivationStepInfo = 0;

    if (world->isDeactivationEnabled())
    {
        timerStream.timerCommand("StSetupDeactivationData");

        const int numVelocities = world->m_solverVelocities.getSize();
        m_deactivationStepInfo = new hknpDeactivationStepInfo(numVelocities, simulationContext.getNumThreads());
        m_deactivationStepInfo->addAllBodyLinks(*world,
            *reinterpret_cast<const hkPointerMap<unsigned __int64, int>*>(world->m_deactivationManager->m_bodyLinks), m_cellIdxToGlobalSolverId);

        const int numBits = HK_NEXT_MULTIPLE_OF(4, numVelocities) + 4;
        for (int i = 0; i < simulationContext.getNumThreads(); i++)
        {
            hknpSimulationThreadContext& context = simulationContext.m_threadContexts[i];
            context.m_deactivationData = &m_deactivationStepInfo->getThreadData(i);
            context.m_deactivationData->m_solverVelOkToDeactivate.setSizeAndFill(0, numBits, 0);
            context.m_cellIdxToGlobalSolverId = &m_cellIdxToGlobalSolverId;
            context.m_deactivationStepInfo = m_deactivationStepInfo;
        }
    }

    m_spaceSplitterData = hkMemHeapBlockAlloc<hknpSpaceSplitterData>(simulationContext.m_numCpuThreads + simulationContext.m_numSpuThreads);
    for (int i = 0; i < simulationContext.getNumThreads(); i++)
    {
        m_spaceSplitterData[i].clear();
        simulationContext.m_threadContexts[i].m_spaceSplitterData = &m_spaceSplitterData[i];
    }

    hknpSolverUtil::initSolverJacGrids(solverData, m_jacobianGrids, m_jacobianGridInfos);

    timerStream.timerCommand("StSetupTempImpulses");
    hknpSolverUtil::allocateSolverTemps(*threadContext, m_jacobianGridInfos, m_jacobianGrids, 3,
        &solverData->m_threadData[threadIdx].m_solverTempsStream, &solverData->m_contactSolverTempsStream);

    timerStream.timerCommand("StSetupScheduler");
    hkTaskGraph* taskGraph = simulationContext.m_taskGraph;
    const int numCells = spaceSplitter->m_numCells;
    hkLocalArray<hkTaskId> lastTaskInCell(numCells);
    lastTaskInCell.setSize(numCells, hkTaskId::invalid());

    m_subTasks.reserve(32);
    m_solverStepInfo = new hknpSolverStepInfo;

    const hknpSolverSchedulerTaskData::ProcessType deactivationTasks[] =
    {
        hknpSolverSchedulerTaskData::PROCESS_DEACTIVATION_SUBSTEP,
        hknpSolverSchedulerTaskData::PROCESS_DEACTIVATION_STEP,
    };
    if (world->isDeactivationEnabled())
    {
        hknpSolverScheduler::addNonSolverTasks(taskGraph, m_subTasks, 2, deactivationTasks, m_solverStepInfo);
    }

    hknpSolverInfo* solverInfo = &world->m_solverInfo;
    const int numThreads = simulationContext.getNumThreads();
    hknpSolverScheduler::addSolverTasks(lastTaskInCell, taskGraph, m_subTasks, solverInfo->m_numSteps,
        solverInfo->m_numMicroSteps, spaceSplitter, m_jacobianGridInfos, m_jacobianGrids, 3, &m_cellIdxToGlobalSolverId,
        world->m_solveInOrder ? hknpSolverScheduler::SCHEDULE_IN_ORDER : hknpSolverScheduler::SCHEDULE_DEFAULT, m_solverStepInfo);
    m_solverStepInfo->m_ready = true;

    timerStream.timerCommand("StSetupSolverStepInfo");
    threadContext->m_solverStepInfo = m_solverStepInfo;
    {
        hknpSolverStepInfo* __restrict info = m_solverStepInfo;
        info->m_tempAllocator = threadContext->m_tempAllocator->m_allocator;
        info->m_heapAllocator = threadContext->m_heapAllocator->m_allocator;
        info->m_simulationContext = &simulationContext;
        info->m_solverData = solverData;
        info->m_solverInfo = solverInfo;
        info->m_spaceSplitter = world->m_spaceSplitter;
        info->m_intSpaceUtil = &world->m_intSpaceUtil;
        info->m_cellIdxToGlobalSolverId = m_cellIdxToGlobalSolverId.m_entries.begin();
        info->m_bodies = world->m_bodies;
        info->m_motions = world->m_motions;
        info->m_eventDispatcher = &world->getEventDispatcher()->m_data20;
        info->m_solverVelocities = world->m_solverVelocities.begin();
        info->m_constraints = world->m_constraints;
        info->m_movingJacGrid = &m_jacobianGrids[0];
        info->m_fixedJacGrid = &m_jacobianGrids[1];
        info->m_constraintJacGrid = &m_jacobianGrids[2];
        info->m_solverSumVelocities = world->m_solverSumVelocities.begin();
        info->m_solverVelOkToDeactivate = world->m_deactivationManager->m_solverVelOkToDeactivate;
        info->m_shapeData = world->getShapeInfo()->m_data;
        info->m_shapeCapacity = world->getShapeInfo()->m_capacityAndFlags & 0x3fffffff;
        const hkArray<hknpBodyId>& activeBodies = world->getActiveBodies();
        info->m_activeBodyIds = activeBodies.begin();
        info->m_numActiveBodyIds = HK_NEXT_MULTIPLE_OF(4, activeBodies.getSize());
        info->m_nextTaskIndex = 0;
        info->m_nextTaskIndexPtr = &info->m_nextTaskIndex;
    }

    m_numThreadsToRun = numThreads;
    m_orgNumThreadsToRun = numThreads;
    m_syncBufferSize = world->m_solverInfo.m_numMicroSteps * world->m_solverInfo.m_numSteps;
    m_syncBuffer = hkMemHeapBlockAlloc<unsigned int>(m_syncBufferSize);
    for (int i = 0; i < m_syncBufferSize; i++)
    {
        m_syncBuffer[i] = m_orgNumThreadsToRun + 1;
    }

    timerStream.timerCommand(str_lt);
}
}   // namespace ns_hknpSolverTask_ctor

// @f4 0x1418fe600
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpSolverTask_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Gives back a block to the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE void hkDeallocateChunk(T* p, int numElements)
{
    hkMemoryRouter::getInstance().heap().blockFree(static_cast<void*>(p), numElements * (int)sizeof(T));
}
// A range of indices.  src: PC_PDB_2019 (class name); layout src: reasoned
struct hknpIdxRange {
    int m_start;
    int m_numElements;
};
// A grid of entries, one per cell.  src: PC_PDB_2019 (class name)
template <class T>
class hknpGrid {
public:
    hkArray<T> m_entries;
};
// The deactivation state of one step.  src: PC_PDB_2019 (class name)
class hknpDeactivationStepInfo {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDeactivationStepInfo)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpDeactivationStepInfo();
    unsigned char pad00[0x1a0];
};
// The work split of one solver thread.  src: PC_PDB_2019 (class name); fields not needed here
class __declspec(align(16)) hknpSpaceSplitterData {
public:
    unsigned char pad00[0x200];
};
// The settings of one solver step.  src: PC_PDB_2019 (class name); fields not needed here
class __declspec(align(16)) hknpSolverStepInfo {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpSolverStepInfo)); }
    HK_FORCE_INLINE ~hknpSolverStepInfo() {}
    unsigned char pad00[0xd0];
};
// A grid of constraint jacobians.  src: PC_PDB_2019 (class name); fields not needed here
struct hknpCsAbstractJacGrid {
    unsigned char pad00[0x10];
};
// How a jacobian grid is scheduled.  src: PC_PDB_2019 (class name); fields not needed here
struct hknpCsJacGridSchedulerInfo {
    unsigned char pad00[0x8];
};
class hkSimpleSchedulerTaskBuilder;
struct hkTaskQueue {
    struct GraphIdDiscriminant;
};
// One task of the solver's schedule.  src: PC_PDB_2019 (class name); fields not needed here
class hknpSolverSchedulerTask {
public:
    virtual ~hknpSolverSchedulerTask();
    unsigned char pad08[0x28];
};
// The base of tasks.  src: modding community (Buffout 4 PDB)
class hkTask : public hkReferencedObject {
};
// The task that runs the constraint solver.  src: PC_PDB_2019 0x1418fe600 (class, field names and types)
class hknpSolverTask : public hkTask {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpSolverTask();

    unsigned int m_numThreadsToRun;                                          // +10
    unsigned int m_orgNumThreadsToRun;                                       // +14
    unsigned int* m_syncBuffer;                                              // +18
    int m_syncBufferSize;                                                    // +20
    unsigned char pad24[0xc];
    hknpGrid<hknpIdxRange> m_cellIdxToGlobalSolverId;                        // +30
    hknpDeactivationStepInfo* m_deactivationStepInfo;                        // +40
    hknpSpaceSplitterData* m_spaceSplitterData;                              // +48
    hknpCsAbstractJacGrid m_jacobianGrids[3];                                // +50
    hknpCsJacGridSchedulerInfo m_jacobianGridInfos[3];                       // +80
    hkSimpleSchedulerTaskBuilder* m_taskBuilder;                             // +98
    hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> m_graphId;    // +A0
    hkArray<hknpSolverSchedulerTask> m_subTasks;                             // +A8
    hknpSolverStepInfo* m_solverStepInfo;                                    // +B8
};

// Frees the buffers and the step state.  src: PC_PDB_2019 0x1418fe600
hknpSolverTask::~hknpSolverTask()
{
    hkDeallocateChunk(m_syncBuffer, m_syncBufferSize);
    delete m_solverStepInfo;
    hkDeallocateChunk(m_spaceSplitterData, m_orgNumThreadsToRun);
    delete m_deactivationStepInfo;
}
}   // namespace ns_hknpSolverTask_dtor
#pragma pop_macro("HK_FORCE_INLINE")
