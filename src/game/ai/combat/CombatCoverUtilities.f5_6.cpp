// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141012ef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMantlePathController_Start {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// The mirror test receives only the actor. The class has no declaration for it.
extern bool Actor_IsMirrored(const Actor *self);
static inline NiPoint3A ToPoint(__m128 value) {
  __declspec(align(16)) NiPoint3A result;
  _mm_store_ps(&result.x, value);
  return result;
}
static inline NiPoint3A Sub(const NiPoint3A &a, const NiPoint3A &b) {
  return ToPoint(_mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
}
static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end) {
  hkVector4f direction;
  direction.setSub(end, start);
  const hkSimdFloat32 fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  hkVector4f dir;
  dir.setXYZ_W(direction, fraction);
  dir.zeroIfTrue(dir.equalZero());
  hkVector4f inv;
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_invDirection = inv;
  ray.m_origin = start;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class CombatObject : public NiRefObject {};
class BSNavmeshInfo;
struct BSNavmeshTriHandle {
  BSNavmeshInfo *pNavMeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
  int iEdgeIndex;
};
struct CombatCoverEdge {
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2], Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
struct CombatCoverLocation : CombatObject {
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[24];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  ActorHandle hActor;
  int eActorStance;
  bool isLow() const {
    switch (eActorStance) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
class CombatPath : public CombatObject {
public:
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  void Suspend();
};

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and result by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

struct bhkCollisionQueryResultHandle {
  unsigned __int64 uiHandle;
  bhkCollisionQueryResultHandle() {}
};
class hknpShape : public hkReferencedObject {};
class bhkCollisionQueryRequest {
public:
  bhkCollisionQueryRequest(const hknpRayCastQuery &, unsigned char);
  hkVector4f From, To, Vec;
  unsigned __int64 CustomCollideLayers;
  hkRefPtr<const hknpShape> spShape;
  unsigned uiFilter, uiFlags, uiResultIdx;
};
class CombatUtilities {
public:
  static unsigned __int64 GetMovementCollisionLayers();
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(bhkCollisionQueryRequest const &);
}

struct QueryEntry {
  bhkCollisionQueryResultHandle result;
  float value;
};
struct QueryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void reserve(unsigned n) {
    if (n > capacity) {
      SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, n,
                   sizeof(QueryEntry));
    }
  }
  void append(bhkCollisionQueryResultHandle h) {
    unsigned i = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity,
                                  sizeof(QueryEntry));
    if (i != ~0u) {
      QueryEntry *dst = static_cast<QueryEntry *>(data) + i;
      if (dst) {
        new (dst) QueryEntry;
        dst->result = h;
        dst->value = -1.f;
      }
    }
  }
};
class CombatPathController : public CombatObject {
public:
  NiPointer<CombatPathController> spNextController;
};
class CombatMantlePathController : public CombatPathController {
public:
  QueryArray CollisionQueryArray;
  NiPointer<CombatCoverLocation> spCoverLocation;
  virtual void Start(CombatPath *);
};
extern unsigned iCombatCoverMantleCollisionQueryCount_uValue_str;
extern float fCombatCoverMantleCollisionQueryForwardOffsetCover_uValue_str, fCombatCoverMantleCollisionQueryForwardOffsetCrouch_uValue_str, fCombatCoverMantleCollisionQueryHorizontalOffsetCover_uValue_str, fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch_uValue_str, fCombatCoverMantleCollisionQueryHeight_uValue_str,
    fCombatCoverMantleCollisionQueryTestOffset_uValue_str, fCombatCoverMantleCollisionQueryDistance_uValue_str, fBS2HkScaleSC_CombatCoverUtilities;
static inline hkVector4f ToHavok(const NiPoint3 &pt) {
  hkVector4f p;
  p.m_quad.m128_f32[0] = pt.x * fBS2HkScaleSC_CombatCoverUtilities;
  p.m_quad.m128_f32[1] = pt.y * fBS2HkScaleSC_CombatCoverUtilities;
  p.m_quad.m128_f32[2] = pt.z * fBS2HkScaleSC_CombatCoverUtilities;
  p.m_quad.m128_f32[3] = 0.0f;
  return p;
}
struct MantleSetup {
  NiPointer<Actor> spactor;
  Actor *actor;
};
// src: PC_PDB_2019 0x141012ef0
void CombatMantlePathController::Start(CombatPath *apPath) {
  apPath->Suspend();
  MantleSetup setup;
  NiPointer<Actor> &spactor = setup.spactor;
  ActorHandle handle = apPath->hActor;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spactor);
  setup.actor = spactor;
  if (setup.actor && spCoverLocation && (setup.actor->nVisFlags & 7) == 7) {

    float forward = spCoverLocation->isLow() ? fCombatCoverMantleCollisionQueryForwardOffsetCover_uValue_str : fCombatCoverMantleCollisionQueryForwardOffsetCrouch_uValue_str;
    float side = spCoverLocation->isLow() ? fCombatCoverMantleCollisionQueryHorizontalOffsetCover_uValue_str : fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch_uValue_str;
    __declspec(align(16)) NiPoint3A height(NiPoint3(0, 0, fCombatCoverMantleCollisionQueryHeight_uValue_str));
    if (Actor_IsMirrored(setup.actor))
      side = -side;
    __declspec(align(16)) NiPoint3A lateral = spCoverLocation->CoverEdge.EdgeVector * side;
    __declspec(align(16)) NiPoint3A offset = spCoverLocation->CoverEdge.Normal * forward;
    __declspec(align(16)) NiPoint3A adjusted = Sub(setup.actor->data.Location, offset);
    __declspec(align(16)) NiPoint3A shifted =
        ToPoint(_mm_add_ps(_mm_load_ps(&lateral.x), adjusted));
    __declspec(align(16)) NiPoint3A origin = ToPoint(_mm_add_ps(_mm_load_ps(&height.x), shifted));
    QueryArray &queries = CollisionQueryArray;
    queries.reserve(queries.size + iCombatCoverMantleCollisionQueryCount_uValue_str);
    for (unsigned i = 0; i < iCombatCoverMantleCollisionQueryCount_uValue_str; ++i) {
      float step = i * fCombatCoverMantleCollisionQueryTestOffset_uValue_str;
      NiPoint3 start =
          static_cast<const NiPoint3 &>(origin) - step * spCoverLocation->CoverEdge.Normal;
      NiPoint3 end = start - NiPoint3(0.f, 0.f, fCombatCoverMantleCollisionQueryDistance_uValue_str);
      hkVector4f to = ToHavok(end);
      hkVector4f from;
      from.m_quad.m128_f32[0] = start.x * fBS2HkScaleSC_CombatCoverUtilities;
      from.m_quad.m128_f32[1] = start.y * fBS2HkScaleSC_CombatCoverUtilities;
      hknpRayCastQuery rayQuery;
      from.m_quad.m128_f32[2] = start.z * fBS2HkScaleSC_CombatCoverUtilities;
      from.m_quad.m128_f32[3] = 0.f;
      rayQuery.m_filterData.m_collisionFilterInfo = 0x60000;
      setEndPoints(rayQuery.m_ray, from, to);
      bhkCollisionQueryRequest request(rayQuery, 1);
      request.CustomCollideLayers = CombatUtilities::GetMovementCollisionLayers();
      queries.append(bhkCollisionQuery::RequestQuery(request));
    }
  }
  spCoverLocation = nullptr;
}
}   // namespace ns_CombatMantlePathController_Start
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
