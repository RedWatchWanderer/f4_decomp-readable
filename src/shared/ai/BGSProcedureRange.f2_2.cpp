// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiTransform.h"

// @f4 0x140019170
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSProcedureRangeExecState_EvalWaypointForActor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class __declspec(align(16)) NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound(const NiPoint3 &center, float radius)
      : m_kCenter(center), m_fRadius(radius) {}
};
class CFilter {
public:
  unsigned uiFilter;
};

// The two virtual calls use the actor as their first argument.
struct ActorMethods {
  void *prior[0xac];
  void (*getLinearVelocity)(const Actor *, NiPoint3 &);
  void *beforeEye[0xdd - 0xad];
  float (*getCurrentEyeLevel)(const Actor *);
};
static inline const ActorMethods *methods(const Actor *actor) {
  return *reinterpret_cast<const ActorMethods *const *>(actor);
}
// The member call passes the result buffer after the actor and returns it for the visibility test.
extern CFilter *Actor_GetCollisionFilter(const Actor *self, CFilter *result);

struct BSNavmeshWaypoint {
  NiPoint3 Position;
  unsigned short usTriangleIndex;
  unsigned uiFlags;
};
class NiCamera;
class BSSceneGraph {
public:
  char sceneData[0x140];
  NiCamera *spCamera;
};
extern BSSceneGraph *Main_spWorldRoot;
extern float fRangingComfortZoneFalloffDistanceSC_uValue_str, fRangingComfortZoneStartSC_uValue_str, fRangingComfortZoneEndSC_uValue_str, fRangingComfortZoneFarHScaleSC_uValue_str,
    fRangingComfortZoneNearHScaleSC_uValue_str, fRangingStickyHScaleSC_uValue_str, fRangingLeaderLOSHScaleSC_uValue_str, fRangingTargetInCameraFrustumHScaleSC_uValue_str, fRangingTargetDirDoesNotCrossLeaderHScaleSC_uValue_str;
extern bool IsStraightPathToPointClearForActor(const Actor *, const NiPoint3 &);
extern bool TestLOS_NiPoint3_NiPoint3_CFilter(const NiPoint3 &, const NiPoint3 &, const CFilter &);
extern bool BoundInFrustum_NiBound_NiCamera(const NiBound &, NiCamera *);
// The transform call takes the leader's movement state subobject.
extern void IMovementState_GetTransform(const IMovementState *, NiTransform &);

static inline float squaredLength(const NiPoint3 &v) {
  return v.Dot(v);
}
static inline float ClampUnit(float value) {
  if (value > 1.f)
    return 1.f;
  if (value < 0.f)
    return 0.f;
  return value;
}

class BGSProcedureRangeExecState {
  char pathingState[0x78];
  BSNavmeshWaypoint CurrentWaypoint;
  char rangeState[0x6c];
  TESObjectREFR *spLeaderRef;

protected:
  float EvalWaypointForActor(const Actor *const apActor,
                             const BSNavmeshWaypoint &arWaypoint) const;
};

// src: PC_PDB_2019 0x140019170
float BGSProcedureRangeExecState::EvalWaypointForActor(
    const Actor *const apActor, const BSNavmeshWaypoint &arWaypoint) const {
  Actor *leader =
      spLeaderRef->cFormType == 0x41 ? static_cast<Actor *>(spLeaderRef) : 0;
  float score = 0.f;
  if (leader) {
    NiPoint3 leaderPos = leader->data.Location, actorPos = apActor->data.Location,
             targetPos = arWaypoint.Position;
    if (IsStraightPathToPointClearForActor(leader, NiPoint3(targetPos))) {
      NiPoint3 leaderVel;
      methods(leader)->getLinearVelocity(leader, leaderVel);
      NiPoint3 targetOffset = targetPos - leaderPos;
      float distance = targetOffset.Length();
      float scale = 1.0f / fRangingComfortZoneFalloffDistanceSC_uValue_str;
      float nearScore = 1.0f - ClampUnit((fRangingComfortZoneStartSC_uValue_str - distance) * scale);
      float farScore = 1.0f - ClampUnit((distance - fRangingComfortZoneEndSC_uValue_str) * scale);

      bool clear;
      {
        NiPoint3 pickStart;
        pickStart.x = leaderPos.x;
        pickStart.y = leaderPos.y;
        pickStart.z = leaderPos.z + methods(leader)->getCurrentEyeLevel(leader);
        NiPoint3 pickEnd;
        pickEnd.x = targetPos.x;
        pickEnd.y = targetPos.y;
        pickEnd.z = targetPos.z + methods(apActor)->getCurrentEyeLevel(apActor);
        CFilter filter;
        clear =
            TestLOS_NiPoint3_NiPoint3_CFilter(pickStart, pickEnd, *Actor_GetCollisionFilter(leader, &filter));
      }
      bool visible;
      {
        NiCamera *camera = Main_spWorldRoot->spCamera;
        NiBound bound(arWaypoint.Position, 1.0f);
        visible = BoundInFrustum_NiBound_NiCamera(bound, camera);
      }

      bool sameSide = false;
      NiPoint3 right;
      if (leaderVel.y * leaderVel.y + leaderVel.x * leaderVel.x +
              leaderVel.z * leaderVel.z > 1.f) {
        leaderVel.z = 0;
        leaderVel.Unitize();
        right = NiPoint3(leaderVel.y, -leaderVel.x, 0);
      } else {
        NiTransform leaderXF;
        leaderXF.m_fScale = 1.f;
        IMovementState_GetTransform(leader, leaderXF);
        right = NiPoint3(leaderXF.m_Rotate.m_pEntry[0].v.x,
                         leaderXF.m_Rotate.m_pEntry[0].v.y, 0);
        right.Unitize();
      }

      NiPoint3 actorOffset(actorPos);
      actorOffset -= leaderPos;
      NiPoint3 waypointOffset = targetPos - leaderPos;
      int waypointSide = waypointOffset.Dot(right) >= 0;
      int actorSide = actorOffset.Dot(right) >= 0;
      if (actorSide == waypointSide)
        sameSide = true;

      const BSNavmeshWaypoint &currentWaypoint = CurrentWaypoint;
      bool current =
          arWaypoint.usTriangleIndex == currentWaypoint.usTriangleIndex &&
          squaredLength(arWaypoint.Position - currentWaypoint.Position) <
              0.01f;

      score = nearScore * fRangingComfortZoneNearHScaleSC_uValue_str;
      score += farScore * fRangingComfortZoneFarHScaleSC_uValue_str;
      if (current)
        score += fRangingStickyHScaleSC_uValue_str;
      if (clear)
        score += fRangingLeaderLOSHScaleSC_uValue_str;
      if (visible)
        score += fRangingTargetInCameraFrustumHScaleSC_uValue_str;
      if (sameSide)
        score += fRangingTargetDirDoesNotCrossLeaderHScaleSC_uValue_str;
    }
  }
  return score;
}
}   // namespace ns_BGSProcedureRangeExecState_EvalWaypointForActor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
