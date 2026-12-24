// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <math.h>

// @f4 0x14128ba20
namespace ns_Inventory3DManager_HandleEvent_MouseMoveEvent {
class NiPoint2 {
public:
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    bool operator==(const NiPoint2& rhs) const { return x == rhs.x && y == rhs.y; }
    bool operator!=(const NiPoint2& rhs) const { return !(*this == rhs); }
};

extern "C" const NiPoint2 NiPoint2_ZERO;
extern "C" const float fInventory3DItemRotMouseSpeed_uValue_str;
extern "C" float appTimer_fRealTimeDelta;
extern "C" bool bInvertYValues_G_uValue_str;
extern "C" const float real_bf800000;

class InputEvent {
    unsigned char eventState[0x24];
    enum Handling : unsigned { kHandled = 2 };
    mutable Handling handling;

public:
    void MarkHandled() const { handling = kHandled; }
};

class MouseMoveEvent : public InputEvent {
    unsigned char mouseState[0x10];

public:
    int mouseX;
    int mouseY;
};

class PlayerControls {
public:
    void ProcessLookInput(NiPoint2& look, NiPoint2* rawLook);
};

extern "C" PlayerControls* BSTSingletonSDMBase_pinstanceS_85;

class Inventory3DManager {
public:
    virtual void HandleEvent(const MouseMoveEvent* event);
    void RotateModel(const NiPoint2& rotation);

private:
    enum Flags : unsigned char { kLookInputActive = 8 };
    unsigned char inputState[0x08];
    unsigned char flags;
    unsigned char modelState[0x8f];
    NiPoint2 previousLook;
    unsigned char rotationState[0x91];
    bool mouseRotationEnabled;
};

// src: PC_PDB_2019 0x14128ba20
void Inventory3DManager::HandleEvent(const MouseMoveEvent* event)
{
    NiPoint2 look(static_cast<float>(event->mouseX), static_cast<float>(event->mouseY));
    if (look != NiPoint2_ZERO && previousLook == NiPoint2_ZERO)
        flags |= kLookInputActive;
    if (previousLook != NiPoint2_ZERO && look == NiPoint2_ZERO)
        flags &= ~kLookInputActive;
    previousLook = look;

    if (mouseRotationEnabled) {
        look.x = -look.x;
        const float scale = appTimer_fRealTimeDelta * fInventory3DItemRotMouseSpeed_uValue_str;
        look.x *= scale;
        look.y *= scale;
        BSTSingletonSDMBase_pinstanceS_85->ProcessLookInput(look, nullptr);
        if (bInvertYValues_G_uValue_str)
            look.y *= real_bf800000;
        RotateModel(look);
        event->MarkHandled();
    }
}
}   // namespace ns_Inventory3DManager_HandleEvent_MouseMoveEvent

// @f4 0x14128bf20
namespace ns_Inventory3DManager_RotateStoredAmount {
extern "C" void Inventory3DManager_RotateModel(void* self, void* value);

struct Inventory3DManager_RotateStoredAmount_Struct {
    uint8_t unk00[0x120];
    float unk120;
};

extern "C" void Inventory3DManager_RotateStoredAmount(Inventory3DManager_RotateStoredAmount_Struct* self)
{
    float value = self->unk120;
    if (value != 0.0f) {
        struct { float f; uint32_t pad; } local;
        local.f = value;
        local.pad = 0;
        Inventory3DManager_RotateModel(self, &local);
    }
}
}   // namespace ns_Inventory3DManager_RotateStoredAmount

// @f4 0x14128cf00
namespace ns_Inventory3DManager_UpdateModelTransform {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
extern NiPoint3 NiPoint3_ZERO_2;
class NiPoint2 {
public:
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
class NiMatrix3 {
public:
  float row[3][4];
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  void FromRotation(const NiMatrix3 &);
};
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class NiAVObject {
public:
  char sceneData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  void Update(NiUpdateData &);
};
class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound() : m_kCenter(NiPoint3_ZERO_2), m_iRadiusAsInt(0) {}
};
struct RotationPositionInfo {
  NiPoint3 position;
  NiQuaternion rotation;
};
struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  float PanMinima[2], PanMaxima[2];
  float fInitialDistance;
  char interpolationData[0x5c];
  NiAVObject *pLightOffsetNode;
};
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *, NiBound &);
}
namespace Interface3D {
class Renderer {
public:
  static Renderer *GetByName(const BSFixedString &);
  void GetWorldPointFromScreenPoint(NiPoint3 &, NiPoint2 &, float, bool);
};
} // namespace Interface3D
extern unsigned Interface3D_Renderer_Offscreen_GetRenderTargetHeight(Interface3D::Renderer *);
extern unsigned Interface3D_Renderer_Offscreen_GetRenderTargetWidth(Interface3D::Renderer *);
extern float fInventory3DItemPosZOffset_uValue_str, fInventory3DItemPosYOffset_uValue_str, fInventory3DBoundRadiusMult_uValue_str;
class Inventory3DManager {
  char baseData[0x10];
  bool bUseBoundForScale : 1, bStartedZoomThisFrame : 1,
      bUseStoredModelPosition : 1, bRotating : 1,
      bModelPositionInScreenCoords : 1;
  NiPoint3 ModelPosition;
  char modelData[0x34];
  NiPoint3 StoredPostion;
  NiMatrix3 InitialRotation;
  NiQuaternion StoredRotation;
  char inputData[0x20];
  BSFixedString str3DRendererName;

protected:
  void StartItemInterpolation(LoadedInventoryModel &, RotationPositionInfo,
                              RotationPositionInfo);
  void UpdateModelTransform(LoadedInventoryModel &, float);
};

