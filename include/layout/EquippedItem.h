// EquippedItem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSEquipIndex.h"
#include "layout/BGSObjectInstance.h"
#include "layout/NiPointer_EquippedItemData.h"

class BGSEquipSlot;

namespace layout {
struct EquippedItem
{
    BGSObjectInstance Item;   // 0x00
    const ::BGSEquipSlot* pEquipSlot;   // 0x10
    BGSEquipIndex EquipIndex;   // 0x18
    char pad1c[0x4];
    NiPointer_EquippedItemData spData;   // 0x20
};   // 0x28
}
