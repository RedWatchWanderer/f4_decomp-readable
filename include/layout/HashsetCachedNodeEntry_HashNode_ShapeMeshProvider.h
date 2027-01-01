// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >,Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::NodeHashF>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/HashNode_ShapeMeshProvider.h"

namespace layout {
struct HashsetCachedNodeEntry_HashNode_ShapeMeshProvider
{
    __int64 NextInChain;   // 0x00
    unsigned __int64 HashValue;   // 0x08
    HashNode_ShapeMeshProvider Value;   // 0x10
};   // 0x20
}
