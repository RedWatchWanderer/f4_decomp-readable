// Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>,2,Scaleform::ArrayDefaultPolicy> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ArrayLH_WeakPtr_DisplayObject;

struct AutoPtr_ArrayLH_WeakPtr_DisplayObject
{
    ArrayLH_WeakPtr_DisplayObject* pObject;   // 0x00
    bool Owner;   // 0x08
    char pad09[0x7];
};   // 0x10
}
