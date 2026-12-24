// Functions of Havok/physics/internal/dynamics/solver/scheduler/hknpSolverScheduler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1419e2140
namespace ns_hknpSolveTaskContext_ctor {
extern unsigned long hkThreadNumber_2, hkMonitorStream_m_instance;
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
hknpSolveTaskContext::hknpSolveTaskContext() : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(TlsGetValue(hkThreadNumber_2)))), m_monitorStream(*static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)))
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
struct HashSlot_1419e2670
{
    uint32_t value;
};

struct HashTable_1419e2670
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1419e2670* slot, void* key, HashTable_1419e2670* table, int capacity, int mode);

HashSlot_1419e2670* hkArrayBase_CellInfo_reserve(HashTable_1419e2670* table, HashSlot_1419e2670* slot, void* key, int capacity)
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
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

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
void hkArrayUtil_reserve(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);

HashSlot* hkArray_CellInfo_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419e2670*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1419e2670*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_CellInfo_hkContainerHeapAllocator_reserve
