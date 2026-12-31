#pragma once
#include "f4_common.h"

class BSFixedString;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
class IMovementHandlerAgent { public:     virtual ~IMovementHandlerAgent();
    virtual const BSFixedString &GetHandlerAgentType() const;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);


public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QPipelineStage();
};
