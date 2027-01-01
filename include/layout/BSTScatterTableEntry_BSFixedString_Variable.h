// BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSScript_Variable.h"

namespace layout {
struct BSTScatterTableEntry_BSFixedString_Variable
{
    char pad00[0x8];
    BSScript_Variable Value;   // 0x08
    BSTScatterTableEntry_BSFixedString_Variable* pNext;   // 0x18
};   // 0x20
}
