// BSScript::MergedBoundScript: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_BoundScript.h"

namespace layout {
struct BSScript_MergedBoundScript
{
    BSTSmartPointer_BoundScript pkChildScript;   // 0x00
    BSTSmartPointer_BoundScript pkParentScript;   // 0x08
};   // 0x10
}
