// Scaleform::GFx::DisplayObject: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_CharacterHandle.h"

namespace layout {
struct DisplayObject
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0x61];
    unsigned char AvmObjOffset;   // 0x6d
    char pad6e[0x2];
    Ptr_CharacterHandle pNameHandle;   // 0x70
    char pad78[0x18];
};   // 0x90
}
