#pragma once
#include "f4_common.h"

class GridArray
{
public:
    virtual ~GridArray();

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)
};
