// ExtraAttachedArrows3D::DataItem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiAVObject.h"

namespace layout {
struct BGSProjectile;

struct ExtraAttachedArrows3D_DataItem
{
    NiPointer_NiAVObject spArrow3D;   // 0x00
    unsigned __int64 uiTimeStamp;   // 0x08
    BGSProjectile* pSource;   // 0x10
};   // 0x18
}
