// BGSActorCellEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSActorEvent.h"

struct BGSActorCellEvent : public BGSActorEvent
{
public:
    unsigned int uiCellID;   // 0x4
    int eType;   // 0x8
};   // 0xc
