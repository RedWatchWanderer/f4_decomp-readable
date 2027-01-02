// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "shared/bscoremath.h"

// @f4 0x1425682e0  bspathfinding/PathFollowerStateFollowToParameter.cpp:296
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class __declspec(align(16)) PathVector : public NiPoint3A {
public:
  PathVector() {}
  PathVector &operator=(const PathVector &v) {
    _mm_store_ps(&x, _mm_load_ps(&v.x));
    return *this;
  }
};

struct MovementParameters {
  virtual ~MovementParameters();
  virtual float GetMaxSpeed() const;
  long uiRefCount;
};
struct ParameterRef {
  MovementParameters *pPtr;
  ParameterRef(const ParameterRef &rhs) : pPtr(rhs.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  void reset() {
    if (pPtr) {
      MovementParameters *old = pPtr;
      pPtr = 0;
      if (!_InterlockedDecrement(&old->uiRefCount))
        delete old;
    }
  }
  ParameterRef &operator=(const ParameterRef &p) {
    MovementParameters *old = pPtr;
    if (p.pPtr != old) {
      if (p.pPtr)
        _InterlockedIncrement(&p.pPtr->uiRefCount);
      pPtr = p.pPtr;
      if (old && !_InterlockedDecrement(&old->uiRefCount))
        delete old;
    }
    return *this;
  }
};

// These calls pass the state in the first argument and dispatch speed through slot seven.
extern bool IMovementState_IsCharacterStateGroundBased(const IMovementState *self);
extern bool IMovementState_CanMoveVertical(const IMovementState *self);
extern float IMovementState_DenormalizeSpeed(const IMovementState *self, float afSpeed);
extern float IMovementState_GetMovementHeading(const IMovementState *self);
struct MovementStateMethods {
  void *beforeMaxSpeed[7];
  float (*GetMaxSpeed)(const IMovementState *);
};

struct BSPathingRequest {
  char requestData[0x83];
  unsigned char Goal_Location_uiClientData;
  char movementOptions[0xc];
  float Goal_fNormalizedSpeedAtGoal;
  char pathOptions[0x100 - 0x94];
  ParameterRef spDefaultParameters;
};

struct PathIdleData {
  char idleData[0x154];
  float fEndParameter;
};

struct IMovementSelectIdle {
  virtual void vf0();
  virtual void SelectIdle();
  virtual void RetrieveIdleData();
  virtual void PlayIdle();
  virtual void StopIdle();
  virtual void FlushIdle();
  virtual void IsWaitingForIdle();
  virtual void IsPlayingPathingInterruptibleIdle();
  virtual void ProjectToEnd(float afSpeed, float afDistance, const float *apParameter, float &arResult);
};
struct IMovementControllerRegisterInterface {
  virtual void vf0();
  virtual void RegisterInterface();
  virtual void vf2();
  virtual IMovementSelectIdle *GetInterface(const void *apType);
};

struct PathPoints {
  char allocator[0x10];
  unsigned iSize;
};
struct BSPathingSolution {
  char pathState[0x90];
  PathPoints CurrentPathingNodes;
};

struct PathFollowerStateUpdateData {
  PathVector CurrentLocation;
  PathVector CurrentEuler;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  IMovementState *rMovementState;
  IMovementControllerRegisterInterface *pRegisterInterface;
  PathVector *rCurrentPointOnPath;
  char fCurrentParameter[4];
  float fDistanceToGoal;
  float fTimeDelta;
};

struct MovementVector {
  PathVector EulerAngles;
  float speed;
};
struct WeightedMotion {
  float fWeight;
  MovementVector Value;
};
struct WeightedParameters {
  float fWeight;
  ParameterRef Value;
  WeightedParameters(const ParameterRef &p, float w) : fWeight(w), Value(p) {}
};
class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedMotion Translation;
  float Angle_fWeight;
  NiPoint3 Angle_Value;
  WeightedParameters spParameters;
  char timing[0x10];
  float fPredictedGoalPathingDistance, fPredictedGoalSpeedAtGoal, fDistanceUntilAction, fRequestedSpeedAtAction;
  bool bValidGoalData, bPredictedGoalSoftGoalRadius;
  unsigned char bValidActionData;
};
struct MovementTweenerAgentOutputData {
  NiPoint3 DeltaVector;
};

class ICheckEndReachedFunctor {
public:
  virtual ~ICheckEndReachedFunctor();
  virtual bool IsEndReached() const;
};

