// Functions of bspathfinding/MovementAgentPathFollowerFlight in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "IMovementState.h"
#include "NiPoint3A.h"
#include <float.h>

// @f4 0x142541490
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerFlight_ProcessUpdate {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// The movement queries take output vectors in slots 3, 4, 8 and 29.
// Slot 5 returns the speed as a float.
struct StateMethods {
  void *base[3];
  void (*GetPosition)(const IMovementState *, NiPoint3 &);
  void (*GetAngles)(const IMovementState *, NiPoint3 &);
  float (*GetSpeed)(const IMovementState *);
  void *otherSpeed[2];
  void (*GetLastRotationSpeed)(const IMovementState *, NiPoint3 &);
  void *speedQueries[20];
  void (*GetMaxAngles)(const IMovementState *, NiPoint3 &);
};
static inline const StateMethods *Queries(const IMovementState *state) {
  return *reinterpret_cast<const StateMethods *const *>(state);
}

class BSBezierCurve {
public:
  BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
  BSTArray<float, BSTArrayHeapAllocator> SamplesA;
  float QApproximateLength() const;
  void GetTangentAtDistance(float afDistance, NiPoint3 &arTangent) const;
  bool EndsAt(const NiPoint3 &point) const {
    unsigned count = PointsA.size;
    return count &&
           static_cast<const NiPoint3 *>(PointsA.data)[count - 1] == point;
  }
};

class BSPathingGoal {
public:
  float GetZAngle(const NiPoint3 &, float) const;
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};

class BSPathingStart {
public:
  BSPathingLocation Location;
  float Tangent;
};

struct BSPathingRequest {
  void *vtable;
  unsigned uiRefCount;
  BSPathingStart Start;
  BSPathingGoal Goal;
};

class BSPathingNode;
class BSVirtualPathingNode;
struct BSPathingSolution : BSIntrusiveRefCounted {
  BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>
      VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

class BSPathingFaceTarget {
public:
  bool HasFaceTarget() const;
  void ComputeTargetAngle(const IMovementState &arState,
                          NiPoint3 &arRetAngle) const;

  enum FACE_TARGET_TYPE : unsigned;
  FACE_TARGET_TYPE eType;
  NiPoint3 Point;
  float fAngle, fAngleToleranceCCW, fAngleToleranceCW;
};

struct MovementPlannerUpdateDataSmallDelta {
  float fTimeDelta;
};

class __declspec(align(16)) MovementVector {
public:
  NiPoint3A EulerAngles;
  float fSpeed;
  MovementVector() {}
  MovementVector(const NiPoint3 &direction, float speed) : fSpeed(speed) {
    EulerAngles.x = -atan2f(direction.z, direction.XYLength());
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(direction.x, direction.y);
  }
  MovementVector &operator=(const MovementVector &v) {
    _mm_store_ps(&EulerAngles.x, _mm_load_ps(&v.EulerAngles.x));
    fSpeed = v.fSpeed;
    return *this;
  }
};

template <class T> struct WeightedModifier {
  float fWeight;
  T Value;
  WeightedModifier(const T &value, float weight) { Set(value, weight); }
  void Set(const T &v, float weight = 1.0f) {
    fWeight = weight;
    Value = v;
  }
};

class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedModifier<MovementVector> Translation;
  WeightedModifier<NiPoint3> Angle;
};

class MovementAgentPathFollowerFlight {
public:
  void *base[2];
  const IMovementState *pMovementState;
  void *interfaces[7];
  struct StateData {
    unsigned ePathFollowerState;
    float fCurveDistanceTraveled;
  } State;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  float fApproximateSolutionDistance, fSolutionDistanceTraveled;
  unsigned uiCurPathNodeIndex, uiLastPathNodeIndex;
  BSBezierCurve Curve;
  unsigned MyID;
  class IMovementControllerRegisterInterface *pRegisterInterface;
  BSReadWriteLock Lock;
  BSPathingFaceTarget CurrentFaceTarget;

private:
  void NextCurve(const NiPoint3 &arMovementLocation, const NiPoint3 &);
  bool GetApproachingFaceGoal() const;
  void ProcessUpdate(const MovementPlannerUpdateDataSmallDelta &,
                     MovementPlannerAgentReturnDataSmallDelta &);
};

extern float fFlightBankScaleC_uValue_str;
// Direct state calls take the movement state first, outside the query table.
// GetDirectionVector writes the direction through its second argument.
extern void IMovementState_GetDirectionVector(const IMovementState *self, NiPoint3 &arRetVector,
                          bool abHeadingOnly);
// NormalizeSpeed returns a scalar for the translation vector.
extern float IMovementState_NormalizeSpeed(const IMovementState *self, float afSpeed);
// CanStrafe controls whether to check the face target.
extern bool IMovementState_CanStrafe(const IMovementState *self);
// IsAtGoalAngle compares the current heading with the requested heading.
extern bool IsAtGoalAngle_float_float(float aAngle, float aGoal);

namespace MovementUtils {
float ComputePitchFromVector(const NiPoint3 &aVector);
float ComputeHeadingFromVector(const NiPoint3 &aVector);
} // namespace MovementUtils

static inline float Clamp(float value, float minimum, float maximum) {
  if (value > maximum)
    value = maximum;
  else if (value < minimum)
    value = minimum;
  return value;
}
// src: PC_PDB_2019 0x142541490
void MovementAgentPathFollowerFlight::ProcessUpdate(
    const MovementPlannerUpdateDataSmallDelta &arUpdateData,
    MovementPlannerAgentReturnDataSmallDelta &arRetData) {
  const float speed = Queries(pMovementState)->GetSpeed(pMovementState);
  NiPoint3 movementDirection;
  IMovementState_GetDirectionVector(pMovementState, movementDirection, false);
  const bool lastCurve =
      (State.ePathFollowerState == 2 || State.ePathFollowerState == 3) ||
      (spRequest && Curve.EndsAt(spRequest->Goal.Location.Location));
  NiPoint3 targetAngles;
  Queries(pMovementState)->GetAngles(pMovementState, targetAngles);
  float goalAngle;
  bool faceGoal;
  if (!CurrentFaceTarget.HasFaceTarget() && spRequest &&
      (spRequest->Goal.Location.uiClientData & 12) == 4) {
    faceGoal = true;
    const BSPathingGoal &goal = spRequest->Goal;
    goalAngle = goal.GetZAngle(goal.Location.Location, FLT_MAX);
  } else {
    faceGoal = false;
    goalAngle = 0.0f;
  }
  if (spPath) {
    NiPoint3 currentLocation;
    Queries(pMovementState)->GetPosition(pMovementState, currentLocation);
    if (spPath->CurrentPathingNodes.size == 2 &&
        spRequest->Start.Location.Location ==
            spRequest->Goal.Location.Location) {
      State.ePathFollowerState = 3;
      return;
    }
    if ((State.ePathFollowerState == 2 || State.ePathFollowerState == 3) &&
        spRequest && spRequest->Goal.fNormalizedSpeedAtGoal == 0.0f) {
      movementDirection = spRequest->Goal.Location.Location - currentLocation;
      movementDirection.Unitize();
      if (State.ePathFollowerState == 2 &&
          IsAtGoalAngle_float_float(targetAngles.z, goalAngle))
        State.ePathFollowerState = 3;
    } else if (speed != 0.0f) {
      float delta = speed * arUpdateData.fTimeDelta;
      float distance = State.fCurveDistanceTraveled + delta;
      State.fCurveDistanceTraveled = distance;
      if (distance >= Curve.QApproximateLength() || !uiCurPathNodeIndex) {
        if (lastCurve && uiCurPathNodeIndex > 0) {
          if (faceGoal && !IsAtGoalAngle_float_float(targetAngles.z, goalAngle))
            State.ePathFollowerState = 2;
          else
            State.ePathFollowerState = 3;
        }
        State.fCurveDistanceTraveled = distance - delta;
        NextCurve(currentLocation, movementDirection);
        State.fCurveDistanceTraveled += delta;
      }
      Curve.GetTangentAtDistance(State.fCurveDistanceTraveled,
                                 movementDirection);
      movementDirection.Unitize();
      targetAngles.x =
          -MovementUtils::ComputePitchFromVector(movementDirection);
      targetAngles.z =
          MovementUtils::ComputeHeadingFromVector(movementDirection);
    }
  }
  arRetData.Translation = WeightedModifier<MovementVector>(
      MovementVector(movementDirection, IMovementState_NormalizeSpeed(pMovementState, speed)),
      1.0f);
  bool useBank = true;
  if (IMovementState_CanStrafe(pMovementState) || GetApproachingFaceGoal()) {
    if (CurrentFaceTarget.HasFaceTarget()) {
      targetAngles.x = targetAngles.y = 0;
      CurrentFaceTarget.ComputeTargetAngle(*pMovementState, targetAngles);
      useBank = false;
    } else if (faceGoal) {
      targetAngles = NiPoint3(0, 0, goalAngle);
      useBank = false;
    }
  }
  {
    NiPoint3 lastRotationSpeed;
    if (useBank) {
      Queries(pMovementState)
          ->GetLastRotationSpeed(pMovementState, lastRotationSpeed);
      targetAngles.y = -(lastRotationSpeed.z * fFlightBankScaleC_uValue_str);
    }
    NiPoint3 maxAngles;
    Queries(pMovementState)->GetMaxAngles(pMovementState, maxAngles);
    targetAngles.x = Clamp(targetAngles.x, -maxAngles.x, maxAngles.x);
    targetAngles.y = Clamp(targetAngles.y, -maxAngles.y, maxAngles.y);
    arRetData.Angle.Set(targetAngles);
  }
}
}   // namespace ns_MovementAgentPathFollowerFlight_ProcessUpdate
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
