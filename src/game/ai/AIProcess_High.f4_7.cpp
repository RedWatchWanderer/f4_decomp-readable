// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e62b60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_OnNewHeadTrackTarget {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short formInfo;
  unsigned char formType;
  char formState[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  const NiPoint3 &GetLookingAtLocation(NiPoint3 &result) const {
    struct ReferenceVtable {
      void *beforeGetLookingAtLocation[123];
      NiPoint3 *(*getLookingAtLocation)(const TESObjectREFR *, NiPoint3 *);
    };
    const ReferenceVtable *methods =
        *reinterpret_cast<const ReferenceVtable *const *>(this);
    return *methods->getLookingAtLocation(this, &result);
  }
  char referenceState[160];
  NiPoint3 location;
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  unsigned Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0xe0];
  unsigned stateFlags;
  bool TestFlag(unsigned bit) const { return ((stateFlags >> bit) & 1) != 0; }
  bool IsThirdPerson() {
    typedef bool (*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[142](this);
  }
  NiAVObject *Get3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[140](this);
  }
  NiAVObject *GetPlayer3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[178](this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void Set(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class BSFixedString {
  const char *data;
};
class BGSHeadPart {
public:
  char headPartData[0x170];
  BSFixedString partName;
};
class NiCamera : public NiAVObject {};
class TESNPC;
class BSFaceGenAnimationData;
struct MiddleHighProcessData;
struct HighProcessData {
  char processData[0x234];
  RefHandle HeadTrackingTargets[6];
  bool HeadTrackingTargetFlags[6];
  float fHeadTrackTargetTimer;
  NiPoint3 HeadTrackTargetOffset;
  float fHeadTrackHoldOffsetHoldTimer, fHeadTrackTargetOffsetTimer;
  unsigned uiEyeTrackHandle;
  RefHandle hLastTarget;
  char movementData[0x589 - 0x274];
  bool bForceRotate;
};
class AIProcess {
public:
  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  void ClearAllHeadTrackTargets(Actor *apForActor);
};
extern float fAIHeadTrackDialogueStayInOffsetMin_uValue_str;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
struct CameraTarget {
  char camera[0x14];
  RefHandle target;
};
extern CameraTarget *BSTSingletonSDMBase_pinstanceS_7;
extern unsigned EyeTrackingService_uiInvalidEyeHandleC;
extern NiPoint3 NiPoint3_ZERO_2;
extern class BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *self,
                                                   class Actor &arActor);
extern class NiCamera *Main_WorldRootCamera();
extern class TESNPC *Actor_GetNPC(Actor const *self);
extern class BGSHeadPart *TESNPC_GetHeadPart_TESNPC_2(TESNPC *self, int aeType);
extern class NiAVObject *BSUtilities_GetObjectByName(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void SetupEyeTrackingTarget_HighProcessData_Actor_NiAVObject_BSFaceGenAnimationData(struct HighProcessData &arData,
                          class Actor const *apActor,
                          class NiAVObject *apTarget,
                          class BSFaceGenAnimationData *apFaceAnimData);
extern void EyeTrackingService_ChangeEyeTarget(unsigned int auiHandle, void *aspTarget);
extern void PendingHeadTrackQueue_AddPending(float afTime, class Actor *apActor,
                          struct MiddleHighProcessData *apData,
                          class NiPoint3 const &arTargetLocation);

inline void UpdateEyeTrackingTarget(HighProcessData &data, Actor *actor,
                                    NiAVObject *node,
                                    BSFaceGenAnimationData *face) {
  if (data.uiEyeTrackHandle == EyeTrackingService_uiInvalidEyeHandleC)
    SetupEyeTrackingTarget_HighProcessData_Actor_NiAVObject_BSFaceGenAnimationData(data, actor, node, face);
  else {
    NiPointer<NiAVObject> target(node);
    EyeTrackingService_ChangeEyeTarget(data.uiEyeTrackHandle, &target);
  }
}

inline void FindActorEyeObject(Actor *actor, NiPointer<NiAVObject> &eye) {
  NiAVObject *object = 0;
  if (actor) {
    BGSHeadPart *part = TESNPC_GetHeadPart_TESNPC_2(Actor_GetNPC(actor), 2);
    if (part) {
      NiAVObject *root = actor == pPlayer_2 ? pPlayer_2->GetPlayer3D()
                                                : actor->Get3D();
      object = BSUtilities_GetObjectByName(root, part->partName, true, true);
    }
  }
  eye.Set(object);
}

namespace {
// src: PC_PDB_2019 0x140e62b60
void OnNewHeadTrackTarget(HighProcessData &data,
                                 MiddleHighProcessData &middle,
                                 Actor *apForActor,
                                 BSFaceGenAnimationData *face) {
  RefHandle target = BSUntypedPointerHandle_21_5_hNull;
  for (int i = 5; i >= 0 && target.value == BSUntypedPointerHandle_21_5_hNull.value; --i) {
    if (data.HeadTrackingTargetFlags[i])
      target = data.HeadTrackingTargets[i];
  }
  if (apForActor == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsThirdPerson() &&
      target.value != BSTSingletonSDMBase_pinstanceS_7->target.value)
    target = BSUntypedPointerHandle_21_5_hNull;
  if (data.hLastTarget.value == target.value)
    return;
  data.bForceRotate = false;
  data.hLastTarget = target;
  NiPointer<TESObjectREFR> reference;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(target,
                                                                  reference);
  NiPointer<NiAVObject> eye;
  if (reference.ptr) {
    NiPoint3 position;
    data.HeadTrackTargetOffset = reference.ptr->GetLookingAtLocation(position);
    Actor *actor =
        reference.ptr->formType == 65 ? static_cast<Actor *>(reference.ptr) : 0;
    if (actor == pPlayer_2 && !pPlayer_2->IsThirdPerson())
      eye.Set(Main_WorldRootCamera());
    else
      FindActorEyeObject(actor, eye);
  }
  data.fHeadTrackTargetOffsetTimer = 0;
  data.fHeadTrackHoldOffsetHoldTimer = fAIHeadTrackDialogueStayInOffsetMin_uValue_str;
  if (apForActor->TestFlag(31))
    UpdateEyeTrackingTarget(data, apForActor, eye.ptr, face);
  else
    UpdateEyeTrackingTarget(data, apForActor, 0, face);
  PendingHeadTrackQueue_AddPending(0.4f, apForActor, &middle, NiPoint3_ZERO_2);
}
}
}   // namespace ns_OnNewHeadTrackTarget
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
