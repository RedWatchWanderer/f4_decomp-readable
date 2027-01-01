// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::NodeRef: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Ptr_ShapeMeshProvider;
struct Render_ShapeMeshProvider;

struct HashNode_NodeRef
{
    Render_ShapeMeshProvider** pFirst;   // 0x00
    const Ptr_ShapeMeshProvider* pSecond;   // 0x08
};   // 0x10
}
