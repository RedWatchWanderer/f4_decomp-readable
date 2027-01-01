// Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr,Scaleform::GFx::StateBagImpl::StatePtrHashOp>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/StateBagImpl_StatePtr.h"

namespace layout {
struct HashsetCachedEntry_StatePtr
{
    __int64 NextInChain;   // 0x00
    char pad08[0x8];
    StateBagImpl_StatePtr Value;   // 0x10
};   // 0x18
}
