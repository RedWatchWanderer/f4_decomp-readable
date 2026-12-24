// Functions of Havok/common/base/thread/task/hkTaskScheduler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e5900
namespace ns_hkTaskScheduler_getNextTask {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Pops the next available task; returns its id with its multiplicity in the high half, or 0xffff when none is ready.
// src: PC_PDB_2019 0x1418e5900
hkUint32 hkTaskScheduler::getNextTask()
{
    if (m_numAvailableTasks)
    {
        const hkTaskGraph::TaskId taskId = m_availableTasks[m_nextTask];
        m_nextTask = (m_nextTask + 1) % m_availableTasks.getSize();
        m_numAvailableTasks--;
        return (m_taskInfos[taskId.value()].m_multiplicity << 16) | taskId.value();
    }
    return 0xffff;
}
}   // namespace ns_hkTaskScheduler_getNextTask

// @f4 0x1418e5950
namespace ns_hkTaskScheduler_activateTask {
struct EntryTable {
    void** entries;
};

void hkTaskScheduler_activateTask(EntryTable* table, uint16_t index, void* value)
{
    uint64_t scaled = (uint64_t)index * 3;
    table->entries[scaled] = value;
}
}   // namespace ns_hkTaskScheduler_activateTask

// @f4 0x1418e5ae0
namespace ns_hkTaskScheduler_calculateTaskDepths {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    hkHandle() {}
    explicit hkHandle(int i) : m_value(TYPE(i)) {}

    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    void calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths);
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Resets every task's depth to unknown, then computes the depths down from each root task (one with no parents).
// src: PC_PDB_2019 0x1418e5ae0
void hkTaskScheduler::calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths)
{
    for (int i = 0; i < m_taskInfos.getSize(); i++)
    {
        TaskDepth& taskDepth = taskDepths[i];
        taskDepth.m_taskId = hkTaskGraph::TaskId(i);
        taskDepth.m_depth = -1;
    }
    for (int i = 0; i < m_taskInfos.getSize(); i++)
    {
        if (m_taskInfos[i].m_numUnfinishedParents == 0)
            calculateTaskDepthsRec(taskDepths[i], taskDepths);
    }
}
}   // namespace ns_hkTaskScheduler_calculateTaskDepths

// @f4 0x1418e5b80
namespace ns_hkTaskScheduler_calculateTaskDepthsRec {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Depth of a task = length of the longest chain of children below it (memoized; -1 = not computed yet).
// src: PC_PDB_2019 0x1418e5b80
int hkTaskScheduler::calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths)
{
    if (node.m_depth != -1)
        return node.m_depth;
    const TaskInfo& taskInfo = m_taskInfos[node.m_taskId.value()];
    const hkUint32 numChildren = taskInfo.m_numChildren;
    const int firstChild = taskInfo.m_firstChildIndex;
    node.m_depth = 0;
    for (int i = 0; i < int(numChildren); i++)
    {
        TaskDepth& child = taskDepths[m_children[firstChild + i].value()];
        calculateTaskDepthsRec(child, taskDepths);
        if (node.m_depth < child.m_depth + 1)
            node.m_depth = child.m_depth + 1;
    }
    return node.m_depth;
}
}   // namespace ns_hkTaskScheduler_calculateTaskDepthsRec

// @f4 0x1418e5c40
namespace ns_hkTaskScheduler_setDepthFirstExecOrderRec {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

class hkTask;

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;
};

class hkTaskScheduler
{
public:
    struct TaskInfo
    {
        hkTask* m_task;
        int m_firstChildIndex;
        hkUint16 m_numUnfinishedParents;
        hkUint16 m_numChildren;
        hkUint8 m_multiplicity;
    };

    struct TaskDepth
    {
        hkTaskGraph::TaskId m_taskId;
        int m_depth;
    };

    hkUint32 getNextTask();

protected:
    int calculateTaskDepthsRec(TaskDepth& node, hkArrayBase<TaskDepth>& taskDepths);
    void setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                   hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable);

public:

    hkArray<TaskInfo, hkContainerHeapAllocator> m_taskInfos;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_children;
    hkArray<hkTaskGraph::TaskId, hkContainerHeapAllocator> m_availableTasks;
    int m_nextTask;
    int m_numAvailableTasks;
    hkUint32 m_numUnfinishedTasks;
};

// Numbers the tasks depth-first, descending only into children exactly one level below.
// src: PC_PDB_2019 0x1418e5c40
void hkTaskScheduler::setDepthFirstExecOrderRec(hkTaskGraph::TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId,
                                                hkArrayBase<TaskDepth>& taskDepths, hkArrayBase<int>& remapTable)
{
    const hkUint16 id = taskId.value();
    if (remapTable[id] == -1)
    {
        remapTable[id] = newId;
        newId++;
        const TaskInfo& taskInfo = m_taskInfos[id];
        const int firstChild = taskInfo.m_firstChildIndex;
        const TaskDepth& taskDepth = taskDepths[taskIdToDepthId[id]];
        const hkUint32 numChildren = taskInfo.m_numChildren;
        for (int i = 0; i < int(numChildren); i++)
        {
            const hkTaskGraph::TaskId childId = m_children[firstChild + i];
            if (taskDepths[taskIdToDepthId[childId.value()]].m_depth == taskDepth.m_depth - 1)
                setDepthFirstExecOrderRec(childId, newId, taskIdToDepthId, taskDepths, remapTable);
        }
    }
}
}   // namespace ns_hkTaskScheduler_setDepthFirstExecOrderRec
