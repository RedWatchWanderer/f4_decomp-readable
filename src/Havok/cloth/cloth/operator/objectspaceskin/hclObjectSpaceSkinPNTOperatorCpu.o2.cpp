// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141e916b0
namespace ns_hclObjectSpaceSkinPNTOperator_ctor_void {
extern "C" {
    extern void* hclObjectSpaceSkinPNTOperator_vftable[];
    void __fastcall hclObjectSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct _141e916b0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e916b0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e916b0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    _141e916b0_Base(uint32_t id) { hclObjectSpaceSkinOperator_ctor(this, id); }
};

struct _141e916b0_Mid : public _141e916b0_Base {
    _141e916b0_Mid(uint32_t id) : _141e916b0_Base(id) {
        vtbl = hclObjectSpaceSkinPNTOperator_vftable;
    }
};

struct _141e916b0_Op : public _141e916b0_Mid {
    _141e916b0_Arr a1;
    _141e916b0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e916b0_Op();
};

_141e916b0_Op::_141e916b0_Op() : _141e916b0_Mid(0x18) {
    hkStringPtr_operator_assign_char(nameSlot, "Object-Space Skin Operator (PNT)");
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_ctor_void

// @f4 0x141e91720
namespace ns_hclObjectSpaceSkinPNTOperator_dtor {
// The engine's memory manager virtual table; Deallocate is its fifth slot.  src: reasoned name
struct MemoryManagerVtbl {
    void (*unknown00)();  // 0x00
    void (*unknown08)();  // 0x08
    void (*unknown10)();  // 0x10
    void (*unknown18)();  // 0x18
    void (*Deallocate)(void* self, void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];  // the memory manager object (its vtable pointer comes first)
extern "C" uint8_t hclObjectSpaceSkinPNTOperator_vftable[];  // the class vtable
extern "C" void hclObjectSpaceSkinOperator_dtor(void* self);

// A heap block with its element count and a capacity whose top bit marks an owned block.  src: reasoned name
struct Buffer {
    void* data;        // 0x00
    int32_t count;     // 0x08
    int32_t capacity;  // 0x0c

    // Releases the block when the capacity says it is owned.  src: reasoned name
    void Destroy(uint32_t shift)
    {
        count = 0;
        if (capacity >= 0)
            (*(MemoryManagerVtbl**)hkContainerHeapAllocator_s_alloc)->Deallocate(hkContainerHeapAllocator_s_alloc, data,
                                                             ((capacity & 0x3fffffff) * 3) << shift);
        data = NULL;
        capacity = (int32_t)0x80000000u;
    }
};

// The skin operator: two buffers, then the base class state.  src: RTTI (class key)
struct SkinOperator {
    char pad00[0xa0];
    Buffer buf0;  // 0xa0
    Buffer buf1;  // 0xb0
};

// Releases both buffers and hands the remaining members to the base destructor.  src: reasoned name
void SkinOperator_Destroy(SkinOperator* self)
{
    *(void**)self = hclObjectSpaceSkinPNTOperator_vftable;

    self->buf1.Destroy(8);
    self->buf0.Destroy(7);

    hclObjectSpaceSkinOperator_dtor(self);
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_dtor

// @f4 0x141e917e0
namespace ns_hclObjectSpaceSkinPNTOperator_spuElfsSupported {
class hclObjectSpaceSkinPNTOperator;

unsigned int hclObjectSpaceSkinPNTOperator_spuElfsSupported(const hclObjectSpaceSkinPNTOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_spuElfsSupported

// @f4 0x141e917f0
namespace ns_hclObjectSpaceSkinPNTOperator_spuSupported {
unsigned char* hclObjectSpaceSkinPNTOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_spuSupported

// @f4 0x141e91800
namespace ns_hclObjectSpaceSkinPNTOperator_getBufferUsage {
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
};

void hclObjectSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclObjectSpaceSkinPNTOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 1);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 2);
}
}   // namespace ns_hclObjectSpaceSkinPNTOperator_getBufferUsage

// @f4 0x141e91b70
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char string_92;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &string_92);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu

// @f4 0x141e91d30
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char string_92;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu_2(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu_2(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &string_92);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu_2(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu_2

// @f4 0x141e91ef0
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char string_92;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu_3(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu_3(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &string_92);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu_3(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTOperatorCpu_3
