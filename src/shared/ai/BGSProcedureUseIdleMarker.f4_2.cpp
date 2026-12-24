// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14070a680
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSProcedureUseIdleMarkerExecState_UpdateAtTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class TESObjectREFR;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() throw() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &other) throw() {
    this->value = other.value;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xc0 - 0x30];
  NiPoint3 angle;
  float scale;
  NiPoint3 location;
  float positionPad;
  TESBoundObject *pObjectReference;
};

template <class T> class NiPointer {
public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *ptr;
};

extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned value = aHandle.value;
  if (value) {
    const unsigned iIndex = value & 0x1fffff;
    const unsigned iAge = value & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->refCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.value = BSUntypedPointerHandle_21_5_hNull.value;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSPathingSolution {};

template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis(1);
  }
  void Reset() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      if (_InterlockedDecrement(&old->refCount) == 0)
        old->DeleteThis(1);
    }
  }
};

class AIProcess {
public:
};

class Actor : public TESObjectREFR {
public:
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  char actorData[0x2d0 - 0xe8];
  unsigned m_uFlags;
  char pad2d4[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
};

extern bool Actor_GetCurrentPathingRequest(
    const Actor *self,
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
        &aspRetPathingSolution) throw();
extern bool Actor_IsPathingComplete(const Actor *self) throw();

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  void SetNodeSucceeded() throw();
};

class AITimeStamp {
public:
  float fTime;
};
class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
  void *vtbl;
  void *sinkVtbl;
  bool bNewPackage;
  ObjectHandle hActorRef;
  ObjectHandle hTarget;
  TESIdleForm *pCurrentIdle;
  int iPackageIdleNumber;
  BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>
      spPathRequest;
  AITimeStamp AllowIdleTimer;
  int PathingFailedCounter;
  bool bSkipMovement;

protected:
  void UpdateAtTarget(BGSProcessContext &arContext) throw();
};

class BGSKeyword;
class BGSIdleCollection {
public:
  void *methods;
  unsigned char cIdleFlags, cIdleCount;
  enum PICK_TYPE { Random, Sequential };
  PICK_TYPE GetPickType();
};
class BGSIdleMarker : public TESBoundObject {
public:
  char modelData[0xb8 - sizeof(TESBoundObject)];
  BGSIdleCollection idles;
  char idleData[0xd8 - 0xb8 - sizeof(BGSIdleCollection)];
  BGSKeyword *pAnimArchetype, *pAnimFlavor;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                   reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
extern unsigned BGSIdleCollection_GetIdlesForActor(BGSIdleCollection *, Actor *, TESObjectREFR *,
                              BSScrapArray<TESIdleForm *> *);
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool);
extern bool AIProcess_GetPickNewIdle(const AIProcess *);
extern bool Actor_IsWaitingOnPath(const Actor *);
extern float BSAngleWrapAndAbs_float(float);
extern bool Actor_RequestRotate_float_float(Actor *, float, float);
extern void *BSTSmartPointer_operator_assign_PathingRequest(void *, PathingRequest *);
extern TESIdleForm *AIProcess_GetCurrentProcessIdle(const AIProcess *);
extern bool AIProcess_StopCurrentIdle(AIProcess *, Actor &, bool, bool);
extern unsigned BSRandom_UnsignedInt_u_int(unsigned);
extern bool AIProcess_SetupSpecialIdle(AIProcess *, Actor &, int, TESIdleForm *, bool,
                          TESObjectREFR *);
extern void AIProcess_SetIdleTarget(AIProcess *, ObjectHandle);
extern bool ActorUtils_ChangeAnimArchetype(Actor &, const BGSKeyword *);
extern bool ActorUtils_ChangeAnimFlavor(Actor &, const BGSKeyword *);
extern float DEG_TO_RAD_BGSProcedureUseIdleMarker, AITimer_fTimer;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius,
    fIdleMarkerAngleTolerance;
