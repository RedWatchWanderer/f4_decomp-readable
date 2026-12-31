#pragma once
#include "f4_common.h"

class BSFixedString;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;
class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
    virtual const BSFixedString &GetTweenerAgentType() const;
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QPipelineStage();
};
