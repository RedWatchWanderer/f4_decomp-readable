// hkArray<hkVector4f,hkContainerHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkVector4f;

struct hkArray_hkVector4f
{
    hkVector4f* m_data;   // 0x00
    int m_size;   // 0x08
    int m_capacityAndFlags;   // 0x0c
};   // 0x10
}
