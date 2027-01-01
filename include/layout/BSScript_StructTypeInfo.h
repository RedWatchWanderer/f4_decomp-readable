// BSScript::StructTypeInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"
#include "layout/BSTArray_StructVar.h"

namespace layout {
struct BSScript_StructTypeInfo
{
    char pad00[0x10];
    BSFixedString sName;   // 0x10
    char pad18[0x8];
    BSTArray_StructVar VariablesA;   // 0x20
    char pad38[0x30];
    int eLinkedValid;   // 0x68
    char pad6c[0x4];
};   // 0x70
}
