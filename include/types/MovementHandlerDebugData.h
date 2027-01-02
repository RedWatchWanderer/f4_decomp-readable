// MovementHandlerDebugData: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"



struct MovementHandlerDebugData
{
public:
    float fMovementSpeedCommand;   // 0x0
    float fMovementDirectionCommand;   // 0x4
    float fAngleCommand;   // 0x8
    float fTimeDelta;   // 0xc
    float fMovementSpeedOutput;   // 0x10
    NiPoint3 RotationSpeedOutput;   // 0x14
    NiPoint3 MovementRotationOutput;   // 0x20
};   // size 0x2c

static_assert(sizeof(MovementHandlerDebugData) == 0x2c, "sizeof(MovementHandlerDebugData)");
static_assert(offsetof(MovementHandlerDebugData, fMovementSpeedCommand) == 0x0, "offsetof(MovementHandlerDebugData, fMovementSpeedCommand)");
static_assert(offsetof(MovementHandlerDebugData, fMovementDirectionCommand) == 0x4, "offsetof(MovementHandlerDebugData, fMovementDirectionCommand)");
static_assert(offsetof(MovementHandlerDebugData, fAngleCommand) == 0x8, "offsetof(MovementHandlerDebugData, fAngleCommand)");
static_assert(offsetof(MovementHandlerDebugData, fTimeDelta) == 0xc, "offsetof(MovementHandlerDebugData, fTimeDelta)");
static_assert(offsetof(MovementHandlerDebugData, fMovementSpeedOutput) == 0x10, "offsetof(MovementHandlerDebugData, fMovementSpeedOutput)");
static_assert(offsetof(MovementHandlerDebugData, RotationSpeedOutput) == 0x14, "offsetof(MovementHandlerDebugData, RotationSpeedOutput)");
static_assert(offsetof(MovementHandlerDebugData, MovementRotationOutput) == 0x20, "offsetof(MovementHandlerDebugData, MovementRotationOutput)");
