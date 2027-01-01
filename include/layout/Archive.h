// Archive: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSArchiveHeader_ArchiveFlag.h"

class BSDirectoryEntry;

namespace layout {
struct Archive
{
    char pad00[0x1cc];
    BSArchiveHeader_ArchiveFlag oFlags;   // 0x1cc
    char pad1d0[0x18];
    ::BSDirectoryEntry* pDirectories;   // 0x1e8
    char pad1f0[0x70];
};   // 0x260
}
