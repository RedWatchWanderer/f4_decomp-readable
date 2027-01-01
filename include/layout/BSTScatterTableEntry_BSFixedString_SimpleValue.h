// BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BoundScript_SimpleValue.h"

namespace layout {
struct BSTScatterTableEntry_BSFixedString_SimpleValue
{
    char pad00[0x8];
    BoundScript_SimpleValue Value;   // 0x08
    BSTScatterTableEntry_BSFixedString_SimpleValue* pNext;   // 0x20
};   // 0x28
}
