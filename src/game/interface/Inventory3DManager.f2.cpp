// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "types/NiCamera.h"
#include "types/ScrapHeap.h"
#include "types/LoadedInventoryModel.h"
#include "enums/BSVisit.h"

// @f4 0x14128ba20  game/interface/Inventory3DManager.cpp:1088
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
    int iMouseInputX;
    int iMouseInputY;
};

class PlayerControls {
public:
    void ProcessLookInput(NiPoint2& look, NiPoint2* rawLook);
};

extern "C" PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

class Inventory3DManager {
public:
    virtual void HandleEvent(const MouseMoveEvent* event);
    void RotateModel(const NiPoint2& rotation);

private:
    enum Flags : unsigned char { kLookInputActive = 8 };
    unsigned char inputState[0x08];
    unsigned char flags;
    unsigned char modelState[0x8f];
    NiPoint2 PreviousInput;
    unsigned char rotationState[0x91];
    bool bMouseRotation;
};

// src: PC_PDB_2019 0x14128ba20
void Inventory3DManager::HandleEvent(const MouseMoveEvent* apEvent)
{
    NiPoint2 input(static_cast<float>(apEvent->iMouseInputX), static_cast<float>(apEvent->iMouseInputY));
    if (input != NiPoint2_ZERO && PreviousInput == NiPoint2_ZERO)
        flags |= kLookInputActive;
    if (PreviousInput != NiPoint2_ZERO && input == NiPoint2_ZERO)
        flags &= ~kLookInputActive;
    PreviousInput = input;

    if (bMouseRotation) {
        input.x = -input.x;
        const float frotationMultiplier = appTimer_fRealTimeDelta * fInventory3DItemRotMouseSpeed_uValue_str;
        input.x *= frotationMultiplier;
        input.y *= frotationMultiplier;
        BSTSingletonSDMBase_pinstanceS_PlayerControls->ProcessLookInput(input, nullptr);
        if (bInvertYValues_G_uValue_str)
            input.y *= -1.0f;
        RotateModel(input);
        apEvent->MarkHandled();
    }
}
}   // namespace ns_Inventory3DManager_HandleEvent_MouseMoveEvent

// @f4 0x14128bf20  game/interface/Inventory3DManager.cpp:1242
extern "C" void Inventory3DManager_RotateModel(void* self, void* value);

struct Inventory3DManager_RotateStoredAmount_Struct {
    uint8_t unk00[0x120];
    float fStoredXRotation;
};

extern "C" void Inventory3DManager_RotateStoredAmount(Inventory3DManager_RotateStoredAmount_Struct* self)
{
    float value = self->fStoredXRotation;
    if (value != 0.0f) {
        struct { float f; uint32_t pad; } local;
        local.f = value;
        local.pad = 0;
        Inventory3DManager_RotateModel(self, &local);
    }
}

// @f4 0x14128c410  game/interface/Inventory3DManager.cpp:1295
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_CenterOnBoundCenter {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" long _InterlockedDecrement(long volatile *value);
extern "C" long _InterlockedIncrement(long volatile *value);


class NiBound {
public:
  NiPoint3 m_kCenter;
  float radius;
  NiBound &operator=(const NiBound &o) {
    float r = o.radius;
    m_kCenter = o.m_kCenter;
    radius = r;
    return *this;
  }
};

class NiUpdateData {
public:
  NiUpdateData() : fTime(0.0f), a0(0), a1(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
  float fTime;
  unsigned int pad;
  unsigned int a0, a1, Flags, RenderObjects;
  unsigned int FadeNodeDepth;
};

struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual void a2();
  virtual void a3();
  virtual NiNode *IsNode();
  virtual void a5();
  virtual void a6();
  virtual void a7();
  virtual void a8();
  virtual void a9();
  virtual void a10();
  virtual void a11();
  virtual void a12();
  virtual void a13();
  virtual void a14();
  virtual void a15();
  virtual void a16();
  virtual void a17();
  virtual void a18();
  virtual void a19();
  virtual void a20();
  virtual void a21();
  virtual void a22();
  virtual void a23();
  virtual void a24();
  virtual void a25();
  virtual void a26();
  virtual void a27();
  virtual void a28();
  virtual void a29();
  virtual void a30();
  virtual void a31();
  virtual void a32();
  virtual void a33();
  virtual void a34();
  virtual void a35();
  virtual void a36();
  virtual void a37();
  virtual void a38();
  virtual void a39();
  virtual void a40();
  virtual void a41();
  virtual void a42();
  virtual void a43();
  virtual void a44();
  virtual void a45();
  virtual void a46();
  virtual void a47();
  virtual void a48();
  virtual void a49();
  virtual void a50();
  virtual void UpdateWorldBound();
  void Update(NiUpdateData &arData);
  long m_uiRefCount;
  char pad0C[0x30 - 0x0c];
  NiMatrix3 m_kLocal_m_Rotate;
  NiPoint3 m_kLocal_m_Translate;
  float m_kLocal_m_fScale;
  char pad70[0xb0 - 0x70];
  NiBound m_kWorldBound;
};
class NiNode : public NiAVObject {
public:
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool first);
  virtual void n59();
  virtual void n60();
  virtual void DetachChild(NiAVObject *child);
};


