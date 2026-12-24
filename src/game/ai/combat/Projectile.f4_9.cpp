// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"

// @f4 0x140fd4370
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_HandleHits {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
  hknpBodyId() {}
  explicit hknpBodyId(int v) : Base(v) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> Base;
  hknpMaterialId() {}
  explicit hknpMaterialId(int v) : Base(v) {}
  static hknpMaterialId invalid() { return hknpMaterialId(0xffff); }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
  }
};
class NiAVObject;
class CFilter {
public:
  unsigned value;
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
class hknpBSWorld;
class bhkPickData {
public:
  struct RayQueryStorage {
    hkVector4f query[6];
  };
  RayQueryStorage npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
  void SortAllCollectorHits();
  float GetHitFraction(const hknpRayCastQueryResult &) const;
};
struct PickVisitor {
  bool *ignoreHead;
  bhkPickData *pickData;
  bool *finished;
};
extern unsigned BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NiAVObject *, PickVisitor *);
struct hknpShapeCastQueryResult : hknpCollisionResult {};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct SurfaceMaterial {
  char properties[16];
  bool useRaycast;
  char response[63];
};
struct MaterialLibrary {
  char settings[40];
  SurfaceMaterial *materials;
};
class hknpBSWorld : public hkReferencedObject {
public:
  char simulation[0x5b8];
  MaterialLibrary *materials;
  char managers[0xc0];
  hknpThreadSafetyCheck check;
  MaterialLibrary *GetMaterialLibrary() {
    struct Scope {
      hknpThreadSafetyCheck &check;
      Scope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
      ~Scope() { check.releaseReadAccess(); }
    } guard(check);
    return materials;
  }
  bool needsRaycast(hknpMaterialId material) {
    return GetMaterialLibrary()->materials[material.value()].useRaycast;
  }
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};

