// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140dc6c20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace ns_StoreMovementDeltaDerivedInfoOnProcess {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct ActorMovementMethods {
  void *baseMethods[90];
  bool (*DoesFloat)(const Actor *);
};
extern void AIProcess_SetDesiredSpeed(AIProcess *self, float afSpeed);
extern void AIProcess_SetDirection(AIProcess *self, float afDirection);
extern void AIProcess_SetPitch(AIProcess *self, float afPitch);
extern void AIProcess_SetRoll(AIProcess *self, float afRoll);
extern void AIProcess_SetHeadingRotationSpeed(AIProcess *self, float afRotationSpeed);
extern void AIProcess_SetPitchRotationSpeed(AIProcess *self, float afRotationSpeed);
extern void AIProcess_SetRollRotationSpeed(AIProcess *self, float afRotationSpeed);
extern bool Actor_IsBeingRidden(const Actor *);
extern bool NiPoint3_IsOk(const NiPoint3 *);
extern const NiPoint3 NiPoint3_ZERO_2, WorldForwardS_Actor;
namespace MovementUtils {
float ComputeHeadingOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
float ComputePitchOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
} // namespace MovementUtils

inline bool isFlying(const Actor &actor) {
  return actor.nFlyState != 0 && actor.nFlyState != 5;
}
// src: PC_PDB_2019 0x140dc6c20
void StoreMovementDeltaDerivedInfoOnProcess(const Actor &arActor,
                                            float afTimeDelta,
                                            const NiPoint3 &arMoveDelta,
                                            const NiPoint3 &arAngleDelta) {
  AIProcess *process = arActor.pCurrentProcess;
  if (process && afTimeDelta > FLT_EPSILON) {
    NiPoint3 moveDelta = arMoveDelta;
    NiPoint3 angleDelta = arAngleDelta;
    if (!NiPoint3_IsOk(&moveDelta))
      moveDelta = NiPoint3_ZERO_2;
    if (!NiPoint3_IsOk(&angleDelta))
      angleDelta = NiPoint3_ZERO_2;
    float inverseTime = 1.0f / afTimeDelta;
    NiPoint3 deltaVec = moveDelta;
    float speed = deltaVec.UnitizeGetLength() * inverseTime;
    AIProcess_SetDesiredSpeed(process, speed);
    if (speed > 0)
      AIProcess_SetDirection(process, MovementUtils::ComputeHeadingOffsetBetweenVectors(
                                 WorldForwardS_Actor, deltaVec));
    if (!Actor_IsBeingRidden(&arActor) || isFlying(arActor) ||
        (*reinterpret_cast<const ActorMovementMethods *const *>(&arActor))
            ->DoesFloat(&arActor)) {
      AIProcess_SetPitch(process, MovementUtils::ComputePitchOffsetBetweenVectors(
                                 deltaVec, WorldForwardS_Actor));
      AIProcess_SetPitchRotationSpeed(process, angleDelta.x * inverseTime);
      if (isFlying(arActor))
        AIProcess_SetRollRotationSpeed(process, angleDelta.y * inverseTime);
    }
    AIProcess_SetRoll(process, 0);
    AIProcess_SetHeadingRotationSpeed(process, angleDelta.z * inverseTime);
  }
}
}   // namespace ns_StoreMovementDeltaDerivedInfoOnProcess
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
