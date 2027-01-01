// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ResourceHandle.h"
#include "layout/ResourceId.h"

namespace layout {
struct HashNode_ResourceId_ResourceHandle
{
    ResourceId First;   // 0x00
    char pad04[0x4];
    ResourceHandle Second;   // 0x08
};   // 0x18
}
