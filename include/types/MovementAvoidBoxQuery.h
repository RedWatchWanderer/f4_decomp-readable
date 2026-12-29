// MovementAvoidBoxQuery: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;   // 0x0
    float fRadius;   // 0x30
    float fHeightOffset;   // 0x34
    float fZAngle;   // 0x38
};   // 0x40
