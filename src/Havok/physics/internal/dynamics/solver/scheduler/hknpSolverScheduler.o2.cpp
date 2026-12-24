// Functions of Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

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
bool hasMoreElements_hknpSolverScheduler(const int* left, const int* right)
{
    return *left > *right;
}
}   // namespace ns_hasMoreElements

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
namespace ns_hkAlgorithm_quickSortRecursive_CellInfo_int_int_bool_CellInfo_CellInfo {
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_CellInfo_int_int_bool_CellInfo_CellInfo

// @f4 0x1419e1f90
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_ctor_int {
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
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_ctor_int
