// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_ShapeMeshProvider.h"

namespace layout {
struct Render_ShapeMeshProvider;

struct HashNode_ShapeMeshProvider
{
    Render_ShapeMeshProvider* First;   // 0x00
    Ptr_ShapeMeshProvider Second;   // 0x08
};   // 0x10
}
