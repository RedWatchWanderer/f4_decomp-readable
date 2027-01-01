// BGSInventoryItem::Stack: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/BSTSmartPointer_Stack.h"

namespace layout {
struct BGSInventoryItem_Stack
{
    char pad00[0x10];
    BSTSmartPointer_Stack spNextStack;   // 0x10
    BSTSmartPointer_ExtraDataList spExtra;   // 0x18
    unsigned int uiCount;   // 0x20
    unsigned short usFlags;   // 0x24
    char pad26[0x2];
};   // 0x28
}
