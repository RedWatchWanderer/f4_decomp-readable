// PathingRequestSafeStraightLine: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequestClosePoint.h"

class TESObjectREFR;

class PathingRequestSafeStraightLine : public PathingRequestClosePoint
{
public:
    virtual ~PathingRequestSafeStraightLine();

    TESObjectREFR *pTarget;   // 0x188
};   // 0x190
