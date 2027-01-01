// Scaleform::GFx::DisplayList: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayLH_DisplayEntry.h"

namespace layout {
struct DisplayObject;

struct DisplayList
{
    ArrayLH_DisplayEntry DisplayObjectArray;   // 0x00
    char pad18[0x8];
    DisplayObject* pCachedChar;   // 0x20
    unsigned short ModId;   // 0x28
    unsigned char Flags;   // 0x2a
    char pad2b[0x5];
};   // 0x30
}
