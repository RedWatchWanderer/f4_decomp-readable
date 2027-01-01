// Scaleform::Render::MeshCacheListType
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
    namespace Render
    {
        enum MeshCacheListType
        {
            MCL_Uncached,
            MCL_InFlight,
            MCL_ThisFrame,
            MCL_PrevFrame,
            MCL_LRUTail,
            MCL_PendingFree,
            MCL_ItemCount,
        };
    }
}
