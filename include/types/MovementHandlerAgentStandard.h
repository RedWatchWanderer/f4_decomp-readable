// MovementHandlerAgentStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementTweenerAgent.h"
#include "types/MovementAgent.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct IPipelineStageInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementTweenerAgentOutputData;
class MovementVector;
class NiPoint3;
class NiPoint3A;
namespace MovementLargeDelta { struct IdleSelectionData; }

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    enum STATE
    {
        SMOOTHING,
        SMOOTHING_TURN_IN_PLACE_UNUSED,
        PLAYING_ANIM,
        WAITING_FOR_ANIM,
        SMOOTHING_LOOKING_TO_ACTION_OR_GOAL,
        SMOOTHING_WAITING_FOR_STOP,
        SMOOTHING_RETURNING_FROM_ANIMATION,
        SMOOTHING_TURN_IN_PLACE_RETURNING_FROM_ANIMATION_UNUSED,
        PLAYING_OTHER_ANIM,
        STATE_COUNT,
    };

    struct StateData;

    MovementHandlerAgentStandard();
    virtual ~MovementHandlerAgentStandard();
    virtual IPipelineStageInterface *GetPipelineStageInterface(const BSFixedString &);
    virtual const BSFixedString &GetAgentType() const;
    static const BSFixedString &QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString &GetHandlerAgentType() const;
    virtual const BSFixedString &GetTweenerAgentType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    STATE QStateEnum() const;
    bool SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const float &, const bool, MovementLargeDelta::IdleSelectionData &);
private:
    void UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta &, const float, const float, const float, const bool, const bool, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    void UpdateLastFrameMovementDataBasedOnRequestedAnimation(float &, NiPoint3A &, NiPoint3A &) const;
    void PerformVectorDampening(const bool, const bool, const bool, const MovementHandlerUpdateDataSmallDelta &, const NiPoint3A &, const NiPoint3A &, const float &, const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, const float &, MovementVector &, NiPoint3A &);

public:
    StateData State;   // 0x30
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x80
};   // 0x90
