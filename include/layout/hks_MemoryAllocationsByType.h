// hkbInternal::hks::MemoryAllocationsByType: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_MemoryAllocationsByType
{
    char pad00[0x18];
    unsigned __int64 m_bytes[23];   // 0x18
    unsigned __int64 m_count[23];   // 0xd0
};   // 0x188
}