// src: PC_PDB_2019 0x14128cf00
void Inventory3DManager::UpdateModelTransform(LoadedInventoryModel &arModel,
                                              float) {
  RotationPositionInfo start, finish;
  if (bUseStoredModelPosition) {
    start.position = StoredPostion;
    bUseStoredModelPosition = false;
    finish.position = start.position;
    start.rotation = StoredRotation;
    finish.rotation = start.rotation;
  } else {
    NiUpdateData updateData;
    arModel.spModel->Update(updateData);
    float distance = arModel.fInitialDistance;
    if (distance == FLT_MAX) {
      distance = arModel.spModel->translate.Length();
      arModel.fInitialDistance = distance;
    }
    NiBound bound;
    NiPoint3 offset = NiPoint3_ZERO_2;
    if (bUseBoundForScale) {
      nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
      offset = arModel.spModel->translate - bound.m_kCenter;
    }
    if (!bUseBoundForScale && !bModelPositionInScreenCoords) {
      NiPoint3 previous = arModel.spModel->translate;
      NiPoint3 offsetPosition(0, fInventory3DItemPosYOffset_uValue_str, -fInventory3DItemPosZOffset_uValue_str);
      NiPoint3 position = offsetPosition + ModelPosition;
      arModel.spModel->translate = position;
      arModel.pLightOffsetNode->translate = position;
      arModel.spModel->Update(updateData);
      finish.position = start.position = previous + ModelPosition;
    } else {
      Interface3D::Renderer *renderer =
          Interface3D::Renderer::GetByName(str3DRendererName);
      if (renderer) {
        NiPoint2 screenPoint(ModelPosition.x * Interface3D_Renderer_Offscreen_GetRenderTargetWidth(renderer),
                             ModelPosition.y * Interface3D_Renderer_Offscreen_GetRenderTargetHeight(renderer));
        NiPoint3 worldLoc;
        if (bUseBoundForScale) {
          renderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint,
              bound.m_fRadius * ModelPosition.z * fInventory3DBoundRadiusMult_uValue_str, false);
          finish.position = start.position = worldLoc + offset;
        } else {
          renderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint, distance * ModelPosition.z, false);
          nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
          worldLoc.x += arModel.spModel->translate.x;
          worldLoc.z += arModel.spModel->translate.z;
          finish.position = start.position = worldLoc;
        }
      }
    }
    finish.rotation.FromRotation(arModel.spModel->rotate);
    start.rotation = finish.rotation;
  }
  StartItemInterpolation(arModel, start, finish);
}
}   // namespace ns_Inventory3DManager_UpdateModelTransform

// @f4 0x14128d950
namespace ns_Inventory3DManager_StartItemInterpolation {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion operator-() const;
  static float Dot(const NiQuaternion &p, const NiQuaternion &q) {
    return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
  }
};
struct RotationPositionInfo {
  NiPoint3 position;
  NiQuaternion rotation;
};
class EaseInEaseOutInterpolator;
class GetCurrentRotationPositionFunctor;
template <class T, class Interp, class Functor> class BSTInterpolator {
public:
  void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent);
};
struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  void *spModel;
  float PanMinima[2], PanMaxima[2];
  float fInitialDistance;
  char modelData[0x40 - 0x2c];
  BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> Interpolator;
};
extern float fInventory3DTransitionTime_uValue_str;

class Inventory3DManager {
  char baseData[0x10];

protected:
  void StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start,
                              RotationPositionInfo finish);
};

// src: PC_PDB_2019 0x14128d950
void Inventory3DManager::StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start,
                                                RotationPositionInfo finish) {
  if (start.position.y < 0.0f)
    start.position.y = -start.position.y;
  if (finish.position.y < 0.0f)
    finish.position.y = -finish.position.y;
  if (NiQuaternion::Dot(start.rotation, finish.rotation) < 0.0f)
    finish.rotation = -finish.rotation;
  arModel.Interpolator.StartInterpolation(start, finish, fInventory3DTransitionTime_uValue_str, 0.0f);
}
}   // namespace ns_Inventory3DManager_StartItemInterpolation

// @f4 0x141290790
namespace ns_BinarySearch_lambda_21a0c683 {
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
struct InventoryPreviewBounds {
    unsigned char boundsState[0x30];
    float offsetX;
};
extern float fInventory3DMinScreenThreshold_uValue_str;
struct InventoryScreenX {
    const NiPoint3& origin;
    const InventoryPreviewBounds& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= fInventory3DMinScreenThreshold_uValue_str ? int(screenX > fInventory3DMinScreenThreshold_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x141290790
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const InventoryScreenX& arEval)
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
}   // namespace ns_BinarySearch_lambda_21a0c683

// @f4 0x141290bb0
namespace ns_BinarySearch_lambda_ef5de1e7 {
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
struct InventoryPreviewVerticalBounds {
    unsigned char boundsState[0x34];
    float halfHeight, centerZ;
};
extern float fInventory3DMaxScreenThreshold_uValue_str;
struct InventoryScreenBottomEdge {
    const NiPoint3& origin;
    const InventoryPreviewVerticalBounds& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset - bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= fInventory3DMaxScreenThreshold_uValue_str ? int(screenY > fInventory3DMaxScreenThreshold_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x141290bb0
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const InventoryScreenBottomEdge& arEval)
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
}   // namespace ns_BinarySearch_lambda_ef5de1e7
