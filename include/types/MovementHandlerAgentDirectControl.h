// MovementHandlerAgentDirectControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentDirectControl : public MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgentDirectControl();
    static const BSFixedString &QClassAgentType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);

    __declspec(align(8)) uint8_t State[0x28];   // MovementHandlerAgentDirectControl::StateData, 0x20
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x48
    BSReadWriteLock Lock;   // 0x50
    NiPoint3 TargetMovementDirectionEuler;   // 0x58
    float fTargetMovementSpeedMult;   // 0x64
    NiPoint3 TargetMovementRotationSpeedMult;   // 0x68
};   // 0x78
