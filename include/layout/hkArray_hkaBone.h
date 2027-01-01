// hkArray<hkaBone,hkContainerHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkArray_hkaBone
{
    char pad00[0x8];
    int m_size;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
