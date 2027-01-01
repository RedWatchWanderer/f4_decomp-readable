// BSScript::NF_util::NativeFunctionBase: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Internal_VDescTable.h"

namespace layout {
struct NF_util_NativeFunctionBase
{
    char pad00[0x30];
    Internal_VDescTable kDescTable;   // 0x30
    char pad40[0x1];
    bool bCallableFromTasklet;   // 0x41
    char pad42[0x2];
    unsigned int uiUserFlags;   // 0x44
    char pad48[0x8];
};   // 0x50
}
