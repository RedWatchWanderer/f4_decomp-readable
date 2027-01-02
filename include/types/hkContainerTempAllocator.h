// hkContainerTempAllocator: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMemoryAllocator;
#if defined(HKARRAY_SPECIAL_MEMBERS)     // the array that is freed through s_alloc (shared/hkArray.h)
#include "hkMemoryAllocator.h"
#endif

struct hkContainerTempAllocator
{
public:
    hkMemoryAllocator &get(const void *);
#if defined(HKARRAY_SPECIAL_MEMBERS)

    struct Allocator : public hkMemoryAllocator
    {
    };

    static Allocator s_alloc;
#endif
};   // 0x1
