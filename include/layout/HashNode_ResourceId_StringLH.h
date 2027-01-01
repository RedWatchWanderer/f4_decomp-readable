// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ResourceId.h"
#include "layout/StringLH.h"

namespace layout {
struct HashNode_ResourceId_StringLH
{
    ResourceId First;   // 0x00
    char pad04[0x4];
    StringLH Second;   // 0x08
};   // 0x10
}