class BGSProjectile;
class NiNode;
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[4];
    NiNode *(*asNode)(NiAVObject *);
  } *methods;
};
class bhkNPCollisionObject {
public:
  char objectState[16];
  NiAVObject *sceneObject;
  NiNode *AsNode() { return sceneObject ? sceneObject->methods->asNode(sceneObject) : 0; }
};
struct ReferenceMethods {
  void *formMethods[0x8b];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class BGSMaterialType {
public:
  char form[0x68];
  unsigned materialID;
};
class Projectile : public TESObjectREFR {
public:
  // Two aligned contact vectors give each record a 64-byte stride.
  struct __declspec(align(16)) ImpactCreation {
    NiPoint3A ContactPoint, ContactNormal;
    TESObjectREFR *pCollidee;
    CFilter CollisionFilter;
    hknpBodyId CollisionBodyId;
    unsigned iCollisionShapeKey;
    bool bSpellCast, bBackface, bTrigger;
  };
  struct Methods {
    void *referenceMethods[0xdc];
    bool (*getKillOnCollision)(Projectile *);
    void *projectileQueries[2];
    bool (*getAllowMovement)(Projectile *);
    unsigned (*getCollisionGroup)(Projectile *);
    void *projectileActions[3];
    unsigned (*addImpact)(Projectile *, const ImpactCreation &);
  };
  const Methods *dispatch() const { return *reinterpret_cast<const Methods *const *>(this); }
  char projectileState[0x150];
  unsigned __int64 uiFlags;

protected:
  virtual bool HandleHits(const hknpAllHitsCollector &, const NiPoint3 &, const NiPoint3 &);
};
class TaskQueueInterface;
extern float fProjectileDefaultWaterSplashSize_uValue_str;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern const __m128 vHk2BSScaleSC_Projectile, xmm_bf800000bf800000bf800000bf800000;
extern void Projectile_ImpactCreation_ctor(Projectile::ImpactCreation *, TESObjectREFR *, const hknpCollisionResult &,
                          bool);
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
// The layer query returns the 32-bit collision layer enum.
extern int BGSProjectile_GetCollisionLayer(BGSProjectile const *self);
extern class TESObjectREFR *TESHavokUtilities_FindBodyIdRef(class hknpBSWorld const &arWorld, struct hknpBodyId aBodyId);
extern bool Projectile_IsValidImpact(class TESObjectREFR *apCollidee, class CFilter aiFilter,
                          class Projectile *apProjectile, struct hknpBodyId aHitBodyId);
extern class bhkNPCollisionObject *bhkNPCollisionObject_Getbhk_bhkWorld_hknpBodyId(class bhkWorld const *apWorld,
                                                 struct hknpBodyId const &aBodyId);
extern bool bhkUtilFunctions_IsShapecastResultBackfaceHit(struct hknpShapeCastQueryResult const &arResult,
                          class bhkWorld const &arWorld);
// The limb enum occupies a 32-bit argument slot and receives the sentinel -1.
extern class BGSMaterialType *Projectile_GetMaterialAtImpact_Projectile_2(Projectile *self, class TESObjectREFR *apTargetRef,
                                            class NiPoint3 const &arHitLocation,
                                            class CFilter aCollisionFilter, struct hknpBodyId aBodyId,
                                            unsigned int aShapeKey, class NiNode *apClosestBone,
                                            int aeDamagedLimb);
// Both calls take the low seven filter bits as a 32-bit layer enum.
extern bool Projectile_HandleSpellCollision(Projectile *self, class TESObjectREFR *apTargetRef,
                          class NiPoint3 const &arHitLocation, class NiPoint3 const &arHitNormal,
                          int aeCollisionLayer, unsigned int auiMaterial);
extern void TaskQueueInterface_QueueWaterSplashEffects(TaskQueueInterface *self, float afSplashingBodySize,
                          class NiPoint3 const &aSplashLocation);
extern bool Projectile_CheckTriggerBox(Projectile *self, class TESObjectREFR *apTarget, int aeCollisionLayer);
extern void Projectile_Kill(Projectile *self);

static __forceinline bool PickActor(TESObjectREFR *actor, bhkPickData &actorPick, bool ignoreHead) {
  NiAVObject *root = (*reinterpret_cast<ReferenceMethods **>(actor))->get3D(actor, false);
  bool finished = false;
  PickVisitor visitor = {&ignoreHead, &actorPick, &finished};
  BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(root, &visitor);
  actorPick.SortAllCollectorHits();
  return finished;
}
// src: PC_PDB_2019 0x140fd4370
bool Projectile::HandleHits(const hknpAllHitsCollector &arCollector, const NiPoint3 &arFrom,
                            const NiPoint3 &arTo) {
  bool allowMovement = true;
  bhkWorld *world = pParentCell ? TESObjectCELL_GetbhkWorld(pParentCell) : 0;
  for (int i = 0; allowMovement && i < arCollector.getNumHits(); ++i) {
    const hknpCollisionResult *hit = &arCollector.getHits()[i];
    unsigned filter = hit->m_hitBodyInfo.m_shapeCollisionFilterInfo;
    if ((filter >> 16) == dispatch()->getCollisionGroup(this))
      continue;
    bool useRaycast =
        (filter & 127) == 8 && world->spWorldNP->needsRaycast(hit->m_hitBodyInfo.m_shapeMaterialId);
    hknpRayCastQueryResult raycastHit;
    // Both contact vectors use aligned full-width stores.
    __declspec(align(16)) NiPoint3A impactHitLocation, impactHitNormal;
    NiNode *bone = 0;
    if (useRaycast) {
      unsigned layer = BGSProjectile_GetCollisionLayer(reinterpret_cast<const BGSProjectile *>(data.pObjectReference));
      CFilter pickFilter = {(layer & 127) | (dispatch()->getCollisionGroup(this) << 16)};
      bhkPickData actorPick(pickFilter, arFrom, arTo);
      hknpAllHitsCollector rayCollector;
      actorPick.pnpCollector = &rayCollector;
      actorPick.eCollectorType = 0;
      TESObjectREFR *actor = TESHavokUtilities_FindBodyIdRef(*world->spWorldNP, hit->m_hitBodyInfo.m_bodyId);
      if (actor) {
        if (PickActor(actor, actorPick, false)) {
          for (int j = 0; j < rayCollector.m_hits.getSize(); ++j) {
            hknpRayCastQueryResult currHit =
                static_cast<const hknpRayCastQueryResult &>(rayCollector.m_hits[j]);
            CFilter impactFilter = {currHit.m_hitBodyInfo.m_shapeCollisionFilterInfo};
            if (!Projectile_IsValidImpact(actor, impactFilter, this, currHit.m_hitBodyInfo.m_bodyId))
              continue;
            bhkNPCollisionObject *object =
                bhkNPCollisionObject_Getbhk_bhkWorld_hknpBodyId(world, hknpBodyId(currHit.m_hitBodyInfo.m_bodyId));
            bone = object ? object->AsNode() : 0;
            raycastHit = currHit;
            NiPoint3 delta = arTo - arFrom;
            impactHitLocation = arFrom + delta * actorPick.GetHitFraction(raycastHit);
            impactHitNormal = raycastHit.m_normal.m_quad;
            break;
          }
        }
      }
    } else {
      const hknpShapeCastQueryResult *__restrict result =
          static_cast<const hknpShapeCastQueryResult *>(hit);
      const __m128 position = _mm_mul_ps(vHk2BSScaleSC_Projectile, result->m_position.m_quad);
      const __m128 normal = result->m_normal.m_quad;
      impactHitLocation = position;
      impactHitNormal = normal;
      if (bhkUtilFunctions_IsShapecastResultBackfaceHit(*result, *world))
        impactHitNormal = _mm_mul_ps(normal, xmm_bf800000bf800000bf800000bf800000);
    }
    if (raycastHit.m_hitBodyInfo.m_bodyId.isValid())
      hit = &raycastHit;
    else if (useRaycast)
      continue;
    if (!hit->m_hitBodyInfo.m_bodyId.isValid())
      continue;
    TESObjectREFR *target = TESHavokUtilities_FindBodyIdRef(*world->spWorldNP, hit->m_hitBodyInfo.m_bodyId);
    CFilter impactFilter = {hit->m_hitBodyInfo.m_shapeCollisionFilterInfo};
    BGSMaterialType *material =
        Projectile_GetMaterialAtImpact_Projectile_2(this, target, impactHitLocation, impactFilter, hit->m_hitBodyInfo.m_bodyId,
                      hit->m_hitBodyInfo.m_shapeKey, bone, -1);
    unsigned materialID = material ? material->materialID : 0;
    unsigned layer = impactFilter.value & 127;
    bool spell = Projectile_HandleSpellCollision(this, target, impactHitLocation, impactHitNormal, layer, materialID);
    ImpactCreation impactCData;
    Projectile_ImpactCreation_ctor(&impactCData, target, *hit, spell);
    bool added = dispatch()->addImpact(this, impactCData) != ~0u;
    if (!added && layer == 11 && !(static_cast<unsigned char>(uiFlags >> 40) & 1)) {
      uiFlags |= 1ull << 40;
      TaskQueueInterface_QueueWaterSplashEffects(TaskQueueInterface_pInstance, fProjectileDefaultWaterSplashSize_uValue_str, impactHitLocation);
    }
    if (!added && target) {
      Projectile_CheckTriggerBox(this, target, layer);
    } else {
      allowMovement = dispatch()->getAllowMovement(this);
      if (dispatch()->getKillOnCollision(this))
        Projectile_Kill(this);
    }
  }
  return allowMovement;
}
}   // namespace ns_Projectile_HandleHits
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
