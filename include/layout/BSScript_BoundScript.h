// BSScript::BoundScript: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"

namespace layout {
struct BSScript_BoundScript
{
    char pad00[0x8];
    BSFixedString sType;   // 0x08
    char pad10[0x8];
};   // 0x18
}
