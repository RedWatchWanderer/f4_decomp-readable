// hkbInternal::hks::MemoryManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hks_ChunkList.h"

namespace layout {
struct hkbInternal_lua_State;
struct hks_ChunkHeader;

struct hks_MemoryManager
{
    char pad00[0x8];
    void* m_allocatorUd;   // 0x08
    int m_chunkColor;   // 0x10
    char pad14[0x4];
    unsigned __int64 m_used;   // 0x18
    unsigned __int64 m_highwatermark;   // 0x20
    hks_ChunkList m_allocationList;   // 0x28
    hks_ChunkList m_sweepList;   // 0x38
    hks_ChunkHeader* m_lastKeptChunk;   // 0x48
    hkbInternal_lua_State* m_state;   // 0x50
};   // 0x58
}
