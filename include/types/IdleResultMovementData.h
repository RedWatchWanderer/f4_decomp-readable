// IdleResultMovementData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct IdleResultMovementData
{
public:
    __declspec(align(8)) uint8_t MovementData[0xd0];   // IdleMovementData, 0x0
    BSFixedString DynamicAnimationFilename;   // 0xd0
    unsigned int IdleFormID;   // 0xd8
};   // 0xe0
