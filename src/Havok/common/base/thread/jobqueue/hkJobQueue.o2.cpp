// Functions of Havok/common/base/thread/jobqueue/hkJobQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1418eef20
namespace ns_hkJobQueueHwSetup_ctor {
struct hkHardwareInfo
{
    char pad00[0x10];
    int m_numThreads;   // 0x10
};

extern hkHardwareInfo* hkSingleton_hkHardwareInfo_s_instance;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool e) { m_bool = (char)e; return *this; }
    char m_bool;
};

template <class T>
struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkJobQueueHwSetup
{
    enum CellRules { THREAD_TO_PPU = 1 };
    enum SpuSchedulePolicy { SCHEDULE_NORMAL = 0 };

    hkJobQueueHwSetup() throw();

    CellRules m_cellRules;                         // 0x00
    hkBool m_noSpu;                                  // 0x04
    SpuSchedulePolicy m_spuSchedulePolicy;         // 0x08
    int m_numCpuThreads;                           // 0x0c
    hkArray<hkArray<int> > m_threadIdsSharingCaches;   // 0x10
};

// src: PC_PDB_2019 0x1418eef20
hkJobQueueHwSetup::hkJobQueueHwSetup() throw()
{
    m_cellRules = THREAD_TO_PPU;
    m_numCpuThreads = hkSingleton_hkHardwareInfo_s_instance->m_numThreads;
    m_spuSchedulePolicy = SCHEDULE_NORMAL;
    m_noSpu = true;
}
}   // namespace ns_hkJobQueueHwSetup_ctor

// @f4 0x1418f12d0
namespace ns_hkJobQueue_DynamicData_scalar_deleting_dtor {
struct Handle;

struct Object;

struct Node {
    uint8_t unk00[0x18];
};

struct Manager {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(Object* object, uint32_t size);
};

struct Object {
    uint8_t unk00[0x38];
    Node nodes[20];
};

struct ThreadState {
    uint8_t unk00[0x58];
    Manager* manager;
};

extern DWORD hkMemoryRouter_s_memoryRouter;
void hkQueue_hkJobQueue_JobQueueEntry_dtor(Handle*);

Object* hkJobQueue_DynamicData_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    Node* node = object->nodes + 20;
    for (int i = 19; i >= 0; --i)
        hkQueue_hkJobQueue_JobQueueEntry_dtor(reinterpret_cast<Handle*>(--node));

    if ((flags & 1) && object) {
        ThreadState* state = (ThreadState*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
        state->manager->unk10(object, 0x220);
    }

    return object;
}
}   // namespace ns_hkJobQueue_DynamicData_scalar_deleting_dtor

// @f4 0x1418f1360
namespace ns_hkSemaphore_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkSemaphore {
public:
    void* m_semaphore;

    ~hkSemaphore();

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router->m_heap->blockFree(p, sizeof(hkSemaphore));
        }
    }
};

// src: PC_PDB_2019 0x1418f1360
void* hkSemaphore_scalar_deleting_dtor(hkSemaphore* self, unsigned int flags) {
    self->~hkSemaphore();
    if (flags & 1) {
        hkSemaphore::operator delete(self);
    }
    return self;
}
}   // namespace ns_hkSemaphore_scalar_deleting_dtor

// @f4 0x1418f13b0
namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_clearAndDeallocate {
// src: PC_PDB_2019 0x1418f13b0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_clearAndDeallocate

// @f4 0x1418f1400
namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_expandOne {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkJobQueue { public: struct CustomJobTypeSetup { int a, b, c; }; };

// src: PC_PDB_2019 0x1418f1400
template <>
hkJobQueue::CustomJobTypeSetup& hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_expandOne(hkMemoryAllocator& alloc) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkJobQueue::CustomJobTypeSetup));
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkJobQueue_CustomJobTypeSetup_expandOne

// @f4 0x1418f1460
namespace ns_hkArray_clearAndDeallocate_hkJobQueue {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f1460)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkJobQueue

// @f4 0x1418f14c0
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_copy {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }

    template<typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x1418f14c0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (this->getCapacity() < a.getSize())
        {
            if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
                Allocator::get(this).template _bufFree<T>(this->m_data, this->getCapacity());
            int n = a.getSize();
            this->m_data = Allocator::get(this).template _bufAlloc<T>(n);
            this->m_capacityAndFlags = n;
        }
        this->m_size = a.getSize();
        hkArrayBase<T>::copy(this->m_data, a.m_data, this->m_size);
        return *this;
    }
};

template void hkArrayBase<hkArray<int, hkContainerHeapAllocator> >::copy(hkArray<int, hkContainerHeapAllocator>* dst, const hkArray<int, hkContainerHeapAllocator>* src, int n);
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_copy

