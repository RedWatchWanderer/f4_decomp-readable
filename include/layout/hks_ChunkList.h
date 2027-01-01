// hkbInternal::hks::ChunkList: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hks_ChunkHeader.h"

namespace layout {
struct hks_ChunkList
{
    hks_ChunkHeader m_head;   // 0x00
};   // 0x10
}
