// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140e4b750
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_AIProcess_ComputeIsAggroRadiusViolated {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class TESAIForm {
public:
  bool HasAnAggroRadius() const;
  unsigned GetAggroRadius(unsigned type) const;
};
class TESActorBase {
public:
  char actorBaseComponents[0xf8];
  TESAIForm ai;
};
struct DetectionEvent {
  unsigned soundLevel;
  NiPoint3 location;
  float timeStamp;
};
struct HighProcessData {
  char processState[0x4b8];
  DetectionEvent *detectionEvent;
};
class AIProcess {
public:
  void *pMiddleLow;
  void *pMiddleHigh;
  HighProcessData *pHigh;
  void StartCombatFleePackage(Actor *, Actor *);
  bool EnterCombat(Actor *, Actor *, Actor *);

private:
  void ComputeIsAggroRadiusViolated(Actor *apActor);
};
enum DETECTION_TYPE { kAggroEvent = 2 };
enum ACTOR_CONFIDENCE { kCowardly };
class Actor {
public:
  char referenceState[0xd0];
  NiPoint3 position;
  char actorState[0x300 - 0xdc];
  AIProcess *pCurrentProcess;
  TESActorBase *GetActorBase() const;
  bool IsInCombatWithActor(Actor *) const;
  bool GetShouldAttackActor(Actor *, char);
  void ForceDetectEvent(Actor &, DETECTION_TYPE, NiPoint3 &);
  ACTOR_CONFIDENCE GetActorConfidence();
};
extern int Actor_GetActorAggression(Actor *);
struct ProjectileHandle {
  void *ptr;
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
};

struct ProjectileManager {
  void *singletonState;
  BSTArray<ProjectileHandle> UnlimitedA, LimitedA, PendingA;
  BSSpinLock ProjectileLock;
};
struct AggroCheck {
  Actor *&actor;
  float &distance;
  bool &violated;
};
extern bool Projectile_Manager_IsProjectileCellAttached(ProjectileHandle const &);
extern int lambda_53ba5a99_operator_call(AggroCheck const &, ProjectileHandle const &);
extern Actor *pPlayer_2;
extern ProjectileManager *BSTSingletonSDMBase_pinstanceS_42;
extern SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult;
extern SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult;
extern SettingT<GameSettingCollection>
    fAggroRadiusViolatedCheckProjectileDistance;
extern float AITimer_fTimer;

// src: PC_PDB_2019 0x140e4b750
void AIProcess::ComputeIsAggroRadiusViolated(Actor *apActor) {
  if (!apActor->GetActorBase()->ai.HasAnAggroRadius() ||
      apActor->IsInCombatWithActor(pPlayer_2) ||
      !apActor->GetShouldAttackActor(pPlayer_2, 1))
    return;
  float radius;
  if (static_cast<float>(apActor->GetActorBase()->ai.GetAggroRadius(2)) >
      0.0f) {
    float scale = fAggroRadiusViolatedAttackRadiusMult.uValue.f;
    radius = apActor->GetActorBase()->ai.GetAggroRadius(2) * scale;
  } else {
    float scale = fAggroRadiusViolatedWarnAttackRadiusMult.uValue.f;
    radius = apActor->GetActorBase()->ai.GetAggroRadius(1) * scale;
  }
  if (radius > 0.0f) {
    bool bviolated = false;
    HighProcessData *high = pPlayer_2->pCurrentProcess->pHigh;
    DetectionEvent *event = high ? high->detectionEvent : 0;
    if (event && AITimer_fTimer - event->timeStamp < 0.1f) {
      NiPoint3 offset = event->location - apActor->position;
      if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z <
          radius * radius) {
        apActor->ForceDetectEvent(*pPlayer_2, kAggroEvent, event->location);
        bviolated = true;
      }
    }
    if (!bviolated) {
      float fdistance =
          radius < fAggroRadiusViolatedCheckProjectileDistance.uValue.f
              ? radius
              : fAggroRadiusViolatedCheckProjectileDistance.uValue.f;
      AggroCheck check = {apActor, fdistance, bviolated};
      ProjectileManager *manager = BSTSingletonSDMBase_pinstanceS_42;
      BSAutoLock<BSSpinLock> guard(manager->ProjectileLock);
      for (const ProjectileHandle &handle : manager->UnlimitedA) {
        if (Projectile_Manager_IsProjectileCellAttached(handle) && lambda_53ba5a99_operator_call(check, handle) != 1)
          break;
      }
    }
    if (bviolated) {
      if (!Actor_GetActorAggression(apActor) && apActor->GetActorConfidence() == kCowardly)
        StartCombatFleePackage(apActor, pPlayer_2);
      else
        EnterCombat(apActor, pPlayer_2, 0);
    }
  }
}
}   // namespace ns_AIProcess_ComputeIsAggroRadiusViolated
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
