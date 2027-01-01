// Scaleform::GFx::MovieDataDef::LoadTaskData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayLH_Frame.h"
#include "layout/DataAllocator.h"
#include "layout/HashLH_ResourceId.h"
#include "layout/Lock.h"
#include "layout/MovieHeaderData.h"
#include "layout/Ptr_LoadUpdateSync.h"

namespace layout {
struct MovieDataDef_LoadTaskData
{
    char pad00[0x10];
    DataAllocator TagMemAllocator;   // 0x10
    char pad30[0x20];
    MovieHeaderData Header;   // 0x50
    unsigned int FileAttributes;   // 0xd0
    char padd4[0x4];
    unsigned char* pMetadata;   // 0xd8
    unsigned int MetadataSize;   // 0xe0
    int LoadState;   // 0xe4
    unsigned int LoadingFrame;   // 0xe8
    char padec[0xc];
    Ptr_LoadUpdateSync pFrameUpdate;   // 0xf8
    char pad100[0x40];
    unsigned int ResIndexCounter;   // 0x140
    char pad144[0x4];
    Lock ResourceLock;   // 0x148
    char pad170[0x18];
    HashLH_ResourceId InvExports;   // 0x188
    Lock PlaylistLock;   // 0x190
    ArrayLH_Frame Playlist;   // 0x1b8
    ArrayLH_Frame InitActionList;   // 0x1d0
    int InitActionsCnt;   // 0x1e8
    char pad1ec[0x24];
};   // 0x210
}