class IPathFollowerState {
public:
  enum PATH_FOLLOWER_STATE_RESULT { PATH_FOLLOWER_STATE_RESULT_CONTINUE = 0, PATH_FOLLOWER_STATE_RESULT_DONE = 1 };
  virtual ~IPathFollowerState();
};

namespace IPathFollowerStateUtils {
float GetDistanceToParameter(const PathFollowerStateUpdateData &arDataC, float afNextNodeParameter);
}

extern const float MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC;
extern const bool bPathFollowerTweenBackToPathCenter_uValue_str;
extern const __m128 DirectX_g_XMInfinity;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern const char IMovementSelectIdle_TypeString[];

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
  virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &arData,
                                            MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                            MovementTweenerAgentOutputData &arReturnTweenerData);

private:
  static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData &arData,
                                              bool &arbActorVectorToPathContributing,
                                              NiPoint3A &arRetDirection);

  __declspec(align(16)) NiPoint3A GoalPosition;
  const ICheckEndReachedFunctor *pEndReachedFunctor;
  // Only the stored pointer is read. The state keeps ownership throughout the update.
  PathIdleData *spAnimationAtEndParameter;
  float fNextNodeSpeed;
  float fNextNodeParameter;
  bool bActorVectorToPathContributing;
  bool bPassedParameterIsGoal;
  bool bNextNodeSpeedNormalized;
};

static __forceinline __m128 length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, t);
  t = _mm_shuffle_ps(t, t, 0x55);
  sq = _mm_add_ss(sq, t);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}

