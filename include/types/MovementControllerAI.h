// MovementControllerAI: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;
struct IMovementInterface;
struct IMovementState;
struct MovementHandlerOutputDataLargeDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerOutputData;

class MovementControllerAI
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString &, IMovementInterface &);
    virtual IMovementInterface *GetInterface(const BSFixedString &);
    virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
    virtual void UnregisterInterface(const BSFixedString &);
    virtual const IMovementState &QCurrentState() const;
    virtual void Init();
    virtual void UpdateSmallDelta(float, MovementHandlerOutputDataSmallDelta &, MovementTweenerOutputData &);
    virtual void UpdateLargeDelta(float, MovementHandlerOutputDataLargeDelta &);
    virtual void PreUpdateSmallDelta();
    virtual void PostUpdateSmallDelta();
};
