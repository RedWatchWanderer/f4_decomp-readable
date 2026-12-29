// MovementActorAvoidanceParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPathingStreamWrite;
class MovementAvoidancePriority;

class MovementActorAvoidanceParameters
{
public:
    bool ShouldAvoidActor(unsigned int, const MovementAvoidancePriority &, unsigned int, const MovementAvoidancePriority &) const;
    bool ShouldAvoidActor(unsigned int, unsigned int) const;
    void AddActor(unsigned int);
    void Write(BSPathingStreamWrite &) const;
    void CopyTo(MovementActorAvoidanceParameters &) const;

    __declspec(align(8)) uint8_t Actors[0x18];   // BSTSmallArray<unsigned int,1>, 0x0
    unsigned int uiFlags;   // 0x18
};   // 0x20
