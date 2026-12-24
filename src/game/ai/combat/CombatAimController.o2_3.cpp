// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"

// @f4 0x140ff4f10
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMatchTargetAimController_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern bool Actor_GetLookAtTarget(const Actor *self, NiPoint3 &arPoint);
extern float Actor_GetAimLooking(const Actor *self);
extern float Actor_GetAimHeading(const Actor *self);

// Movement state slot 16 returns the vertical component of the eye position.
struct MovementStateVTable {
  void (*preceding[16])();
  float (*DoGetLookingHeight)(const IMovementState *);
};
static inline float GetLookingHeight(const IMovementState *state) {
  return (*reinterpret_cast<const MovementStateVTable *const *>(state))->DoGetLookingHeight(state);
}

template<class T> class CombatHandlePtrProxy {
public:
  T *pObject;
  BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
  explicit CombatHandlePtrProxy(T *object) : pObject(object), hObject() {}
};

class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>, public CombatHandlePtrProxy<TESObjectREFR> {};

template<class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->BSHandleRefObject::DecRefCount();
  }
};

template<class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
};

class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR> {
public:
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &arProxy);
};

template<class T> class CombatFlagsT {
public:
  T Flags;
  void Set(unsigned bit, bool value) {
    if (value)
      Flags |= 1u << bit;
    else
      Flags &= ~(1u << bit);
  }
};

extern float AITimer_fTimer;
extern float fCombatAimMatchTargetAimDistance_uValue_str, fCombatAimMatchTargetUpdateTime_uValue_str;
class CombatUtilities {
public:
  static NiPoint3 &CalculateHeadingVector(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector);
};

static inline void StartTimer(AITimer &timer, float time) {
  timer.fStartTime = AITimer_fTimer;
  timer.fTargetTime = time;
}

class CombatAimControllerBase : public NiRefObject {};

class CombatAimController : public CombatAimControllerBase {
public:
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
  unsigned ePriority, eCurrentPriority, uiOwnerID;
  CombatFlagsT<int> Flags;
  AITimer UpdateTimer;

  CombatTargetPtrProxy GetTarget() const;
};

class CombatMatchTargetAimController : public CombatAimController {
public:
  virtual void Update();
};

// src: PC_PDB_2019 0x140ff4f10
void CombatMatchTargetAimController::Update() {
  StartTimer(UpdateTimer, 0.0f);
  Flags.Set(0, false);
  const CombatHandlePtrProxy<Actor> &target = CombatHandlePtrProxy<Actor>(CombatTargetPtr(GetTarget()).pActor);
  if (Actor *pTargetActor = target.pObject) {
    NiPoint3 targetAimLocation = NiPoint3::ZERO;
    if (!Actor_GetLookAtTarget(pTargetActor, targetAimLocation)) {
      float fDistance = fCombatAimMatchTargetAimDistance_uValue_str;
      __declspec(align(16)) NiPoint3A aimOffset =
          CombatUtilities::CalculateHeadingVector(Actor_GetAimHeading(pTargetActor), Actor_GetAimLooking(pTargetActor),
                                                   targetAimLocation) * fDistance;
      __declspec(align(16)) NiPoint3A eyeHeight(NiPoint3(0.0f, 0.0f, GetLookingHeight(pTargetActor)));
      NiPoint3A eyePosition(_mm_add_ps(_mm_load_ps(&pTargetActor->data.Location.x), _mm_load_ps(&eyeHeight.x)));
      aimOffset += eyePosition;
      targetAimLocation = NiPoint3A(_mm_load_ps(&aimOffset.x));
    }
    AimLocation = targetAimLocation;
    StartTimer(UpdateTimer, 0.0f);
    Flags.Set(0, true);
  }
  StartTimer(UpdateTimer, fCombatAimMatchTargetUpdateTime_uValue_str);
}
}   // namespace ns_CombatMatchTargetAimController_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
