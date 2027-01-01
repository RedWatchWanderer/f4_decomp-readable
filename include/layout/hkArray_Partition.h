// hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkaSkeleton_Partition;

struct hkArray_Partition
{
    hkaSkeleton_Partition* m_data;   // 0x00
    int m_size;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
