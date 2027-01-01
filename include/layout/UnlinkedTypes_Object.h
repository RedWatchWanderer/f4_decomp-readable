// BSScript::UnlinkedTypes::Object: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"

namespace layout {
struct UnlinkedTypes_Object
{
    char pad00[0xc0];
    BSFixedString sName;   // 0xc0
    char padc8[0x178];
};   // 0x240
}
