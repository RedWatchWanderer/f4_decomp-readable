// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include <math.h>

// @f4 0x140851440
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_lambda_38c8ef60_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct TargetHandle : RefHandle {
  TargetHandle(const RefHandle &src) { iBits = src.iBits; }
  TargetHandle(const TargetHandle &src) { iBits = src.iBits; }
};
static inline bool HasFormFlag(const TESForm &form, unsigned bit) {
  return ((form.iFormFlags >> bit) & 1u) != 0;
}
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *value) {
    T *old = m_pObject;
    if (value != old) {
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &result) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      result.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || ((entry.state ^ bits) & 0x3e00000) ||
          (result.m_pObject->m_uiRefCount >> 11) != index) {
        aHandle.iBits = 0;
        result.Set(0);
      }
    } else
      result.Set(0);
    return result.m_pObject != 0;
  }
};
class BGSKeyword;
class NiAVObject;
class bhkNPCollisionObject;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  float GetDistanceSquared(const BGSWorldLocation &) const throw();
};
struct ReferenceMethods {
  void *earlier[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};
struct KeywordView {
  virtual ~KeywordView();
  virtual bool HasKeyword(const BGSKeyword *, void *) const = 0;
};
struct ChargingState {
  char chargingData[0x48];
  RefHandle selected;
  char selectionData[12];
  char problematicTargets[1];
  bool contains(TargetHandle h) const;
};
extern bool CombatProblematicTargets_QContains(const void *, TargetHandle) throw();
inline bool ChargingState::contains(TargetHandle h) const {
  return CombatProblematicTargets_QContains(problematicTargets, h);
}
extern bhkNPCollisionObject *bhkUtilFunctions_FindFirstCollisionObject(NiAVObject *) throw();
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *,
                                       BGSWorldLocation *) throw();
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR *) throw();
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *) throw();
extern float GetAngleDelta(float, float) throw();
extern const float fCombatChargingFlipThrowMaxDegrees_uValue_str, DEG_TO_RAD_CombatBehaviorChargingMovement;

struct lambda_38c8ef606d2f3268bc0c6a6be8487a4d {
  BGSKeyword **keyword;
  ChargingState *charging;
  float *radius;
  bool *testHeading;
  BGSWorldLocation *attacker;
  BGSWorldLocation *target;
  float *closest;
  bool *found;
  int operator()(void *, RefHandle &ahRef) const;
};
// src: PC_PDB_2019 0x140851440
int lambda_38c8ef606d2f3268bc0c6a6be8487a4d::operator()(
    void *, RefHandle &ahRef) const {
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(ahRef, spref);
  TESObjectREFR *ref = spref.m_pObject;
  if (!ref)
    return 1;
  if (HasFormFlag(*ref, 11) || HasFormFlag(*ref, 5))
    return 1;
  const BGSKeyword *expected = *keyword;
  IKeywordFormBase *form = ref;
  if (!reinterpret_cast<const KeywordView *>(form)->HasKeyword(expected, 0))
    return 1;
  if (charging->contains(ahRef))
    return 1;
  NiAVObject *model =
      (*reinterpret_cast<const ReferenceMethods *const *>(ref))->Get3D(ref);
  if (!model || !bhkUtilFunctions_FindFirstCollisionObject(model))
    return 1;
  BGSWorldLocation worldLocObject;
  TESObjectREFR_GetWorldLocation(ref, &worldLocObject);
  float range = TESObjectREFR_GetModelBoundSize(ref) + *radius;
  if (*testHeading) {
    const NiPoint3 &attackerPoint = attacker->Point;
    const NiPoint3 &targetPoint = target->Point;
    NiPoint3 attackerToObject = worldLocObject.Point - attackerPoint;
    NiPoint3 objecttoTarget = targetPoint - worldLocObject.Point;
    bool validAngle = true;
    if ((attackerToObject.x || attackerToObject.y) &&
        (objecttoTarget.x || objecttoTarget.y)) {
      float delta = GetAngleDelta(NiPoint3_GetZAngleFromVector(&attackerToObject),
                                  NiPoint3_GetZAngleFromVector(&objecttoTarget));
      validAngle = DEG_TO_RAD_CombatBehaviorChargingMovement * fCombatChargingFlipThrowMaxDegrees_uValue_str >= fabsf(delta);
    }
    if (!validAngle)
      return 1;
  }
  if (worldLocObject.GetDistanceSquared(*target) <= range * range) {
    float distance = worldLocObject.GetDistanceSquared(*attacker);
    if (distance <= *closest) {
      *closest = distance;
      charging->selected = ahRef;
      *found = true;
    }
  }
  return 1;
}
}   // namespace ns_lambda_38c8ef60_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
