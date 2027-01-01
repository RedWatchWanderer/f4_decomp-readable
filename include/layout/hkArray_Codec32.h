// hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkcdDynamicTree_Codec32;

struct hkArray_Codec32
{
    hkcdDynamicTree_Codec32* m_data;   // 0x00
    char pad08[0x8];
};   // 0x10
}
