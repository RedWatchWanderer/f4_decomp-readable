// BGSInventoryItem::Stack::Flag
// src: PC_PDB_2019
#pragma once

namespace BGSInventoryItem_Stack_Flag
{
    enum Flag
    {
        INV_SLOT_INDEX_1,
        INV_SLOT_INDEX_2,
        INV_SLOT_INDEX_3,
        INV_EQUIP_STATE_LOCKED,
        INV_SHOULD_EQUIP,
        INV_TEMPORARY,
        INV_SLOT_MASK = 7,
    };
}
