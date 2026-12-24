// Functions of game/ai/combat/CombatArea in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include <float.h>
#include <new>

// @f4 0x140ffca60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_CombatAreaHoldPosition_ctor_CombatController_CombatAreaHoldPosition_Area {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct BlackboardReadGuard {
  BSReadWriteLock *lock;
  explicit BlackboardReadGuard(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
  ~BlackboardReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};

class CombatBlackboard {
public:
  unsigned char Map[0x30];
  CombatBehaviorStack Stack;
  BSReadWriteLock Lock;
};

class CombatTarget;
class CombatMember;
class CombatCluster;
class CombatGroupDetectionListener;

class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
  BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
  NiPointer<CombatGroupDetectionListener> spDetectionListener;
  BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
  AITimer CombatStrengthTimer, UpdateTimer, CombatMusicUpdateTimer, StealthPointUpdateTimer;
  CombatBlackboard *pCombatBlackboard;
};

class CombatEventSource {
  unsigned char Map[0x30];
  BSSpinLock Lock;
  unsigned uiRegisteredEvents, uiModifiedCount;
};

class CombatController : public CombatEventSource {
public:
  CombatGroup *pCombatGroup;
};
namespace CombatMathUtilities {
class GenericShape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
  char shapeData[156];
  GenericShape() : ucType(255) {}
};
} // namespace CombatMathUtilities
class TESForm;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull, hPlayer_2;
extern float AITimer_fTimer;
class CombatObjectBase : public NiRefObject {
public:
  virtual ~CombatObjectBase();
};

class CombatObject : public CombatObjectBase {};

class CombatArea : public CombatObject {
public:
  virtual ~CombatArea();

  CombatController *pCombatController;
  TESForm *pOwner;
  AITimer UpdateTimer;
  unsigned ePriority;
  bool bEnabled, bActive;
};

class CombatAreaShape : public CombatArea {
public:
  virtual ~CombatAreaShape();
  CombatMathUtilities::GenericShape Shape;
  TESForm *pSpace;
  CombatAreaShape(CombatController *, TESForm *, const CombatMathUtilities::GenericShape &);
};

class CombatAreaReference : public CombatAreaShape {
public:
  RefHandle hRef;
  AITimer UpdateRefTimer;
  virtual ~CombatAreaReference();
  __forceinline CombatAreaReference(CombatController *controller)
      : CombatAreaShape(controller, 0, CombatMathUtilities::GenericShape()), hRef() {
    UpdateRefTimer.fStartTime = -FLT_MAX;
    UpdateRefTimer.fTargetTime = -FLT_MAX;
    hRef.iBits = BSUntypedPointerHandle_21_5_hNull;
    const float now = AITimer_fTimer;
    float &startTime = UpdateTimer.fStartTime;
    UpdateTimer.fTargetTime = 0.25f;
    startTime = now;
  }
};

class CombatAreaHoldPosition : public CombatAreaReference {
public:
  class Area {
  public:
    CombatMathUtilities::GenericShape Shape;
    TESForm *pSpace;
    RefHandle hRef;
    Area(const CombatMathUtilities::GenericShape &shape, TESForm *space, RefHandle ref)
        : Shape(shape), pSpace(space), hRef(ref) {}
    Area(const Area &);
  };
  enum HOLD_AREA { FirstArea, SecondArea, ThirdArea };
  struct HoldEntry {
    HOLD_AREA kind;
    Area area;
    HoldEntry(HOLD_AREA type, const CombatMathUtilities::GenericShape &shape, TESForm *space, RefHandle ref)
        : kind(type), area(shape, space, ref) {}
    HoldEntry(HOLD_AREA type, const Area &source) : kind(type), area(source) {}
  };
  typedef BSTArray<HoldEntry, BSTArrayHeapAllocator> AreaArray;
  static __forceinline HoldEntry &Back(AreaArray &array) {
    return static_cast<HoldEntry *>(array.data)[array.size - 1];
  }
  static __forceinline unsigned Append(AreaArray &array, const HoldEntry &copy) {
    const HOLD_AREA kind = copy.kind;
    unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array),
                                            array.capacity, sizeof(HoldEntry));
    HoldEntry *dest = static_cast<HoldEntry *>(array.data) + index;
    new (dest) HoldEntry(kind, copy.area);
    return index;
  }
  AreaArray HoldAreaArray;
  AITimer InvalidateAreaTimer;
  int iActiveAreaIndex;

