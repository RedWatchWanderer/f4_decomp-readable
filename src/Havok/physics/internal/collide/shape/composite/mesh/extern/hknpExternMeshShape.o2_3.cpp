// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165d190
namespace ns_hkMath_quadReciprocal_hknpExternMeshShape {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpExternMeshShape(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hknpExternMeshShape

// @f4 0x14165d1b0
namespace ns_hkMath_quadReciprocalSquareRoot_hknpExternMeshShape {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hknpExternMeshShape(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpExternMeshShape

// @f4 0x14165d1e0
namespace ns_hkMath_quadFabs_hknpExternMeshShape {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14165d1e0
hkQuad hkMath::quadFabs(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace ns_hkMath_quadFabs_hknpExternMeshShape

// @f4 0x14165d200
namespace ns_hkMath_max2_int_int_hknpExternMeshShape {
int hkMath_max2_int_int_hknpExternMeshShape(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hknpExternMeshShape

// @f4 0x14165d210
namespace ns_hkVector4UtilInternal_surfaceArea {
__m128* hkVector4UtilInternal_surfaceArea(__m128* out, const __m128* points)
{
    __m128 diff = _mm_sub_ps(points[1], points[0]);
    __m128 squared = _mm_mul_ps(_mm_shuffle_ps(diff, diff, 0xc9), diff);

    __m128 y = _mm_shuffle_ps(squared, squared, 0x55);
    __m128 x = _mm_shuffle_ps(squared, squared, 0);
    __m128 z = _mm_shuffle_ps(squared, squared, 0xaa);

    __m128 sum = _mm_add_ps(y, x);
    sum = _mm_add_ps(sum, z);

    *out = sum;
    return out;
}
}   // namespace ns_hkVector4UtilInternal_surfaceArea

// @f4 0x14165dd70
namespace ns_hknpExternMeshShape_swapRebuildBuffers {
struct Manager
{
    uint8_t unk00[0x68];
    void* child;
};

struct Child
{
    uint8_t unk00[0x58];
    void* state;
};

extern "C" void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap(void* first, void* second);
void hkSignal1_unsigned_char_fire(void* state, uint8_t mode);

void hknpExternMeshShape_swapRebuildBuffers(Manager* manager)
{
    Child* child = (Child*)manager->child;
    hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap((uint8_t*)child + 0x48, (uint8_t*)child->state + 0x38);
    Child* again = (Child*)manager->child;
    return hkSignal1_unsigned_char_fire((uint8_t*)again->state + 0x48, 3);
}
}   // namespace ns_hknpExternMeshShape_swapRebuildBuffers

// @f4 0x14165ddb0
namespace ns_hknpExternMeshShape_getMutationSignals {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpShapeSignals
{
    uint8_t unknown000[0x48];
};

struct hknpShapeSignalsHolder
{
    uint8_t unknown000[0x48];
    hknpShapeSignals unknown048;
};

struct hknpExternMeshShapeData
{
    uint8_t unknown000[0x58];
    hknpShapeSignalsHolder* unknown058;
};

struct hknpExternMeshShape
{
    uint8_t unknown000[0x68];
    hknpExternMeshShapeData* unknown068;
};

hknpShapeSignals* hknpExternMeshShape_getMutationSignals(hknpExternMeshShape* object)
{
    hknpExternMeshShapeData* data = object->unknown068;
    hknpShapeSignalsHolder* holder = data->unknown058;
    if (holder != NULL)
        return &holder->unknown048;
    return NULL;
}
}   // namespace ns_hknpExternMeshShape_getMutationSignals

// @f4 0x14165ddd0
namespace ns_hknpExternMeshShape_getShapeKeys {
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned, bool);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned) const;
};
struct hknpShapeKeyPath {
  unsigned m_key;
  int m_size;
  unsigned appended(unsigned key, unsigned char bits) const {
    return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) |
           (((key + 1) << (hkUlong(32) - (m_size + bits))) - 1);
  }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  struct GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
  };
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
  virtual int getNumTriangles() const = 0;
};
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3];
  hkUint8 m_hiData;
  hkUint16 m_loData;
  bool isInternal() const { return (m_hiData & 0x80) != 0; }
  unsigned getData() const { return (m_hiData << 16) | m_loData; }
};
struct DefaultTreeStorage6 {
  hkArray<Codec3Axis6> m_nodes;
  hkAabb m_domain;
  int getNextLeafIndex(int node) const {
    for (int i = node + 1; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal())
        return i;
    return -1;
  }
  int findLeaf(unsigned key) const {
    int i = 0;
    for (; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal() && m_nodes[i].getData() == key)
        break;
    return i;
  }
};
} // namespace hkcdStaticTree
struct hkcdSimdTree : hkBaseObject {
  struct Node;
  hkArray<Node> m_nodes;
};
struct hknpExternMeshShapeData : hkReferencedObject {
  hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
  hkcdSimdTree m_simdTree;
  struct hknpExternMeshShapeBuildContext *m_buildContext;
};
class hknpExternMeshShape : public hknpCompositeShape {
  const hknpExternMeshShapeGeometry *m_geometry;
  const hknpExternMeshShapeData *m_boundingVolumeData;

public:
  virtual int getShapeKeys(unsigned *, int, unsigned,
                           const GetShapeKeysConfig &) const;
};

// src: PC_PDB_2019 0x14165ddd0
int hknpExternMeshShape::getShapeKeys(unsigned *shapeKeysOut, int capacity,
                                      unsigned previousKey,
                                      const GetShapeKeysConfig &config) const {
  const hknpExternMeshShapeData *data = m_boundingVolumeData;
  if (data->m_buildContext) {
    const int numTriangles = m_geometry->getNumTriangles();
    if (!numTriangles)
      return 0;
    int numKeys = 0;
    int currentTriangle;
    if (previousKey != ~0u)
      currentTriangle = (previousKey >> (hkUlong(32) - m_numShapeKeyBits)) + 1;
    else
      currentTriangle = 0;
    for (; currentTriangle < numTriangles && numKeys < capacity;
         ++currentTriangle) {
      if (!config.m_mask || config.m_mask->isShapeKeyEnabled(
                                ((unsigned(currentTriangle) + 1)
                                 << (hkUlong(32) - m_numShapeKeyBits)) -
                                1))
        shapeKeysOut[numKeys++] = config.m_parentShapeKeyPath.appended(
            currentTriangle, m_numShapeKeyBits);
    }
    return numKeys;
  }
  int numKeysInBuffer = 0;
  const hkcdStaticTree::DefaultTreeStorage6 &tree = data->m_aabbTree;
  int leafNodeIndex;
  if (previousKey == ~0u)
    leafNodeIndex = tree.getNextLeafIndex(-1);
  else {
    const unsigned previousLeafNodeKey =
        previousKey >> (hkUlong(32) - m_numShapeKeyBits);
    leafNodeIndex = tree.getNextLeafIndex(tree.findLeaf(previousLeafNodeKey));
  }
  while (leafNodeIndex >= 0) {
    const unsigned leafNodeKey = tree.m_nodes[leafNodeIndex].getData();
    if (!config.m_mask ||
        config.m_mask->isShapeKeyEnabled(
            ((leafNodeKey + 1) << (hkUlong(32) - m_numShapeKeyBits)) - 1)) {
      *shapeKeysOut =
          config.m_parentShapeKeyPath.appended(leafNodeKey, m_numShapeKeyBits);
      if (++numKeysInBuffer == capacity)
        return capacity;
      ++shapeKeysOut;
    }
    leafNodeIndex = tree.getNextLeafIndex(leafNodeIndex);
  }
  return numKeysInBuffer;
}
}   // namespace ns_hknpExternMeshShape_getShapeKeys

