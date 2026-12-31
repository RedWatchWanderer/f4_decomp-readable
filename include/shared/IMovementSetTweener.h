#pragma once
#include "f4_common.h"

class MovementCorrection;
// src: PC_PDB_2019 (IMovementSetTweener, reduced)
class IMovementSetTweener
{
public:
    virtual ~IMovementSetTweener();
    virtual bool SetupTweenerForNextAnim(const MovementCorrection &);
    virtual void ClearTweenerData();
    virtual void InitTweeningCorrection();
};
