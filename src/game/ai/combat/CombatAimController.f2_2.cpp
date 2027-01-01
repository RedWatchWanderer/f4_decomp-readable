// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <float.h>
#include <intrin.h>
#include "shared/CombatTargetPtrProxy.h"

// @f4 0x140ff0e90  game/ai/combat/CombatAimController.cpp:590
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    long n = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
class TESObjectREFR {
public:
  struct Methods {
    void *beforeLOS[0x898 / 8];
    NiPoint3 *(*GetLOSLocation)(Actor *, NiPoint3 *, int);
  } *methods;
  char formData[0x18];
  BSHandleRefObject handle;
  char referenceState[0xa0];
  NiPoint3A data_Location;
};
class Actor : public TESObjectREFR {
public:
  bool IsMobile() const;
  class DetectionState *GetDetectionState(Actor *);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
template <class T> struct CombatHandlePtrProxy {
  T *direct;
  ActorHandle handle;
  CombatHandlePtrProxy() : direct(0), handle(0) {}
  CombatHandlePtrProxy(const CombatHandlePtrProxy &s)
      : direct(s.direct), handle(s.handle) {}
  CombatHandlePtrProxy(T *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

typedef CombatHandlePtrProxy<Actor> CombatActorProxy;
struct CombatActorPtr {
  Actor *spObject;
  Actor *pObject;

  CombatActorPtr(const CombatActorProxy &source) : spObject(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, spObject);
      pObject = spObject;
    } else
      pObject = source.direct;
  }
};

class CombatTargetPtr {
public:
  TESObjectREFR *spObject, *pObject;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
};
struct CombatController {
  char controllerData[0x50];
  struct Inventory {
    char data[0x1bc];
    float fActorExtents;
  } *pCombatInventory;
  char state[0x10];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
struct CombatFlags {
  unsigned Flags;
  bool test(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
  void set(unsigned bit, bool value) {
    if (value)
      Flags |= 1u << bit;
    else
      Flags &= ~(1u << bit);
  }
};
extern float AITimer_fTimer;
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  CombatFlags Flags;
  struct Timer {
    float fStartTime, fTargetTime;
    void Start(float time) {
      fStartTime = AITimer_fTimer;
      fTargetTime = time;
    }
  } UpdateTimer;
  bool HasTargetLOS() const;
  bool GetTargetLastSeenLocation(NiPoint3 &) const;
  bool IsTargetKnown(float) const;
  bool GetTargetLastSuspectedLocation(NiPoint3 &) const;
  bool GetTargetLastDetectedEventLocation(NiPoint3 &) const;
  void SetAimLocation(const NiPoint3 &where) {
    AimLocation.x = where.x;
    AimLocation.y = where.y;
    AimLocation.z = where.z;
    UpdateTimer.Start(0);
    Flags.set(0, true);
  }
  CombatTargetPtrProxy GetTarget() const;
  CombatActorProxy GetAttacker() const {
    return pCombatController
               ? CombatActorProxy(pCombatController->spCachedAttacker,
                                  ActorHandle(pCombatController->hAttacker))
               : CombatActorProxy();
  }
};

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
};

class CombatTrackTargetAimController : public CombatAimController {
public:
  virtual void Update();
  float fMaxDistance;
  bool bTrackLastSeen;
};

struct AITimeStamp {
  float fTimeStamp;
  float Age() const { return AITimer_fTimer - fTimeStamp; }
};
class DetectionState : public NiRefObject {
public:
  char detectionData[0x18];
  NiPoint3 LastDetectedLocation;
  char times[0x10];
  AITimeStamp fLastDetectedTimeStamp;
  AITimeStamp GetLastDetectedTime() const { return fLastDetectedTimeStamp; }
};
extern float fCombatAimTrackTargetLastKnownThreshold_uValue_str, fCombatAimLastKnownLocationTimeLimit_uValue_str, fCombatAimTrackTargetUpdateTime_uValue_str;
// src: PC_PDB_2019 0x140ff0e90
void CombatTrackTargetAimController::Update() {
  CombatActorProxy source(GetAttacker());
  CombatActorPtr spattacker(source);
  Actor *attacker = spattacker.pObject;
  Actor *held = spattacker.spObject;
  {
    CombatTargetPtr sptarget(GetTarget());
    bool wasTracking = Flags.test(0) && !Flags.test(14);
    Flags.set(0, false);
    float distance = fMaxDistance + pCombatController->pCombatInventory->fActorExtents;
    NiPoint3 targetLocation;
    if (sptarget.pObject &&
        (fMaxDistance == FLT_MAX ||
         !(CombatUtilities::CalculateDistanceSquared(attacker, sptarget.pObject) >=
           distance * distance))) {
      if (bTrackLastSeen && wasTracking && !HasTargetLOS() &&
          GetTargetLastSeenLocation(targetLocation))
        SetAimLocation(targetLocation);
      else if (IsTargetKnown(fCombatAimTrackTargetLastKnownThreshold_uValue_str)) {
        float height = 0;
        if (sptarget.pActor) {
          NiPoint3 los;
          TESObjectREFR *ref = sptarget.pObject;
          height =
              sptarget.pActor->methods->GetLOSLocation(sptarget.pActor, &los, 3)
                  ->z -
              ref->data_Location.z;
        }

        NiPoint3A offset;
        offset.x = 0;
        offset.y = 0;
        offset.z = height;
        __declspec(align(16)) float result[4];
        _mm_store_ps(result, _mm_add_ps(_mm_load_ps(&sptarget.pObject->data_Location.x),
                                        _mm_load_ps(&offset.x)));
        NiPoint3 location = {result[0], result[1], result[2]};
        SetAimLocation(location);
      } else if (bTrackLastSeen &&
                 GetTargetLastSuspectedLocation(targetLocation))
        SetAimLocation(targetLocation);
      else if (!attacker->IsMobile()) {
        DetectionState *state = attacker->GetDetectionState(sptarget.pActor);
        if (state && state->GetLastDetectedTime().Age() < fCombatAimLastKnownLocationTimeLimit_uValue_str) {
          AimLocation = state->LastDetectedLocation;
          UpdateTimer.Start(0);
          Flags.set(0, true);
        } else if (GetTargetLastDetectedEventLocation(targetLocation))
          SetAimLocation(targetLocation);
      }
    }
    UpdateTimer.Start(fCombatAimTrackTargetUpdateTime_uValue_str);
    if (sptarget.spObject) {
      sptarget.spObject->handle.release();
      held = spattacker.spObject;
    }
  }
  if (held)
    held->handle.release();
}
