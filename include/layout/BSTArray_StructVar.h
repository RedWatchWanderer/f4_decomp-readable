// BSTArray<BSScript::StructTypeInfo::StructVar,BSTArrayHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTArray_StructVar
{
    char pad00[0x10];
    unsigned int iSize;   // 0x10
    char pad14[0x4];
};   // 0x18
}
