// BSScript::PropertyTypeInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSScript_PropertyTypeInfo
{
    char pad00[0x30];
    unsigned int uiAutoVarIndex;   // 0x30
    char pad34[0xc];
};   // 0x40
}
