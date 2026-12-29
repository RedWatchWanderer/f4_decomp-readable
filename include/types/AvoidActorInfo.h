// AvoidActorInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/MovementAvoidancePriority.h"

class BSPathingStreamRead;

struct AvoidActorInfo
{
public:
    void Read(BSPathingStreamRead &);

    NiPoint3 CurrentLocation;   // 0x0
    NiPoint3 AvoidNodeLocation;   // 0xc
    NiPoint3 MovementDirection;   // 0x18
    MovementAvoidancePriority Priority;   // 0x24
    unsigned int iActorID;   // 0x2c
    float fActorRadius;   // 0x30
    float fTimeSinceLastCheck;   // 0x34
    float fMovementSpeed;   // 0x38
    bool bTriggerRepath;   // 0x3c
};   // 0x40
