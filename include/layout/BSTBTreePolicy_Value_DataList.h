// BSTBTreePolicy<BSSHA1::Value,BSStaticTriShapeDB::Builder::DataList,BSStaticTriShapeDB::Builder::BTEntry,BSTObjectArenaHeapAlloc,1024,0>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTBTreePolicy_Value_DataList
{
    unsigned int uiActiveEntry;   // 0x00
    unsigned int uiAllocatedSize;   // 0x04
    void* pRoot;   // 0x08
    void* pAvailNodes;   // 0x10
};   // 0x18
}
