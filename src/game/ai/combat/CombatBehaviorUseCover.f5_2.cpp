// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include <math.h>
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x1411be240
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCoverFlank_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// Both actor calls receive the target actor first.
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern float Actor_GetAimHeading(const Actor *);
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
inline bool HasElapsed(const AITimer &timer) { return AITimer_fTimer - timer.fStartTime >= timer.fTargetTime; }
template <class T> class CombatBlackboardKey;
extern CombatBlackboardKey<AITimer> CoverFlankRestrictionTimerKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const;
};

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(const T &aFlags) : Flags(aFlags) {}
};
void *AllocateDefaultAlignedBytes(unsigned __int64 aSize);
class CombatObject : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  // Q14: A failed allocation skips construction.
  static void *operator new(size_t aSize) throw() { return AllocateDefaultAlignedBytes(aSize); }
};
class CombatState {
public:
  bool GetTargetLastKnownLocation(NiPoint3 &arLastKnownLocation) const;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange;
};
class CombatMember;
class CombatGroup {
public:
  char groupState[0x20];
  BSTArray<CombatMember *, BSTArrayHeapAllocator> MemberArray;
  char targets[0x40];
  CombatBlackboard *pCombatBlackboard;
};
class CombatController {
public:
  char eventSource[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char controllerState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  CombatState *GetCombatState() const { return pCombatState; }
};
// The call passes the same three coordinates written by GetTargetLastKnownLocation.
extern bool CombatController_CheckMovement_NiPoint3_float(const CombatController *self, const NiPoint3 &arLocation, float afRadius);
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

class CombatAIFormulas {
public:
  static void CalcCoverRanges(Actor *apActor, const NiPoint3 &arTargetLocation, CombatRange &arCoverRange);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};

class CombatCoverSearchData {
public:
  char searchData[0x78];
  CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                        const CombatRange &arCoverRange, const CombatRange &arMaximumCoverRange);
  ~CombatCoverSearchData();
};
class CombatCoverSearch : public CombatObject {
public:
  char searchState[0x168];
  CombatCoverSearch(const CombatCoverSearchData &arSearchData);
};
class CombatCoverSearchResult : public CombatObject {
public:
  char resultState[0x10];
  CombatCoverSearchResult(CombatCoverSearch *apCoverSearch);
};
// Both assignments use the concrete search types constructed immediately before each call.
extern NiPointer<CombatCoverSearch> &NiPointer_CombatCoverSearch_operator_assign_CombatCoverSearch(NiPointer<CombatCoverSearch> *self,
                                                   CombatCoverSearch *apObject);
extern NiPointer<CombatCoverSearchResult> &NiPointer_CombatCoverSearchResult_operator_assign(NiPointer<CombatCoverSearchResult> *self,
                                                         CombatCoverSearchResult *apObject);

namespace CombatMathUtilities {
struct ShapeHeader {
  unsigned short usID;
  unsigned char eType;
  bool bFlag;
};
struct PlaneShape {
  ShapeHeader header;
  NiPoint3 normal;
  float fDistance;
  NiPoint3 point;
};
class GenericShape {
public:
  char shapeData[0xa0];
  template <class T> GenericShape(const T &arShape) {
    memcpy_s(shapeData, sizeof(shapeData), &arShape, sizeof(T));
  }
};
} // namespace CombatMathUtilities
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

class CombatPathingRequest {
public:
  void AddSearchArea(const CombatMathUtilities::GenericShape &arShape, unsigned short ausSearchAreaID,
                     bool abAddUnique);
};
class CombatPath : public CombatObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual CombatPathingRequest *GetPathingRequest();
};
// The assignment takes the path returned by CreateGenericPath and its return value is unused.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatPath(NiPointer<CombatPath> *self, CombatPath *apObject);
extern void CombatPath_SetSearchRadius(CombatPath *self, float afDistance);
extern void CombatPath_SetSearchDistance(CombatPath *self, float afDistance);

class CombatPathingGoalPolicyFindFlankCover {
public:
  CombatPathingGoalPolicyFindFlankCover(CombatCoverSearch *apCoverSearch, float afTargetHeading)
      : pRequest(0), spCoverSearch(apCoverSearch) {
    if (spCoverSearch)
      spCoverSearch->IncRefCount();
    fTargetHeading = afTargetHeading;
  }
  ~CombatPathingGoalPolicyFindFlankCover() {
    if (spCoverSearch) {
      long remaining = _InterlockedDecrement(reinterpret_cast<long *>(&spCoverSearch->m_uiRefCount));
      if (remaining == 0)
        spCoverSearch->DeleteThis();
    }
  }
  CombatPathingRequest *pRequest;
  // The last release reads the member again after decrementing its count.
  CombatCoverSearch *spCoverSearch;
  float fTargetHeading;
};
class CombatPathUtilities {
public:
  template <class Goal>
  static CombatPath *CreateGenericPath(Actor *apActor, const Goal &arGoalPolicy,
                                       CombatFlagsT<__int64> aParameters);
};

struct FindThreatenedMemberCountFunctor {
  FindThreatenedMemberCountFunctor(NiPointer<Actor> &arTarget, unsigned int &aruiCount)
      : rTarget(arTarget), ruiCount(aruiCount) {
    ruiCount = 0;
  }
  NiPointer<Actor> &rTarget;
  unsigned int &ruiCount;
};
extern void CombatGroup_ForEachActiveMemberT_lambda_8843e561(CombatGroup *self, FindThreatenedMemberCountFunctor &arFunctor, Actor *apExclude);

