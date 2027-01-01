// NiPointer<EquippedItemData>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class EquippedItemData;

namespace layout {
struct NiPointer_EquippedItemData
{
    ::EquippedItemData* m_pObject;   // 0x00
};   // 0x8
}