// @f4 0x1418f1840
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dequeue {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void dequeue(T& data);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1840
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::dequeue(hkJobQueue::JobQueueEntry& data)
{
    data = m_data[m_head];
    m_head++;
    if (m_head == m_capacity)
    {
        m_head = 0;
    }
    m_elementsInUse--;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_dequeue

// @f4 0x1418f1900
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueue {
struct hkJob
{
    uint64_t m_unk00;
    uint64_t m_unk08;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int n);
    void enqueue(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1900
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueue(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    if (m_tail == m_capacity)
    {
        m_tail = 0;
    }

    m_data[m_tail] = element;
    ++m_tail;
    ++m_elementsInUse;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueue

// @f4 0x1418f19e0
namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void enqueueInFront(const T& element);
    void setCapacity(int capacity);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f19e0
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueueInFront(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    if (m_head == 0)
    {
        m_head = m_capacity;
    }
    m_head--;
    m_data[m_head] = element;
    m_elementsInUse++;
}
}   // namespace ns_hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront

// @f4 0x1418f1ab0
namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_expandOne {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12
{
    float v[3];
};

struct Array
{
    Elem12* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

Elem12* hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_expandOne(Array* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Elem12));
    return &array->m_data[array->m_size++];
}
}   // namespace ns_hkArray_hkJobQueue_CustomJobTypeSetup_hkContainerHeapAllocator_expandOne

// @f4 0x1418f1f00
namespace ns_hkJobQueue_findNextJob {
extern uint32_t hkThreadNumber_2;

struct JobQueue;

struct JobQueueEntry
{
    uint8_t unk00;
    uint8_t unk01;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

struct JobQueueStorage
{
    uint8_t* unk00;
};

struct QueueSlot
{
    JobQueueStorage unk00;
    int32_t unk08;
    int32_t unk0c;
    uint32_t unk10;
    int32_t pendingCount;
};

struct DynamicData
{
    uint16_t unk00[0x1c];
    QueueSlot unk38[0x16];
};

struct QueueOrder
{
    int8_t unk00[0x16];
};

typedef int (*PopJobFunc)(JobQueue* queue, DynamicData* data,
                                    JobQueueEntry* job, void* jobOut);

struct JobQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    PopJobFunc unk30;
    uint64_t unk38;
    int32_t unk40;
    int32_t unk44;
    int32_t unk48;
    int32_t unk4c;
    int32_t unk50;
    int32_t unk54;
    int32_t unk58;
    int32_t unk5c;
    int32_t unk60;
    int32_t unk64;
    int32_t unk68;
    int32_t unk6c;
    int32_t unk70;
    int32_t unk74;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    int32_t unkc8;
    QueueOrder unkcc[5];
    int8_t unk13a[12];
};

void hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(JobQueueStorage* queue, const JobQueueEntry& job);
void hkJobQueue_checkQueueAndReleaseOneWaitingThread(JobQueue* queue, int32_t queueIndex, DynamicData* data);

// src: PC_PDB_2019 0x1418f1f00
int hkJobQueue_findNextJob(JobQueue* queue, void* jobOut, DynamicData* data)
{
    int32_t tlsThread = (int32_t)(uintptr_t)TlsGetValue(hkThreadNumber_2);
    int32_t threadIndex;
    if (tlsThread == 0)
        threadIndex = queue->unk70;
    else
    {
        int32_t tlsIndex = (int32_t)(uintptr_t)TlsGetValue(hkThreadNumber_2);
        threadIndex = queue->unk13a[tlsIndex];
    }

    const QueueOrder* orders = queue->unkcc;
    const int8_t* cursor = orders[threadIndex].unk00;
    int32_t queueIndex = cursor[0];

    while (queueIndex >= 0)
    {
        ++cursor;

        QueueSlot* slot = &data->unk38[queueIndex];
        if (slot->pendingCount != 0)
        {
            int32_t current = slot->unk0c;
            JobQueueEntry job;
            uint8_t* source = slot->unk00.unk00 + (static_cast<int64_t>(current) << 8);
            memcpy(&job, source, 0x100);

            int32_t next = current + 1;
            if (next == slot->unk08)
                next = 0;
            --slot->pendingCount;
            slot->unk0c = next;

            int32_t result = queue->unk30(queue, data, &job, jobOut);
            if (result == 1)
            {
                hkQueue_hkJobQueue_JobQueueEntry_enqueueInFront(&slot->unk00, job);
                hkJobQueue_checkQueueAndReleaseOneWaitingThread(queue, queueIndex, data);
            }

            uint32_t counter = job.unk01;
            ++data->unk00[counter];
            return queueIndex;
        }

        queueIndex = cursor[0];
    }

    return -1;
}
}   // namespace ns_hkJobQueue_findNextJob

// @f4 0x142ae30c0
namespace ns_init_hkThreadNumber {
extern uint32_t hkThreadNumber_2;
extern uint32_t atexit_hkThreadNumber;

void atexit_atonexit(uint32_t* key);

void init_hkThreadNumber()
{
    uint32_t key = TlsAlloc();
    hkThreadNumber_2 = key;
    atexit_atonexit(&atexit_hkThreadNumber);
}
}   // namespace ns_init_hkThreadNumber
