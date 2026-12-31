#pragma once
#include "f4_common.h"

class BSFixedString;
class NiPoint3A;
class BSPathingLocation;
class BSPathingNode;
class NiPoint3;
class IMovementQueryPathFollowing { public:
    // src: PC_PDB_2019
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT
    {
        TIPR_NOT_TURNING,
        TIPR_TURNING_TO_START_PATH,
        TIPR_TURNING_WHILE_ON_PATH,
        TIPR_TURNING_TO_END_PATH,
        TIPR_TURNING_TO_FACE_TARGET,
    };

private:
public:     virtual ~IMovementQueryPathFollowing();
    virtual bool QLastGoalReached() const;
    virtual bool QLastPathInterrupted() const;
    virtual float QCurrentPathParameter() const;
    virtual bool IsPathing() const;
    virtual bool IsMoving() const;
    virtual bool GetCurrentRequest(void *) const;   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> &
    virtual bool GetCurrentPath(void *) const;   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> &
    virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const;
    virtual bool GetDistanceToCurrentGoal(float &) const;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3 &) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float, NiPoint3 &, NiPoint3 &) const;
    virtual bool CalculateMaximumSpeedToFollowPath(const float, const float, const float, const float, const float, const float, float &) const;
    virtual bool FindPointOnPath(float, NiPoint3A &) const;
    virtual bool FindPointOnPath(float, NiPoint3A &, NiPoint3A &, float &) const;
    virtual bool FindClosestPointOnPath(const NiPoint3A &, float &, NiPoint3A &, NiPoint3A &) const;
    virtual bool GetDistanceToParameter(float, float &) const;
    virtual bool GetDistanceToStoppingPoint(float &) const;
    virtual bool GetStoppingPoint(NiPoint3A &, float &) const;
    virtual bool GetNextAction(void *, float &, BSPathingLocation &) const;   // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> &
    virtual int GetNumNodesRemaining() const;
    virtual const BSPathingNode *GetNextNode() const;
    virtual const BSPathingNode *GetLastNode() const;
    virtual unsigned int GetLastNodeIndex() const;
    virtual bool IterateOverNextNodes(void *) const;   // IMovementQueryPathFollowing::INodeVisitor &
    virtual bool GetCurrentPathDirection(NiPoint3A &) const;
    virtual int IsPathFollowerTurningInPlace() const;
    virtual void RecalculateNextActionNode(float);


public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
    bool FindPointOnPath(float, NiPoint3A &, NiPoint3A &) const;
    bool FindClosestPointOnPath(const NiPoint3A &, NiPoint3A &, NiPoint3A &) const;
};
