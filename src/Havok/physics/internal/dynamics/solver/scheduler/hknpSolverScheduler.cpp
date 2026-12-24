// Functions of Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x1419e0750
namespace ns_hknpSolverSchedulerTask_process {
typedef __int64 (*Callback)(int);
extern __int64 imp_TlsGetValue;
extern unsigned char str_Et[];
extern unsigned char str_TtPhysics[];
extern unsigned char str_TtSolve[];
extern int hkMonitorStream_m_instance;
extern int hkThreadNumber;
void hknpSolverScheduler_executeTask(__int64, __int64, int, int, int, __int64);

__int64 hknpSolverSchedulerTask_process(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr7;
    __int64 ptr8;
    __int64 value = ((Callback)imp_TlsGetValue)((int)(unsigned int)hkThreadNumber);
    unsigned int value2 = hkMonitorStream_m_instance;
    __int64 value3 = value;
    __int64 ptr = ((Callback)imp_TlsGetValue)((int)value2);
    __int64 ptr2 = ptr;
    if ((int)(unsigned int)value3 > 0) {
        ptr3 = *(__int64*)((char*)ptr + 8);
        if ((unsigned __int64)ptr3 < (unsigned __int64)*(__int64*)((char*)ptr + 0x18)) {
            *(__int64*)ptr3 = (__int64)str_TtPhysics;
            *(int*)((char*)ptr3 + 8) = (unsigned int)__rdtsc();
            *(__int64*)((char*)ptr2 + 8) = ptr3 + 16;
        }
        ptr4 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr4 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr4 = (__int64)str_TtSolve;
            *(int*)((char*)ptr4 + 8) = (unsigned int)__rdtsc();
            *(__int64*)((char*)ptr2 + 8) = ptr4 + 16;
        }
    }
    __int64 ptr5 = *(__int64*)((char*)obj + 0x10);
    hknpSolverScheduler_executeTask((__int64)(int)value3 * 992 + (*(__int64*)((char*)ptr5 + 0x10) + 16), ptr5, (unsigned int)*(unsigned char*)((char*)obj + 0x20), (unsigned int)*(unsigned char*)((char*)obj + 0x21), (int)value3, obj + 24);
    __int64 ptr6 = *(__int64*)((char*)obj + 0x10);
    unsigned int value4 = *(unsigned char*)((char*)obj + 0x21);
    __int64 result = (unsigned int)*(int*)((char*)*(__int64*)((char*)ptr6 + 0x28) + 0xbc) - 1;
    if (value4 == (unsigned int)result) {
        *(unsigned char*)((char*)obj + 0x20) += (unsigned char)1;
        *(unsigned char*)((char*)obj + 0x21) = 0;
    } else {
        *(unsigned char*)((char*)obj + 0x21) = (unsigned char)((unsigned char)value4 + 1);
    }
    if ((int)(unsigned int)value3 > 0) {
        ptr7 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr7 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr7 = (__int64)str_Et;
            *(int*)((char*)ptr7 + 8) = (unsigned int)__rdtsc();
            result = ptr7 + 16;
            *(__int64*)((char*)ptr2 + 8) = result;
        }
        ptr8 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr8 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr8 = (__int64)str_Et;
            *(int*)((char*)ptr8 + 8) = (unsigned int)__rdtsc();
            result = ptr8 + 16;
            *(__int64*)((char*)ptr2 + 8) = result;
        }
    }
    return result;
}
}   // namespace ns_hknpSolverSchedulerTask_process

// @f4 0x1419e08a0
namespace ns_hknpSolverSchedulerTask_getName {
// src: PC_PDB_2019 0x1419e08a0
// virtual void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
// (Havok/Physics/Internal/Dynamics/Solver/Scheduler/hknpSolverScheduler.cpp): names the task for a dependency graph
// dump as "<code>(<a>,<b>)" from its task data, and gives the graph node's shape attributes.

// src: Havok (hkStringBuf)
class hkStringBuf
{
public:
    hkStringBuf& operator=(const char* s);
    void printf(const char* fmt, ...);
};

// src: Havok (hkTask, reduced)
class hkTask
{
public:
    virtual ~hkTask();