// @f4 0x14167c180
namespace ns_hkArrayUtil_destruct_hknpExternMeshShape {
class Allocator_14167c180b {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Inner_14167c180b {
    uint32_t* data;
    uint32_t size;
    uint32_t capacity;
};

struct Item_14167c180b {
    Inner_14167c180b inner;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_destruct_hknpExternMeshShape(Item_14167c180b* items, uint32_t count)
{
    Allocator_14167c180b* allocator = reinterpret_cast<Allocator_14167c180b*>(hkContainerHeapAllocator_s_alloc);
    int index = (int)count - 1;
    while (index >= 0) {
        Inner_14167c180b& item = items[index].inner;
        uint32_t capacity = item.capacity;
        item.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(item.data, (capacity & 0x3fffffff) * 4);
        item.data = 0;
        item.capacity = 0x80000000;
        --index;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpExternMeshShape

// @f4 0x14167c200
namespace ns_hkArrayUtil_destruct_hknpExternMeshShape_2 {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
    };
    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkArrayUint32 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel {
    hkArrayUint32 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void hkArrayUtil_destruct_hknpExternMeshShape_2(MinMaxLevel* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel();
}
}   // namespace ns_hkArrayUtil_destruct_hknpExternMeshShape_2

// @f4 0x14167c5c0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape {
// src: PC_PDB_2019 0x14167c5c0

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    void* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;
class hknpTriangleShape;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

struct hknpShapeQueryInfo {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_hknpExternMeshShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpExternMeshShape

// @f4 0x14167c7b0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_insert_int {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  protected:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14167c7b0
unsigned Tree<DynamicStorage32>::insert<int>(const hkAabb &aabb, int data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_insert_int

// @f4 0x14167cad0
namespace ns_hkcdDynamicTree_AnisotropicMetric_metricSelect_hknpExternMeshShape {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdReal, SSE)
class hkSimdReal
{
public:
    __forceinline hkSimdReal operator*(const hkSimdReal& r) const { hkSimdReal s; s.m_real = _mm_mul_ps(m_real, r.m_real); return s; }
    __forceinline hkBool32 operator>(const hkSimdReal& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f, SSE)
class hkVector4
{
public:
    __forceinline void setAdd(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void sub(const hkVector4& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }

    __forceinline hkSimdReal horizontalAdd3() const
    {
        const __m128 x = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        hkSimdReal s;
        s.m_real = _mm_add_ps(_mm_add_ps(x, y), z);
        return s;
    }

    __forceinline hkSimdReal lengthSquared3() const
    {
        hkVector4 sq;
        sq.m_quad = _mm_mul_ps(m_quad, m_quad);
        return sq.horizontalAdd3();
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
struct Aabb
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRaw<T>: a plain box plus parent and children links)
    template <class T>
    struct CodecRaw
    {
        __forceinline void getAabb(Aabb& aabb) const { aabb = m_aabb; }

        Aabb m_aabb;    // 00
        T m_parent;              // 20
        T m_children[2];         // 28
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint)
    struct CodecRawUint : CodecRaw<unsigned int>
    {
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::AnisotropicMetric)
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4 m_center;    // 00
            hkVector4 m_extent;    // 10
        };

        template <class CODEC>
        int metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const;
    };
};

// src: PC_PDB_2019 0x14167cad0
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    Aabb xAabb; x->getAabb(xAabb);
    Aabb yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd3()) > (cy.lengthSquared3() * ey.horizontalAdd3()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUint>(const MetricData& metricData, const hkcdDynamicTree::CodecRawUint* __restrict x, const hkcdDynamicTree::CodecRawUint* __restrict y) const;
}   // namespace ns_hkcdDynamicTree_AnisotropicMetric_metricSelect_hknpExternMeshShape
