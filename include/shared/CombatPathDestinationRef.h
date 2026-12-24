#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathRefOffset.h"

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};
