// BSScript::Internal::VDescTable: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTTuple_BSFixedString;

struct Internal_VDescTable
{
    BSTTuple_BSFixedString* pEntries;   // 0x00
    unsigned short usParamCount;   // 0x08
    unsigned short usTotalEntries;   // 0x0a
    char pad0c[0x4];
};   // 0x10
}
