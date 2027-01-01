#include "f4_common.h"
#include <intrin.h>

class hkTask
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct TaskInfo
{
    TaskInfo() throw() : m_task(0) {}

    hkTask* m_task;
    uint32_t m_multiplicity;
    uint32_t pad;
};

inline void* operator new(size_t, void* p) throw() { return p; }

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);
extern char hkContainerHeapAllocator_s_alloc;

struct hkTaskGraph
{
    TaskInfo* m_tasks_m_data;      // 0x00
    uint32_t m_tasks_m_size;
    uint32_t m_tasks_m_capacityAndFlags;  // 0x0c

    uint16_t* hkTaskGraph_addTaskAndDontIncrementReference(uint16_t* outSize, hkTask* ptr, uint32_t value);
};

uint16_t* hkTaskGraph::hkTaskGraph_addTaskAndDontIncrementReference(uint16_t* outSize, hkTask* task, uint32_t multiplicity)
{
    int* sizePtr = (int*)&m_tasks_m_size;
    *outSize = (uint16_t)*sizePtr;
    if (*sizePtr == (int)(m_tasks_m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    new (&m_tasks_m_data[*sizePtr]) TaskInfo();
    TaskInfo* taskInfo = &m_tasks_m_data[*sizePtr];
    ++*sizePtr;
    hkTask* old = taskInfo->m_task;
    if (old && old != task)
        old->Release();
    taskInfo->m_task = task;
    taskInfo->m_multiplicity = multiplicity;
    return outSize;
}
