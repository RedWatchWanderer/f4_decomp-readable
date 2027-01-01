// hkbInternal::hks::ChunkHeader: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_ChunkHeader
{
    char pad00[0x8];
    hks_ChunkHeader* m_next;   // 0x08
};   // 0x10
}