class Renderer {
public:
  char pad00[0x1b0];
  NiCamera *spCamera_NativeAspect;
};


class TESForm;
class TESBoundObject;
struct LoadedInventoryModel {
  TESForm* spItemBase;
  TESBoundObject* pModelObj;
  NiAVObject *spModel;
  float PanMinima_x, PanMinima_y, PanMaxima_x, PanMaxima_y;
  char pad[0xa0 - 0x28];
};

extern NiPoint3 NiPoint3_ZERO;   // the zero vector NiBound starts from (no name in the map)
extern float fInspectModeMinZoomDistance_uValue_str;


struct BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr {
  NiAVObject *Key;
  NiNode *Value;
  BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *pNext;
};
extern BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
extern void BSTScatterTableBase_dtor_NiAVObject_NiNode(void *table);

struct BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr {
  unsigned pad08, uiSize, uiFree, uiLastFree;
  BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *pTerminator;
  ScrapHeap *pThreadScrapHeap;
  BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *pTable;
  ~BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr() { BSTScatterTableBase_dtor_NiAVObject_NiNode(this); }
};
struct ScatterTable {
  void *pad00;
  BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr table;
};
static inline bool IsEmpty(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *p, BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *end) { return p < end && !p->pNext; }
static inline BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *Seek(BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *p, BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(NiAVObject *apObject, Closure &arFunc);

namespace nsInventory3DManager {
// src: PC_PDB_2019 0x14128e9b0 (same unit; the target's load order needs this body visible, see notes.md)
// @f4-second-body 0x14128e9b0
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound) {
  if (!apObject)
    return;
  if (apObject->IsNode()) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.pTerminator = &BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    objsToIgnore.table.uiSize = 0;
    objsToIgnore.table.uiFree = 0;
    objsToIgnore.table.uiLastFree = 0;
    objsToIgnore.table.pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    objsToIgnore.table.pTable = 0;
    Closure fn = {objsToIgnore};
    BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(apObject, fn);
    BSTDefaultScrapScatterTable_NiPointer_NiAVObject_NiNode_ptr &t = objsToIgnore.table;
    if (t.uiSize != t.uiFree) {
      BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *first = 0, *bound = 0;
      if (t.pTable) {
        bound = t.pTable + t.uiSize;
        first = Seek(t.pTable, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *limit = iter.limit;
      BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *end = t.pTable ? t.pTable + t.uiSize : 0;
      for (; iter.p != end;) {
        iter.p->Value->DetachChild(iter.p->Key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
      NiUpdateData data;
      apObject->Update(data);
      apObject->UpdateWorldBound();
      arBound = apObject->m_kWorldBound;
      BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *first2 = 0, *bound2 = 0;
      if (t.pTable) {
        bound2 = t.pTable + t.uiSize;
        first2 = Seek(t.pTable, bound2);
      }
      Cursor iter2;
      iter2.p = first2;
      iter2.limit = bound2;
      BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *limit2 = iter2.limit;
      BSTScatterTableEntry_NiPointer_NiAVObject_NiNode_ptr *end2 = t.pTable ? t.pTable + t.uiSize : 0;
      for (; iter2.p != end2;) {
        iter2.p->Value->AttachChild(iter2.p->Key, true);
        do {
          ++iter2.p;
        } while (IsEmpty(iter2.p, limit2));
      }
      apObject->Update(data);
    } else {
      arBound = apObject->m_kWorldBound;
    }
  } else {
    arBound = apObject->m_kWorldBound;
  }
}
}

extern Renderer *Interface3D_Renderer_GetByName(const BSFixedString &astrName);

// The four lambdas passed to BinarySearch<lambda> (testPt, model and pcamera captured by reference); the
// instantiations bind by address only, so the closures are plain structs here.
struct Lam1 {
  Lam1(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), rmodel(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *rmodel; NiCamera **cam;
};
struct Lam2 {
  Lam2(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), rmodel(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *rmodel; NiCamera **cam;
};
struct Lam3 {
  Lam3(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), rmodel(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *rmodel; NiCamera **cam;
};
struct Lam4 {
  Lam4(NiPoint3 *t, LoadedInventoryModel *m, NiCamera **c) : testPt(t), rmodel(m), cam(c) {}
  NiPoint3 *testPt; LoadedInventoryModel *rmodel; NiCamera **cam;
};
extern float BinarySearch_lambda_971a2f08(float a, float b, float c, const Lam1 &f);
extern float BinarySearch_lambda_21a0c683(float a, float b, float c, const Lam2 &f);
extern float BinarySearch_lambda_ef5de1e7(float a, float b, float c, const Lam3 &f);
extern float BinarySearch_lambda_a2d81d79(float a, float b, float c, const Lam4 &f);

class Inventory3DManager {
public:
  void CenterOnBoundCenter();

  char pad00[0x10];
  bool bUseBoundForScale : 1;
  bool bStartedZoomThisFrame : 1;
  bool bUseStoredModelPosition : 1;
  bool bRotating : 1;
  bool bModelPositionInScreenCoords : 1;
  bool bCenterOnBoundCenter : 1;
  char pad14[0x30 - 0x14];
  BSTArrayHeapAllocator loadedAlloc;
  BSTArrayBase loadedBase;
  char pad44[0x48 - 0x44];
  NiPoint3 InitialPosition;
  char pad54[0x60 - 0x54];
  NiMatrix3 InitialRotation;
  char pad90[0xc0 - 0x90];
  BSFixedString str3DRendererName;
  char padc8[0x130 - 0xc8];
  float MaxZoomModifier;
};

// src: PC_PDB_2019 0x14128c410
void Inventory3DManager::CenterOnBoundCenter() {
  if (!bCenterOnBoundCenter)
    return;
  LoadedInventoryModel *models = static_cast<LoadedInventoryModel *>(loadedAlloc.data);
  NiAVObject *pModel = models[loadedBase.size - 1].spModel;
  if (pModel)
    _InterlockedIncrement(&pModel->m_uiRefCount);
  NiUpdateData updateData;
  NiBound bound;
  bound.m_kCenter = NiPoint3_ZERO;
  bound.radius = 0.0f;
  nsInventory3DManager::CalcWorldBound(pModel, bound);
  NiPoint3 kPos = pModel->m_kLocal_m_Translate;
  kPos.x = -(bound.m_kCenter.x - kPos.x);
  pModel->m_kLocal_m_Translate = kPos;
  pModel->Update(updateData);
  if (!bUseStoredModelPosition) {
    InitialPosition = pModel->m_kLocal_m_Translate;
    InitialRotation = pModel->m_kLocal_m_Rotate;
  }
  LoadedInventoryModel &model = static_cast<LoadedInventoryModel *>(loadedAlloc.data)[loadedBase.size - 1];
  NiPoint3 testPt = model.spModel->m_kLocal_m_Translate + NiPoint3(0.0f, fInspectModeMinZoomDistance_uValue_str * MaxZoomModifier, 0.0f);
  NiCamera *pcamera = Interface3D_Renderer_GetByName(str3DRendererName)->spCamera_NativeAspect;
  model.PanMaxima_x = BinarySearch_lambda_971a2f08(0.0f, 2048.0f, 1.0f, Lam1(&testPt, &model, &pcamera)) + testPt.x;
  model.PanMinima_x = BinarySearch_lambda_21a0c683(-2048.0f, 0.0f, 1.0f, Lam2(&testPt, &model, &pcamera)) + testPt.x;
  model.PanMaxima_y = BinarySearch_lambda_ef5de1e7(0.0f, 2048.0f, 1.0f, Lam3(&testPt, &model, &pcamera)) + testPt.z;
  model.PanMinima_y = BinarySearch_lambda_a2d81d79(-2048.0f, 0.0f, 1.0f, Lam4(&testPt, &model, &pcamera)) + testPt.z;
  if (pModel) {
    unsigned int n = _InterlockedDecrement(&pModel->m_uiRefCount);
    if (n == 0)
      pModel->DeleteThis();
  }
}
}   // namespace ns_Inventory3DManager_CenterOnBoundCenter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128cf00  game/interface/Inventory3DManager.cpp:894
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
extern NiPoint3 NiPoint3_ZERO;
class NiPoint2 {
public:
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  void FromRotation(const NiMatrix3 &);
};
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera* pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class NiAVObject {
public:
  char sceneData[0x30];
  NiMatrix3 m_kLocal_m_Rotate;
  NiPoint3 m_kLocal_m_Translate;
  void Update(NiUpdateData &);
};
class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadiusAsInt(0) {}
};
struct RotationPositionInfo {
  NiPoint3 Position;
  NiQuaternion Rotation;
};
class TESForm;
class TESBoundObject;
struct LoadedInventoryModel {
  TESForm* spItemBase;
  TESBoundObject* pModelObj;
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
    start.Position = StoredPostion;
    bUseStoredModelPosition = false;
    finish.Position = start.Position;
    start.Rotation = StoredRotation;
    finish.Rotation = start.Rotation;
  } else {
    NiUpdateData updateData;
    arModel.spModel->Update(updateData);
    float distance = arModel.fInitialDistance;
    if (distance == FLT_MAX) {
      distance = arModel.spModel->m_kLocal_m_Translate.Length();
      arModel.fInitialDistance = distance;
    }
    NiBound bound;
    NiPoint3 offset = NiPoint3_ZERO;
    if (bUseBoundForScale) {
      nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
      offset = arModel.spModel->m_kLocal_m_Translate - bound.m_kCenter;
    }
    if (!bUseBoundForScale && !bModelPositionInScreenCoords) {
      NiPoint3 finalPosition = arModel.spModel->m_kLocal_m_Translate;
      NiPoint3 startPos(0, fInventory3DItemPosYOffset_uValue_str, -fInventory3DItemPosZOffset_uValue_str);
      NiPoint3 position = startPos + ModelPosition;
      arModel.spModel->m_kLocal_m_Translate = position;
      arModel.pLightOffsetNode->m_kLocal_m_Translate = position;
      arModel.spModel->Update(updateData);
      finish.Position = start.Position = finalPosition + ModelPosition;
    } else {
      Interface3D::Renderer *p3DRenderer =
          Interface3D::Renderer::GetByName(str3DRendererName);
      if (p3DRenderer) {
        NiPoint2 screenPoint(ModelPosition.x * Interface3D_Renderer_Offscreen_GetRenderTargetWidth(p3DRenderer),
                             ModelPosition.y * Interface3D_Renderer_Offscreen_GetRenderTargetHeight(p3DRenderer));
        NiPoint3 worldLoc;
        if (bUseBoundForScale) {
          p3DRenderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint,
              bound.m_fRadius * ModelPosition.z * fInventory3DBoundRadiusMult_uValue_str, false);
          finish.Position = start.Position = worldLoc + offset;
        } else {
          p3DRenderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint, distance * ModelPosition.z, false);
          nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
          worldLoc.x += arModel.spModel->m_kLocal_m_Translate.x;
          worldLoc.z += arModel.spModel->m_kLocal_m_Translate.z;
          finish.Position = start.Position = worldLoc;
        }
      }
    }
    finish.Rotation.FromRotation(arModel.spModel->m_kLocal_m_Rotate);
    start.Rotation = finish.Rotation;
  }
  StartItemInterpolation(arModel, start, finish);
}
}   // namespace ns_Inventory3DManager_UpdateModelTransform

