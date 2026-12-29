// CellAttachDetachEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CellAttachDetachEvent
{
public:
    __declspec(align(8)) uint8_t rCell[0x8];   // TESObjectCELL &, 0x0
    int eType;   // 0x8
};   // 0x10
