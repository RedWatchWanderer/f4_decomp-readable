// Workshop::WorkshopMenuNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_WorkshopMenuNode.h"

class BGSConstructibleObject;
class BGSKeyword;

namespace layout {
struct Workshop_WorkshopMenuNode
{
    ::BGSKeyword* pFilterKeyword;   // 0x00
    Workshop_WorkshopMenuNode* pParent;   // 0x08
    BSTArray_WorkshopMenuNode ChildA;   // 0x10
    ::BGSConstructibleObject* pRecipe;   // 0x28
    char pad30[0x14];
    unsigned short uiRow;   // 0x44
    unsigned short uiColumn;   // 0x46
    bool bSelected;   // 0x48
    char pad49[0x7];
};   // 0x50
}