// @f4 0x14128d950  game/interface/Inventory3DManager.cpp:1279
namespace ns_Inventory3DManager_StartItemInterpolation {
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion operator-() const;
  static float Dot(const NiQuaternion &p, const NiQuaternion &q) {
    return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
  }
};
struct RotationPositionInfo {
  NiPoint3 Position;
  NiQuaternion Rotation;
};
class EaseInEaseOutInterpolator;
class GetCurrentRotationPositionFunctor;
template <class T, class Interp, class Functor> class BSTInterpolator {
public:
  void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent);
};
class TESForm;
class TESBoundObject;
class NiAVObject;
struct LoadedInventoryModel {
  TESForm* spItemBase;
  TESBoundObject* pModelObj;
  NiAVObject* spModel;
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
  if (start.Position.y < 0.0f)
    start.Position.y = -start.Position.y;
  if (finish.Position.y < 0.0f)
    finish.Position.y = -finish.Position.y;
  if (NiQuaternion::Dot(start.Rotation, finish.Rotation) < 0.0f)
    finish.Rotation = -finish.Rotation;
  arModel.Interpolator.StartInterpolation(start, finish, fInventory3DTransitionTime_uValue_str, 0.0f);
}
}   // namespace ns_Inventory3DManager_StartItemInterpolation

