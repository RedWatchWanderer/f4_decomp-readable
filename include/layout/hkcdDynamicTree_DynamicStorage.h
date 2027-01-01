// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkArray_Codec32.h"

namespace layout {
struct hkcdDynamicTree_DynamicStorage
{
    hkArray_Codec32 m_nodes;   // 0x00
    unsigned short m_firstFree;   // 0x10
    char pad12[0x6];
};   // 0x18
}
