// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ResourceId.h"
#include "layout/ResourcePtr_ImageResource.h"

namespace layout {
struct HashNode_ResourceId_ResourcePtr_ImageResource
{
    ResourceId First;   // 0x00
    char pad04[0x4];
    ResourcePtr_ImageResource Second;   // 0x08
};   // 0x18
}
