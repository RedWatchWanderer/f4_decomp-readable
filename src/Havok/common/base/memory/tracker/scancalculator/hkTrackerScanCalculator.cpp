// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>
#include "shared/ValueBuffer.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkTrackerLayoutBlock.h"
#include "types/hkTrackerTypeTreeNode.h"

// @f4 0x141ac0e80  Havok/common/base/memory/tracker/scancalculator/hkTrackerScanCalculator.cpp:16
struct Manager
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void clearTypeDefinitions() = 0;
};

class hkMemoryTracker;
extern hkMemoryTracker* hkMemoryTracker_s_singleton;

void hkTrackerTypeInit_registerTypes(Manager* manager);
uint64_t hkTrackerScanCalculator_createSnapshot_2(uint64_t arg1, uint64_t arg2, uint64_t arg3);

uint64_t hkTrackerScanCalculator_createSnapshot(uint64_t self, uint64_t snapshot, uint64_t layoutCalc)
{
    hkTrackerTypeInit_registerTypes((*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton)));
    uint64_t result = hkTrackerScanCalculator_createSnapshot_2(self, snapshot, layoutCalc);
    if ((*&hkMemoryTracker_s_singleton) != 0)
        (*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton))->clearTypeDefinitions();
    return result;
}

// @f4 0x141ac1490  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_void_hkContainerHeapAllocator_dtor_hkTrackerScanCalculator {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac1490)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_dtor_hkTrackerScanCalculator

// @f4 0x141ac1500
namespace ns_hkTrackerLayoutBlock_dtor {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator



class hkTrackerLayoutBlock
{
public:
	~hkTrackerLayoutBlock();

	uint8_t unk00[0x20];
	hkArray<const void*> m_children;  // 20
};

// src: PC_PDB_2019 0x141ac1500
hkTrackerLayoutBlock::~hkTrackerLayoutBlock()
{
}
}   // namespace ns_hkTrackerLayoutBlock_dtor

// @f4 0x141ac1570  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:66
namespace ns_hkTrackerLayoutBlock_operator_new {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTrackerLayoutBlock_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     (*(hkMemoryAllocator **)(value1 + 0x58))->blockAlloc(0x30);
  return;
}
}   // namespace ns_hkTrackerLayoutBlock_operator_new

// @f4 0x141ac15a0  Havok/common/base/memory/tracker/scancalculator/hkTrackerScanSnapshot.h:66
namespace ns_hkTrackerScanSnapshot_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void blockAlloc(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkTrackerScanSnapshot_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->blockAlloc(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerScanSnapshot_operator_new

// @f4 0x141ac15d0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:66
namespace ns_hkTrackerLayoutBlock_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

void hkTrackerLayoutBlock_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(p, 0x30);
    }
}
}   // namespace ns_hkTrackerLayoutBlock_operator_delete

// @f4 0x141ac1630
namespace ns_hkTrackerLayoutBlock_scalar_deleting_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

class Destructor {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t flags);
};

struct ThreadState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Destructor* destructor;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkTrackerLayoutBlock {
    hkTrackerTypeTreeNode* m_type;
    void* m_start;
    void* m_size;
    void* unk18;
    void* m_references_m_data;
    uint32_t m_references_m_size;
    int32_t m_references_m_capacityAndFlags;
};

hkTrackerLayoutBlock* hkTrackerLayoutBlock_scalar_deleting_dtor(hkTrackerLayoutBlock* buffer, uint32_t flags)
{
    int32_t count = buffer->m_references_m_capacityAndFlags;
    buffer->m_references_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_references_m_data, bytes);
    }
    buffer->m_references_m_data = 0;
    buffer->m_references_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadState* state = static_cast<ThreadState*>(tls);
        Destructor* destructor = state->destructor;
        destructor->blockFree(buffer, 0x30);
    }
    return buffer;
}
}   // namespace ns_hkTrackerLayoutBlock_scalar_deleting_dtor

// @f4 0x141ac16c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_void_clearAndDeallocate_hkTrackerScanCalculator {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void bufFree(void* block, uint32_t bytes);
};

void hkArrayBase_void_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_void_clearAndDeallocate_hkTrackerScanCalculator

// @f4 0x141ac1720  Havok/common/base/container/array/hkarray.inl:274
template void hkArrayBase<hkTrackerLayoutBlock const*>::_pushBack(hkMemoryAllocator&, const hkTrackerLayoutBlock* const&);

// @f4 0x141ac1780  Havok/common/base/container/array/hkarray.h:343
// src: PC_PDB_2019 0x140060630 (twin 0x141ac1780)
template void hkArray<void const*, hkContainerHeapAllocator>::clearAndDeallocate();

// @f4 0x141ac1830  Havok/common/base/container/array/hkarray.h:345
template void hkArray<hkTrackerLayoutBlock const*, hkContainerTempAllocator>::pushBack(const hkTrackerLayoutBlock* const&);
