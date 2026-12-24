// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1411656b0
namespace ns_CombatBehaviorContextMelee_CheckAttack {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
  NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
  NiPoint3 &operator+=(const NiPoint3 &o) {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
extern const NiPoint3 NiPoint3_ZERO_2;

__declspec(align(16)) class NiMatrix3 {
public:
  float entry[3][4];
  NiPoint3 operator*(const NiPoint3 &p) const {
    return NiPoint3(p.x * entry[0][0] + p.y * entry[1][0] + p.z * entry[2][0],
                    p.x * entry[0][1] + p.y * entry[1][1] + p.z * entry[2][1],
                    p.x * entry[0][2] + p.y * entry[1][2] + p.z * entry[2][2]);
  }
};

class TESForm;
class BGSWorldLocation {
public:
  BGSWorldLocation(const NiPoint3 &p, TESForm *s) : pos(p), pSpace(s) {}
  NiPoint3 pos;
  TESForm *pSpace;
};

class ActorState {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual float GetSpeed();
  unsigned flags;
  unsigned GetKnockState() const { return flags & 0xe000000; }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
  TESForm *GetSpace() const;
  char refData[0xc8];
  NiPoint3 location;
  char refData2[0x4c];
};
class Actor : public TESObjectREFR {
public:
  ActorState state;
  float GetHeading() { return (*(float (**)(Actor *))(*(void ***)this + 199))(this); }
};

class BGSAttackData {
public:
  char data[0x28];
  unsigned flags;
  float fStrikeAngle;
};

struct CombatAttackData {
  BGSAttackData *pAttackData;
  NiPoint3 attackVector;
  NiPoint3 attackTranslation;
  float fAttackLength;
  float fAttackTime;
};

struct CombatInventory {
  char data[0x1bc];
  float fReach;
};
struct CombatController {
  char data[0x50];
  CombatInventory *pInventory;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern bool CombatController_CheckMovement_BGSWorldLocation_float(const CombatController *self, const BGSWorldLocation &arWorldLoc, float afRadius);
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern Actor *TESObjectREFR_pPlayerRefr;
extern float fCombatAttackStationaryAttackDistance_uValue_str, fCombatAttackMovingAttackDistance_uValue_str, fCombatChargeAttackMinDistance_uValue_str, fCombatAttackAllowedOverrunDistance_uValue_str, fCombatAttackPlayerAnticipateMult_uValue_str, fCombatAttackDirectionalStrikeAngleMult_uValue_str, fCombatAttackMovingStrikeAngleMult_uValue_str;

extern float CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(const Actor *apAttacker, const Actor *apTarget);
extern float CombatUtilities_CalculateAnticipatedLocationAndHeading(Actor *apActor, float afTime, NiPoint3 &arLocation);
extern float CombatAIFormulas_Interpolate_float_float_float_float_float(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax);
extern bool CombatUtilities_CheckStraightPath(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance);
extern bool CombatUtilities_IsActorMovingAway_Actor_Actor(Actor *apActor, Actor *apTarget);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
extern float CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(const Actor *apAttacker, const NiPoint3 &arAttackerLocation, const Actor *apTarget, const NiPoint3 &arTargetLocation);
extern NiPoint3 CombatUtilities_GetTargetAttackOffset(TESObjectREFR *apTarget, int aeLOSLocation);
extern bool CombatUtilities_CalculateMovementLOS_CombatUtilities(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit, float *apDistanceFraction);
extern bool CombatUtilities_IsTargetWithinStrikeAngle_CombatUtilities(Actor *apAttacker, TESObjectREFR *apTarget, const NiPoint3 &arAttackerLocation, const NiPoint3 &arAttackerRotation, const NiPoint3 &arTargetLocation, BGSAttackData *apAttackData, float afAngleMult, float *afDelta, bool abStriking);

class CombatBehaviorContextMelee {
public:
  bool CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData);
  char arrays[0x30];
  int eType;
  float fReach;
  float fMinAttackDistance;
  float fMaxAttackDistance;
  float fSpeedMult;
};

// src: PC_PDB_2019 0x1411656b0
bool CombatBehaviorContextMelee::CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData) {
  int result = 15;
  float attackTime = fSpeedMult * arAttackData.fAttackTime;
  float attackLength = arAttackData.fAttackLength;
  if (attackLength < 0.0f)
    attackLength = arAttacker.state.GetSpeed() * attackTime;
  float weaponReach = CombatBehaviorController_pCurrentThread->pController->pCombatController->pInventory->fReach;
  float targetMove = arTarget.state.GetSpeed() * attackTime;
  bool charge = ((arAttackData.pAttackData->flags >> 3) & 1) != 0;
  bool knocked = charge && arAttacker.state.GetKnockState() == 0x2000000;
  NiPoint3 anticipatedAttackerLocation(NiPoint3_ZERO_2);
  NiPoint3 anticipatedAttackerRotation(NiPoint3_ZERO_2);
  NiPoint3 anticipatedTargetLocation(NiPoint3_ZERO_2);
  float maxDistance = attackLength + fReach + weaponReach + targetMove;
  if (CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(&arAttacker, &arTarget) > maxDistance * maxDistance) {
    result = 8;
  } else {
    NiMatrix3 attackerOrientation;
    const NiPoint3 &attackerLocation = arAttacker.location;
    if (!CombatController_CheckMovement_BGSWorldLocation_float(
            CombatBehaviorController_pCurrentThread->pController->pCombatController,
            BGSWorldLocation(arAttacker.GetOrientation(attackerOrientation) * arAttackData.attackTranslation + attackerLocation,
                             arAttacker.GetSpace()),
            0.0f)) {
      result = 9;
    } else {
      anticipatedAttackerLocation = arAttacker.location;
      if (arAttackData.fAttackLength < 0.0f) {
        anticipatedAttackerRotation.z = CombatUtilities_CalculateAnticipatedLocationAndHeading(&arAttacker, attackTime, anticipatedAttackerLocation);
      } else {
        anticipatedAttackerRotation.z = arAttacker.GetHeading();
        if (attackLength > fCombatAttackStationaryAttackDistance_uValue_str) {
          const NiPoint3 &attackVector = arAttackData.attackVector;
          anticipatedAttackerLocation += attackerOrientation * attackVector;
          if (attackLength > fCombatAttackMovingAttackDistance_uValue_str) {
            float time = attackLength / attackTime;
            float minDistance = attackLength - fMinAttackDistance;
            if (!(minDistance > 0.0f))
              minDistance = 0.0f;
            if (knocked)
              minDistance = 0.0f;
            else if (charge)
              minDistance = fCombatChargeAttackMinDistance_uValue_str + weaponReach;
            else if (minDistance > fCombatAttackAllowedOverrunDistance_uValue_str * 2.0f)
              minDistance -= fCombatAttackAllowedOverrunDistance_uValue_str;
            else
              minDistance = CombatAIFormulas_Interpolate_float_float_float_float_float(minDistance, fCombatAttackMovingAttackDistance_uValue_str, fCombatAttackAllowedOverrunDistance_uValue_str * 2.0f, 0.0f, fCombatAttackAllowedOverrunDistance_uValue_str);
            if (!CombatUtilities_CheckStraightPath(&arAttacker, arAttacker.location, anticipatedAttackerLocation, time, minDistance)) {
              result = 10;
              goto done;
            }
          }
        }
      }
      float targetTime;
      if (charge && attackLength > 0.0f)
        targetTime = (anticipatedAttackerLocation - arAttacker.location).Length() * attackTime / attackLength;
      else
        targetTime = attackTime;
      if (&arTarget == TESObjectREFR_pPlayerRefr && !CombatUtilities_IsActorMovingAway_Actor_Actor(&arTarget, &arAttacker))
        targetTime *= fCombatAttackPlayerAnticipateMult_uValue_str;
      CombatUtilities_CalculateAnticipatedLocation(&arTarget, targetTime, anticipatedTargetLocation);
      float distanceSq = CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(&arAttacker, anticipatedAttackerLocation, &arTarget, anticipatedTargetLocation);
      bool moved = (anticipatedAttackerLocation - arAttacker.location).SqrLength() > fCombatAttackMovingAttackDistance_uValue_str * fCombatAttackMovingAttackDistance_uValue_str;
      float reach = (moved ? 0.9f : 1.0f) * fReach + weaponReach;
      if (distanceSq > reach * reach) {
        result = 11;
      } else {
        bool hasAngle = arAttackData.pAttackData->fStrikeAngle != 0.0f;
        if ((moved || hasAngle) &&
            !CombatUtilities_IsTargetWithinStrikeAngle_CombatUtilities(&arAttacker, &arTarget, anticipatedAttackerLocation, anticipatedAttackerRotation, anticipatedTargetLocation,
                           arAttackData.pAttackData, hasAngle ? fCombatAttackDirectionalStrikeAngleMult_uValue_str : fCombatAttackMovingStrikeAngleMult_uValue_str, 0, false)) {
          result = 12;
        } else {
          NiPoint3 attackerLOSLocation(anticipatedAttackerLocation + CombatUtilities_GetTargetAttackOffset(&arAttacker, 3));
          NiPoint3 targetLOSLocation(anticipatedTargetLocation + CombatUtilities_GetTargetAttackOffset(&arTarget, 3));
          if (!CombatUtilities_CalculateMovementLOS_CombatUtilities(arAttacker, arTarget, attackerLOSLocation, targetLOSLocation, 0, 0, 0))
            result = 13;
        }
      }
    }
  }
done:
  return result == 15;
}
}   // namespace ns_CombatBehaviorContextMelee_CheckAttack
