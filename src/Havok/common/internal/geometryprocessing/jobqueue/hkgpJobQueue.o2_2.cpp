// Functions of Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1419edfb0
namespace ns_hkgpJobQueue_ctor {
struct HashSlot;
struct HashTable;

void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);
extern void* hkContainerHeapAllocator_s_alloc;
extern char string_2;

struct HardwareInfo
{
    char pad00[0x10];
    int numThreads;
};

extern HardwareInfo* hkSingleton_hkHardwareInfo_s_instance;

struct BlockAllocator
{
    virtual void unk00();
    virtual void* unk08(int numBytes);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

struct MemoryRouter
{
    char m_pad00[0x58];
    BlockAllocator* m_heap;
};

inline void* heapAlloc(int numBytes)
{
    return static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->m_heap->unk08(numBytes);
}

struct Result
{
    int m_value;
};

// src: PC_PDB_2019 hkThread
class hkThread;

void hkThread_startThread(hkThread* thread, Result* result, void* (*func)(void*), void* parameter, const char* name,
                   int stackSize);

// src: PC_PDB_2019 0x14174e170
class hkCriticalSection
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x14175b4f0

    hkCriticalSection(int spinCount) throw();  // src: PC_PDB_2019 0x14174e170

    char m_section[0x28];
};

// src: PC_PDB_2019 0x1418e7290
class hkSemaphore
{
public:
    hkSemaphore(int initialCount, int maxCount, int priority) throw();  // src: PC_PDB_2019 0x1418e7290

    void* m_semaphore;
};

// src: PC_PDB_2019 0x14174e1a0
class hkThread
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x1419eec90

    hkThread() throw();  // src: PC_PDB_2019 0x14174e1a0

    void* m_thread;
    unsigned __int64 m_threadId;
};

template <class T>
struct Object
{
    Object() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000)) {}
    Object(T* data, int capacityAndFlags) : m_data(data), m_size(0), m_capacityAndFlags(capacityAndFlags) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int size, const T& fill)
    {
        const int capacity = getCapacity();
        if (capacity < size)
        {
            const int doubled = capacity * 2;
            Result result;
            hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(&result), &hkContainerHeapAllocator_s_alloc,
                          reinterpret_cast<HashTable*>(this), size < doubled ? doubled : size, sizeof(T));
        }
        const int count = size - m_size;
        T* destination = m_data + m_size;
        for (int i = 0; i < count; ++i)
        {
            destination[i] = fill;
        }
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, int N>
struct InplaceArray : Object<T>
{
    InplaceArray() : Object<T>(m_storage, static_cast<int>(0x80000000) | N) {}

    T m_storage[N];
};

// src: PC_PDB_2019 hkgpJobQueue
struct hkgpJobQueue
{
    hkgpJobQueue(int numThreads);

private:
    static void* threadStart(void* parameter);  // src: PC_PDB_2019 0x1419ee980

    InplaceArray<hkThread*, 8> m_threads;
    hkCriticalSection* m_jobsLock;
    hkSemaphore* m_newJobEvent;
    hkSemaphore* m_endJobEvent;
    hkSemaphore* m_endThreadEvent;
    Object<void*> m_jobs;
    Object<void*> m_jobsToDelete;
    Object<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419edfb0
hkgpJobQueue::hkgpJobQueue(int numThreads)
{
    if (numThreads <= 0)
    {
        numThreads = hkSingleton_hkHardwareInfo_s_instance->numThreads;
    }
    m_numPendings = 0;
    m_jobsLock = new hkCriticalSection(0);
    m_newJobEvent = new (heapAlloc(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endJobEvent = new (heapAlloc(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endThreadEvent = new (heapAlloc(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_threads.setSize(numThreads, 0);
    if (numThreads > 1)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            m_threads.m_data[i] = new hkThread();
            Result result;
            hkThread_startThread(m_threads.m_data[i], &result, threadStart, this, &string_2, 0);
        }
    }
}
}   // namespace ns_hkgpJobQueue_ctor