// @f4 0x14128f200  game/interface/Inventory3DManager.cpp:629
namespace ns_Inventory3DManager_lambda_cf545824_operator_call {
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}


class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row m_pEntry[3];
  static void TransformVertices(const NiMatrix3 &rot, const NiPoint3 &trn,
                            unsigned int uiVertexCount,
                            const NiPoint3 *pInVertex, NiPoint3 *pOutVertex);
};
class NiTransform {
public:
  NiTransform() {}
  NiMatrix3 m_Rotate;
  union {
    float packed[4];
    struct {
      NiPoint3 translate;
      float scale;
    };
  };
  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }
};

namespace BSGraphics {
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char pad00[0x28];
  unsigned char *pData;
};
class Renderer {
public:
  TriShapeDataAccess *GetTriShapeDataAccess(DynamicTriShape *apTriShape,
                                    bool abWaitUntilReady);
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDynamicTriShape;

class BSGeometry {
public:
  virtual void v00();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void v03();
  virtual void v04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual BSDynamicTriShape *IsTriShape();
  char pad08[0x68];
  NiTransform m_kWorld;
};

class BSDynamicTriShape {
public:
  char pad00[0x148];
  BSGraphics::DynamicTriShape *pRendererData;
  char pad150[0x14];
  unsigned short usVertexCount;
  uint64_t BSGeometry_GetVertexDesc() const;
};


static inline unsigned int HalfToFloatBits(unsigned short aValue) {
  unsigned int mantissa = aValue & 0x3ff;
  unsigned int exponent;
  if ((aValue & 0x7c00) != 0) {
    exponent = (aValue >> 10) & 0x1f;
  } else if (mantissa != 0) {
    exponent = 1;
    do {
      exponent--;
      mantissa <<= 1;
    } while ((mantissa & 0x400) == 0);
    mantissa &= 0x3ff;
  } else {
    exponent = static_cast<unsigned int>(-112);
  }
  return ((aValue & 0x8000) << 16) |
         ((exponent + 112) << 23) | (mantissa << 13);
}

__declspec(align(16)) union VectorU32 {
  unsigned int u[4];
  __m128 v;
};

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  VectorU32 r = {{HalfToFloatBits(p[0]), HalfToFloatBits(p[1]),
                  HalfToFloatBits(p[2]), HalfToFloatBits(p[3])}};
  return r.v;
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline void SetMin(float &r, float v) { r = r < v ? r : v; }
inline void SetMax(float &r, float v) { r = r > v ? r : v; }
struct Closure {
  float &maxRadSq;
  float &minZ;
  float &maxZ;
  int Inventory3DManager_lambda_cf545824_operator_call(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x14128f200
int Closure::Inventory3DManager_lambda_cf545824_operator_call(BSGeometry *apGeom) {
  BSDynamicTriShape *tri = apGeom->IsTriShape();
  BSGraphics::DynamicTriShape *dyn = tri ? tri->pRendererData : 0;
  unsigned int j = 0;
  if (dyn) {
    NiTransform ktrans;
    ktrans.m_Rotate = apGeom->m_kWorld.m_Rotate;
    ktrans.scale = 1.0f;
    ktrans.setVector(apGeom->m_kWorld.vector());
    unsigned int vertCount = tri->usVertexCount;

    NiPoint3 *pverts = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(vertCount * sizeof(NiPoint3), 8));
    NiPoint3 *pworldVerts = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(vertCount * sizeof(NiPoint3), 8));

    BSGraphics::TriShapeDataAccess *paccess =
        BSGraphics_gRenderer.GetTriShapeDataAccess(dyn, true);
    unsigned char *pvertices = paccess->pData;
    uint64_t desc = tri->BSGeometry_GetVertexDesc();
    unsigned int stride = (desc << 2) & 0x3c;
    for (unsigned int i = 0; i < vertCount; ++i) {
      StoreFloat3(&pverts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(pvertices + i * stride)));
    }
    NiMatrix3::TransformVertices(ktrans.m_Rotate, ktrans.translate, vertCount, pverts, pworldVerts);
    for (; j < vertCount; ++j) {
      float x = pverts[j].x, y = pverts[j].y;
      float dist = x * x + y * y;
      if (dist > maxRadSq)
        maxRadSq = dist;
      SetMin(minZ, pverts[j].z);
      SetMax(maxZ, pverts[j].z);
    }
    BSGraphics_gRenderer.ReleaseTriShapeDataAccess(paccess);
    GetMemoryManager().GetThreadScrapHeap()->Deallocate(pverts);
    GetMemoryManager().GetThreadScrapHeap()->Deallocate(pworldVerts);
  }
  return BSVisit::Continue;
}
}   // namespace ns_Inventory3DManager_lambda_cf545824_operator_call

