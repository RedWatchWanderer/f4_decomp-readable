// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSFixedString.h"

// @f4 0x14118b5a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorStrafe_Enter {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// No unwind frame surrounds the actor references or the movement animation.
// The calls in their lifetimes use nonthrowing declarations.
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned uiState;
  BSHandleRefObject *pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) throw() {
  if (aHandle.iBits) {
    unsigned uiIndex = aHandle.iBits & 0x1fffff;
    unsigned uiAge = aHandle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiAge ||
        (spSmartPointerOut->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h) : direct(a), handle() {
    handle.iBits = (a ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  __forceinline ActorRef(const ActorSource &source) throw() {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

struct CombatState {
  char perception[0x21];
  bool bTargetLost;
  char detected[5];
  bool bTarget360LOS;
};

class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  char handles[0x18];
  ActorHandle hAttacker, hTarget;
  unsigned stanceState, eStance;
  char stanceData[0x100];
  Actor *spCachedAttacker;
  Actor *spCachedTarget;
};

struct BehaviorFrame {
  void *node;
  unsigned stackOffset, state;
};

struct BehaviorFrames {
  char *buffer;
  unsigned capacity, size;
  unsigned frameCapacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
  BehaviorFrame *entries() { return frameCapacity >> 31 ? local : heap; }
};

struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};

struct CombatBehaviorThread {
  char state[0x128];
  struct Cursor {
    BehaviorFrames *frames;
    unsigned index, depth;
  } current;
  Cursor getCurrent() const { return current; }
  char data[0x20];
  CombatBehaviorController *pController;
};

extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern const float CombatPath_DEFAULT_RADIUS;
extern unsigned StrafeRestrictionTimer_uiOffset;
extern float AITimer_fTimer, DEG_60_CombatBehaviorRangedMovement, fCombatStrafeMaxAngle_uValue_str, DEG_1_CombatBehaviorRangedMovement, fCombatStrafeOffsetMult_uValue_str,
    fCombatStrafeDistanceMin_uValue_str, fCombatStrafeCrouchChance_uValue_str, fCombatStrafeCrouchDistanceMax_uValue_str, fCombatStrafeShuffleChance_uValue_str, fCombatStrafeShuffleDistanceMult_uValue_str, fCombatStrafeShuffleDistanceOffset_uValue_str,
    DEG_180_CombatBehaviorRangedMovement;
static inline bool elapsed(const AITimer &t) {
  return AITimer_fTimer - t.fStartTime >= t.fTargetTime;
}
static __forceinline AITimer &timer(CombatBehaviorThread *t) {
  CombatBehaviorThread::Cursor cursor = t->getCurrent();
  BehaviorFrames *f = cursor.frames;
  return *reinterpret_cast<AITimer *>(f->buffer + f->entries()[cursor.index].stackOffset +
                                      StrafeRestrictionTimer_uiOffset);
}
struct CombatRange {
  float min, max;
  float clamp(float value) const { return value > max ? max : (value < min ? min : value); }
};
template <class T> struct CombatFlagsT {
  T value;
  CombatFlagsT(T v) : value(v) {}
};

struct CombatPath;
struct PathTable {
  void *base[7];
  void (*start)(CombatPath *);
};

struct CombatPath {
  PathTable *vt;
  void IncRefCount();
  void DecRefCount();
  __forceinline void start() throw() { vt->start(this); }
};

struct CombatBehaviorStrafe {
  NiPointer<CombatPath> spPath;
  void Enter() throw();
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern void ActionInput_dtor(void *) throw();
extern void *BGSActionData_vftable[];
namespace AnimationSystemUtils {
struct UtilsClipData {
  void *clip;
  void *bound;
  float timing[4];
  ~UtilsClipData() throw();
};
} // namespace AnimationSystemUtils
struct BGSActionData {
  void **vt;
  char action[0x20];
  BSFixedString event;
  BSFixedString targetEvent;
  char flags[0x28];
  __forceinline ~BGSActionData() throw() {
    vt = BGSActionData_vftable;
    BSFixedString_dtor(&targetEvent);
    BSFixedString_dtor(&event);
    ActionInput_dtor(this);
  }
};

struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
  __forceinline ~ClipArray() throw() {
    if (data) {
      AnimationSystemUtils::UtilsClipData *p =
          static_cast<AnimationSystemUtils::UtilsClipData *>(data);
      if (size) {
        size_t remaining = size;
        do {
          p->~UtilsClipData();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatAnimation {
  BGSActionData ActionData;
  ClipArray ClipData;
};

struct CombatMovementAnimation : CombatAnimation {
  __forceinline ~CombatMovementAnimation() throw() {}
  unsigned eState;
  unsigned stateAlign;
  NiPoint3 MovementVector, EndLocation;
  float fMovementDirection, fMovementDistance;
};

extern bool Actor_IsMovementAnimationDriven(const Actor *) throw();
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float) throw();
extern float CombatAIFormulas_CalcStrafeDistance(Actor *) throw();
extern void CombatAIFormulas_CalcActiveOptimalRanges(Actor *, const NiPoint3 &, CombatRange &) throw();
extern float BSRandom_Float(float, float) throw();
extern void BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(const NiPoint3 &, float, NiPoint3 &, unsigned) throw();
extern bool CombatController_ChooseBestMovementDirection(const CombatController *, const NiPoint3 &, const NiPoint3 &,
                          float) throw();
extern float Actor_GetRadius(const Actor *) throw();
// The speed and direction enums occupy two 32-bit arguments.
extern float CombatPath_CalculateSpeed_Actor_CombatPath_SPEED_CombatPath_DIRECTION(Actor *, int speed, int direction) throw();
extern bool CombatController_CheckStraightPath(const CombatController *, NiPoint3 &, float, float,
                          CombatFlagsT<int>) throw();
extern float BSRandom_Float0To1() throw();
extern bool CombatController_CheckAim_NiPoint3(const CombatController *, const NiPoint3 &) throw();
// The stance call explicitly passes 2 as its second argument.
extern void CombatController_ChangeStance(CombatController *, int) throw();
extern bool Actor_IsStartingAction(Actor *) throw();
extern unsigned char Actor_GetMobilityCrippled(const Actor *) throw();
// Animation construction takes the local object, the actor, action 29 and a relative position.
extern void CombatMovementAnimation_ctor(CombatMovementAnimation *, Actor *, unsigned, const NiPoint3 &) throw();
extern bool CombatMovementAnimation_FindAnimation(CombatMovementAnimation *, float, float, float, float) throw();
extern float CombatAnimation_GetLength(CombatAnimation *) throw();
extern bool CombatController_CheckLocation(const CombatController *, const NiPoint3 &, float,
                          CombatFlagsT<int>) throw();
extern bool CombatMovementAnimation_Execute(CombatMovementAnimation *) throw();
extern CombatPath *CombatPathUtilities_CreateAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>) throw();
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>) throw();
// Both calls assign the returned path to spPath through the folded pointer assignment.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatPath(NiPointer<CombatPath> *, CombatPath *) throw();
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool) throw();
extern void CombatBehaviorThread_Ascend_void(CombatBehaviorThread *) throw();
static inline bool roll(float probability) { return BSRandom_Float0To1() <= probability; }
static inline float smaller(float a, float b) { return a < b ? a : b; }
static inline float square(const NiPoint3 &p) { return p.Dot(p); }

// src: PC_PDB_2019 0x14118b5a0
void CombatBehaviorStrafe::Enter() throw() {
  CombatController *active = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(active->spCachedAttacker, active->hAttacker));
  active = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef sptarget(ActorSource(active->spCachedTarget, active->hTarget));

  Actor *actor = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &goal = target->data.Location;
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  if (elapsed(timer(CombatBehaviorController_pCurrentThread)) && !Actor_IsMovementAnimationDriven(actor) &&
      Actor_IsPointInAimCone(actor, goal, DEG_60_CombatBehaviorRangedMovement)) {
    CombatState *state = controller->pCombatState;
    if (!state->bTargetLost) {
      NiPoint3 targetVec;
      targetVec = actor->data.Location - goal;
      NiPoint3 displacement;
      displacement = -targetVec;
      float distance = targetVec.UnitizeGetLength();
      bool lineOfSight = state->bTarget360LOS;
      float arc = CombatAIFormulas_CalcStrafeDistance(actor) / distance;
      float angle = smaller(arc, DEG_1_CombatBehaviorRangedMovement * fCombatStrafeMaxAngle_uValue_str);
      float spread = angle * distance * fCombatStrafeOffsetMult_uValue_str;

      CombatRange optimalRange = {0, 0};
      CombatAIFormulas_CalcActiveOptimalRanges(actor, goal, optimalRange);
      float nearRange = distance;
      if (distance >= optimalRange.min)
        nearRange = optimalRange.clamp(distance - spread);
      float farRange =
          distance <= optimalRange.max ? optimalRange.clamp(distance + spread) : distance;
      NiPoint3 movementVectorArray[2];
      BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(targetVec * BSRandom_Float(nearRange, farRange), angle, movementVectorArray[0],
                    2);
      BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(targetVec * BSRandom_Float(nearRange, farRange), -angle, movementVectorArray[1],
                    2);
      bool direction = CombatController_ChooseBestMovementDirection(controller, movementVectorArray[1] + displacement,
                                     movementVectorArray[0] + displacement, 0.5f);

      for (unsigned n = 0; n < 2; direction = !direction, ++n) {
        if (spPath)
          break;
        NiPoint3 newLocation = goal + movementVectorArray[direction];
        float maxRadius = fCombatStrafeDistanceMin_uValue_str;
        float radius = smaller(Actor_GetRadius(actor) * 2.0f, maxRadius);
        float speed = CombatPath_CalculateSpeed_Actor_CombatPath_SPEED_CombatPath_DIRECTION(actor, 2, direction ? 2 : 3);
        int flags = lineOfSight ? 0x2b : 0x23;
        if (!CombatController_CheckStraightPath(controller, newLocation, speed, radius, flags))
          continue;
        if (controller->eStance == 2 && roll(fCombatStrafeCrouchChance_uValue_str) &&
            square(actor->data.Location - newLocation) < fCombatStrafeCrouchDistanceMax_uValue_str * fCombatStrafeCrouchDistanceMax_uValue_str &&
            (!lineOfSight || CombatController_CheckAim_NiPoint3(controller, newLocation)))
          CombatController_ChangeStance(controller, 2);
        if (roll(fCombatStrafeShuffleChance_uValue_str) && !Actor_IsStartingAction(actor) && !Actor_GetMobilityCrippled(actor)) {
          CombatMovementAnimation shuffleAnim;
          CombatMovementAnimation_ctor(&shuffleAnim, actor, 29, newLocation - actor->data.Location);
          float movementDistance = shuffleAnim.fMovementDistance;
          float factor = fCombatStrafeShuffleDistanceMult_uValue_str;
          float minimum = factor * movementDistance < movementDistance - fCombatStrafeShuffleDistanceOffset_uValue_str
                              ? factor * movementDistance
                              : movementDistance - fCombatStrafeShuffleDistanceOffset_uValue_str;
          if (!(minimum > 0))
            minimum = 0;
          if (CombatMovementAnimation_FindAnimation(&shuffleAnim, minimum, movementDistance, 0, DEG_180_CombatBehaviorRangedMovement) &&
              CombatController_CheckLocation(controller, shuffleAnim.EndLocation, CombatAnimation_GetLength(&shuffleAnim),
                            flags))
            NiPointer_CombatPath_operator_assign_CombatPath(&spPath, CombatMovementAnimation_Execute(&shuffleAnim)
                                       ? CombatPathUtilities_CreateAnimatedPath(actor, shuffleAnim.EndLocation, 0)
                                       : 0);
        }
        if (!spPath) {
          NiPointer_CombatPath_operator_assign_CombatPath(&spPath, CombatPathUtilities_CreateStraightPath(actor, newLocation, CombatPath_DEFAULT_RADIUS, 2));
          spPath->start();
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend_void(thread);
  }
}
}   // namespace ns_CombatBehaviorStrafe_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
