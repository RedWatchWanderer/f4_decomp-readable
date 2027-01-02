// MovementHandlerAgentStorePlannerOutput: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "types/IMovementQueryDesiredDeltas.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
class NiPoint3;

class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas
{
public:
    struct StateData;

    MovementHandlerAgentStorePlannerOutput();
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString &GetAgentType() const;
    virtual unsigned char GetAgentSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual void UnregisterWithController();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual float GetDesiredMovementSpeed() const;
    virtual void GetDesiredMovementAngle(NiPoint3 &) const;
    virtual void GetDesiredAngle(NiPoint3 &) const;
private:
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);

public:
    StateData State;   // 0x30
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x60
};   // 0x70