// @f4 0x141290790  shared/misc/GlobalFunc.h:138
namespace ns_BinarySearch_lambda_21a0c683 {
extern float fInventory3DMinScreenThreshold_uValue_str;
struct InventoryScreenX {
    const NiPoint3& origin;
    const LoadedInventoryModel& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.HorizontalBound, 0, 0) + origin;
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
        float mid = (aMin + aMax) * 0.5f;
        int side = arEval(mid);
        if (side < 0) aMin = mid;
        else if (side > 0) aMax = mid;
        else aMax = aMin = mid;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_21a0c683

// @f4 0x141290a50  shared/misc/GlobalFunc.h:138
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BinarySearch_lambda_a2d81d79 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS


class TESBoundObject;

namespace BGSCreatedObjectManager { struct BSTCreatedObjectSmartPointerPolicy; }
template<class T, class Policy> struct BSTSmartPointer { T* ptr; };

struct BaseLoadedInventoryModel {
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima, PanMaxima;
    float fInitialDistance, fBoundRadius, HorizontalBound;
    float VerticalBound, VerticalBoundOffset;
};


struct ScreenHeightEval {
    NiPoint3& testPt;
    LoadedInventoryModel& rmodel;
    NiCamera*& pcamera;
};

extern float fInventory3DMinScreenThreshold_uValue_str;

template<class Eval>
float BinarySearch(float aMin, float aMax, float aGranularity, const Eval& arEval);

// src: PC_PDB_2019 0x141290a50
template<>
float BinarySearch(float aMin, float aMax, float aGranularity, const ScreenHeightEval& arEval)
{
    while (aMax - aMin > aGranularity) {
        const float mid = (aMin + aMax) * 0.5f;
        const NiPoint3 world = arEval.testPt + NiPoint3(0, 0, mid + arEval.rmodel.VerticalBound + arEval.rmodel.VerticalBoundOffset);
        float x = 0.0f, y = 0.0f;
        arEval.pcamera->WorldPtToScreenPtNoClip(world, x, y, 1e-5f);
        int comparison = y < fInventory3DMinScreenThreshold_uValue_str ? -1 : (y > fInventory3DMinScreenThreshold_uValue_str);
        if (comparison < 0)
            aMin = mid;
        else if (comparison > 0)
            aMax = mid;
        else
            aMin = aMax = mid;
    }
    return (aMin + aMax) * 0.5f;
}

}   // namespace ns_BinarySearch_lambda_a2d81d79
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141290bb0  shared/misc/GlobalFunc.h:138
namespace ns_BinarySearch_lambda_ef5de1e7 {
struct LoadedInventoryModel {
    unsigned char boundsState[0x34];
    float halfHeight, centerZ;
};
extern float fInventory3DMaxScreenThreshold_uValue_str;
struct InventoryScreenBottomEdge {
    const NiPoint3& origin;
    const LoadedInventoryModel& bounds;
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
        float mid = (aMin + aMax) * 0.5f;
        int side = arEval(mid);
        if (side < 0) aMin = mid;
        else if (side > 0) aMax = mid;
        else aMax = aMin = mid;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_ef5de1e7
