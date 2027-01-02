// MovementHandlerUpdateDataSmallDelta: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "BSTObjectArena.h"
#include "types/VelocityObstacle_ObstacleMovingSphere.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/VelocityObstacle_ObstaclePolygon.h"
#include "types/MovementVector.h"
#include "NiPoint3.h"



struct MovementHandlerUpdateDataSmallDelta
{
public:
    MovementHandlerUpdateDataSmallDelta(const MovementHandlerUpdateDataSmallDelta &);
    MovementHandlerUpdateDataSmallDelta(float);
    MovementHandlerUpdateDataSmallDelta();
    void Clear();
    bool GetDataForActionOrGoal(float &, float &) const;
    const MovementHandlerUpdateDataSmallDelta & operator=(const MovementHandlerUpdateDataSmallDelta &);
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32> MovingSphereObstacles;   // 0x0
    BSTObjectArena<VelocityObstacle::ObstaclePolygon,BSTObjectArenaScrapAlloc,32> PolygonObstacles;   // 0x40
    MovementVector Translation;   // 0x80
    NiPoint3 Angle;   // 0xa0
    bool bValidGoalData;   // 0xac
    float fPredictedGoalPathingDistance;   // 0xb0
    float fPredictedGoalSpeedAtGoal;   // 0xb4
    bool bPredictedGoalSoftGoalRadius;   // 0xb8
    bool bValidActionData;   // 0xb9
    float fDistanceUntilAction;   // 0xbc
    float fRequestedSpeedAtAction;   // 0xc0
    float fTimeDelta;   // 0xc4
    float fMaxAcceleration;   // 0xc8
    float fMaxDeceleration;   // 0xcc
    NiPoint3 MaxRotationSpeed;   // 0xd0
    float fAngleAcceleration;   // 0xdc
};   // size 0xe0

static_assert(sizeof(MovementHandlerUpdateDataSmallDelta) == 0xe0, "sizeof(MovementHandlerUpdateDataSmallDelta)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, MovingSphereObstacles) == 0x0, "offsetof(MovementHandlerUpdateDataSmallDelta, MovingSphereObstacles)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, PolygonObstacles) == 0x40, "offsetof(MovementHandlerUpdateDataSmallDelta, PolygonObstacles)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, Translation) == 0x80, "offsetof(MovementHandlerUpdateDataSmallDelta, Translation)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, Angle) == 0xa0, "offsetof(MovementHandlerUpdateDataSmallDelta, Angle)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, bValidGoalData) == 0xac, "offsetof(MovementHandlerUpdateDataSmallDelta, bValidGoalData)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fPredictedGoalPathingDistance) == 0xb0, "offsetof(MovementHandlerUpdateDataSmallDelta, fPredictedGoalPathingDistance)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fPredictedGoalSpeedAtGoal) == 0xb4, "offsetof(MovementHandlerUpdateDataSmallDelta, fPredictedGoalSpeedAtGoal)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, bPredictedGoalSoftGoalRadius) == 0xb8, "offsetof(MovementHandlerUpdateDataSmallDelta, bPredictedGoalSoftGoalRadius)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, bValidActionData) == 0xb9, "offsetof(MovementHandlerUpdateDataSmallDelta, bValidActionData)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fDistanceUntilAction) == 0xbc, "offsetof(MovementHandlerUpdateDataSmallDelta, fDistanceUntilAction)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fRequestedSpeedAtAction) == 0xc0, "offsetof(MovementHandlerUpdateDataSmallDelta, fRequestedSpeedAtAction)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fTimeDelta) == 0xc4, "offsetof(MovementHandlerUpdateDataSmallDelta, fTimeDelta)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fMaxAcceleration) == 0xc8, "offsetof(MovementHandlerUpdateDataSmallDelta, fMaxAcceleration)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fMaxDeceleration) == 0xcc, "offsetof(MovementHandlerUpdateDataSmallDelta, fMaxDeceleration)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, MaxRotationSpeed) == 0xd0, "offsetof(MovementHandlerUpdateDataSmallDelta, MaxRotationSpeed)");
static_assert(offsetof(MovementHandlerUpdateDataSmallDelta, fAngleAcceleration) == 0xdc, "offsetof(MovementHandlerUpdateDataSmallDelta, fAngleAcceleration)");
