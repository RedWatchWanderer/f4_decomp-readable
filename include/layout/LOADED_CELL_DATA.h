// LOADED_CELL_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTAtomicValue_unsigned_int.h"
#include "layout/NiPointer_NiNode.h"

namespace layout {
struct LOADED_CELL_DATA
{
    char pad00[0x1c0];
    NiPointer_NiNode spCell3D;   // 0x1c0
    char pad1c8[0x38];
    int iCriticalQueuedRefCount;   // 0x200
    int iQueuedRefCount;   // 0x204
    char pad208[0x4];
    unsigned int RefsAttachedDelay;   // 0x20c
    BSTAtomicValue_unsigned_int CombinedObjectsAttached;   // 0x210
    bool bDecalsQueued;   // 0x214
    bool bRefsFullyLoaded;   // 0x215
    char pad216[0x2];
};   // 0x218
}
