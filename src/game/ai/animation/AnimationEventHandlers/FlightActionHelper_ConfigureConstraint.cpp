#define NIPOINT3_SPECIAL_MEMBERS
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "enums/BGSBodyPartDefs.h"
namespace BSStringPool {
class Entry;
}
class BSFixedString {
public:
  BSStringPool::Entry *pData;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
#include "NiPoint3.h"
#include <intrin.h>
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class bhkWorld;
class TESObjectCELL;
class NiAVObject {
public:
  virtual void slot0();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void slot3();
  virtual void slot4();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void UpdateControllers();
  virtual void PerformOp();
  virtual void AttachProperty();
  virtual void SetMaterialNeedsUpdate();
  virtual void SetDefaultMaterialNeedsUpdateFlag();
  virtual void SetAppCulled();
  virtual NiAVObject *GetObjectByName(const BSFixedString &);
};
class NiNode : public NiAVObject {};
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *m_pkSceneObject;
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x48 - 0x30];
  IAnimationGraphManagerHolder graphManager;
  char cellState[0xb8 - 0x50];
  TESObjectCELL *pParentCell;
};
class Actor : public TESObjectREFR {};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
};
class PathingRequestFlyAction : public BSPathingRequest {
public:
  char requestData[0x164 - 0x10];
  ObjectHandle hTarget;
  char actionData[0x194 - 0x168];
  unsigned uiTargetCollisionGroup;
};
struct RequestPtr {
  BSPathingRequest *pPtr;
  RequestPtr() : pPtr(0) {}
  ~RequestPtr() {
    BSPathingRequest *p = pPtr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
};
class TaskQueueInterface;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern const float fConstraintTargetDynamicMassScaleInv;
extern const NiPoint3 NiPoint3_ZERO;
extern const BSFixedString FixedStrings_strConstraintOffset;
extern bool Actor_GetCurrentPathingRequest(Actor const *self, void *aspRetPathingSolution);
extern unsigned int PathingRequestFlyAction_GetClassType();
extern class NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self);
extern class bhkNPCollisionObject *bhkNPCollisionObject_GetbhkNPCollisionObject(class NiAVObject *apObj);
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
extern class NiNode *Actor_GetNodeFromBodyPart(Actor *self, int aeLimb);
extern class bhkNPCollisionObject *bhkUtilFunctions_FindFirstCollisionObject(class NiAVObject *apObject);
extern bool Actor_IsDeferredKill(Actor *self);
extern void Actor_EndDeferredKill(Actor *self, bool abFromScript);
extern void Actor_Kill(Actor *self, class Actor *apAttacker, float afDamage,
                          bool abSendEvent, bool abRagdollInstant);
extern bool IAnimationGraphManagerHolder_GetGraphVariable_BSFixedString(IAnimationGraphManagerHolder const *self,
                          class BSFixedString const &arVariable,
                          class NiPoint3 &arOut);
extern void TaskQueueInterface_QueueHavokConstrainObjectsAndAdd(TaskQueueInterface *self, int aiConstraintType,
                          class TESObjectREFR *apRefA,
                          class TESObjectREFR *apRefB,
                          class NiAVObject *apAttachObjectA,
                          class NiAVObject *apAttachObjectB,
                          class NiPoint3 const &arLocalOffsetA,
                          class NiPoint3 const &arLocalOffsetB,
                          unsigned int auiOriginalCollisionGroupB,
                          float afDynamicMassScaleB, bool abAdd);
namespace FlightActionHelper {
bool ConfigureConstraint(Actor &arActor, const BSFixedString &arPayload,
                         bool abAdd);
}
// src: PC_PDB_2019 0x140f704b0
bool FlightActionHelper::ConfigureConstraint(Actor &arActor,
                                             const BSFixedString &arPayload,
                                             bool abAdd) {
  RequestPtr sprequest;
  Actor_GetCurrentPathingRequest(&arActor, &sprequest);
  if (sprequest.pPtr && sprequest.pPtr->GetType() == PathingRequestFlyAction_GetClassType()) {
    PathingRequestFlyAction *pflyActionRequest =
        static_cast<PathingRequestFlyAction *>(sprequest.pPtr);
    BSPointerHandleSmartPointer<RefManager> sptarget(pflyActionRequest->hTarget);
    TESObjectREFR *target = sptarget;
    if (target) {
      NiAVObject *rootA = TESObjectREFR_Get3D(&arActor);
      NiAVObject *rootB = TESObjectREFR_Get3D(target);
      NiAVObject *attachA =
          rootA ? rootA->GetObjectByName(BSFixedString(arPayload)) : 0;
      bhkNPCollisionObject *collisionA = attachA ? bhkNPCollisionObject_GetbhkNPCollisionObject(attachA) : 0;
      bhkWorld *world =
          arActor.pParentCell ? TESObjectCELL_GetbhkWorld(arActor.pParentCell) : 0;
      Actor *ptargetActor =
          target->cFormType == ACHR_ID ? static_cast<Actor *>(target) : 0;
      NiAVObject *pattachNodeB = ptargetActor ? Actor_GetNodeFromBodyPart(ptargetActor, BGSBodyPartDefs::LIMB_FLY_GRAB) : 0;
      bhkNPCollisionObject *collisionB = pattachNodeB ? bhkNPCollisionObject_GetbhkNPCollisionObject(pattachNodeB) : 0;
      if (!collisionB) {
        collisionB = rootB ? bhkUtilFunctions_FindFirstCollisionObject(rootB) : 0;
        pattachNodeB = collisionB ? collisionB->m_pkSceneObject : 0;
      }
      if (attachA && pattachNodeB && collisionA && collisionB && world) {
        if (abAdd && ptargetActor) {
          if (Actor_IsDeferredKill(ptargetActor))
            Actor_EndDeferredKill(ptargetActor, false);
          Actor_Kill(ptargetActor, &arActor, 0.f, true, true);
        }
        NiPoint3 constraintOffsetA(NiPoint3_ZERO.x, NiPoint3_ZERO.y,
                                   NiPoint3_ZERO.z);
        NiPoint3 constraintOffsetB(NiPoint3_ZERO.x, NiPoint3_ZERO.y,
                                   NiPoint3_ZERO.z);
        IAnimationGraphManagerHolder_GetGraphVariable_BSFixedString(&arActor.graphManager, FixedStrings_strConstraintOffset, constraintOffsetA);
        TaskQueueInterface_QueueHavokConstrainObjectsAndAdd(TaskQueueInterface_pInstance, 0, &arActor, target, attachA, pattachNodeB,
                      constraintOffsetA, constraintOffsetB,
                      pflyActionRequest->uiTargetCollisionGroup,
                      abAdd ? 0.0001f : fConstraintTargetDynamicMassScaleInv, abAdd);
      }
    }
  }
  return true;
}
