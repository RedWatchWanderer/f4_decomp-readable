// MovementHandlerAgentSpeedPassThrough: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentSpeedPassThrough : public MovementHandlerAgent
{
public:
    MovementHandlerAgentSpeedPassThrough();
    virtual const BSFixedString &GetAgentType() const;
    static const BSFixedString &QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
};   // 0x20
