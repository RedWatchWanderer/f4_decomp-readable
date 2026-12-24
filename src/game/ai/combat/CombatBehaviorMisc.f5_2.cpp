// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include "Actor.h"
#include "AITimer.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"

// @f4 0x14116da00
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCheckUnreachableTarget_Update {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS


class CombatBehaviorController;
class CombatGroup;
class CombatInventory;

template <class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *p = pPtr;
    if (p && p->DecRef() == 0)
      p->DeleteThis();
  }
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Both static handle lookups take the handle and output reference directly.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(
    ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<Actor *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(
    const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<Actor *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern ActorHandle hPlayer_2;
// Q14: explicit copy ctor preserves frame size (our stand-in types for CombatHandlePtrProxy/CombatHandlePtr: ActorKey, ActorSource, ActorRef).
struct ActorKey : ActorHandle {
  ActorKey(const ActorKey &source) { iBits = source.iBits; }
  ActorKey(const ActorHandle &source) { iBits = source.iBits; }
};
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorKey h) : direct(ptr) {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : static_cast<const ActorHandle &>(h)).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorHandle &handle) {
    ActorHandle aHandle = handle;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(aHandle, held);
    actor = held;
  }
  operator Actor *() const { return actor; }
  Actor &operator*() const { return *actor; }
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
  BGSWorldLocation() {}
  BGSWorldLocation(const BSPathingLocation &arLocation);
};
extern float Actor_GetHeight(const Actor *self);
extern float Actor_GetRadius(const Actor *self);
// The member takes the caller's result buffer after the object pointer.
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *self, BGSWorldLocation *result);
// Q14: movement interface view; slot 16 returns a float while the shared header declares it void (our names: MovementMethods, ActorEyeView).
struct MovementMethods {
  void *other[16];
  float (*GetEyeOffset)(ActorState *);
};
struct ActorEyeView : TESObjectREFR, MagicTarget {
  ActorState movement;
};
static inline float GetEyeOffset(Actor &actor) {
  ActorState &state = reinterpret_cast<ActorEyeView &>(actor).movement;
  return (*reinterpret_cast<MovementMethods **>(&state))->GetEyeOffset(&state);
}

