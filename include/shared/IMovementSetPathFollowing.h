#pragma once
#include "f4_common.h"

class IMovementSetPathFollowing {
public:
    virtual ~IMovementSetPathFollowing();
    virtual int StopMoving(int);
};
