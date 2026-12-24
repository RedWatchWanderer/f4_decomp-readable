#include "f4_common.h"

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Array allocations of the game go through its memory manager.
void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Description with a small table of values copied by value.
struct ValueTableData
{
    uint64_t header;
    uint64_t source;
    uint64_t target;
    uint64_t* values;
    uint8_t valueCount;
    uint8_t mode;
    uint8_t priority;
    uint8_t flags;

    ValueTableData* ActorLockData_ctor_ActorLockData(const ValueTableData& other);
};

// Copies other into this object, giving it its own copy of the value table.
ValueTableData* ValueTableData::ActorLockData_ctor_ActorLockData(const ValueTableData& other)
{
    header = other.header;
    source = other.source;
    target = other.target;
    valueCount = other.valueCount;
    if (valueCount)
    {
        values = new uint64_t[valueCount];
        // Only four bytes per entry are copied.
        memcpy_s(values, valueCount * 4, other.values, valueCount * 4);
    }
    else
    {
        values = 0;
    }
    mode = other.mode;
    priority = other.priority;
    flags = other.flags;
    return this;
}
