// hkContainerHeapAllocator: struct
// src: PC_PDB_2019 (bases, members; the allocator of the memory system's container heap)
#pragma once
#include "f4_common.h"
#include "hkMemoryAllocator.h"

struct hkContainerHeapAllocator
{
public:
    struct Allocator : public hkMemoryAllocator
    {
    };

    hkMemoryAllocator &get(const void *);

    static Allocator s_alloc;
};   // 0x1
