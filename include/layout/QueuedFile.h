// QueuedFile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct QueuedFile
{
    char pad00[0x30];
    int iRefCount;   // 0x30
    char pad34[0x2c];
};   // 0x60
}
