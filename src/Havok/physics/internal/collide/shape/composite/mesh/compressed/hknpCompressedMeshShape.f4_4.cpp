// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141580170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
struct hknpCollisionQueryContext {
  void *m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  virtual int getType() const;
  virtual int calcSize() const;
  virtual void calcAabb(const hkTransformf &, hkAabb &) const;
};
struct hknpClosestPointsQuery {
  char m_collisionQuery[32];
  const hknpShape *m_shape;
};
struct hknpShapeQueryInfo {
  const void *m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void getScaledTransform(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  struct CodecParameters {
    hkVector4f offset, scale;
    CodecParameters() { offset.setZero(); scale.setZero(); }
  };
  CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_sharedParms.scale.setSub(m_mesh->m_domain.m_max, m_mesh->m_domain.m_min);
    m_sharedParms.offset = m_mesh->m_domain.m_min;
    m_sharedParms.scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer);
  }
};
struct MeshPairDecoders {
  Decoder m_decoders[2];
  int m_bitsShift[2];
};
struct MeshPairQuery : MeshPairDecoders {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpCompressedMeshShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpShapeTagCodec *m_queryShapeTagCodec;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToMeshQueryUnscaled : MeshPairQuery {};
struct GetClosestPointsToMeshQueryScaled : MeshPairQuery {};
}
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct NodeContext;
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template<class TreeA, class TreeB> struct SlotPair {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot m_slots[2];
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> MeshQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, MeshQueries::SlotPair<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeTree> > MeshPairStack;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
using namespace hknpCompressedMeshShapeInternals;
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape_4(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryUnscaled &, const MeshNodeContext *, const MeshNodeContext *);
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape_3(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryScaled &, const MeshNodeContext *, const MeshNodeContext *);
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToCompressedMesh(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
void hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpCompressedMeshShape *queryShape = static_cast<const hknpCompressedMeshShape *>(query.m_shape);
  const hknpCompressedMeshShapeTree &treeA = queryShape->m_data->m_meshTree;
  const hknpCompressedMeshShapeTree &treeB = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!queryShapeInfo.m_shapeIsScaled && !targetShapeInfo.m_shapeIsScaled) {
    GetClosestPointsToMeshQueryUnscaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(treeA);
    cmsQuery.m_decoders[1].initialize(treeB);
    cmsQuery.m_bitsShift[0] = 32 - treeA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - treeB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = queryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_targetToQuery = targetToQuery;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    hkcdTreeQueries_binary_hknpCompressedMeshShape_4(false, treeA, treeB, MeshPairStack(), cmsQuery, 0, 0);
  } else {
    GetClosestPointsToMeshQueryScaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(treeA);
    cmsQuery.m_decoders[1].initialize(treeB);
    cmsQuery.m_bitsShift[0] = 32 - treeA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - treeB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = queryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    targetShapeInfo.getScaledTransform(targetToQuery, cmsQuery.m_targetToQuery);
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    hkcdTreeQueries_binary_hknpCompressedMeshShape_3(false, treeA, treeB, MeshPairStack(), cmsQuery, 0, 0);
  }
}
}   // namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141580ca0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
struct hknpCollisionQueryContext {
  void *m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
};
class hknpHeightFieldShape : public hknpShape {};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  void *m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const void *m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
};
struct hknpShapeQueryInfo {
  const void *m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void getScaledTransform(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_primitives = 0;
    m_packedVertices = 0;
    m_section = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_mesh = &tree;
    m_sharedParms[1] = _mm_sub_ps(m_mesh->m_domain.m_max.m_quad,
                                  m_mesh->m_domain.m_min.m_quad);
    m_sharedParms[0] = m_mesh->m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer.m_quad);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const hknpShapeKeyMask *m_mask;
};
struct GetClosestPointsToHeightFieldQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpHeightFieldShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpQueryFilterData *m_targetShapeFilterData;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  hknpCollisionQueryCollector *m_collector;
  hknpClosestPointsQuery m_flippedQuery;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  int m_selectResult;
};
struct GetClosestPointsToHeightFieldQueryUnscaled
    : GetClosestPointsToHeightFieldQueryBase {};
struct GetClosestPointsToHeightFieldQueryScaled0
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield;
};
struct GetClosestPointsToHeightFieldQueryScaled1
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_targetToQueryWithScale;
};
struct GetClosestPointsToHeightFieldQueryScaled2
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield,
      m_targetToWorldWithScale;
};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
template <class Query>
static __forceinline void traverse(const hknpCompressedMeshShapeTree &smt,
                                   Query &cmsQuery) {
  hkcdTreeQueriesStacks::Dynamic<
      64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
      stack;
  MeshQueries::unary(smt, stack, cmsQuery);
}

class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToHeightfield(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x141580ca0
void hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpHeightFieldShape *heightfieldQueryShape =
      query.m_shape->m_flags & 8
          ? static_cast<const hknpHeightFieldShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &smt = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!targetShapeInfo.m_shapeIsScaled) {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryUnscaled cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled0 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      traverse(smt, cmsQuery);
    }
  } else {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryScaled1 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      targetShapeInfo.getScaledTransform(targetToQuery,
                                         cmsQuery.m_targetToQueryWithScale);
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled2 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      targetShapeInfo.getScaledTransform(*targetShapeInfo.m_shapeToWorld,
                                         cmsQuery.m_targetToWorldWithScale);
      traverse(smt, cmsQuery);
    }
  }
}
}   // namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dcd70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_CustomGeometryConverter_appendCustomPrimitiveToGeometry {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : public hkReferencedObject {
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    virtual ~hkGeometry();
    hkResult appendGeometry(const hkGeometry&, const hkMatrix4f*);
};
class hknpShape {
public:
    enum ConvexRadiusDisplayMode { NONE, PLANAR, ROUNDED };
};
class hknpShapeUtil {
public:
    static hkResult createConvexHullGeometry(const hkVector4f*, int, float,
                                             hknpShape::ConvexRadiusDisplayMode, hkGeometry*, int);
};
class hkGeometryUtils {
public:
    static void createCapsuleGeometry(const hkVector4f&, const hkVector4f&, float, int, int,
                                      const hkTransformf&, hkGeometry&);
    static void createSphere(const hkVector4f&, float, int, hkGeometry*, int);
};

