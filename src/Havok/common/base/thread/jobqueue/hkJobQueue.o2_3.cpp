// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2130
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_releaseMemory {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct JobQueueEntry
{
    uint8_t unknown000[0x10];
};

struct Queue
{
    JobQueueEntry* entries;
    uint32_t count;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* memory, uint32_t bytes);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void hkQueue_hkJobQueue_JobQueueEntry_releaseMemory(Queue* queue)
{
    uint32_t count = queue->count;
    if (count != 0)
    {
        JobQueueEntry* entries = queue->entries;
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        uint32_t bytes = count << 8;
        Allocator* allocator = data->allocator;
        allocator->unknown010(entries, bytes);
    }
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_releaseMemory

// @f4 0x1418f2170
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_setCapacity {
class hkJobQueue
{
public:
    struct __declspec(align(16)) JobQueueEntry
    {
        unsigned char m_jobData[256];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int capacity);

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

// Copies bytes; the byte count is a 32-bit parameter.
extern "C" void hkString_memCpy(void* destination, const void* source, int numBytes);

// src: PC_PDB_2019 0x1418f2170
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::setCapacity(int capacity)
{
    if (m_capacity >= capacity)
        return;

    const int doubledCapacity = m_capacity * 2;
    capacity = doubledCapacity >= capacity ? doubledCapacity : capacity;

    const int entryBytes = sizeof(hkJobQueue::JobQueueEntry);
    hkJobQueue::JobQueueEntry* data = static_cast<hkJobQueue::JobQueueEntry*>(
        hkMemoryRouter::getInstance().heap().blockAlloc(capacity * entryBytes));
    if (data && m_data)
    {
        if (m_size)
        {
            const int tail = m_tail;
            const int head = m_head;
            if (tail <= head)
            {
                const int firstRun = m_capacity - head;
                hkString_memCpy(data, m_data + head, firstRun * entryBytes);
                hkString_memCpy(data + firstRun, m_data, tail * entryBytes);
            }
            else
            {
                hkString_memCpy(data, m_data + head, m_size * entryBytes);
            }
        }
        m_head = 0;
        m_tail = m_size;
    }
    const int oldCapacity = m_capacity;
    if (oldCapacity)
    {
        hkJobQueue::JobQueueEntry* oldData = m_data;
        hkMemoryRouter::getInstance().heap().blockFree(oldData, oldCapacity * entryBytes);
    }
    m_data = data;
    m_capacity = capacity;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_setCapacity
