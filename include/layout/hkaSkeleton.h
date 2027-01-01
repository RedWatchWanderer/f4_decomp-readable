// hkaSkeleton: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkArray_Partition.h"
#include "layout/hkArray_hkaBone.h"

namespace layout {
struct hkaSkeleton
{
    char pad00[0x28];
    hkArray_hkaBone m_bones;   // 0x28
    char pad38[0x40];
    hkArray_Partition m_partitions;   // 0x78
};   // 0x88
}
