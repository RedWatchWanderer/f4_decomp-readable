// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_CallbackList.h"

namespace layout {
struct BSTScatterTableEntry_BSFixedString_CallbackList
{
    char pad00[0x8];
    BSTSmartPointer_CallbackList Value;   // 0x08
    BSTScatterTableEntry_BSFixedString_CallbackList* pNext;   // 0x10
};   // 0x18
}
