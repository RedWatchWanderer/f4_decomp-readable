// IMovementSetPlayerControls: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

struct IMovementSetPlayerControls : public IMovementInterface
{
public:
    virtual ~IMovementSetPlayerControls();
    virtual void SetDampenAccelerationMultiplier(float);
};   // 0x8
