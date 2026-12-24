// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <cmath>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x1406f3d40
namespace ns_BGSProcedureSandbox_Process {
// src: PC_PDB_2019 0x1406f3d40

void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apData);

struct PackageParam {
	void* vtbl;
	uint8_t flags;
	uint8_t pad09[7];
	union { float fValue; void* pValue; };
};

class Actor {
public:
	int GetActorBaseEnergyLevel();
};

struct PackageFlagsHolder {
	uint8_t pad00[0x28];
	uint16_t usFlags;
};

struct BGSProcessParams {
	Actor* pActor;
	void* p08;
	void* pData;
	PackageFlagsHolder* pPackage;
	void* GetData() const { return pData; }
	Actor* GetActor() const { return pActor; }
};

class ProcTarget {
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18();
	virtual bool IsValid();
};

class BGSProcessContext;

class BGSProcedureSandboxExecState {
public:
	uint8_t pad00[0x40];
	ProcTarget* pTarget;
	void* pObject;
	uint8_t pad50[0x14];
	uint32_t uiFlags;
	uint8_t pad68[0xb0 - 0x68];
	float fMinWander;
	float fMaxWander;
	uint8_t padb8[0xd0 - 0xb8];
	float fEnergy;
	float fRadius;
	uint8_t padd8[0xe7 - 0xd8];
	bool bE7;
	uint8_t pade8[2];
	bool bEA;
	bool bEB;
	void Process(BGSProcessContext& arContext);
};

class BGSProcessContext { public:
	BGSProcessParams& rParams;
	BGSProcedureSandboxExecState& rExecState;
	bool bNodeDone;
	bool bNodeSucceeded;
	bool bSuccessCompletesPackage;
};

extern const float fAIWanderDefaultMinDist_uValue_str;
extern const float fSandboxCylinderTop_uValue_str;
extern const float fSandboxCylinderBottom_uValue_str;


class BGSProcedureSandbox {
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08();
	virtual void Base_Process(BGSProcessContext& arContext) const;
	virtual void v10(); virtual void v11();
	virtual void Process(BGSProcessContext& arContext) const;

	void* ParamArray;

	bool GetBool(unsigned int i, BGSProcessContext& c) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		return p ? (bool)((p->flags >> 1) & 1) : false;
	}
	bool GetBool(unsigned int i, BGSProcessContext& c, bool d) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) d = (p->flags >> 1) & 1;
		return d;
	}
	float GetFloat(unsigned int i, BGSProcessContext& c, float d) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) d = p->fValue;
		return d;
	}
	void* GetPtr(unsigned int i, BGSProcessContext& c) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) p = (PackageParam*)p->pValue;
		return p;
	}
};

static inline void SetFlag(uint32_t& f, uint32_t m, bool b) {
	if (b) f |= m; else f &= ~m;
}

void BGSProcedureSandbox::Process(BGSProcessContext& arContext) const
{
	BGSProcedureSandboxExecState& rState = arContext.rExecState;
	if (GetBool(3, arContext))
		arContext.rParams.pPackage->usFlags |= 2;
	if (rState.pTarget && rState.pTarget->IsValid()) {
		if (GetBool(1, arContext)) rState.uiFlags |= 1; else rState.uiFlags &= ~1;
		if (GetBool(2, arContext)) rState.uiFlags |= 2; else rState.uiFlags &= ~2;
		if (GetBool(4, arContext)) rState.uiFlags |= 8; else rState.uiFlags &= ~8;
		if (GetBool(5, arContext)) rState.uiFlags |= 0x10; else rState.uiFlags &= ~0x10;
		if (GetBool(9, arContext, (bool)((rState.uiFlags >> 4) & 1))) rState.uiFlags |= 0x40; else rState.uiFlags &= ~0x40;
		if (GetBool(6, arContext)) rState.uiFlags |= 0x20; else rState.uiFlags &= ~0x20;
		rState.bE7 = GetBool(7, arContext);
		rState.fEnergy = GetFloat(8, arContext, (float)arContext.rParams.GetActor()->GetActorBaseEnergyLevel());
		rState.fRadius = GetFloat(10, arContext, fAIWanderDefaultMinDist_uValue_str);
		rState.bEB = GetBool(11, arContext);
		rState.bEA = GetBool(12, arContext);
		rState.pObject = GetPtr(13, arContext);
		rState.fMinWander = std::abs(GetFloat(14, arContext, fSandboxCylinderTop_uValue_str));
		rState.fMaxWander = -std::abs(GetFloat(15, arContext, fSandboxCylinderBottom_uValue_str));
		rState.Process(arContext);
	} else {
		Base_Process(arContext);
		if (rState.pTarget && rState.pTarget->IsValid())
			rState.Process(arContext);
	}
}
}   // namespace ns_BGSProcedureSandbox_Process

