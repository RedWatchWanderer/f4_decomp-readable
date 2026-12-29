// UnreachableLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "types/BGSWorldLocation.h"

class UnreachableLocation
{
public:
    BGSWorldLocation Location;   // 0x0
    AITimeStamp fTimeStamp;   // 0x18
};   // 0x20
