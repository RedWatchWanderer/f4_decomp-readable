// Functions of Umbra/RuntimeStructBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f2dd0
namespace ns_Umbra_RuntimeStructBuilder_reserveHeap {
struct Allocator
{
    virtual ~Allocator();
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct Page
{
    uint8_t* base;
    uint8_t* cursor;
    uint32_t capacity;

    uint32_t Remaining() const
    {
        return capacity - static_cast<uint32_t>(cursor - base);
    }
};

struct Pages
{
    uint64_t allocationState;
    Page* data;
    uint32_t capacity;
    int32_t count;

    bool Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack(const Page& page);
};

struct Arena
{
    Allocator* allocator;
    uint8_t arenaState[0x84];
    bool available;
    bool fixedCapacity;
    Pages pages;

    bool Umbra_RuntimeStructBuilder_reserveHeap(size_t required, size_t growth);
};

static inline uint8_t* AllocatePage(Allocator* allocator, size_t size)
{
    uint8_t* raw = static_cast<uint8_t*>(allocator->Allocate(size + 0x14, 0));
    if (!raw)
        return 0;
    uintptr_t alignedAddress = (reinterpret_cast<uintptr_t>(raw) + 0x13) & ~uintptr_t(0xf);
    uint8_t* aligned = reinterpret_cast<uint8_t*>(alignedAddress);
    reinterpret_cast<uint32_t*>(aligned)[-1] = static_cast<uint32_t>(aligned - raw);
    return aligned;
}

bool Arena::Umbra_RuntimeStructBuilder_reserveHeap(size_t required, size_t growth)
{
    if (!pages.count || pages.data[pages.count - 1].Remaining() < required)
    {
        if (fixedCapacity)
            return false;
        if (required <= growth)
            required += growth;

        Page page;
        page.base = AllocatePage(allocator, required);
        if (!page.base)
            return false;
        page.cursor = page.base;
        page.capacity = static_cast<uint32_t>(required);
        if (!pages.Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack(page))
            return false;
    }

    available = true;
    return true;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_reserveHeap

// @f4 0x1428f2ea0
namespace ns_Umbra_RuntimeStructBuilder_reserveOutput {
namespace Umbra {

class Allocator_1428f2ea0 {
public:
    virtual ~Allocator_1428f2ea0();
    virtual void* allocate(size_t auiSize, const char* apInfo = 0);
};

template <class T>
class Array {
public:
    bool pushBack(const T& arItem);
    unsigned char pad00[0x18];
};

class RuntimeStructBuilder {
public:
    struct HeapBlock {
        char* pBase;
        char* pCurrent;
        uint32_t uiSize;
    };


    unsigned char pad00[0x8d];
    bool bHasHeap;
    unsigned char pad8e[0x2];
    Array<HeapBlock> kHeaps;
};

static inline char* allocAligned16(Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    char* pRaw = static_cast<char*>(apAllocator->allocate(auiSize + 0x14));
    if (!pRaw)
        return 0;
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pRaw) + 0x13) & ~static_cast<uintptr_t>(0xf));
    reinterpret_cast<uint32_t*>(pAligned)[-1] = static_cast<uint32_t>(pAligned - pRaw);
    return pAligned;
}

}

// src: PC_PDB_2019 0x1428f2ea0
bool Umbra_RuntimeStructBuilder_reserveOutput(Umbra::RuntimeStructBuilder* apBuilder, Umbra::Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    if (auiSize < 0x40)
        return false;
    size_t uiHeapSize = auiSize - 0x40;
    Umbra::RuntimeStructBuilder::HeapBlock kBlock;
    kBlock.pBase = Umbra::allocAligned16(apAllocator, uiHeapSize);
    if (!kBlock.pBase)
        return false;
    kBlock.pCurrent = kBlock.pBase;
    kBlock.uiSize = static_cast<uint32_t>(uiHeapSize);
    if (!apBuilder->kHeaps.pushBack(kBlock))
        return false;
    apBuilder->bHasHeap = true;
    return true;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_reserveOutput
