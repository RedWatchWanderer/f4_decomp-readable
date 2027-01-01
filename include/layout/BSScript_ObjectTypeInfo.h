// BSScript::ObjectTypeInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"
#include "layout/BSTSmartPointer_ObjectTypeInfo.h"

namespace layout {
struct BSScript_ObjectTypeInfo
{
    char pad00[0x10];
    BSFixedString sName;   // 0x10
    BSTSmartPointer_ObjectTypeInfo pParentTypeInfo;   // 0x18
    char pad20[0x30];
    void* pData;   // 0x50
};   // 0x58
}
