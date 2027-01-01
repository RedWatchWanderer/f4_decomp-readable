// BSStorageDefs::StreamBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/MemoryManager_AutoScrapBuffer.h"

namespace layout {
struct BSStorageDefs_StreamBuffer
{
    unsigned __int64 Capacity;   // 0x00
    MemoryManager_AutoScrapBuffer Buffer;   // 0x08
    unsigned char* pHead;   // 0x10
};   // 0x18
}
