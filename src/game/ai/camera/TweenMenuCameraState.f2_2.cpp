// Functions of game/ai/camera/TweenMenuCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141256120
namespace ns_TweenMenuCameraState_UpdateInterpolation {
struct NiPoint2 {
  float x, y;
  NiPoint2 operator-(const NiPoint2 &b) const {
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
  }
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
  float SqrLength() const { return x * x + y * y; }
  bool operator==(const NiPoint2 &b) const { return x == b.x && y == b.y; }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern float appTimer_fRealTimeDelta, fTweenCamRotSpeed_uValue_str, fTweenCamRotClosingSpeed_uValue_str, fTweenCamZoomSpeed_uValue_str;

class TESCameraState {
public:
  void *vtbl;
  char stateData[0x20];
};

class TweenMenuCameraState : public TESCameraState {
public:
  NiQuaternion InitialRotation;
  float fInitialFOV;
  NiPoint2 CurrentAddedRot;
  NiPoint2 TargetAddedRot;
  float fCurrentAddedFOV;
  float fTargetAddedFOV;
  bool bEndingState;

protected:
  void UpdateInterpolation();
};

// src: PC_PDB_2019 0x141256120
void TweenMenuCameraState::UpdateInterpolation() {
  if (!(CurrentAddedRot == TargetAddedRot)) {
    NiPoint2 deltaVec = TargetAddedRot - CurrentAddedRot;
    NiPoint2 step = deltaVec * appTimer_fRealTimeDelta;
    float rate = bEndingState ? fTweenCamRotClosingSpeed_uValue_str : fTweenCamRotSpeed_uValue_str;
    step.x *= rate;
    step.y *= rate;
    if (step.SqrLength() > (TargetAddedRot - CurrentAddedRot).SqrLength())
      CurrentAddedRot = TargetAddedRot;
    else
      CurrentAddedRot += step;
  }
  if (fCurrentAddedFOV != fTargetAddedFOV) {
    float fovStep = fTweenCamZoomSpeed_uValue_str * appTimer_fRealTimeDelta;
    if (fabsf(fovStep) > fabsf(fTargetAddedFOV - fCurrentAddedFOV))
      fCurrentAddedFOV = fTargetAddedFOV;
    else if (fTargetAddedFOV < fCurrentAddedFOV)
      fCurrentAddedFOV -= fovStep;
    else
      fCurrentAddedFOV += fovStep;
  }
}
}   // namespace ns_TweenMenuCameraState_UpdateInterpolation
