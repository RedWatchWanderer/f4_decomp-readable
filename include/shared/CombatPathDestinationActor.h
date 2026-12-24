#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestinationRef.h"

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};