// src: PC_PDB_2019 0x1425682e0
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT
PathFollowerStateFollowPathToParameter::Update(const PathFollowerStateUpdateData &arData,
                                               MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                               MovementTweenerAgentOutputData &arReturnTweenerData) {
  PATH_FOLLOWER_STATE_RESULT status;
  if (pEndReachedFunctor && pEndReachedFunctor->IsEndReached())
    status = PATH_FOLLOWER_STATE_RESULT_DONE;
  else if (arData.spPath->CurrentPathingNodes.iSize > 0) {
    PathVector movementDirection;
    if (ComputeCurrentMovementDirection(arData, bActorVectorToPathContributing, movementDirection)) {
      float fnormalizedMaxSpeed = arData.spRequest->spDefaultParameters.pPtr->GetMaxSpeed();
      MovementVector desired;
      desired.speed = fnormalizedMaxSpeed;
      desired.EulerAngles.x = -atan2f(movementDirection.z, sqrtf(movementDirection.x * movementDirection.x +
                                                            movementDirection.y * movementDirection.y));
      desired.EulerAngles.y = 0;
      desired.EulerAngles.z = atan2f(movementDirection.x, movementDirection.y);
      WeightedMotion command;
      command.fWeight = 1.0f;
      command.Value = desired;
      arReturnPlannerData.Translation = command;
      WeightedParameters weighted(arData.spRequest->spDefaultParameters, 1.f);
      arReturnPlannerData.spParameters.fWeight = weighted.fWeight;
      arReturnPlannerData.spParameters.Value = weighted.Value;
      weighted.Value.reset();
      if (IMovementState_IsCharacterStateGroundBased(arData.rMovementState)) {
        NiPoint3 target = NiPoint3_INFINITY_POINT3;
        arReturnPlannerData.Angle_fWeight = .5f;
        arReturnPlannerData.Angle_Value = target;
      } else {
        arReturnPlannerData.Angle_fWeight = .5f;
        arReturnPlannerData.Angle_Value = NiPoint3(0.f, 0.f, arReturnPlannerData.Translation.Value.EulerAngles.z);
      }
      arReturnPlannerData.bValidGoalData = true;
      PathVector vectorToGoal;
      _mm_store_ps(&vectorToGoal.x, GoalPosition - *arData.rCurrentPointOnPath);
      if (!IMovementState_CanMoveVertical(arData.rMovementState))
        vectorToGoal.z = 0;
      float distance;
      if (bPassedParameterIsGoal)
        distance = _mm_cvtss_f32(length3(vectorToGoal));
      else
        distance = arData.fDistanceToGoal;
      arReturnPlannerData.fPredictedGoalPathingDistance = distance;
      arReturnPlannerData.fPredictedGoalSpeedAtGoal = IMovementState_DenormalizeSpeed(arData.rMovementState, arData.spRequest->Goal_fNormalizedSpeedAtGoal);
      arReturnPlannerData.bPredictedGoalSoftGoalRadius = (arData.spRequest->Goal_Location_uiClientData & 3) == 1;
      int parameterTarget = !bPassedParameterIsGoal || spAnimationAtEndParameter;
      arReturnPlannerData.bValidActionData = static_cast<unsigned char>(parameterTarget);
      if (arReturnPlannerData.bValidActionData) {
        arReturnPlannerData.fDistanceUntilAction =
            IPathFollowerStateUtils::GetDistanceToParameter(arData, fNextNodeParameter);
        arReturnPlannerData.fRequestedSpeedAtAction =
            bNextNodeSpeedNormalized ? IMovementState_DenormalizeSpeed(arData.rMovementState, fNextNodeSpeed) : fNextNodeSpeed;
      }
      float flastFrameMovementYaw = IMovementState_GetMovementHeading(arData.rMovementState);
      float fdeltaRequestToLastFrameYaw;
      if (movementDirection.x == 0 && movementDirection.y == 0)
        fdeltaRequestToLastFrameYaw = 3.1415927f;
      else {
        fdeltaRequestToLastFrameYaw = movementDirection.GetZAngleFromVector() - flastFrameMovementYaw;
        if (fdeltaRequestToLastFrameYaw > 3.1415927f)
          fdeltaRequestToLastFrameYaw = fmodf(fdeltaRequestToLastFrameYaw - -3.1415927f, 6.2831855f) - 3.1415927f;
        else if (fdeltaRequestToLastFrameYaw < -3.1415927f)
          fdeltaRequestToLastFrameYaw = fmodf(fdeltaRequestToLastFrameYaw - -3.1415927f, 6.2831855f) + 3.1415927f;
      }
      if (!bActorVectorToPathContributing && fabsf(fdeltaRequestToLastFrameYaw) < MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC && bPathFollowerTweenBackToPathCenter_uValue_str) {
        PathVector actorToPathVector;
        _mm_store_ps(&actorToPathVector.x, *arData.rCurrentPointOnPath - arData.CurrentLocation);
        actorToPathVector.z = 0;
        __m128 v = actorToPathVector;
        __m128 sq = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
        sq = _mm_add_ss(sq, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        sq = _mm_add_ss(sq, yz);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
        v = _mm_div_ps(v, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());

        float threshold = 0.033333335f / arData.fTimeDelta * 0.1f;
        v = _mm_and_ps(v, nonzero);
        v = _mm_and_ps(v, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
        length = _mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
        float magnitude = _mm_cvtss_f32(length);
        if (magnitude > threshold) {
          float fmaxDelta = (*reinterpret_cast<const MovementStateMethods *const *>(arData.rMovementState))
                            ->GetMaxSpeed(arData.rMovementState) *
                        0.033f * arData.fTimeDelta;
          magnitude = BSMIN(magnitude, fmaxDelta);
          v = _mm_mul_ps(v, _mm_set1_ps(magnitude));
          float vY = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
          float vX = _mm_cvtss_f32(v);
          v = _mm_shuffle_ps(v, v, 0xaa);
          arReturnTweenerData.DeltaVector.x = vX;
          arReturnTweenerData.DeltaVector.z = _mm_cvtss_f32(v);
          arReturnTweenerData.DeltaVector.y = vY;
        }
      }
      status = PATH_FOLLOWER_STATE_RESULT_CONTINUE;
      if (spAnimationAtEndParameter && arData.pRegisterInterface) {
        IMovementSelectIdle *query = arData.pRegisterInterface->GetInterface(IMovementSelectIdle_TypeString);
        if (query) {
          float speed = IMovementState_DenormalizeSpeed(arData.rMovementState, fnormalizedMaxSpeed);
          union {
            float result;
            unsigned bits;
          } projection;
          // Start with the largest finite float in case the query leaves the result untouched.
          projection.bits = 0x7f7fffff;
          query->ProjectToEnd(speed, arReturnPlannerData.fDistanceUntilAction,
                              &spAnimationAtEndParameter->fEndParameter, projection.result);
          if (projection.result < FLT_MAX) {
            __m128 delta =
                _mm_mul_ps(_mm_set1_ps((projection.result - speed) * arData.fTimeDelta), movementDirection);
            float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0x55));
            arReturnTweenerData.DeltaVector.x += _mm_cvtss_f32(delta);
            delta = _mm_shuffle_ps(delta, delta, 0xaa);
            arReturnTweenerData.DeltaVector.z += _mm_cvtss_f32(delta);
            arReturnTweenerData.DeltaVector.y += deltaY;
          }
        }
      }
    } else
      status = PATH_FOLLOWER_STATE_RESULT_DONE;
  } else
    status = PATH_FOLLOWER_STATE_RESULT_CONTINUE;
  return status;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
