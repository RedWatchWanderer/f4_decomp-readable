// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"

// @f4 0x140fcef60
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_PickSceneGraph_NiAVObject_NiPoint3_NiPoint3_float_bool {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
      Base;
  hknpBodyId() {}
  explicit hknpBodyId(int v) : Base(v) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
struct hknpMaterialId
    : hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 0xffff,
                   struct hknpMaterialIdBaseDiscriminant>
      Base;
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
    void reset() { m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid(); m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0; }
    BodyInfo() {}
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { m_queryType = 0; m_position.setZero(); m_normal.setZero(); m_hitResult = 0; m_fraction = 3.40282e38f; m_queryBodyInfo.m_bodyId = hknpBodyId::invalid(); m_queryBodyInfo.m_shapeKey = ~0u; m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid(); m_queryBodyInfo.m_shapeCollisionFilterInfo = 0; m_queryBodyInfo.m_shapeUserData = 0; m_hitBodyInfo.m_bodyId = hknpBodyId::invalid(); m_hitBodyInfo.m_shapeKey = ~0u; m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid(); m_hitBodyInfo.m_shapeCollisionFilterInfo = 0; m_hitBodyInfo.m_shapeUserData = 0;  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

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
class bhkPickData {
public:
  struct RayQueryStorage {
    hkVector4f query[6];
  };
  RayQueryStorage npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<hkReferencedObject> spCastWorld;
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
extern void BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NiAVObject *, PickVisitor *);
class hknpMaterial {
public:
  char materialHeader[20];
  unsigned flags;
};
class bhkPhysicsSystem;
extern const hknpMaterial &bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem *, unsigned);
struct bhkNPCollisionObject {
  char objectState[16];
  NiAVObject *sceneObject;
  void *shape;
  bhkPhysicsSystem *system;
  unsigned bodyIndex;
};
class Projectile {
public:
  static NiAVObject *PickSceneGraph(NiAVObject *, const NiPoint3 &,
                                    const NiPoint3 &, float &, bool);
};
// src: PC_PDB_2019 0x140fcef60
NiAVObject *Projectile::PickSceneGraph(NiAVObject *apObject,
                                       const NiPoint3 &arPickFrom,
                                       const NiPoint3 &arDirection,
                                       float &arfPickLength,
                                       bool abIgnoreHead) {
  NiAVObject *result = 0;
  NiPoint3 to = arPickFrom + arDirection * arfPickLength;
  CFilter filter = {0};
  bhkPickData pickData(filter, arPickFrom, to);
  hknpAllHitsCollector collector;
  collector.reset();
  pickData.pnpCollector = &collector;
  pickData.eCollectorType = 0;
  {
    bool ignoreHead = abIgnoreHead;
    bool finished = false;
    PickVisitor visitor = {&ignoreHead, &pickData, &finished};
    BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(apObject, &visitor);
  }
  pickData.SortAllCollectorHits();
  for (int i = 0; i < collector.m_hits.getSize() && !result; ++i) {
    bhkNPCollisionObject *object =
        reinterpret_cast<bhkNPCollisionObject *>(static_cast<hkUlong>(
            collector.m_hits[i].m_queryBodyInfo.m_shapeUserData));
    if (object && object->system &&
        (bhkPhysicsSystem_GetBodyCinfo(object->system, object->bodyIndex).flags & 127) != 5) {
      result = object->sceneObject;
      arfPickLength *= pickData.GetHitFraction(
          reinterpret_cast<const hknpRayCastQueryResult &>(
              collector.m_hits[i]));
    }
  }
  return result;
}
}   // namespace ns_Projectile_PickSceneGraph_NiAVObject_NiPoint3_NiPoint3_float_bool
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
