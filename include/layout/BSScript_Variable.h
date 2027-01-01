// BSScript::Variable: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSScript_Variable
{
    char pad00[0x8];
    unsigned __int64 uiValue;   // 0x08
};   // 0x10
}
