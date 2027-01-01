#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestinationPoint.h"

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    // src: PC_PDB_2019
    enum UPDATE_RESULT
    {
        NONE,
        FAILED,
        UPDATED,
    };

    virtual ~CombatPathDestination();
};
