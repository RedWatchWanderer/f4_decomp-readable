// BSTScatterTableEntry<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSScript_PropertyTypeInfo.h"

namespace layout {
struct BSTScatterTableEntry_BSFixedString_PropertyTypeInfo
{
    char pad00[0x8];
    BSScript_PropertyTypeInfo Value;   // 0x08
    BSTScatterTableEntry_BSFixedString_PropertyTypeInfo* pNext;   // 0x48
};   // 0x50
}
