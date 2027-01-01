// Functions of shared/camera/TESCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14082eca0  shared/camera/TESCameraState.cpp:58
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  float Normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
    return length;
  }
};
struct NiQuaternion {
  float m_fW, m_fX, m_fY, m_fZ;
  void Slerp(float, const NiQuaternion &, const NiQuaternion &);
  void ToRotation(float (*)[4]) const;
};
class SceneNode {
public:
  virtual ~SceneNode();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!remaining)
      DeleteThis();
  }
  char sceneState[0x30 - 12];
  float m_kLocal_m_Rotate[3][4];
  NiPoint3 m_kLocal_m_Translate;
};
struct CameraRoot {
  SceneNode *m_pObject;
  CameraRoot() : m_pObject(0) {}
  ~CameraRoot() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  void operator=(const BSTSmartPointer &other) {
    T *incoming = other.pPtr;
    if (incoming != pPtr) {
      T *old = pPtr;
      if (incoming)
        _InterlockedIncrement(&incoming->refCount);
      pPtr = incoming;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class TESCameraState {
public:
  virtual ~TESCameraState();
  void *eventState;
  long refCount;
  void *camera;
  unsigned stateID;
};
typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>
    StatePtr;
struct CameraUpdate {
  float fTime;
  void *pCamera, *request;
  unsigned FadeNodeDepth;
  CameraUpdate() : fTime(0), pCamera(0), request(0), FadeNodeDepth(0) {}
};
extern unsigned __int64 appTimer_uiLastTime;
bool TESCamera_GetCameraRoot(void *, CameraRoot &);
void ProcessForwardableRequest(void *, void *);
class TransitionState : public TESCameraState {
  NiQuaternion StartRotation, EndRotation;
  NiPoint3 StartTranslation, EndTranslation;
  unsigned __int64 uiStartTime;
  float fDuration;
  NiPoint3 Translation;
  float fProgress;
  StatePtr spTargetState;

protected:
  virtual void Update(StatePtr &aspNextState);
};
// src: PC_PDB_2019 0x14082eca0
void TransitionState::Update(StatePtr &aspNextState) {
  CameraRoot spcameraRoot;
  fProgress =
      fDuration != 0.0f ? float(appTimer_uiLastTime - uiStartTime) / fDuration : 1.0f;
  if (fProgress > 1.0f)
    fProgress = 1.0f;
  else if (fProgress < 0.0f)
    fProgress = 0.0f;
  if (TESCamera_GetCameraRoot(camera, spcameraRoot)) {
    NiQuaternion rot;
    if (fProgress == 1.0f)
      rot = EndRotation;
    else
      rot.Slerp(fProgress, StartRotation, EndRotation);
    rot.ToRotation(spcameraRoot.m_pObject->m_kLocal_m_Rotate);
    NiPoint3 translation = EndTranslation - StartTranslation;
    float length = translation.Normalize();
    float scale = length * fProgress;
    translation.x *= scale;
    translation.y *= scale;
    translation.z *= scale;
    spcameraRoot.m_pObject->m_kLocal_m_Translate = StartTranslation + translation;
    CameraUpdate update;
    ProcessForwardableRequest(spcameraRoot.m_pObject, &update);
    Translation = StartTranslation + translation;
  }
  if (1.0f == fProgress)
    aspNextState = spTargetState;
}