    char m_unk08[0x10 - 0x08];
};

struct hknpSolverStepInfo;

// src: PC_PDB_2019 (hknpSolverSchedulerTaskData; field names reasoned from their use in the task name)
struct hknpSolverSchedulerTaskData
{
    unsigned char m_stage;          // 00
    unsigned char m_stageType;      // 01
    unsigned char m_unk02;          // 02
    unsigned char m_firstIndex;     // 03
    unsigned char m_secondIndex;    // 04
};

// src: PC_PDB_2019 (hknpSolverSchedulerTask)
struct hknpSolverSchedulerTask : public hkTask
{
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;

    hknpSolverStepInfo* m_solverStepInfo;       // 10
    hknpSolverSchedulerTaskData m_data;         // 18
};

void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    const char* attributes = "shape=box";
    const char* name;
    switch (m_data.m_stage) {
    case 0:
        switch (m_data.m_stageType) {
        case 0:
            name = "JC";
            attributes = "shape=diamond,style=rounded";
            break;
        case 1:
            name = "MC";
            attributes = "shape=ellipse";
            break;
        case 2:
            name = "FC";
            attributes = "shape=ellipse";
            break;
        default:
            name = "?C";
            break;
        }
        break;
    case 1:
        name = "IN";
        break;
    case 2:
        name = "GC";
        break;
    case 3:
        name = "AB";
        break;
    default:
        name = "??";
        break;
    }
    nameOut.printf("%s(%d,%d)", name, m_data.m_firstIndex, m_data.m_secondIndex);
    if (nodeAttributesOut)
        *nodeAttributesOut = attributes;
}
}   // namespace ns_hknpSolverSchedulerTask_getName

// @f4 0x1419e1720
namespace ns_hknpSolverScheduler_addNonSolverTasks {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkTaskGraph;
class hknpSolverStepInfo;

class hkTask : public hkReferencedObject {
public:
    virtual void process() = 0;
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;
    virtual void* getSpuElf();
};

struct hknpSolverSchedulerTaskData {
    enum ProcessType { SOLVE, SUB_INTEGRATE, GARBAGE_COLLECT_INACTIVE_CACHES, ADD_ACTIVE_BODY_PAIRS };

    hknpSolverSchedulerTaskData() {}
    explicit hknpSolverSchedulerTaskData(ProcessType type)
        : m_processType(type), m_gridType(0), m_linkIndex(0), m_cellIndex(0xff), m_otherCellIndex(0xff),
          m_subIntegrateFlags(0) {}

    hkEnum<ProcessType, hkUint8> m_processType;
    hkUint8 m_gridType;
    hkUint8 m_linkIndex;
    hkUint8 m_cellIndex;
    hkUint8 m_otherCellIndex;
    hkUint8 m_subIntegrateFlags;
};

__declspec(align(16)) struct hknpSolverSchedulerTask : hkTask {
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverSchedulerTaskData::ProcessType type, hknpSolverStepInfo* stepInfo)
        : m_stepInfo(stepInfo), m_iteration(0), m_subStep(0)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(&m_data)) hknpSolverSchedulerTaskData(type);
    }

    virtual void process();
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;

    hknpSolverStepInfo* m_stepInfo;
    hknpSolverSchedulerTaskData m_data;
    hkUint16 m_taskDataPadding;
    hkUint8 m_iteration;
    hkUint8 m_subStep;
};

class hknpSolverScheduler {
public:
    static void addNonSolverTasks(hkTaskGraph* graph, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                  const hknpSolverSchedulerTaskData::ProcessType* types, hknpSolverStepInfo* stepInfo);
};

