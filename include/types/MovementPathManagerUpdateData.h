// MovementPathManagerUpdateData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct MovementPathManagerUpdateData
{
public:
    // src: PC_PDB_2019
    enum UPDATE_TYPE
    {
        SMALL_DELTA_UPDATE,
        LARGE_DELTA_UPDATE,
    };

    float fTimeDelta;   // 0x0
    int eUpdateType;   // 0x4
};   // 0x8
