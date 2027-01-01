// WorkbenchData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct WorkbenchData
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        NONE,
        CREATE_OBJECT,
        SMITHING_WEAPON,
        ENCHANTING,
        LEARN_ENCHANT_EFFECTS,
        ALCHEMY,
        ALCHEMY_EXPERIMENT,
        SMITHING_ARMOR,
        POWER_ARMOR_MOD,
        ROBOT_MOD,
        COUNT,
    };

    char cType;   // 0x0
};   // 0x1
