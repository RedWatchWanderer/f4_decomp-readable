// CombatPath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "combat/CombatObject.h"
#include "combat/CombatPathController.h"
#include "shared/CombatFlagsT.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingAvoidNode;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class CombatPathingRequest;
class NiPoint3;

class CombatPath : public CombatObject
{
public:
    enum DIRECTION
    {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        DIRECTION_COUNT,
    };

    enum FLAGS
    {
        DESTINATION_UPDATED = 1,
        HAS_CHILD_PATH,
        CONTINUOUS = 8,
        QUERY = 0x10,
        STARTED = 0x20,
        SPEED_OFFSET = 0,
        SPEED_MASK = 7,
        PARAM_MASK = 0xfff8,
        FLAG_END = 0x200,
    };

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

    CombatPath(Actor *, CombatFlagsT<__int64>);
    CombatPath() : Flags(0) {}
    virtual ~CombatPath();
    virtual void Update();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QActor() const { return hActor; }
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QStarted() const;
    bool QFailed() const;
    bool QComplete() const;
    bool QBuilding() const;
    bool QWaiting() const;
    bool QQueued() const;
    bool QRetrying() const;
    bool QRequeuing() const;
    bool QBuilt() const;
    bool QPaused() const;
    bool QFinished() const;
    bool QFinishedBuilding() const;
    bool QFinishedQueuing() const;
    bool QStartedFollowing() const;
    bool QBuildingFailed() const;
    bool QActive() const;
    virtual void Queue();
    virtual void Start();
    void Build();
    void Stop();
    void StopImmediate();
    void Pause();
    void Suspend();
    void Resume();
    void Fail();
    void Restart();
    void Repath();
    bool QFlag(int aiFlag) const { return Flags.Check(aiFlag); }
    bool QFlags(int) const;
    void SetFlag(int, bool);
    void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool GetPathDestination(BSPathingLocation &) const;
    virtual void *GetPathDestination(unsigned int) = 0;
    float GetPathDistance() const;
    virtual bool GetPathDistance(float &) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3 &) const;
    CombatFlagsT<__int64> GetParameters() const;
    void AddAvoidNode(const BSPathingAvoidNode &);
    CombatPathController *GetPathController(unsigned int) const;
    void AddPathController(CombatPathController *);
    void RemovePathController(CombatPathController *);
    void StartPathControllers();
    void UpdatePathControllers();
    SPEED QSpeed() const;
    static float CalculateSpeed(Actor *, SPEED, DIRECTION);
    static float CalculateSpeed(Actor *, SPEED);
    float CalculateSpeed(SPEED) const;
    virtual void SetSpeed(SPEED);
    virtual void SetSpeed(float);
    void ResetSpeed();
    virtual void SetAccelerationDecelerationMult(float, float);
    static float GetNormalizedSpeed(SPEED);
    void SetSearchRadius(float);
    void SetSearchDistance(float);
    void SetRetryTime(float);
    float QRetryTime() const;
    virtual void *GetPathRequest(unsigned int) = 0;
    virtual CombatPathingRequest *GetRequest() const = 0;
    virtual BSPathingRequest *GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPath");
        return uiclassType;
    }
protected:
    void SetNormalizedSpeed(float);
    void GetSpeedName(char *, unsigned int) const;
    void UpdatePathState();
    virtual void BuildRequest(CombatFlagsT<__int64>);
    void UpdateRequest();
    bool UpdateCurrentRequest();
    bool CanRetryPath() const;
    bool StartRetryWaitTimer();
    void RetryPath();
    void RestartPath();
    void RestartInterruptedPath();
    void StartPath();
    bool StartQueuedPath();
    void StopMoving(float);
    void SetState(STATE);
    void SetLastState(STATE);
    STATE QState() const;
    STATE QInternalState() const { return eState; }
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest *CreateRequest() = 0;
    virtual CombatPathingRequest *CloneRequest() = 0;
public:
    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;
    friend class CombatPathUtilities;   // calls BuildRequest, which is protected

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x10
    STATE eState;   // 0x14
    STATE eLastState;   // 0x18
    SPEED eSpeed;   // 0x1c
    AITimer RetryTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
    NiPointer<CombatPathController> spPathController;   // 0x30
    CombatFlagsT<int> Flags;   // 0x38
};   // 0x40
