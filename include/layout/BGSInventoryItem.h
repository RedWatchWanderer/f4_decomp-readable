// BGSInventoryItem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_Stack.h"

class TESBoundObject;

namespace layout {
struct BGSInventoryItem
{
    ::TESBoundObject* pObject;   // 0x00
    BSTSmartPointer_Stack spStackData;   // 0x08
};   // 0x10
}