// src: PC_PDB_2019 0x1419e1720
void hknpSolverScheduler::addNonSolverTasks(hkTaskGraph*, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                           const hknpSolverSchedulerTaskData::ProcessType* types,
                                           hknpSolverStepInfo* stepInfo)
{
    for (int i = 0; i < numTypes; ++i) {
        const hknpSolverSchedulerTaskData::ProcessType type = types[i];
        new (&tasks._expandOne(hkContainerHeapAllocator_s_alloc)) hknpSolverSchedulerTask(type, stepInfo);
    }
}
}   // namespace ns_hknpSolverScheduler_addNonSolverTasks

// @f4 0x1419e1820
namespace ns_hknpSolverScheduler_executeTask {
// src: PC_PDB_2019 0x1419e1820
class hknpSolverData;
class hknpDeactivationStepInfo;
template <typename T> class hknpGrid {};
struct hknpIdxRange {};

class hknpSimulationThreadContext {
public:
    unsigned char m_f00[0x250];
    hknpDeactivationStepInfo* m_f250;
    hknpGrid<hknpIdxRange>* m_f258;
};

class hknpSolverStepInfo {
public:
    unsigned char m_f00[0x18];
    const hknpSolverData* m_f18;
    unsigned char m_f20[8];
    struct {
        unsigned char m_f00[0xbc];
        int m_f0bc;
    }* m_f28;
};

struct hknpSolverSchedulerTaskData {
    unsigned char m_type;
    unsigned char m_f01;
    unsigned char m_f02;
    unsigned char m_f03;
    unsigned char m_f04;
    unsigned char m_flags;
};

void hknpAddActiveBodyPairsProcess(const hknpSolverData* a, hknpDeactivationStepInfo* b, hknpGrid<hknpIdxRange>* c);
void hknpGarbageCollectInactiveCachesProcess(const hknpSimulationThreadContext& a, unsigned char b);
void hknpSubIntegrateProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, hknpSolverStepInfo* f);
void hknpStepConstraintJacobianProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g, unsigned char h, hknpSolverStepInfo* i);

class hknpSolverScheduler {
public:
    static bool executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData);
};

bool hknpSolverScheduler::executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData) {
    bool isFirst = (a == 0 && b == 0);
    bool isLast = (b == stepInfo->m_f28->m_f0bc - 1);
    unsigned char f4 = taskData.m_f04;
    unsigned char f3 = taskData.m_f03;
    switch (taskData.m_type) {
    case 0:
        hknpStepConstraintJacobianProcess(threadCtx, a, b, c, taskData.m_f01, taskData.m_f02, f3, f4, stepInfo);
        break;
    case 1:
        if (isLast) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f3, stepInfo);
        }
        break;
    case 2:
        if (isFirst) {
            hknpGarbageCollectInactiveCachesProcess(threadCtx, f3);
        }
        break;
    case 3:
        if (isFirst) {
            hknpAddActiveBodyPairsProcess(stepInfo->m_f18, threadCtx.m_f250, threadCtx.m_f258);
        }
        break;
    }
    if (isLast) {
        if (taskData.m_flags & 1) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f3, stepInfo);
        }
        if (taskData.m_flags & 2) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f4, stepInfo);
        }
    }
    return false;
}
}   // namespace ns_hknpSolverScheduler_executeTask

// @f4 0x1419e19b0
namespace ns_hasMoreElements {
bool hasMoreElements(const int* left, const int* right)
{
    return *left > *right;
}
}   // namespace ns_hasMoreElements

// @f4 0x1419e19c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_createTask {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverStepInfo;

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTask.h (class, the constructor, virtual functions)
class hkTask : public hkReferencedObject
{
public:
    hkTask() {}

    virtual void process() = 0;
    virtual void* getSpuElf();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Task/hkTaskGraph.h (nested handle discriminant and Dependency)
struct hkTaskGraph
{
    struct TaskIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, TaskIdDiscriminant> TaskId;

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h (class, members)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PDB 1.10.155 (class, the enumeration and its enumerators, members, the constructors)
struct hknpSolverSchedulerTaskData
{
    enum ProcessType
    {
        PROCESS_STEP_JACOBIAN_CONSTRAINT = 0,
        PROCESS_STEP_SUBINTEGRATE = 1,
        PROCESS_GC_INACTIVE_CACHES = 2,
        PROCESS_ADD_ACTIVE_BODY_PAIRS = 3
    };

