// Functions of Havok/common/base/memory/allocator/malloc/hkMallocAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1417fb100
namespace ns_hkMallocAllocator_blockAlloc {
struct Object {
    uint32_t unk00;
    uint32_t unk04;
    int32_t size;
    int32_t used;
    int32_t peak;
};

void* hkMallocAllocator_blockAlloc(Object* allocator, int32_t size)
{
    int32_t previous = _InterlockedExchangeAdd((long*)&allocator->used, size);
    uint32_t total = (uint32_t)previous + (uint32_t)size;
    if (total > (uint32_t)allocator->peak)
        allocator->peak = allocator->used;

    return _aligned_malloc(size, allocator->size);
}
}   // namespace ns_hkMallocAllocator_blockAlloc

// @f4 0x1417fb130
namespace ns_hkMallocAllocator_blockFree {
extern "C" __declspec(dllimport) void _aligned_free(void* p);

struct hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMallocAllocator : hkMemoryAllocator {
    virtual void blockFree(void* p, int numBytes);

    int m_align;
    long m_currentUsed;
    unsigned int m_peakUse;
};

// src: PC_PDB_2019 0x1417fb130
void hkMallocAllocator::blockFree(void* p, int numBytes) {
    _InterlockedExchangeAdd(&m_currentUsed, -numBytes);
    _aligned_free(p);
}
}   // namespace ns_hkMallocAllocator_blockFree

// @f4 0x1417fb150
namespace ns_hkMallocAllocator_getMemoryStatistics {
// src: PC_PDB_2019 0x1417fb150

// The Havok memory allocator classes are not part of the shared headers, so the part of them
// this override needs is declared here.

class hkMemoryAllocator
{
public:
    // The counters every allocator reports.
    struct MemoryStatistics
    {
        __int64 m_allocated;       // 0x00
        __int64 m_inUse;           // 0x08
        __int64 m_peakInUse;       // 0x10
        __int64 m_available;       // 0x18
        __int64 m_totalAvailable;  // 0x20
        __int64 m_largestBlock;    // 0x28
    };

    virtual void getMemoryStatistics(MemoryStatistics& u) const;
};

// The allocator that hands every request to the C runtime, tracking the usage itself.
class hkMallocAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(MemoryStatistics& u) const;

    int m_align;                   // 0x08
    unsigned int m_currentUsed;    // 0x0c
    unsigned int m_peakUse;        // 0x10
};

// Reports the bytes in use and the peak, which is all this allocator tracks.
void hkMallocAllocator::getMemoryStatistics(MemoryStatistics& u) const
{
    u.m_allocated = m_currentUsed;
    u.m_peakInUse = m_peakUse;
}
}   // namespace ns_hkMallocAllocator_getMemoryStatistics

// @f4 0x1417fb170
namespace ns_hkMallocAllocator_getAllocatedSize {
class hkMallocAllocator {
public:
    virtual int getAllocatedSize(void const *, int) const;
};

int hkMallocAllocator::getAllocatedSize(void const *, int arg1) const
{
    return arg1;
}
}   // namespace ns_hkMallocAllocator_getAllocatedSize

// @f4 0x1417fb180
namespace ns_hkMallocAllocator_resetPeakMemoryStatistics {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
void hkMallocAllocator_resetPeakMemoryStatistics(Record* record)
{
    record->unk10 = record->unk0c;
}
}   // namespace ns_hkMallocAllocator_resetPeakMemoryStatistics

// @f4 0x1417fb190
namespace ns_hkMallocAllocator_ctor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkMallocAllocator
{
public:
    virtual void* unknown008();
    virtual void unknown010();
    virtual void* unknown018();
    virtual void unknown020();
    virtual void* unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();

    int align;
    unsigned int currentUsed;
    unsigned int peakUse;

    hkMallocAllocator(int value) : align(value), currentUsed(0), peakUse(0) {}
};

hkMallocAllocator hkMallocAllocator_ctor(int align)
{
    return hkMallocAllocator(align);
}
}   // namespace ns_hkMallocAllocator_ctor

// @f4 0x1417fb1b0
namespace ns_hkMallocAllocator_dtor {
void hkMemoryAllocator_dtor();

void hkMallocAllocator_dtor(void)
{
    hkMemoryAllocator_dtor();
    return;
}
}   // namespace ns_hkMallocAllocator_dtor

// @f4 0x1417fb1c0
namespace ns_hkMallocAllocator_scalar_deleting_dtor {
void hkMemoryAllocator_dtor(void*);

void* hkMallocAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkMallocAllocator_scalar_deleting_dtor

// @f4 0x142ae1ea0
namespace ns_init_s_defaultMallocAllocator {
void atexit_s_defaultMallocAllocator();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_defaultMallocAllocator()
{
    atexit_atonexit(atexit_s_defaultMallocAllocator);
}
}   // namespace ns_init_s_defaultMallocAllocator

// @f4 0x142bfcab0
namespace ns_atexit_s_defaultMallocAllocator {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_defaultMallocAllocator;
void hkMemoryAllocator_dtor(void *object);

void atexit_s_defaultMallocAllocator() { hkMemoryAllocator_dtor(&s_defaultMallocAllocator); }
}   // namespace ns_atexit_s_defaultMallocAllocator
