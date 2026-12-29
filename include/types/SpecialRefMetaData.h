// SpecialRefMetaData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SpecialRefMetaData
{
public:
    bool GetFlag(int) const;

    unsigned int uiFlags;   // 0x0
    unsigned int uiLastSeenTime;   // 0x4
};   // 0x8
