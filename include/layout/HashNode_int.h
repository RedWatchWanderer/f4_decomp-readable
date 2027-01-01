// Scaleform::HashNode<int,Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>,2,Scaleform::ArrayDefaultPolicy> >,Scaleform::IdentityHash<int> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AutoPtr_ArrayLH_WeakPtr_DisplayObject.h"

namespace layout {
struct HashNode_int
{
    int First;   // 0x00
    char pad04[0x4];
    AutoPtr_ArrayLH_WeakPtr_DisplayObject Second;   // 0x08
};   // 0x18
}