    hknpSolverSchedulerTaskData();
    hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);

    hkEnum<ProcessType, unsigned char> m_processType;
    unsigned char m_grid;
    unsigned char m_gridEntryIndex;
    unsigned char m_cellA;
    unsigned char m_cellB;
    unsigned char m_launchAB;
    unsigned short m_pad;
};

// src: PDB 1.10.155 0x1419e2280
inline hknpSolverSchedulerTaskData::hknpSolverSchedulerTaskData() {}

// src: PDB 1.10.155 0x1419e2250
inline hknpSolverSchedulerTaskData::hknpSolverSchedulerTaskData(ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
    : m_processType(processType), m_grid(grid), m_gridEntryIndex(gridEntryIndex), m_cellA(cellA), m_cellB(cellB), m_launchAB(0)
{
}

// src: PDB 1.10.155 (class, base, members, the constructors, virtual functions)
struct hknpSolverSchedulerTask : public hkTask
{
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB);

    virtual void process();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut = 0) const;

    hknpSolverStepInfo* m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
    unsigned char unknown022[0xe];
};

// src: PDB 1.10.155 0x1419e21e0
inline hknpSolverSchedulerTask::hknpSolverSchedulerTask(hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char grid, unsigned char gridEntryIndex, unsigned char cellA, unsigned char cellB)
    : m_solverStepInfo(solverStepInfo), m_subStep(0), m_microStep(0)
{
    new (&m_data) hknpSolverSchedulerTaskData(processType, grid, gridEntryIndex, cellA, cellB);
}

// src: PDB 1.10.155 0x1419e19c0
void createTask(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>& lastTaskInCell, hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>& tasks, hkLocalArray<hkTaskGraph::Dependency>& dependencies, hknpSolverStepInfo* solverStepInfo, hknpSolverSchedulerTaskData::ProcessType processType, unsigned char gridIndex, unsigned char linkIndex, unsigned char cellA, unsigned char cellB)
{
    hkTaskGraph::TaskId taskId(tasks.getSize());
    hkTask* task = ::new (&tasks.expandOne()) hknpSolverSchedulerTask(solverStepInfo, processType, gridIndex, linkIndex, cellA, cellB);

    if (lastTaskInCell[cellA].isValid())
    {
        hkTaskGraph::Dependency& dependency = dependencies.expandOne();
        dependency.m_parentId = lastTaskInCell[cellA];
        dependency.m_childId = taskId;
    }
    lastTaskInCell[cellA] = taskId;

    if (cellA != cellB)
    {
        if (lastTaskInCell[cellB].isValid())
        {
            hkTaskGraph::Dependency& dependency = dependencies.expandOne();
            dependency.m_parentId = lastTaskInCell[cellB];
            dependency.m_childId = taskId;
        }
    }
    lastTaskInCell[cellB] = taskId;
}
}   // namespace ns_createTask
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419e1bf0
namespace ns_hkAllocateStack_hkTaskGraph_Dependency {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e1bf0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkTaskGraph_Dependency(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkTaskGraph_Dependency

// @f4 0x1419e1c40
namespace ns_hkDeallocateStack_hkTaskGraph_Dependency {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e1c40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkTaskGraph_Dependency(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkTaskGraph_Dependency

// @f4 0x1419e1cb0
namespace ns_hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler {
struct CmpLess
{
    void* m_pContext;
};

void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(void* pArr, int iLow, int iHigh, CmpLess cmpLess);

void hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(void* pArr, int iSize, CmpLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler

// @f4 0x1419e1cf0
namespace ns_hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler {
namespace
{
// Orders jacobian grid cells by their priority byte.  src: PDB name; layout from the code (8-byte entries, priority at +4)
struct JacGridPrioritySorter
{
    struct Cell
    {
        uint32_t uiData;
        uint8_t ucPriority;
        uint8_t pad05[3];
    };

    bool operator()(unsigned char a, unsigned char b) const { return m_cells[a].ucPriority < m_cells[b].ucPriority; }

    const Cell* m_cells;
};
}

// hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter> (Havok's hkSort.inl).
// src: PC_PDB_2019 0x1419e1cf0
void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i, j;
    unsigned char zal;
begin:
    i = h;
    j = d;
    zal = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], zal)) j++;
        while (cmpLess(zal, pArr[i])) i--;
        if (i >= j)
        {
            if (i != j)
            {
                unsigned char t = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverScheduler

// @f4 0x1419e1dd0
namespace ns_hkAlgorithm_quickSortRecursive_CellInfo {
// src: PDB 1.10.155
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Elem { uint64_t raw; };

void quickSortRecursive(
    Elem* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Elem&, const Elem&))
{
    int i, j;
    __declspec(align(16)) Elem str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Elem zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_CellInfo

// @f4 0x1419e1f90
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_ctor_hknpSolverScheduler {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n);
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419e1f90
template <>
hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int n)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	unsigned char* p = 0;
	if (n)
		p = hkContainerHeapAllocator::get()._bufAlloc<unsigned char>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_ctor_hknpSolverScheduler

// @f4 0x1419e2140
namespace ns_hknpSolveTaskContext_ctor {
extern unsigned long hkThreadNumber, hkMonitorStream_m_instance;
class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};
struct hknpSolveTaskContext
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext();
};
// src: PC_PDB_2019 0x1419e2140
hknpSolveTaskContext::hknpSolveTaskContext() : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(TlsGetValue(hkThreadNumber)))), m_monitorStream(*static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtSolve");
    }
}
}   // namespace ns_hknpSolveTaskContext_ctor

// @f4 0x1419e2290
namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2290)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_dtor