extern const float real_ff7fffff;
// src: PC_PDB_2019 0x14070a680
void BGSProcedureUseIdleMarkerExecState::UpdateAtTarget(
    BGSProcessContext &arContext) throw() {
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  Actor *actor = arContext.pData->pActor;
  AIProcess *process = actor->pCurrentProcess;
  TESObjectREFR *target = sptarget.ptr;
  if (!target)
    return;
  float radius = fAIMarkerDestinationRadius.uValue.f;
  if (!(TESObjectREFR_GetDistanceSqFromReference(actor, target, false, false, false) > radius * radius)) {
    if ((pCurrentIdle && !AIProcess_GetPickNewIdle(process)) || actor->GetFlag(31) ||
        AllowIdleTimer.fTime - AITimer_fTimer > 0.0f)
      return;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
        currentRequest;
    Actor_GetCurrentPathingRequest(actor, currentRequest);
    if (!currentRequest.ptr ||
        (!Actor_IsWaitingOnPath(actor) && Actor_IsPathingComplete(actor))) {
      float tolerance = DEG_TO_RAD_BGSProcedureUseIdleMarker * fIdleMarkerAngleTolerance.uValue.f;
      if (BSAngleWrapAndAbs_float(target->angle.z - actor->angle.z) > tolerance) {
        if (Actor_RequestRotate_float_float(actor, target->angle.z, tolerance)) {
          Actor_GetCurrentPathingRequest(actor, currentRequest);
          BSTSmartPointer_operator_assign_PathingRequest(&spPathRequest,
                        static_cast<PathingRequest *>(currentRequest.ptr));
        }
      } else {
        if (AllowIdleTimer.fTime <= real_ff7fffff)
          AllowIdleTimer.fTime = AITimer_fTimer;
        BGSIdleMarker *marker =
            static_cast<BGSIdleMarker *>(target->pObjectReference);
        bool next = true;
        if (pCurrentIdle) {
          arContext.SetNodeSucceeded();
          if (marker && (marker->idles.cIdleFlags & 4))
            next = false;
        }
        if (AIProcess_GetCurrentProcessIdle(process)) {
          AIProcess_StopCurrentIdle(process, *actor, false, true);
        } else if (next) {
          if (marker->idles.cIdleCount > 0) {
            BSScrapArray<TESIdleForm *> idlearray(10);
            int count =
                BGSIdleCollection_GetIdlesForActor(&marker->idles, actor, target, &idlearray);
            if (count) {
              switch (marker->idles.GetPickType()) {
              case BGSIdleCollection::Random: {
                unsigned chosen = BSRandom_UnsignedInt_u_int(count);
                pCurrentIdle = idlearray[chosen];
                iPackageIdleNumber = chosen;
                break;
              }
              case BGSIdleCollection::Sequential:
                if (iPackageIdleNumber != -1 && iPackageIdleNumber + 1 < count)
                  ++iPackageIdleNumber;
                else
                  iPackageIdleNumber = 0;
                pCurrentIdle = idlearray[iPackageIdleNumber];
                break;
              }
              if (pCurrentIdle && !AIProcess_SetupSpecialIdle(actor->pCurrentProcess, *actor,
                                                 53, pCurrentIdle, false, 0))
                pCurrentIdle = 0;
            }
          } else {
            AIProcess_SetIdleTarget(actor->pCurrentProcess, hTarget);
            if (marker->pAnimArchetype) {
              ActorUtils_ChangeAnimArchetype(*actor, marker->pAnimArchetype);
              arContext.SetNodeSucceeded();
            } else if (marker->pAnimFlavor) {
              ActorUtils_ChangeAnimFlavor(*actor, marker->pAnimFlavor);
              arContext.SetNodeSucceeded();
            } else if (!AIProcess_SetupSpecialIdle(actor->pCurrentProcess, *actor, 53, 0,
                                      false, 0))
              pCurrentIdle = 0;
          }
        }
      }
    }
  } else {
    AIProcess_StopCurrentIdle(process, *actor, false, true);
    AIProcess_SetIdleTarget(actor->pCurrentProcess, BSUntypedPointerHandle_21_5_hNull);
    spPathRequest.Reset();
  }
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_UpdateAtTarget
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
