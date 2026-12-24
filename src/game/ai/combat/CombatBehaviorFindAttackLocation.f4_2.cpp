// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x141107a40
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindLateralAttackLocation_Enter {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  T *operator->() const { return m_pObject; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char referenceState[0xd0 - 0x30];
  NiPoint3 Location;
  char otherState[0x128 - 0xdc];
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void vf1();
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
  virtual float DoGetLookingHeight() const;
};
class Actor : public TESObjectREFR, public IMovementState {
public:
  bool IsMovementAnimationDriven() const;
  bool IsPointInAimCone(const NiPoint3 &arPoint, float afFOV) const;
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) || (rEntry.uiState & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

struct AITimer {
  float fStartTime, fTargetTime;
};
extern float AITimer_fTimer;
class CombatController;
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kPriority0, kPriority1, kPriority2 };
  CombatAimController(CombatController *apCombatController, PRIORITY aePriority,
                      const NiPoint3 &arAimLocation);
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
  virtual void Update();
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  unsigned char IsFlagClear(unsigned int auiBit) const { return ~(unsigned char)(Flags >> auiBit) & 1; }
  void CheckUpdate() {
    if (AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime && IsFlagClear(1))
      Update();
  }
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned int hTarget;
  PRIORITY ePriority, eCurrentPriority;
  unsigned int uiOwnerID;
  unsigned int Flags;
  AITimer UpdateTimer;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char rangeState[0x1c];
  float fDetectionRange;
  float GetMaxRange() const { return Min(fMaxRange, fDetectionRange); }
};
class CombatState;
class CombatController {
public:
  bool ChooseBestMovementDirection(const NiPoint3 &arDirection1, const NiPoint3 &arDirection2,
                                   float afDirectionWeight) const;
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x40];
  CombatAimController *pActiveAimController;
  char controllerState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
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

class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
};

class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation();
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const float DEG_60_CombatBehaviorFindAttackLocation, CombatPath_SMALL_RADIUS;
extern SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax,
    fCombatFindLateralAttackLocationDistanceMin, fCombatFindAttackLocationCheckLOSInitialTime;

extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(TESObjectREFR const *, NiPoint3 const &);

extern float CombatPath_CalculateSpeed_Actor_CombatPath_SPEED_CombatPath_DIRECTION(Actor *, int, int);
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T flags) : Flags(flags) {}
};
extern bool CombatController_CheckStraightPath(CombatController const *, NiPoint3 &, float, float, CombatFlagsT<int>);
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, NiPoint3 const &, float, CombatFlagsT<__int64>);
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline NiPoint3 operator*(float f, const NiPoint3 &a) { return NiPoint3(f * a.x, f * a.y, f * a.z); }
extern NiPoint3 *NiPoint3_UnitCross(const NiPoint3 *, NiPoint3 *, const NiPoint3 &);
class CombatBehaviorFindLateralAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatAimController> spAimController;
  AITimer CheckLOSTimer;
  void Enter();
};
// src: PC_PDB_2019 0x141107a40
void CombatBehaviorFindLateralAttackLocation::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));
  pController = CurrentController();
  if (pController->pActiveAimController) {
    const NiPoint3 &aim = pController->pActiveAimController->AimLocation;
    if (!spattacker.actor->IsMovementAnimationDriven() &&
        spattacker.actor->IsPointInAimCone(aim, DEG_60_CombatBehaviorFindAttackLocation)) {
      float range = pController->pCombatInventory->GetMaxRange();
      if (!(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(spattacker.actor, aim) >= range * range)) {
        const NiPoint3 &start = spattacker.actor->Location;
        BSPathingLocation attackerPathingLocation = BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(spattacker.actor);
        NiPoint3 targetVec;
        targetVec.x = start.x - aim.x;
        targetVec.y = start.y - aim.y;
        targetVec.z = start.z - aim.z;
        NiPoint3 leftVector;
        NiPoint3_UnitCross(&targetVec, &leftVector, NiPoint3_UNIT_Z);
        static const float directionWeight = 0.5f;
        bool left = pController->ChooseBestMovementDirection(leftVector, -leftVector, directionWeight);
        const float distance = fCombatFindLateralAttackLocationDistanceMax.uValue.f;
        const CombatFlagsT<int> &flags = CombatFlagsT<int>(0x8000001b);
        for (int i = 0; i < 2; ++i) {

          NiPoint3 newLocation = start + distance * (left ? leftVector : -leftVector);
          float speed = CombatPath_CalculateSpeed_Actor_CombatPath_SPEED_CombatPath_DIRECTION(spattacker.actor, 2, left ? 2 : 3);
          if (CombatController_CheckStraightPath(pController, newLocation, speed,
                            fCombatFindLateralAttackLocationDistanceMin.uValue.f, flags)) {
            spPath = CombatPathUtilities_CreateStraightPath(spattacker.actor, newLocation, CombatPath_SMALL_RADIUS, 2);
            spPath->Start();
            spAimController = new CombatAimController(
                CurrentController(), CombatAimController::kPriority2,
                NiPoint3(aim.x, aim.y, spattacker.actor->DoGetLookingHeight() + aim.z));
            spAimController->CheckUpdate();
            const float interval = fCombatFindAttackLocationCheckLOSInitialTime.uValue.f;
            CheckLOSTimer.fStartTime = AITimer_fTimer;
            CheckLOSTimer.fTargetTime = interval;
          }
          left = !left;
        }
      }
    }
  }
  if (!spPath.m_pObject) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_Enter
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
