// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141e89420
namespace ns_hclObjectSpaceSkinPNOperator_ctor_void {
extern "C" {
    extern void* hclObjectSpaceSkinPNOperator_vftable[];
    void __fastcall hclObjectSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct _141e89420_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e89420_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e89420_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    _141e89420_Base(uint32_t id) { hclObjectSpaceSkinOperator_ctor(this, id); }
};

struct _141e89420_Mid : public _141e89420_Base {
    _141e89420_Mid(uint32_t id) : _141e89420_Base(id) {
        vtbl = hclObjectSpaceSkinPNOperator_vftable;
    }
};

struct _141e89420_Op : public _141e89420_Mid {
    _141e89420_Arr a1;
    _141e89420_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e89420_Op();
};

_141e89420_Op::_141e89420_Op() : _141e89420_Mid(0x17) {
    hkStringPtr_operator_assign_char(nameSlot, "Object-Space Skin Operator (PN)");
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_ctor_void

// @f4 0x141e89490
namespace ns_hclObjectSpaceSkinPNOperator_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclObjectSpaceSkinPNOperator_vftable[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098;ArrayStorage first,second;void hclObjectSpaceSkinOperator_dtor();void hclObjectSpaceSkinPNOperator_dtor();};
void Owner::hclObjectSpaceSkinPNOperator_dtor(){vtable=hclObjectSpaceSkinPNOperator_vftable;second.release(512);first.release(256);hclObjectSpaceSkinOperator_dtor();}
}   // namespace ns_hclObjectSpaceSkinPNOperator_dtor

// @f4 0x141e89550
namespace ns_hclObjectSpaceSkinPNOperator_spuElfsSupported {
class hclObjectSpaceSkinPNOperator;

unsigned int hclObjectSpaceSkinPNOperator_spuElfsSupported(const hclObjectSpaceSkinPNOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_spuElfsSupported

// @f4 0x141e89560
namespace ns_hclObjectSpaceSkinPNOperator_spuSupported {
unsigned char* hclObjectSpaceSkinPNOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_spuSupported

// @f4 0x141e89570
namespace ns_hclObjectSpaceSkinPNOperator_getBufferUsage {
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

void hclObjectSpaceSkinPNOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 1);
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_getBufferUsage

// @f4 0x141e895c0
namespace ns_hclObjectSpaceSkinPNOperator_executeCpu {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char string_92[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timerBegin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclObjectSpaceDeformer { struct LocalBlockPN; struct LocalBlockUnpackedPN; }
namespace hclNSObjectSpaceDeformer {
    struct PackedBlockData; struct UnpackedBlockData;
    struct FloatComponent; struct SIMDComponent; struct IgnoreComponent;
}

class hclTransformSet;
class hclBuffer;

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclObjectSpaceSkinOperator
{
protected:
    char m_baseData[160];

    template<class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclTransformSet const&, hclBuffer const&) const;
};

class hclObjectSpaceSkinPNOperator : public hclObjectSpaceSkinOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut) const;
};

class hclTransformSet { char m_data[48]; };
class hclBuffer { char m_data[272]; };

// src: PC_PDB_2019 0x141e895c0
void hclObjectSpaceSkinPNOperator::executeCpu(
    hclTransformSet const& transformSetIn, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timerBegin(tls, "TtObject-Space Skin (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        }
    }

    timerBegin(tls, string_92);
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_executeCpu

// @f4 0x141e89890
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu(Worker* worker, void* argument, Source* source, Output* output)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu

// @f4 0x141e89a50
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_2 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_2(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_2(Worker* worker, void* argument, Source* source, Output* output)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_2(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_2

// @f4 0x141e89c10
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_3 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_3(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_3(Worker* worker, void* argument, Source* source, Output* output)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_3(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_3

// @f4 0x141e89dd0
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_4 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_4(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_4(Worker* worker, void* argument, Source* source, Output* output)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_4(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_4

// @f4 0x141e89f90
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_5 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_5(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_5(Worker* worker, void* argument, Source* source, Output* output)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNOperatorCpu_5(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNOperatorCpu_5
