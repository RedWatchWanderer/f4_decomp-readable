#pragma once
#include "f4_common.h"

class BSFixedString;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
class IMovementPlannerAgent { public:     virtual ~IMovementPlannerAgent();
    virtual const BSFixedString &GetPlannerAgentType() const;
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
 };
