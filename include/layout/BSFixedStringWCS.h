// BSFixedStringWCS: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSStringPool_Entry;

struct BSFixedStringWCS
{
    BSStringPool_Entry* pData;   // 0x00
};   // 0x8
}
