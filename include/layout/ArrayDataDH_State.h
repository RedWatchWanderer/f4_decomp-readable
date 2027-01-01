// Scaleform::ArrayDataDH<Scaleform::GFx::AS3::TR::State *,Scaleform::AllocatorDH<Scaleform::GFx::AS3::TR::State *,328>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct TR_State;

struct ArrayDataDH_State
{
    TR_State** Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x10];
};   // 0x20
}
