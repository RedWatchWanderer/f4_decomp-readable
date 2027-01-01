// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeHashF>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/HashNode_ResourceId_ResourcePtr_ImageResource.h"

namespace layout {
struct HashsetCachedNodeEntry_HashNode_ResourceId
{
    __int64 NextInChain;   // 0x00
    unsigned __int64 HashValue;   // 0x08
    HashNode_ResourceId_ResourcePtr_ImageResource Value;   // 0x10
};   // 0x28
}
