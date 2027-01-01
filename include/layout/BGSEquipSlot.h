// BGSEquipSlot: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BGSEquipSlot.h"

namespace layout {
struct ActorValueInfo;

struct BGSEquipSlot
{
    char pad00[0x20];
    BSTArray_BGSEquipSlot ParentSlotA;   // 0x20
    unsigned int uiFlags;   // 0x38
    char pad3c[0x4];
    ActorValueInfo* pConditionActorValue;   // 0x40
};   // 0x48
}
