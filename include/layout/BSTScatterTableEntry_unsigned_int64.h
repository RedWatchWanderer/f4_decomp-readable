// BSTScatterTableEntry<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int64
{
    unsigned __int64 Key;   // 0x00
    BSFixedString Value;   // 0x08
    BSTScatterTableEntry_unsigned_int64* pNext;   // 0x10
};   // 0x18
}
