// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14089d760
namespace ns_CombatController_ChangeProcessLevel {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatInventory;
class CombatState;
class CombatGroup;
class CombatBehaviorController;
class TaskQueueInterface;
enum PROCESS_TYPE { PROCESS_HIGH };
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x20];
  float fLowMovementDelta;
  char cacheState[0x178 - 0x94];
  Actor *spCachedAttacker, *spCachedTarget;
  void ChangeProcessLevel(PROCESS_TYPE, PROCESS_TYPE);
};

extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern float fCombatChangeProcessFaceTargetDistance_uValue_str;
extern void CombatState_ChangeProcessLevel(CombatState *self, int aeOldLevel, int aeNewLevel);
extern void CombatGroup_ChangeMemberProcessLevel(CombatGroup const *self, class Actor *apMember,
                          int aeOldLevel, int aeNewLevel);
extern void CombatBehaviorController_Abort(CombatBehaviorController *self);
extern void CombatController_StartBehaviorController(CombatController *self);
extern int Actor_GetProcessLevel(Actor const *self);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern void TaskQueueInterface_QueueActorSetPosition(TaskQueueInterface *self, class Actor *apActor,
                          class TESObjectCELL *apCell,
                          class NiPoint3 const &aLocation, float afHeading,
                          bool abUpdatePitchRoll, bool aUpdate3dPosition);
// src: PC_PDB_2019 0x14089d760
void CombatController::ChangeProcessLevel(PROCESS_TYPE aeOldLevel,
                                          PROCESS_TYPE aeNewLevel) {
  ActorRef spattacker(ActorSource(spCachedAttacker, hAttacker));
  Actor *attacker = spattacker.actor;
  CombatState_ChangeProcessLevel(pCombatState, aeOldLevel, aeNewLevel);
  CombatGroup_ChangeMemberProcessLevel(pCombatGroup, attacker, aeOldLevel, aeNewLevel);
  if (aeOldLevel == PROCESS_HIGH || aeNewLevel == PROCESS_HIGH) {
    CombatBehaviorController_Abort(pBehaviorController);
    CombatController_StartBehaviorController(this);
    fLowMovementDelta = -1.0f;
  }
  ActorRef sptarget(ActorSource(spCachedTarget, hTarget));
  Actor *target = sptarget.actor;
  if (aeNewLevel == PROCESS_HIGH && target &&
      Actor_GetProcessLevel(target) == PROCESS_HIGH) {
    __m128 delta = _mm_sub_ps(target->position, attacker->position);
    NiPoint3 targetVec = {delta.m128_f32[0], delta.m128_f32[1],
                          delta.m128_f32[2]};
    if ((targetVec.x != 0 || targetVec.y != 0) &&
        targetVec.y * targetVec.y + targetVec.x * targetVec.x +
                targetVec.z * targetVec.z <
            fCombatChangeProcessFaceTargetDistance_uValue_str * fCombatChangeProcessFaceTargetDistance_uValue_str) {
      TESObjectCELL *cell = attacker->parentCell;
      TaskQueueInterface *queue = TaskQueueInterface_pInstance;
      float heading = NiPoint3_GetZAngleFromVector(&targetVec);
      TaskQueueInterface_QueueActorSetPosition(queue, attacker, cell, attacker->location, heading, false,
                    false);
    }
  }
  sptarget.held.Set(0);
  spattacker.held.Set(0);
}
}   // namespace ns_CombatController_ChangeProcessLevel
