// Scaleform::GFx::Sprite: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/DisplayList.h"
#include "layout/Ptr_DrawingContext.h"

namespace layout {
struct MovieDefRootNode;

struct Sprite
{
    char pad00[0x6a];
    unsigned short Flags;   // 0x6a
    char pad6c[0x1];
    unsigned char AvmObjOffset;   // 0x6d
    char pad6e[0x6a];
    DisplayList mDisplayList;   // 0xd8
    MovieDefRootNode* pRootNode;   // 0x108
    char pad110[0x10];
    Ptr_DrawingContext pDrawingAPI;   // 0x120
    char pad128[0x18];
};   // 0x140
}
