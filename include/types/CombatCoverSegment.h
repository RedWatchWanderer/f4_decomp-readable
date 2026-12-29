// CombatCoverSegment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CombatCoverLocation;

class CombatCoverSegment
{
public:
    void SetData(float, float, CombatCoverLocation *);

    CombatCoverLocation *pCoverLocation;   // 0x0
    float fStart;   // 0x8
    float fEnd;   // 0xc
};   // 0x10