// @f4 0x1419e2300
namespace ns_hkInplaceArray_CellInfo_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2300)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkInplaceArray_CellInfo_32_hkContainerHeapAllocator_dtor

// @f4 0x1419e2540
namespace ns_hknpSolverSchedulerTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpSolverSchedulerTask_scalar_deleting_dtor

// @f4 0x1419e25a0
namespace ns_hkArrayBase_CellInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_CellInfo_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_CellInfo_clearAndDeallocate

// @f4 0x1419e2600
namespace ns_hkArrayBase_hknpSolverSchedulerTask_expandOne {
struct TaskEntry
{
    void* vtable;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray
{
    TaskEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern uint8_t hknpSolverSchedulerTask_vftable;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

TaskEntry* hkArrayBase_hknpSolverSchedulerTask_expandOne(TaskEntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x30);

    TaskEntry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->vtable = &hknpSolverSchedulerTask_vftable;
        slot->flags = 0xffff0001;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hknpSolverSchedulerTask_expandOne

// @f4 0x1419e2670
namespace ns_hkArrayBase_CellInfo_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_CellInfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_CellInfo_reserve

// @f4 0x1419e26f0
namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1419e26f0

extern char hkContainerHeapAllocator_s_alloc[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class CellInfo {
public:
    char m_pad[8];
};

class CellInfoArray {
public:
    CellInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_CellInfo_hkContainerHeapAllocator_clearAndDeallocate(CellInfoArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(CellInfo)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419e2750
namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_expandOne {
struct TaskEntry
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray
{
    TaskEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern uint8_t hknpSolverSchedulerTask_vftable;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

TaskEntry* hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_expandOne(TaskEntryArray* array)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    TaskEntry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk08 = 0xffff0001;
        slot->vtable = &hknpSolverSchedulerTask_vftable;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_expandOne

// @f4 0x1419e2840
namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_CellInfo_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_reserve
