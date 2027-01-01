// hkbInternal::hks::StringTable: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_InternString;

struct hks_StringTable
{
    hks_InternString** m_data;   // 0x00
    char pad08[0x4];
    unsigned int m_mask;   // 0x0c
    char pad10[0x8];
};   // 0x18
}
