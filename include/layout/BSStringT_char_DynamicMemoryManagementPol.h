// BSStringT<char,-1,DynamicMemoryManagementPol>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSStringT_char_DynamicMemoryManagementPol
{
    char* pString;   // 0x00
    unsigned short sLen;   // 0x08
    unsigned short sMaxLen;   // 0x0a
    char pad0c[0x4];
};   // 0x10
}
