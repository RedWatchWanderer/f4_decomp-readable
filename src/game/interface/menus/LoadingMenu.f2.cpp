// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141297940
namespace ns_LoadingMenu_HandleEvent_ThumbstickEvent {
class NiPoint2 {
public:
  float x, y;
};

class ThumbstickEvent {
public:
  virtual ~ThumbstickEvent();
  char inputData[0x1c];
  int handled;
  char userEvent[8];
  int idCode;
  bool disabled;
  float xValue;
  float yValue;
};

extern float fLoadingModel_ThumbstickAxisMin_uValue_str;
extern float fLoadingModel_ThumbstickToRotateSpeed_uValue_str;
extern float fLoadingModel_ThumbstickToPanSpeed_uValue_str;

class IMenu {
public:
  virtual ~IMenu();
  void *menuData;
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void HandleEvent(const ThumbstickEvent *apEvent);
  bool inputEventHandlingEnabled;
};

class LoadingMenu : public IMenu, public BSInputEventUser {
public:
  char menuState[0x1a8 - 0x20];
  float fFrameTimeDelta;
  char viewState[0x210 - 0x1ac];
  unsigned __int64 LastAdvanceMovieTime;
  unsigned __int64 LastUserInteractTime;
  char modelState[0x274 - 0x220];
  bool AllowRotation;
  bool AutoRotate;
  bool AutoRotateInvert;
  bool HoloMode;
  bool bLoadScreenShown;
  bool LeftStickReady;
  bool RightStickReady;
  bool LeftStickWasPreviouslyActive;
  bool RightStickWasPreviouslyActive;

  virtual void HandleEvent(const ThumbstickEvent *apEvent);

protected:
  void RotateModel(float afDelta);
  void AdjustPan(const NiPoint2 &arDelta);
};

// src: PC_PDB_2019 0x141297940
void LoadingMenu::HandleEvent(const ThumbstickEvent *apEvent) {
  if (apEvent->idCode == 12 && AllowRotation) {
    if (!RightStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        RightStickReady = true;
      else
        RightStickWasPreviouslyActive = true;
      return;
    }
    float fX = apEvent->xValue;
    if (fabsf(fX) <= fLoadingModel_ThumbstickAxisMin_uValue_str)
      return;
    float fDelta = fX * fFrameTimeDelta * fLoadingModel_ThumbstickToRotateSpeed_uValue_str;
    LastUserInteractTime = LastAdvanceMovieTime;
    RotateModel(-fDelta);
  } else if (apEvent->idCode == 11) {
    if (!LeftStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        LeftStickReady = true;
      else
        LeftStickWasPreviouslyActive = true;
      return;
    }
    float fX = fabsf(apEvent->xValue) >= fLoadingModel_ThumbstickAxisMin_uValue_str ? apEvent->xValue : 0.0f;
    float fY = fabsf(apEvent->yValue) < fLoadingModel_ThumbstickAxisMin_uValue_str ? 0.0f : apEvent->yValue;
    NiPoint2 delta;
    delta.x = fFrameTimeDelta * fX * fLoadingModel_ThumbstickToPanSpeed_uValue_str;
    delta.y = fFrameTimeDelta * fY * fLoadingModel_ThumbstickToPanSpeed_uValue_str;
    AdjustPan(delta);
    LastUserInteractTime = LastAdvanceMovieTime;
  } else {
    return;
  }
  const_cast<ThumbstickEvent *>(apEvent)->handled = 2;
  AutoRotate = false;
}
}   // namespace ns_LoadingMenu_HandleEvent_ThumbstickEvent

// @f4 0x14129ac20
namespace ns_BinarySearch_lambda_2158f985 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
struct LoadingPreviewVerticalBounds {
    unsigned char previewState[0x1bc];
    float halfHeight, centerZ;
};
extern float fLoadingModel_MinScreenThresholdY_uValue_str;
struct LoadingScreenTopEdge {
    const NiPoint3& origin;
    const LoadingPreviewVerticalBounds& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset + bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= fLoadingModel_MinScreenThresholdY_uValue_str ? int(screenY > fLoadingModel_MinScreenThresholdY_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ac20
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenTopEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_2158f985

// @f4 0x14129ad90
namespace ns_BinarySearch_lambda_73a52c3e {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float fLoadingModel_MaxScreenThresholdX_uValue_str;
struct LoadingScreenLeftEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset - bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= fLoadingModel_MaxScreenThresholdX_uValue_str ? int(screenX > fLoadingModel_MaxScreenThresholdX_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ad90
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenLeftEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_73a52c3e

// @f4 0x14129aef0
namespace ns_BinarySearch_lambda_b87e4430 {
extern float fLoadingModel_MaxScreenThresholdY_uValue_str;

class NiCamera
{
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& arWorldPt, float& arOutX, float& arOutY, float afZeroTolerance = 1e-5f) const;
};

struct CameraData
{
    uint8_t unk00[0x1bc];
    float fOffset1BC;
    float fOffset1C0;
};

struct SceneNode
{
    uint8_t unk00[0x1b0];
    const NiCamera* pCamera;
};

struct SceneHolder
{
    const SceneNode* pNode;
};

struct LoadingEvalLambda
{
    const NiPoint3& rPosition;
    const CameraData& rCameraData;
    const SceneHolder& rScene;

    int operator()(float afValue) const
    {
        NiPoint3 kOffset = { 0.0f, 0.0f, (afValue - rCameraData.fOffset1BC) + rCameraData.fOffset1C0 };
        float fPz = kOffset.z + rPosition.z;
        float fPy = kOffset.y + rPosition.y;
        float fPx = kOffset.x + rPosition.x;
        float fX = 0.0f;
        float fY = 0.0f;
        NiPoint3 kPt;
        kPt.z = fPz;
        kPt.x = fPx;
        kPt.y = fPy;
        rScene.pNode->pCamera->WorldPtToScreenPtNoClip(kPt, fX, fY, 1e-5f);

        if (fY >= fLoadingModel_MaxScreenThresholdY_uValue_str)
            return (fY > fLoadingModel_MaxScreenThresholdY_uValue_str) ? 1 : 0;
        return -1;
    }
};

// src: PC_PDB_2019 0x14129aef0
float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingEvalLambda& arEval)
{
    while (aMax - aMin > aGranularity)
    {
        float fMid = (aMin + aMax) * 0.5f;
        int iCmp = arEval(fMid);
        if (iCmp < 0)
        {
            aMin = fMid;
        }
        else if (iCmp > 0)
        {
            aMax = fMid;
        }
        else
        {
            aMax = fMid;
            aMin = fMid;
        }
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_b87e4430
