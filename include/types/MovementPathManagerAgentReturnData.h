// MovementPathManagerAgentReturnData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"

struct MovementPathManagerAgentReturnData
{
public:
    int eResult;   // 0x0
    BSPathingLocation FailureLocation;   // 0x8
    float fFailureRadius;   // 0x38
};   // 0x40
