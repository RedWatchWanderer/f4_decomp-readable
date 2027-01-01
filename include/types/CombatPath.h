// CombatPath: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/CombatObject.h"

class BSPathingLocation;
class BSPathingRequest;
class CombatPathingRequest;
class NiPoint3;

class CombatPath : public CombatObject
{
public:
    // src: PC_PDB_2019
    enum STATE
    {
        NONE,
        BUILDING,
        FOLLOWING,
        RETRYING,
        PAUSED,
        COMPLETED,
        FAILED,
        QUEUED,
        BUILT,
        REQUEUING,
        STATE_COUNT,
    };

    // src: PC_PDB_2019
    enum SPEED
    {
        SPEED_NONE,
        SPEED_WALK,
        SPEED_FAST_WALK,
        SPEED_JOG,
        SPEED_SLOW_RUN,
        SPEED_RUN,
        SPEED_FAST_RUN,
        SPEED_SPRINT,
        SPEED_COUNT,
    };

    // src: PC_PDB_2019
    enum DIRECTION
    {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        DIRECTION_COUNT,
    };

    virtual ~CombatPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation &) const;
    virtual void *GetPathDestination(unsigned int);
    virtual bool GetPathDistance(float &) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3 &) const;
    virtual void SetSpeed(int);
    virtual void SetSpeed(float);
    virtual void SetAccelerationDecelerationMult(float, float);
    virtual void *GetPathRequest(unsigned int);
    virtual CombatPathingRequest *GetRequest() const;
    virtual BSPathingRequest *GetPathingRequest() const;
    virtual unsigned int GetPathType() const;
    virtual unsigned int GetRequestType() const;
    virtual void BuildRequest(void *);   // CombatFlagsT<__int64> by value
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual bool StartRequest();
    virtual bool QueueRequest();
    virtual bool BuildPath();
    virtual CombatPathingRequest *CreateRequest();
    virtual CombatPathingRequest *CloneRequest();
};
