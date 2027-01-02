// BSPathingRequest: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "NiPointer.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingSearchParameters.h"
#include "types/BSPathingAvoidNode.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingRestrictions.h"
#include "types/BSPathingStart.h"
#include "types/MeanderSettingsData.h"
#include "types/MovementActorAvoidanceParameters.h"

struct BSPathSmootherRayCastParams;
class BSPathingActorAttributes;
class BSPathingAvoidNodeArray;
struct BSPathingFaceTarget;
class BSPathingLocation;
class BSPathingLockData;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct FindTriangleForLocationFilter;
class IDebugText;
class IMovementParameters;
class IPathBuilderTracker;
class NiPoint3;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    BSPathingRequest(const BSPathingRequest &);
    BSPathingRequest();
    virtual ~BSPathingRequest();
    static void InitSDM();
    static void KillSDM();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest *) const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void CheckValid() const;
    bool QRequiresHavok() const;
    void SetRequiresHavok(bool);
    bool QProcessSynchronously() const;
    void SetProcessSynchronously(bool);
    bool QAllowUnattachedCell() const;
    void SetAllowUnattachedCell(bool);
    bool QMustQueue() const;
    void SetMustQueue(bool);
    void SetOrigin(const BSPathingLocation &);
    BSPathingLocation &GetOrigin();
    const BSPathingLocation &GetOrigin() const;
    void ClearOriginTriangleData();
    bool ResolveOriginNavMeshInfo();
    bool ResolveOriginNavMeshInfo(FindTriangleForLocationFilter &);
    bool ResolveOriginToClosestNavmeshAndTriangle();
    bool ResolveOriginToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &);
    void SetDestination(const BSPathingLocation &);
    void SetNoDestination();
    BSPathingLocation &GetDestination();
    const BSPathingLocation &GetDestination() const;
    void ClearDestinationTriangleData();
    bool ResolveDestinationNavMeshInfo();
    bool ResolveDestinationNavMeshInfo(FindTriangleForLocationFilter &);
    bool ResolveDestinationToClosestNavmeshAndTriangle();
    bool ResolveDestinationToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &);
    void SetActorRadius(float);
    float GetActorRadius() const { return ActorAttributes.fRadius; }
    void SetActorHeight(float);
    float GetActorHeight() const;
    void SetActorFloatHeight(float);
    float GetActorFloatHeight() const;
    void SetGoalZDelta(float);
    float GetGoalZDelta() const;
    void SetTargetRadius(float);
    float GetTargetRadius() const;
    void SetCenterRadius(const NiPoint3 &, float);
    float GetCenterRadius() const;
    const NiPoint3 &GetCenter() const;
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &);
    const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &GetActorLockData() const;
    void SetGoalAngleToFace(float, float);
    void SetGoalPointToFace(const NiPoint3 &, float);
    void SetGoalAngleTolerance(float);
    void ClearGoalFaceTarget();
    bool GetFaceTargetAtGoal() const;
    float GetGoalAngleToFace(float) const;
    bool HasGoalAngleToFace() const;
    void SetNormalizedSpeedAtGoal(float);
    float QNormalizedSpeedAtGoal() const;
    void SetStartsMoving(bool);
    bool QStartsMoving() const;
    NiPointer<BSPathingAvoidNodeArray> &GetAvoidNodeArray();
    const NiPointer<BSPathingAvoidNodeArray> &GetAvoidNodeArray() const;
    void SetAvoidNodeArray(const NiPointer<BSPathingAvoidNodeArray> &);
    void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE);
    unsigned char QTraversalFlags() const;
    void SetTraversalFlags(const unsigned char);
    bool GetAllowIncompletePath() const { return SearchParameters.QFlag(BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH); }
    void SetAllowIncompletePath(bool);
    bool QUsePreferredPath() const;
    void SetUsePreferredPath(bool);
    bool QAvoidPreferredPath() const;
    void SetAvoidPreferredPath(bool);
    float GetPreferredTriangleCost() const;
    void SetPreferredTriangleCost(float);
    bool GetSoftGoalRadius() const;
    void SetSoftGoalRadius(bool);
    bool GetGoalHeightFixed() const;
    void SetGoalHeightFixed(bool);
    bool QCantOpenDoors() const;
    void SetCantOpenDoors(bool);
    bool GetCanWalk() const;
    void SetCanWalk(bool);
    bool GetCanSwim() const;
    void SetCanSwim(bool);
    bool GetCanFly() const;
    void SetCanFly(bool);
    bool GetCanFloat() const;
    void SetCanFloat(bool);
    bool GetCanJump() const;
    void SetCanJump(bool);
    bool GetWaitIfPlayerWaits() const;
    void SetWaitIfPlayerWaits(bool);
    void SetInitialPathHeading(float);
    void ClearInitialPathHeading();
    bool GetFirstTangentUsesHeading() const;
    float GetInitialPathHeading() const;
    bool GetGoDirectIfPathingFails() const;
    void SetGoDirectIfPathingFails(bool);
    bool GetCanShortcut() const;
    void SetCanShortcut(bool);
    bool GetIgnoreSmoothingIfFails() const;
    void SetIgnoreSmoothingIfFails(bool);
    bool GetResolveGoalToClosestValidLoc() const;
    void SetResolveGoalToClosestValidLoc(bool);
    bool GetIgnoreLocks() const;
    void SetIgnoreLocks(bool);
    unsigned short GetRetryCount() const;
    void SetRetryCount(unsigned short);
    bool GetFailIfGoalOccupied() const;
    void SetFailIfGoalOccupied(bool);
    void SetDefaultParameters(const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> &);
    const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> &QDefaultParameters() const;
    void SetFaceTarget(const BSPathingFaceTarget &);
    MovementActorAvoidanceParameters &QActorAvoidanceParameters();
    const MovementActorAvoidanceParameters &QActorAvoidanceParameters() const;
    BSPathingActorAttributes &QActorAttributes();
    const BSPathingActorAttributes &QActorAttributes() const;
    void SetActorAvoidanceParametersAllActors();
    void SetActorAvoidanceParametersNoActor();
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int);
    virtual void PrintDebugText(IDebugText *) const;
    static float GetDefaultRadius();
    static float GetDefaultHeight();
    const BSPathingStart &QStart() const { return Start; }
    const BSPathingGoal &QGoal() const;
    void GetSmoothingParameters(BSPathSmootherRayCastParams &) const;
    void SetTangentSmoothingFactor(float);
    float GetTangentSmoothingFactor() const;
    void SetPathBuilderTracker(IPathBuilderTracker &);
    IPathBuilderTracker &GetPathBuilderTracker() const;
    bool IsValid() const;
    void SetDisableRepathing(bool);
    bool QDisableRepathing() const;
    void SetStaticPathing(bool);
    bool QStaticPathing() const;
    void SetSkipRepathRestrictions(bool);
    bool QSkipRepathRestrictions() const;
    void SetAllowWarpOnConsecutiveFailure(bool);
    bool QAllowWarpOnConsecutiveFailure() const;
    void SetPathAsLargeCreature(bool);
    bool GetLargeCreature() const;
    void AddOptionalStart(const BSPathingLocation &, bool, float, const bool);
    const BSTArray<BSPathingStart, BSTArrayHeapAllocator> &GetOptionalStartArray() const;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> &GetOptionalStartArray();
    void SetShouldMotionCorrectStartIdle(bool);
    bool QShouldMotionCorrectStartIdle() const;
    void SetRequiresPathStartIdle(bool);
    bool QRequiresPathStartIdle() const;
    void SetDisablePathEndIdle(bool);
    bool QDisablePathEndIdle() const;
    void SetMeanderSettings(const MeanderSettingsData &);
    MeanderSettingsData &QMeanderSettings();
    virtual bool UpdateRequest();
    BSPathingRequest &operator=(const BSPathingRequest &);

    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    BSPathingRestrictions Restrictions;   // 0x98
    BSPathingSearchParameters SearchParameters;   // 0xb0
    BSPathingActorAttributes ActorAttributes;   // 0xc0
    MovementActorAvoidanceParameters ActorAvoidanceParameters;   // 0xe0
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;   // 0x100
    MeanderSettingsData MeanderSettings;   // 0x108
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;   // 0x120
    bool bShouldMotionCorrectStartIdle;   // 0x138
    bool bRequiresPathStartIdle;   // 0x139
    bool bDisablePathEndIdle;   // 0x13a
};   // 0x140
