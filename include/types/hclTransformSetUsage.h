// hclTransformSetUsage: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hclTransformSetUsage
{
public:
    unsigned char m_perComponentFlags[2];   // 0x0
    __declspec(align(8)) uint8_t m_perComponentTransformTrackers[0x10];   // hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>, 0x8
};   // 0x18