namespace hkcdStaticTree {
struct Codec3Axis4 { hkUint8 m_xyz[3], m_data; };
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
    };
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        unsigned char m_indices[4];
        Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
                return INVALID;
            return QUAD;
        }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
};

template<class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRunData { hkUint16 m_data; };
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};
template<class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DataRun *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

extern const hkQuadReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_2;
extern const hkQuadReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_3;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const __m128i hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const char string_1398[], string_1399[], string_1400[];

// Packed vertices are stored in 64-bit words. Narrower vertices run in reverse order within each word.
static __forceinline int swap16(int i) { return (i & 0xfffffffc) - (i & 3) + 3; }
static __forceinline int swap32(int i) { return (i & 0xfffffffe) - (i & 1) + 1; }

static __forceinline int findLeaf(const MeshTree::Section* tree, int data)
{
    for (int i = 0; i < tree->m_nodes.getSize(); ++i) {
        const hkcdStaticTree::Codec3Axis4& node = tree->m_nodes[i];
        if (!(node.m_data & 1) && data == (node.m_data >> 1)) {
            return i;
        }
    }
    return -1;
}

static __forceinline void decode16(hkUint16 packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i xyz = _mm_setr_epi32(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode32(const hkUint32* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float*>(packed)));
    const __m128i maskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ, maskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY, maskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 22), 0), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 11), 0), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode64(const hkUint64* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(packed)));
    const __m128i maskZ = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ, maskY = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY, maskX = hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 10), 0x55), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(v, 2), 5), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(const MeshTree::Decoder& decoder, int primitiveIndex)
{
    const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun* run = 0;
    int first = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun* current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

namespace {
class CustomGeometryConverter {
    hknpShape::ConvexRadiusDisplayMode m_radiusMode;
    float m_convexRadius;
public:
    virtual void appendCustomPrimitiveToGeometry(const MeshTree::Decoder&, int, hkGeometry&) const;
};

// src: PC_PDB_2019 0x1415dcd70
void CustomGeometryConverter::appendCustomPrimitiveToGeometry(const MeshTree::Decoder& decoder,
                                                              int primitiveIndex, hkGeometry& geometry) const
{
    const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
    hkVector4f origin, maximum;
    {
        hkAabb aabb;
        const MeshTree::Primitive& primitive = decoder.m_primitives[primitiveIndex];
        if (primitive.getType() == MeshTree::Primitive::CUSTOM)
            decoder.m_section->getNodeAabb(decoder.m_primitives[primitiveIndex].m_indices[1], aabb);
        else
            decoder.m_section->getNodeAabb(findLeaf(decoder.m_section, primitiveIndex), aabb);

        origin = aabb.m_min;
        maximum = aabb.m_max;
    }

    // The first word holds the vertex count, radius flags, compression method and shape type.
    const hkUint16* header = decoder.m_sharedVerticesIndex + decoder.m_primitives[primitiveIndex].m_indices[0];
    const hkUint16 info = header[0];
    float convexRadius = m_convexRadius;
    if (info & 0xc0)
        convexRadius = reinterpret_cast<const hkHalf*>(header + 2)->getFloat32();
    const int numVertices = hkMath::min2(int(info >> 8), 112);
    const hkUint16 firstPackedVertex = header[1];
    hkVector4f vertices[112];
    switch ((info >> 4) & 3) {
    case 0: {
        const hkUint64* packed = decoder.m_sharedVertices + firstPackedVertex;
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[0]);
            decode64(&packed[i + 1], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, vertices[i]);
        }
    } break;
    case 1: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_2);
        const hkUint32* packed =
            reinterpret_cast<const hkUint32*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode32(&packed[swap32(i)], origin, scale, out[0]);
            decode32(&packed[swap32(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode32(&packed[swap32(i)], origin, scale, vertices[i]);
        }
    } break;
    case 2: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_3);
        const hkUint16* packed =
            reinterpret_cast<const hkUint16*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode16(packed[swap16(i)], origin, scale, out[0]);
            decode16(packed[swap16(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode16(packed[swap16(i)], origin, scale, vertices[i]);
        }
    } break;
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << string_1399
             << ((decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3)
             << string_1400;
        if (hkError::messageError(0x902f09ed, assertBuf, string_1398, 499)) {
            __debugbreak();
        }
    } break;
    }

    const int type = decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] & 15;
    switch (type) {
    case 0:
        hkGeometryUtils::createSphere(vertices[0], convexRadius, 12, &geometry, material);
        break;
    case 1: {
        hkGeometry geometryTmp;
        hkGeometryUtils::createCapsuleGeometry(vertices[0], vertices[1], convexRadius, 1, 8,
                                               hkTransformf::getIdentity(), geometryTmp);
        geometry.appendGeometry(geometryTmp, 0);
        break;
    }
    case 2: {
        hkResult result = hknpShapeUtil::createConvexHullGeometry(vertices, numVertices, convexRadius,
                                                                  m_radiusMode, &geometry, material);
        (void)result;
        break;
    }
    }
}
}
}   // namespace ns_CustomGeometryConverter_appendCustomPrimitiveToGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
