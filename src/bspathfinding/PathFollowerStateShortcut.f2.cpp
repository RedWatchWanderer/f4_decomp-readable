// Functions of bspathfinding/PathFollowerStateShortcut in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>

// @f4 0x142569550  bspathfinding/PathFollowerStateShortcut.cpp:252
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 &operator*=(float a) {
    x *= a;
    y *= a;
    z *= a;
    return *this;
  }
  float length() const { return sqrtf(x * x + y * y + z * z); }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A(float a, float b, float c) : NiPoint3(a, b, c) {}
  NiPoint3A operator+(const NiPoint3A &p) const {
    NiPoint3A sum;
    _mm_store_ps(&sum.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    return sum;
  }
  NiPoint3A &operator=(const NiPoint3A &p) {
    _mm_store_ps(&x, _mm_load_ps(&p.x));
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
struct BSPathingRequest {
  char requestData[0x83];
  unsigned char Goal_Location_uiClientData;
  char pathOptions[0x7c];
  ParameterRef spDefaultParameters;
};
struct PathKnot {
  NiPoint3 Location_Location;
  char pathData[60];
};
struct BSPathingSolution {
  char pathState[0x90];
  PathKnot *CurrentPathingNodes_pBuffer;
};
struct PathFollowerStateUpdateData {
  NiPoint3A CurrentLocation, CurrentEuler;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
};
struct MovementVector {
  NiPoint3A EulerAngles;
  float speed;
};
struct WeightedMotion {
  float fWeight;
  MovementVector Value;
};
struct WeightedParameters {
  float fWeight;
  ParameterRef Value;
  WeightedParameters(const ParameterRef &p, float w)
      : fWeight(w), Value(p) {}
};
struct MovementPlannerAgentReturnDataSmallDelta {
  WeightedMotion Translation;
  float Angle_fWeight;
  NiPoint3 Angle_Value;
  WeightedParameters spParameters;
  char timing[0x10];
  float fPredictedGoalPathingDistance, fPredictedGoalSpeedAtGoal;
  char movementState[8];
  bool bValidGoalData, bPredictedGoalSoftGoalRadius;
};
extern const float real_3f800000;
extern float fMaxArrivalDistanceSC;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
struct PathFollowerStateShortcut {
  virtual ~PathFollowerStateShortcut();
  char followerState[0x10];
  float fNextTraceTime;
  unsigned uiCurrentPathNodeIndex, uiCurrentTraceNodeIndex;
  bool bCanShortcut;
  virtual int Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &);
};
extern bool PathFollowerStateShortcut_UpdateCanShortcut(PathFollowerStateShortcut *, const PathFollowerStateUpdateData &);
// src: RTTI identifies PathFollowerStateShortcut.
int PathFollowerStateShortcut::Update(const PathFollowerStateUpdateData &arData,
                                             MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData) {
  enum StateUpdate { Continue, Handled };
  StateUpdate handled = Continue;
  PathFollowerStateShortcut_UpdateCanShortcut(this, arData);
  const NiPoint3A origin = arData.CurrentLocation + NiPoint3A(0, 0, 128);
  const PathKnot *knot = arData.spPath->CurrentPathingNodes_pBuffer + uiCurrentTraceNodeIndex;
  if (knot) {
    NiPoint3 direction = (knot->Location_Location + NiPoint3(0, 0, 128)) - origin;
    float distance = direction.length();
    if (distance > 0.f) {
      direction *= 1.f / distance;
      float speed = arData.spRequest->spDefaultParameters.pPtr->GetMaxSpeed();
      if (bCanShortcut) {
        if (distance <= fMaxArrivalDistanceSC) {
          handled = Handled;
          bCanShortcut = false;
        }
        arReturnPlannerData.fPredictedGoalPathingDistance = distance;
        arReturnPlannerData.fPredictedGoalSpeedAtGoal = 0;
        const bool specialMode = (arData.spRequest->Goal_Location_uiClientData & 3) == 1;
        arReturnPlannerData.bValidGoalData = true;
        arReturnPlannerData.bPredictedGoalSoftGoalRadius = specialMode;
      } else {
        speed = 0;
        handled = Handled;
        arReturnPlannerData.bValidGoalData = false;
      }
      MovementVector desired;
      desired.speed = speed;
      desired.EulerAngles.x = -atan2f(direction.z, sqrtf(direction.x * direction.x +
                                                    direction.y * direction.y));
      desired.EulerAngles.y = 0;
      desired.EulerAngles.z = atan2f(direction.x, direction.y);
      WeightedMotion command;
      command.fWeight = real_3f800000;
      command.Value = desired;
      arReturnPlannerData.Translation = command;
    }
  }
  WeightedParameters weighted(arData.spRequest->spDefaultParameters, 1.f);
  arReturnPlannerData.spParameters.fWeight = weighted.fWeight;
  arReturnPlannerData.spParameters.Value = weighted.Value;
  weighted.Value.reset();
  NiPoint3 target = NiPoint3_INFINITY_POINT3;
  arReturnPlannerData.Angle_fWeight = .5f;
  arReturnPlannerData.Angle_Value = target;
  return handled;
}
