// BSFlattenedBoneRef: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiAVObject.h"

namespace layout {
struct BSFlattenedBoneRef
{
    NiPointer_NiAVObject spBaseObj;   // 0x00
    int iBone;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
