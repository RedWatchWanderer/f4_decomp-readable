// QUEST_STAGE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct QUEST_STAGE_DATA
{
public:
    // src: PC_PDB_2019
    enum FLAGS
    {
        DONE = 1,
        START_UP,
        SHUT_DOWN = 4,
        KEEP_INSTANCE = 8,
    };

    unsigned short usIndex;   // 0x0
    unsigned char ucFlags;   // 0x2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetFlag(int, bool);
};   // 0x4
