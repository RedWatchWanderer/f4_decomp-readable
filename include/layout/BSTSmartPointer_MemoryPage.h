// BSTSmartPointer<BSScript::MemoryPage,BSTSmartPointerAutoPtr>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSScript_MemoryPage;

struct BSTSmartPointer_MemoryPage
{
    BSScript_MemoryPage* pPtr;   // 0x00
};   // 0x8
}