// The path end is a local copy with its own cleanup.
extern void BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation &source);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern bool BSPathingLocation_ResolveNavMeshLocation_void(BSPathingLocation *self);
struct ScopedLocation : BSPathingLocation {
  explicit ScopedLocation(const BSPathingLocation &source) { BSPathingLocation_ctor_BSPathingLocation(this, source); }
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

struct BSPathingNode {
  BSPathingLocation Location;
  class MovementMessage *spActionAtNode;
  NiPoint3 Tangent;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char requestData[0x48 - 0xc];
  struct {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
  } Goal;
  char restrictionsAndSearch[0xc0 - 0x98];
  struct {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    class BSPathingLockData *spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
  } ActorAttributes;
  void DeleteThis() { delete this; }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self);
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  char solutionData[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  const BSPathingLocation *GetLastLocation() const {
    if (CurrentPathingNodes.size == 0)
      return 0;
    return &static_cast<BSPathingNode *>(CurrentPathingNodes.data)[CurrentPathingNodes.size - 1].Location;
  }
  void DeleteThis() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
};
class CombatPath : public NiRefObject {
public:
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Update();
  virtual void Start();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual BSPathingRequest *GetPathingRequest();
  int ePathType;
  int eResult;
  int eState;
};
class CombatPathManager {
public:
  bool GetPath(const CombatPath *apPath, BSTSmartPointer<BSPathingRequest> &arspRequest,
               BSTSmartPointer<BSPathingSolution> &arspPath);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_112;
// Q14: converting constructor reproduces the game's path-flag temporary store before CreatePath (our name: CombatPathFlag).
struct CombatPathFlag {
  __int64 iFlags;
  explicit CombatPathFlag(__int64 bits) : iFlags(bits) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  template <class F> CombatFlagsT(const F &flags) : Flags(flags.iFlags) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *apActor, Actor *apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
};
class CombatUtilities {
public:
  static float CalculatePathingDistanceSquared(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2,
                                               float afLocationHeight1, float afLocationHeight2);
  static bool CalculateMovementLOS(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation,
                                   const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit,
                                   float *apDistanceFraction);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
class CombatGroup {
public:
  bool IsTarget(Actor *apActor) const;
};
template<class T> static __forceinline void RemoveAt(BSTArray<T, BSTArrayHeapAllocator> &items, unsigned int index) {
  if (items.size == 1) {
    if (items.data)
      items.size = 0;
  } else {
    items.MoveItems(items.data, index, index + 1, items.size - index - 1, sizeof(T));
    --items.size;
  }
}
struct CombatUnreachableTarget {
  ActorHandle hTarget;
  char locationData[0x1c];
  float fDistance;
  float fPad;
};
class CombatState {
public:
  BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargets;
  float GetUnreachableTargetDistance(Actor *apTarget) const;
  void ModifyUnreachableTargetDistance(Actor *apTarget, const BGSWorldLocation &arTargetWorldLoc, float afDistance,
                                       bool abMax);
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool CombatController_CheckMovement_BGSWorldLocation_float(const CombatController *self, const BGSWorldLocation &arWorldLoc, float afRadius);
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
extern float AITimer_fTimer;
static inline void SetTimer(AITimer &timer, float duration) {
  timer.fStartTime = AITimer_fTimer;
  timer.fTargetTime = duration;
}
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}
struct UnreachableTargetEntry {
  ActorHandle Key;
  AITimeStamp Value;
  UnreachableTargetEntry *pNext;
};
struct NoOpPreviousValueFunctor {};
// The map passes its kernel subobject, entry storage and callback by address.
extern bool BSTScatterTableKernel_SetAt_CombatBehaviorMisc(void *self, void *apTable, unsigned int auiHashValue, const void *aKey,
                          const AITimeStamp &aValue, void *arPreviousValueHandler);
// Rehash receives the same kernel address as insertion.
extern void BSTScatterTableBase_Rehash_CombatBehaviorMisc(void *self);
class UnreachableTargetTable {
public:
  char pad[8];
  unsigned int uiPad;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiGood;
  UnreachableTargetEntry *pSentinel;
  char allocatorPad[8];
  UnreachableTargetEntry *pEntries;
  void *Kernel() { return &uiPad; }
  __forceinline void SetAt(const ActorHandle &aKey, const AITimeStamp &aValue) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey.iBits, 0);
    unsigned int uiHashValue = uiHash;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorMisc(Kernel(), pEntries, uiHashValue, &aKey, aValue, &functor))
      BSTScatterTableBase_Rehash_CombatBehaviorMisc(Kernel());
  }
  __forceinline const UnreachableTargetEntry *Find(const ActorHandle &aKey) const {
    const ActorHandle key = aKey;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, key.iBits, 0);
    const UnreachableTargetEntry *pFound = 0;
    if (pEntries) {
      const UnreachableTargetEntry *pEntry = &pEntries[uiHash & (uiSize - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->Key.iBits == key.iBits) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    return pFound;
  }
  __forceinline bool GetAt(const ActorHandle &aKey, AITimeStamp &arValue) const {
    const UnreachableTargetEntry *pEntry = Find(aKey);
    if (pEntry) {
      arValue = pEntry->Value;
      return true;
    }
    return false;
  }
};
extern float fCombatUnreachableTargetCheckTime_uValue_str;
extern float fCombatUnreachableTargetCurrentScoreMult_uValue_str;
extern float fCombatUnreachableTargetPlayerScoreMult_uValue_str;
class CombatBehaviorAction {};
class CombatUnreachableTargetAddedEvent;
class CombatAreaChangedEvent;
template <class T, class Event> class CombatBehaviorEventSink {};
class CombatBehaviorCheckUnreachableTarget
    : public CombatBehaviorAction,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatUnreachableTargetAddedEvent>,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatAreaChangedEvent> {
public:
  UnreachableTargetTable UnreachableTargetMap;
  NiPointer<CombatPath> spPath;
  AITimer WaitTimer;
  ActorHandle hCurrentTarget;
  void Update();
};
// src: PC_PDB_2019 0x14116da00
void CombatBehaviorCheckUnreachableTarget::Update() {
  if (spPath) {
    spPath->Update();
    if (spPath->eState != 1 && spPath->eState != 7)
      return;
    if (spPath->eResult == 1 || spPath->eResult == 3 || spPath->eResult == 7 || spPath->eResult == 9)
      return;
    ActorRef spunreachableTarget(hCurrentTarget);
    if (spunreachableTarget) {
      CombatState *pcombatState = CurrentController()->pCombatState;
      float fdistance = pcombatState->GetUnreachableTargetDistance(spunreachableTarget);
      BSTSmartPointer<BSPathingRequest> sprequest;
      BSTSmartPointer<BSPathingSolution> spsolution;
      if (spPath->eResult == 8 && BSTSingletonSDMBase_pinstanceS_112->GetPath(spPath, sprequest, spsolution) &&
          spsolution->CurrentPathingNodes.size != 0) {
        CombatController *pcontroller = CurrentController();
        ActorRef spattacker(ActorSource(pcontroller->spCachedAttacker, pcontroller->hAttacker));
        ScopedLocation pathEndLocation(*spsolution->GetLastLocation());
        if (!(sprequest->ActorAttributes.ucTraversalFlags & 8) || BSPathingLocation_ResolveNavMeshLocation_void(&pathEndLocation)) {
          if (CombatUtilities::CalculatePathingDistanceSquared(pathEndLocation.Location,
                                                               sprequest->Goal.Location.Location,
                                                               Actor_GetHeight(spattacker.actor),
                                                               Actor_GetHeight(spunreachableTarget)) <
              fdistance * fdistance) {
            float fdeltaX = sprequest->Goal.Location.Location.x - pathEndLocation.Location.x;
            float fdeltaY = sprequest->Goal.Location.Location.y - pathEndLocation.Location.y;
            float fdistanceSquared = fdeltaX * fdeltaX + fdeltaY * fdeltaY;
            float fradius = Actor_GetRadius(spunreachableTarget);
            fradius += Actor_GetRadius(spattacker.actor);
            float fradiusSquared = fradius * fradius;
            if (fdistanceSquared < fradiusSquared ||
                CombatUtilities::CalculateMovementLOS(
                    *spattacker.actor, *spunreachableTarget,
                    pathEndLocation.Location + NiPoint3(0.0f, 0.0f, GetEyeOffset(*spattacker.actor)),
                    sprequest->Goal.Location.Location + NiPoint3(0.0f, 0.0f, GetEyeOffset(*spunreachableTarget)),
                    0, 0, 0)) {
              fdistance = fdistanceSquared > fradiusSquared ? sqrtf(fdistanceSquared) : 0.0f;
            }
          }
        }
      }
      BGSWorldLocation worldLocation(spPath->GetPathingRequest()->Goal.Location);
      CurrentController()->pCombatState->ModifyUnreachableTargetDistance(spunreachableTarget, worldLocation,
                                                                         fdistance, false);
    }
    AITimeStamp now = { AITimer_fTimer };
    UnreachableTargetMap.SetAt(hCurrentTarget, now);
    spPath = 0;
    SetTimer(WaitTimer, CurrentController()->pCombatState->UnreachableTargets.size != 0 ? fCombatUnreachableTargetCheckTime_uValue_str : 0.0f);
  } else {
    if (!(AITimer_fTimer - WaitTimer.fStartTime >= WaitTimer.fTargetTime))
      return;
    float fbestScore = 0.0f;
    unsigned int uiBestIndex = static_cast<unsigned int>(-1);
    CombatController *pcontroller = CurrentController();
    ActorRef spattacker(ActorSource(pcontroller->spCachedAttacker, pcontroller->hAttacker));
    pcontroller = CurrentController();
    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> &rtargets = pcontroller->pCombatState->UnreachableTargets;
    CombatGroup *pgroup = pcontroller->pCombatGroup;
    for (unsigned int i = 0; i < rtargets.size; ++i) {
      CombatUnreachableTarget &rentry = static_cast<CombatUnreachableTarget *>(rtargets.data)[i];
      ActorRef sptarget(rentry.hTarget);
      if (sptarget.actor && pgroup->IsTarget(sptarget.actor)) {
        BGSWorldLocation targetLocation;
        if (CombatController_CheckMovement_BGSWorldLocation_float(pcontroller, *TESObjectREFR_GetWorldLocation(sptarget.actor, &targetLocation), 0.0f)) {
          AITimeStamp flastUpdateTimeStamp;
          flastUpdateTimeStamp.fTimeStamp = -FLT_MAX;
          UnreachableTargetMap.GetAt(rentry.hTarget, flastUpdateTimeStamp);
          float felapsed = AITimer_fTimer - flastUpdateTimeStamp.fTimeStamp;
          float fscore = felapsed * felapsed * 4096.0f /
                         sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.actor, sptarget.actor));
          fscore *= rentry.hTarget == pcontroller->hTarget ? fCombatUnreachableTargetCurrentScoreMult_uValue_str : 1.0f;
          fscore *= rentry.hTarget == hPlayer_2 ? fCombatUnreachableTargetPlayerScoreMult_uValue_str : 1.0f;
          if (fscore > fbestScore) {
            fbestScore = fscore;
            uiBestIndex = i;
          }
        }
      } else {
        RemoveAt(rtargets, i);
        --i;
      }
    }
    if (uiBestIndex != static_cast<unsigned int>(-1)) {
      CombatUnreachableTarget &rtarget = static_cast<CombatUnreachableTarget *>(rtargets.data)[uiBestIndex];
      // Q14: named ActorHandle copy before assignment/CreatePath schedules the array base load and keeps rtarget.hTarget in eax.
      ActorHandle htarget = rtarget.hTarget;
      hCurrentTarget = htarget;
      float fradius = rtarget.fDistance;
      spPath = CombatPathUtilities::CreatePath(spattacker.actor, ActorRef(htarget), fradius, CombatPathFlag(0x415));
      spPath->Start();
      WaitTimer.fStartTime = -FLT_MAX;
      WaitTimer.fTargetTime = -FLT_MAX;
    } else if (rtargets.size > 0) {
      SetTimer(WaitTimer, fCombatUnreachableTargetCheckTime_uValue_str);
    } else {
      CombatBehaviorController_pCurrentThread->Ascend();
    }
  }
}
}   // namespace ns_CombatBehaviorCheckUnreachableTarget_Update
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
