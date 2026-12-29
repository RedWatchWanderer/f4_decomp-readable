// PathingRequestFlyHover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "types/PathingRequestFly.h"

class BSPathingGoal;

class PathingRequestFlyHover : public PathingRequestFly
{
public:
    virtual ~PathingRequestFlyHover();

    NiPoint3 HoverLocation;   // 0x160
    BSTArray<BSPathingGoal,BSTArrayHeapAllocator> ProspectiveGoalsA;   // 0x170
};   // 0x188