// @f4 0x1406f79b0
namespace ns_BGSProcedureSandboxExecState_ShouldPickNewProcedure {
class Actor;

class TESObjectREFR;
class HandleManager;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, Handle> &rhs) : Handle(rhs) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;
class MarkerUserPointer : public NiPointer<TESObjectREFR> {
public:
  explicit MarkerUserPointer(const ReferenceHandle handle) {
    ReferenceManager::GetSmartPointer(handle, *this);
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ActorHandle GetMarkerUser(unsigned, bool) const;
};
class ActorState {
public:
  virtual void unresolved_vfunc_0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual void slot17();
  virtual void slot18();
  virtual void slot19();
  virtual void slot20();
  virtual void slot21();
  virtual void slot22();
  virtual void slot23();
  virtual void slot24();
  virtual void slot25();
  virtual void slot26();
  virtual void slot27();
  virtual void slot28();
  virtual void slot29();
  virtual void slot30();
  virtual void slot31();
  virtual void slot32();
  virtual void slot33();
  virtual void slot34();
  virtual void slot35();
  virtual unsigned GetSitSleepState() const;
};
class Actor : public TESObjectREFR {
public:
  char referenceAndMagicTarget[0x128 - sizeof(TESObjectREFR)];
  ActorState state;
  void StopInteractingQuick(bool, bool, bool);
};
class Calendar;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float Calendar_GetHour(const Calendar *);
extern bool Actor_IsPathing(const Actor *);
extern bool Actor_GetCurrentPathfindingGoal_NiPoint3(Actor *, NiPoint3 &);
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *, const NiPoint3 &);
extern ActorHandle hPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern float fSandboxGoalTooCloseToPlayer_uValue_str;
extern const float real_41c00000;
extern int BGSProcedureSandboxExecState_ProceduresForActivities[];
struct AITimeStamp {
  float fTimeStamp;
  AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
template <class T> struct SandboxArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  unsigned eState;
  SandboxArray<struct SandBoxTarget> PotentialTargets;
  SandboxArray<struct SandboxFurnitureInfo> PotentialFurnitures;
  const class IAIWorldLocation *pLocation;
  const class PackageTarget *pAllowedTargets;
  class BSPathingRequest *spPathRequest;
  class BSActorPathingMessageQueue *spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  int eProcedure;
  void *pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  AITimeStamp NextTimeToChangeLocations, NextTimeToScanWorld,
      AtLocationLongEnough;
  int iIdleMarkers;
  float HeightUp, HeightDown;
  ReferenceHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  ReferenceHandle hPrevTargetObject;
  unsigned iActivityStartDay;
  float fActivityStartHour, fActivityDuration, fEnergy, fMinWanderDist;
  int eActivity;
  unsigned char ucProcedureWeight[7];
  bool bStarted, bShouldPickNewProcedure, bChair, bBed, bWanderPreferred,
      bMightHaveNextLocation, bReservationWasStolen;
  bool hasFurnitureForActivity() const {
    switch (eActivity) {
    case 0:
      return bBed;
    case 1:
    case 2:
    case 3:
      return bChair;
    default:
      return false;
    }
  }

  bool flag(unsigned n) const { return ((uiBitFlag >> n) & 1) != 0; }
  bool MatchesActivity(int desired) const {
    if (eProcedure != desired && (eProcedure != 2 || desired != 3))
      return false;
    return true;
  }

protected:
  bool IsActivityFinished(bool *);
  bool IsActivityActive() const;
  bool ShouldPickNewProcedure(Actor *apActor) throw();
};
// src: PC_PDB_2019 0x1406f79b0
bool BGSProcedureSandboxExecState::ShouldPickNewProcedure(
    Actor *apActor) throw() {
  bool lostFurniture = false;
  if (bBed && !flag(1)) {
    bBed = false;
    lostFurniture = true;
  }
  if (bChair && !flag(4) && !flag(0)) {
    bChair = false;
    lostFurniture = true;
  }
  if (!bReservationWasStolen) {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceManager::GetSmartPointer(hCurrentTargetObject, sptarget);
    if (sptarget) {
      MarkerUserPointer spmarkerUser(
          sptarget->GetMarkerUser(cCurrentTargetMarker, false));
      if (spmarkerUser && spmarkerUser.m_pObject != apActor) {
        bReservationWasStolen = true;
        Actor *actor = spmarkerUser->cFormType == 65
                           ? static_cast<Actor *>(spmarkerUser.m_pObject)
                           : 0;
        if (actor) {
          unsigned state = actor->state.GetSitSleepState();
          if (state == 3 || state == 7)
            apActor->StopInteractingQuick(true, true, true);
        }
      }
    }
  }
  if (Actor_IsPathing(apActor)) {
    NiPoint3 goalPt;
    if (Actor_GetCurrentPathfindingGoal_NiPoint3(apActor, goalPt)) {
      float distance = fSandboxGoalTooCloseToPlayer_uValue_str;
      NiPointer<Actor> spPlayer;
      ActorManager::GetSmartPointer(hPlayer_2, spPlayer);
      if (spPlayer && TESObjectREFR_GetDistanceSqFromPoint(spPlayer, goalPt) < distance * distance)
        bReservationWasStolen = true;
    }
  }
  if (lostFurniture || bReservationWasStolen) {
    hPrevTargetObject.iBits = BSUntypedPointerHandle_21_5_hNull;
    hCurrentTargetObject.iBits = BSUntypedPointerHandle_21_5_hNull;
    cCurrentTargetMarker = 255;
    NextTimeToScanWorld = AITimeStamp();
    return true;
  }
  if (bShouldPickNewProcedure || eProcedure == -1 || fProcedureDuration <= 0 ||
      !bStarted || IsActivityFinished(0))
    return true;
  if (IsActivityActive() && hasFurnitureForActivity())
    return !MatchesActivity(BGSProcedureSandboxExecState_ProceduresForActivities[eActivity]);
  bool result = false;
  float elapsed = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - fLastTimeChanged;
  if (elapsed < 0)
    elapsed += real_41c00000;
  if (elapsed > fProcedureDuration)
    result = true;
  return result;
}
}   // namespace ns_BGSProcedureSandboxExecState_ShouldPickNewProcedure
