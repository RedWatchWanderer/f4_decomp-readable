// RangeFollowerInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"

class BGSSaveGameBuffer;

class RangeFollowerInfo
{
public:
    void SaveGame(BGSSaveGameBuffer *) const;

    AITimeStamp fExpiration;   // 0x0
    int iGroup;   // 0x4
    float fRelativeRowSpacing;   // 0x8
    float fAbsoluteRowSpacing;   // 0xc
    float fNormalizedSideOffset;   // 0x10
};   // 0x14