protected:
  void SetActiveArea(int);
  long EligibleIndex(int kind, unsigned index);

public:
  virtual ~CombatAreaHoldPosition();
  CombatAreaHoldPosition(CombatController *, Area *const);
};

extern char CombatAreaInvalidatedAreaSetKey;
extern unsigned CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, CombatEventT_CombatActorKilledEvent_uiEventID, CombatEventT_CombatGroupMergedEvent_uiEventID;
// The lookup passes the key by address and forwards the returned set directly to the membership test.
extern void *CombatBlackboard_Get_CombatArea(const CombatBlackboard *board, void *key);
extern bool BSTSetBase_GetIsElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void *set, const RefHandle &handle);
class CombatPtr {
public:
  const void *pPointer;
  unsigned uiOffset;
};

class CombatDelegateBase {
public:
  CombatPtr pObjectPtr;
  void (*pFunction)();
};

extern void CombatPtr_ctor_void(CombatDelegateBase *, CombatAreaHoldPosition *);
// Only the event callback addresses are stored here.
extern void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent(), CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatActorKilledEvent(), CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent();
extern void CombatEventSource_Register(CombatEventSource *, unsigned, const CombatDelegateBase &);

__forceinline long CombatAreaHoldPosition::EligibleIndex(int kind, unsigned index) {
  if (kind == ThirdArea) {
    HoldEntry &last = Back(HoldAreaArray);
    CombatBlackboard *board = pCombatController->pCombatGroup->pCombatBlackboard;
    bool excluded;
    {
      BlackboardReadGuard guard(&board->Lock);
      void *set = CombatBlackboard_Get_CombatArea(board, &CombatAreaInvalidatedAreaSetKey);
      excluded = set && BSTSetBase_GetIsElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(set, last.area.hRef);
    }
    if (excluded)
      return -1;
  }
  return index;
}

// src: PC_PDB_2019 0x140ffca60
CombatAreaHoldPosition::CombatAreaHoldPosition(CombatController *apCombatController,
                                               Area *const arHoldAreaArray)
    : CombatAreaReference(apCombatController) {
  InvalidateAreaTimer.fStartTime = -FLT_MAX;
  InvalidateAreaTimer.fTargetTime = -FLT_MAX;
  iActiveAreaIndex = -1;
  long active = -1;
  for (int kind = 0; kind < 3; ++kind) {
    const Area &area = arHoldAreaArray[kind];
    if (!area.pSpace)
      continue;
    const unsigned index =
        Append(HoldAreaArray, HoldEntry(static_cast<HOLD_AREA>(kind), area.Shape, area.pSpace, area.hRef));
    const long eligible = EligibleIndex(kind, index);
    active = active > eligible ? active : eligible;
  }
  ePriority = arHoldAreaArray[0].hRef.iBits == hPlayer_2 ? 5 : 3;
  SetActiveArea(static_cast<int>(active));
  {
    CombatDelegateBase delegate;
    CombatPtr_ctor_void(&delegate, this);
    delegate.pFunction = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent;
    CombatEventSource_Register(pCombatController, CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, delegate);
    CombatPtr_ctor_void(&delegate, this);
    delegate.pFunction = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatActorKilledEvent;
    CombatEventSource_Register(pCombatController, CombatEventT_CombatActorKilledEvent_uiEventID, delegate);
    CombatPtr_ctor_void(&delegate, this);
    delegate.pFunction = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent;
    CombatEventSource_Register(pCombatController, CombatEventT_CombatGroupMergedEvent_uiEventID, delegate);
  }
}
}   // namespace ns_CombatAreaHoldPosition_ctor_CombatController_CombatAreaHoldPosition_Area
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
