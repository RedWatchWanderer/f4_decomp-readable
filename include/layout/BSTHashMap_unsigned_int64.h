// BSTHashMap<unsigned __int64,BSFixedString,BSTDefaultScatterTable>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTHashMap_unsigned_int64
{
    char pad00[0xc];
    unsigned int uiSize;   // 0x0c
    unsigned int uiFree;   // 0x10
    char pad14[0x1c];
};   // 0x30
}
