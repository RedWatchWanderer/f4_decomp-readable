// BSTArray<BSGraphics::CameraStateData,BSTArrayHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTArray_CameraStateData
{
    void* pBuffer;   // 0x00
    unsigned int iAllocSize;   // 0x08
    char pad0c[0x4];
    unsigned int iSize;   // 0x10
    char pad14[0x4];
};   // 0x18
}
