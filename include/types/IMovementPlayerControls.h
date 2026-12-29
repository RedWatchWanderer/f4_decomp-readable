// IMovementPlayerControls: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

struct PlayerControlsMovementData;

struct IMovementPlayerControls : public IMovementInterface
{
public:
    virtual ~IMovementPlayerControls();
    virtual void GetControllerOutput(const unsigned int, PlayerControlsMovementData &);
};   // 0x8