extern const float fCombatCoverFlankTargetAimCone_uValue_str, fCombatCoverFlankTargetAimConeOffset_uValue_str, fCombatCoverFlankTargetAimDelta_uValue_str, fCombatCoverFlankSearchRadius_uValue_str, fCombatCoverFlankSearchDistance_uValue_str;
extern const unsigned int iCombatCoverFlankMemberCount_uValue_str;
extern float DEG_1_CombatBehaviorUseCover, DEG_90_CombatBehaviorUseCover, NiPoint3_ZERO_z, TWOPI_CombatBehaviorUseCover;

class CombatBehaviorFindCover {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  char coverState[0x20];

protected:
  void QueuePath();
};
class CombatBehaviorCoverFlank : public CombatBehaviorFindCover {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1411be240
void CombatBehaviorCoverFlank::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));
  NiPoint3 targetLocation;
  const NiPoint3A &attackerLocation = spattacker.actor->data.Location;
  if (Actor_IsPointInAimCone(sptarget.actor, attackerLocation, DEG_1_CombatBehaviorUseCover * fCombatCoverFlankTargetAimCone_uValue_str) &&
      CurrentController()->GetCombatState()->GetTargetLastKnownLocation(targetLocation)) {
    CombatGroup *pGroup = CurrentController()->pCombatGroup;
    if (pGroup->MemberArray.size > 1) {
      if (HasElapsed(pGroup->pCombatBlackboard->GetValue(CoverFlankRestrictionTimerKey))) {
        CombatRange coverRange, maximumCoverRange;
        CombatAIFormulas::CalcCoverRanges(spattacker.actor, targetLocation, coverRange);
        float fCoverMaxRange = coverRange.fMaxRange;
        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.actor, targetLocation));
        float fMaxRange = CurrentController()->pCombatInventory->fMaxRange;
        fMaxRange = fMaxRange < fDistance ? fMaxRange : fDistance;
        fMaxRange = fMaxRange > fCoverMaxRange ? fMaxRange : fCoverMaxRange;
        maximumCoverRange.fMinRange = coverRange.fMinRange;
        maximumCoverRange.fMaxRange = fMaxRange;
        if (CombatController_CheckMovement_NiPoint3_float(CurrentController(), targetLocation, fMaxRange)) {
          unsigned int uithreatenedMemberCount;
          FindThreatenedMemberCountFunctor findThreatenedMemberCountFunctor(sptarget.held,
                                                                            uithreatenedMemberCount);
          CombatGroup_ForEachActiveMemberT_lambda_8843e561(pGroup, findThreatenedMemberCountFunctor, spattacker.actor);
          if (uithreatenedMemberCount + 1 >= iCombatCoverFlankMemberCount_uValue_str) {
            NiPointer_CombatCoverSearch_operator_assign_CombatCoverSearch(&spCoverSearch, new CombatCoverSearch(CombatCoverSearchData(
                                              CurrentController(), 0x201, coverRange, maximumCoverRange)));
            NiPointer_CombatCoverSearchResult_operator_assign(&spCoverSearchResult, new CombatCoverSearchResult(spCoverSearch));
            CombatPathingGoalPolicyFindFlankCover coverGoal(spCoverSearch, Actor_GetAimHeading(sptarget.actor));
            NiPointer_CombatPath_operator_assign_CombatPath(&spPath, CombatPathUtilities::CreateGenericPath(spattacker.actor, coverGoal, 5));
            CombatPath_SetSearchRadius(spPath, fCombatCoverFlankSearchRadius_uValue_str);
            CombatPath_SetSearchDistance(spPath, fCombatCoverFlankSearchDistance_uValue_str);
            float fTargetHeading = Actor_GetAimHeading(sptarget.actor);
            // The vector subtraction reads and writes aligned points.
            __declspec(align(16)) NiPoint3A targetPoint(targetLocation);
            __declspec(align(16)) NiPoint3A targetVec = attackerLocation - targetPoint;
            float fDiff = targetVec.GetZAngleFromVector() - fTargetHeading;
            float fSign = 0.0f;
            if (fDiff != 0.0f) {
              fSign = 1.0f;
              if (fDiff < 0.0f) {
                if (fDiff > -3.14159274f) {
                  fDiff = -fDiff;
                  fSign = -1.0f;
                } else
                  fDiff += TWOPI_CombatBehaviorUseCover;
              } else if (fDiff > 3.14159274f) {
                fDiff = TWOPI_CombatBehaviorUseCover - fDiff;
                fSign = -1.0f;
              }
            }
            fDiff = fabsf(fDiff);
            if (fDiff > fCombatCoverFlankTargetAimDelta_uValue_str * DEG_1_CombatBehaviorUseCover) {
              CombatMathUtilities::PlaneShape plane;
              plane.normal.z = NiPoint3_ZERO_z;
              float fAngle = (fDiff - DEG_90_CombatBehaviorUseCover - fCombatCoverFlankTargetAimConeOffset_uValue_str * DEG_1_CombatBehaviorUseCover) * fSign + fTargetHeading;
              plane.header.usID = 0;
              plane.header.bFlag = false;
              plane.header.eType = CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;
              plane.normal.x = sinf(fAngle);
              plane.normal.y = cosf(fAngle);
              plane.fDistance = targetLocation.Dot(plane.normal);
              plane.point = targetLocation;
              CombatMathUtilities::GenericShape searchArea(plane);
              spPath->GetPathingRequest()->AddSearchArea(searchArea, 0, false);
            }
            QueuePath();
          }
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorCoverFlank_Enter
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
