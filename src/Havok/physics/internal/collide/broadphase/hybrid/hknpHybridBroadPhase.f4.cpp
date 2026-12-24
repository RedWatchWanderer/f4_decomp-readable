// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x14178d180
namespace ns_hknpHybridBroadPhase_queryPoint {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
extern const char string_176[]; // TtQueryPoint
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
        bool (*isLayerEnabled)(const hknpCollisionFilter *, int, hkUint8);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0, xmm_3f8000003f8000003f8000003f800000;
class hknpWorld {
  public:
    char m_worldState[0x200];
    void *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    void *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const void *m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector {
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
struct hknpShapeQueryInterface {
    static __forceinline void queryPoint(hknpCollisionQueryContext *context, const hknpPointQuery &query,
                                         const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData,
                                         const hknpShapeQueryInfo &targetShapeInfo,
                                         hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer(string_176);
        hknpShapeQueryInfo info(targetShapeInfo);
        info.m_shapeConvexRadius = targetShape->m_convexRadius;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              hkSimdFloat32::fromFloat(query.m_maxDistance));
        targetShape->vtable->queryPoint(targetShape, context, query, targetShapeFilterData, info, collector);
        monitor.timer(string_92);
    }
};
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    PointQueryVisitor(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                      const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector)
        : m_queryTriangle(0.0f), m_targetTriangle(0.0f), m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()), m_query(&query), m_bodies(bodies),
          m_collector(collector), m_intSpaceUtil(&intSpaceUtil) {
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
    }
    void setMaxDistance(hkSimdFloat32Parameter distance) { m_maxDistSquared.setMul(distance, distance); }
    __forceinline hkSimdFloat32 distanceToNode(const hkAabb &box, const hkVector4f &point,
                                               const hkVector4f &radius) const {
        hkVector4f lo, hi, closest;
        lo.setSub(box.m_min, radius);
        hi.setAdd(box.m_max, radius);
        closest.setMin(hi, point);
        closest.setMax(lo, closest);
        hkVector4f delta;
        delta.setSub(closest, point);
        hkVector4f squared;
        squared.setMul(delta, delta);
        const hkSimdFloat32 x = squared.getComponent<0>();
        const hkSimdFloat32 y = squared.getComponent<1>();
        const hkSimdFloat32 z = squared.getComponent<2>();
        return x + y + z;
    }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point);
};
__forceinline void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        hkVector4f squared;
        squared.setMul(closest, closest);
        if (!squared.horizontalAdd<3>().isLessEqual(m_maxDistSquared))
            continue;
        const hknpBody &body = m_bodies[(unsigned(packed.m_key1) << 16) | packed.m_key];
        if (m_query->m_filter &&
            !m_query->m_filter->vtable->isCollisionEnabled(m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape, targetShapeFilterData);
        hknpShapeQueryInterface::queryPoint(&m_queryContext, *m_query, targetShape, targetShapeFilterData,
                                            targetShapeInfo, m_collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}

__forceinline void PointQueryVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point) {
    const hkVector4f radius = g_vectorfConstants_2_m128_f32_0;
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int *children = node.m_children;
            const int left = children[0];
            const hkArray<BroadPhaseTree::Node> &nodes = tree->m_nodeManager.m_nodes;
            const BroadPhaseTree::Node &leftNode = nodes[left];
            const BroadPhaseTree::Node &rightNode = nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = distanceToNode(leftBox, point, radius);
            const hkSimdFloat32 rightDist = distanceToNode(rightBox, point, radius);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}


class hknpHybridBroadPhaseUtils {
  public:
    static __forceinline void queryPoint(const BroadPhaseTree *, unsigned, const hknpPointQuery &, const hknpBody *,
                           const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};
__forceinline void hknpHybridBroadPhaseUtils::queryPoint(const BroadPhaseTree *tree, unsigned rootIdx,
                                           const hknpPointQuery &query, const hknpBody *bodies,
                                           const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                           hknpCollisionQueryCollector *collector) {
    hkSimdFloat32 maxDistance;
    maxDistance.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    PointQueryVisitor visitor(query, bodies, world, intSpaceUtil, collector);
    visitor.setMaxDistance(maxDistance);
    visitor.traverse(tree, rootIdx, intSpaceUtil, query.m_point);
}

class hknpHybridBroadPhase {
    const void *m_broadPhaseConfig;
    BroadPhaseTree *m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
  public:
    virtual void queryPoint(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                            const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) const;
};

// src: PC_PDB_2019 0x14178d180
void hknpHybridBroadPhase::queryPoint(const hknpPointQuery &query, const hknpBody *bodies,
                                     const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                     hknpCollisionQueryCollector *collector) const {
    for (hkUint8 layer = 0; layer < m_numLayers; ++layer) {
        if (query.m_filter && !query.m_filter->vtable->isLayerEnabled(query.m_filter, 4, layer))
            continue;
        const BroadPhaseTree *tree = m_trees[layer];
        hknpHybridBroadPhaseUtils::queryPoint(tree, tree->m_rootNodeIdx, query, bodies, world, intSpaceUtil, collector);
    }
}
}   // namespace ns_hknpHybridBroadPhase_queryPoint

// @f4 0x1417904c0
namespace ns_hknpHybridBroadPhaseUtils_build {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
template <class T, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    Volume m_volume;
    Index m_leafData;
    int m_sibling, m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Volume m_aabbs[31];
  };
  hkArray<Node> m_nodes;
  hkArray<Index> m_freeList;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
  void build(Volume *, T *, int);
  static void collectLeaves(Index, const hknpHybridAabbTree *,
                            hkArray<Index> &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
class hknpHybridBroadPhaseUtils {
public:
  static void build(Tree *, hknpBody *, hknpBodyId *, int);
};

// src: PC_PDB_2019 0x1417904c0
void hknpHybridBroadPhaseUtils::build(Tree *tree, hknpBody *bodies,
                                      hknpBodyId *ids, int numObjects) {
  hkAabb16 *volumes = hkAllocateStack<hkAabb16>(numObjects);
  for (int i = 0; i < numObjects; ++i)
    volumes[i] = bodies[ids[i].m_value].getAabb();
  tree->build(volumes, reinterpret_cast<unsigned *>(ids), numObjects);
  hkDeallocateStack(volumes, numObjects);
  hkLocalArray<unsigned> leafIdx(numObjects);
  Tree::collectLeaves(tree->m_rootNodeIdx, tree, leafIdx);
  for (int iLeaf = 0; iLeaf < leafIdx.getSize(); ++iLeaf) {
    const unsigned dataIndex = tree->m_nodes[leafIdx[iLeaf]].m_leafData;
    for (int ib = 0; ib < tree->m_leafDatas[dataIndex].m_numAabbs; ++ib) {
      const hkUlong bIdx = tree->m_leafDatas[dataIndex].m_aabbs[ib].getKey();
      hknpBody &body = bodies[bIdx];
      body.m_broadPhaseId = (body.m_broadPhaseId & 0xe0000000) | leafIdx[iLeaf];
    }
  }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_build

// @f4 0x141790980
namespace ns_hknpHybridBroadPhaseUtils_addBodyBatch {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    hkUint16 m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};
template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Bounds m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        };
        struct NodeLeafType {
            Index m_leafArrayIdx;
            unsigned m_leafFlg;
        };
        union {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    Node *getRootNodeNonZero() { return &m_nodeManager.m_nodes[m_rootNodeIdx]; }
    static unsigned queryClosestLeaf(const Node *, const hknpHybridAabbTree *, unsigned *const, unsigned);
    int fixupVolume(Node *);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

  public:
    T *begin() { return m_data; }
    T &operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
    ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
    unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &, const T &) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less> inline void quickSort(T *data, int size, Less less) {
    if (size > 1)
        quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) { quickSort(data, size, less<T>()); }
} // namespace hkAlgorithm
static inline void getCenter(const hkAabb16 &box, unsigned *center) {
    for (int axis = 0; axis < 3; ++axis)
        center[axis] = (box.m_min[axis] >> 1) + (box.m_max[axis] >> 1);
}
class hknpHybridBroadPhaseUtils {
    static void insertToLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *, unsigned);

  public:
    static void addBody(BroadPhaseTree *, hknpBodyId, hknpBody *);
    static void addBodyBatch(BroadPhaseTree *, unsigned char, const hknpBodyId *, int, hknpBody *);
};

// src: PC_PDB_2019 0x141790980
void hknpHybridBroadPhaseUtils::addBodyBatch(BroadPhaseTree *tree, unsigned char treeIndex, const hknpBodyId *idx,
                                             int numIdx, hknpBody *bodies) {
    if (tree->m_rootNodeIdx == 0x7fffffff) {
        hknpBody &body = bodies[idx[numIdx - 1].value()];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
        addBody(tree, idx[numIdx - 1], bodies);
        if (!--numIdx)
            return;
    }
    tree->m_numObjects += numIdx;
    {
        hkLocalBuffer<unsigned> closestNodesIdx(numIdx);
        hkLocalBuffer<TreeSortData> sortDatas(numIdx);
        for (int i = 0; i < numIdx; ++i) {
            hknpBody &body = bodies[idx[i].value()];
            unsigned center[3];
            getCenter(body.m_aabb, center);
            body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
            closestNodesIdx[i] = BroadPhaseTree::queryClosestLeaf(tree->getRootNodeNonZero(), tree, center, ~0u);
        }
        for (int i = 0; i < numIdx; ++i) {
            sortDatas[i].m_key = closestNodesIdx[i];
            sortDatas[i].m_userData = i;
        }
        hkAlgorithm::quickSort(sortDatas.begin(), numIdx);
        unsigned currentLeafIdx = ~0u;
        int iStart = -1;
        for (int i = 0; i < numIdx; ++i) {
            const int iBody = sortDatas[i].m_userData;
            if (closestNodesIdx[iBody] != currentLeafIdx) {
                if (currentLeafIdx != ~0u) {
                    int size = i - iStart;
                    hkLocalBuffer<hknpBodyId> ids(size);
                    for (int iIdx = 0; iIdx < size; ++iIdx)
                        ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
                    insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
                }
                iStart = i;
                currentLeafIdx = closestNodesIdx[iBody];
            }
        }
        int size = numIdx - iStart;
        hkLocalBuffer<hknpBodyId> ids(size);
        for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
        insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
    }
    tree->fixupVolume(tree->getRootNodeNonZero());
}
}   // namespace ns_hknpHybridBroadPhaseUtils_addBodyBatch

// @f4 0x141790ea0
namespace ns_hknpHybridBroadPhaseUtils_removeBodyBatch {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hkAabb16;
template <class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
  unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
} // namespace hkAlgorithm
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *,
                             unsigned);

public:
  static void removeBodyBatch(BroadPhaseTree *, const hknpBodyId *, int,
                              hknpBody *);
};

// src: PC_PDB_2019 0x141790ea0
void hknpHybridBroadPhaseUtils::removeBodyBatch(BroadPhaseTree *tree,
                                                const hknpBodyId *idx,
                                                int numIdx, hknpBody *bodies) {
  if (!numIdx)
    return;
  int numSortData = 0;
  hkLocalBuffer<TreeSortData> sortDatas(numIdx);
  for (int i = 0; i < numIdx; ++i) {
    unsigned broadPhaseId = bodies[idx[i].value()].m_broadPhaseId;
    if (broadPhaseId != ~0u) {
      sortDatas[numSortData].m_key = broadPhaseId & 0x1fffffff;
      sortDatas[numSortData++].m_userData = i;
    }
  }
  if (numSortData) {
    hkAlgorithm::quickSort(sortDatas.begin(), numSortData);
    unsigned currentLeafidx = ~0u;
    int iStart = -1;
    for (int i = 0; i < numSortData; ++i) {
      if (sortDatas[i].m_key != currentLeafidx) {
        if (currentLeafidx != ~0u) {
          int size = i - iStart;
          hkLocalBuffer<hknpBodyId> ids(size);
          for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
          removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
        }
        currentLeafidx = sortDatas[i].m_key;
        iStart = i;
      }
    }
    int size = numSortData - iStart;
    hkLocalBuffer<hknpBodyId> ids(size);
    for (int iIdx = 0; iIdx < size; ++iIdx)
      ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
    removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
  }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_removeBodyBatch

// @f4 0x14179aa80
namespace ns_hknpHybridBroadPhaseInternals_assignBodiesToTrees {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
    };
    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char* name) {
        TimerCommand* entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->command = name;
            entry->time = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    hknpBodyId();
};
class hknpShape;
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer;
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(hkUint8) const = 0;
    virtual void getLayerIndices(const hknpBodyId*, int, hknpBody*, hkUint8*) const = 0;
};
template<class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void removeBodyBatch(BroadPhaseTree*, const hknpBodyId*, int, hknpBody*);
    static void addBodyBatch(BroadPhaseTree*, hkUint8, const hknpBodyId*, int, hknpBody*);
};
class hknpHybridBroadPhase {
public:
    virtual ~hknpHybridBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    BroadPhaseTree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
};
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase {
public:
    void assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);
};

// src: PC_PDB_2019 0x14179aa80
void hknpHybridBroadPhaseInternals::assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices,
                                                         int numIds, hknpBody* bodies) {
    hkMonitorStream::getInstance().timer("TtGetLayerIndices");
    m_broadPhaseConfig->getLayerIndices(ids, numIds, bodies, layerIndices);
    hkMonitorStream::getInstance().timer(string_92);
    hkInplaceArray<hknpBodyId,64> bodiesToRemove[8];
    hkInplaceArray<hknpBodyId,64> bodiesToAdd[8];
    for (int i = 0; i < numIds; ++i) {
        unsigned prevTree = bodies[ids[i].m_value].m_broadPhaseId >> 29;
        int newTree = layerIndices[i];
        if (prevTree == newTree && m_isTreeVolatile[newTree])
            continue;
        bodiesToRemove[prevTree].pushBackUnchecked(ids[i]);
        bodiesToAdd[newTree].pushBackUnchecked(ids[i]);
        if (bodiesToRemove[prevTree].getSize() == 64 || bodiesToAdd[newTree].getSize() == 64) {
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToRemove[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToRemove[j].clear();
                }
            }
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToAdd[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToAdd[j].clear();
                }
            }
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToRemove[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToAdd[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
}
}   // namespace ns_hknpHybridBroadPhaseInternals_assignBodiesToTrees

// @f4 0x14179e6e0
namespace ns_hknpHybridBroadPhaseUtils_queryPoint {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
extern const char string_176[]; // TtQueryPoint
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUlong m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionFilter {
    struct Methods {
        void *beforeQuery[7];
        bool (*isCollisionEnabled)(const hknpCollisionFilter *, int, const hknpQueryFilterData &,
                                   const hknpBody &);
    } *vtable;
};
struct hknpPointQuery {
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
struct hknpShapeTagCodec {
    struct Methods {
        void *beforeQuery[4];
        void (*overrideBodyCollisionFilterInfo)(const hknpShapeTagCodec *, int, const hknpBody &,
                                                const hknpShape &, hknpQueryFilterData &);
    } *vtable;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0, xmm_3f8000003f8000003f8000003f800000;
class hknpWorld {
  public:
    char m_worldState[0x200];
    void *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    void *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext() : m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    const hknpBody *m_body;
    const hknpShape *m_rootShape, *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf *m_shapeToWorld;
    const void *m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(o.m_shapeToWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale),
          m_shapeScaleOffset(o.m_shapeScaleOffset) {}
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0), m_shapeIsScaled(0), m_shapeScaleMode(0) {
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector {
  public:
    void *vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape {
  public:
    struct Methods {
        void *beforeQuery[23];
        void (*queryPoint)(const hknpShape *, hknpCollisionQueryContext *, const hknpPointQuery &,
                           const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *);
    } *vtable;
    char referenceAndShapeFlags[12];
    float m_convexRadius;
};
struct hknpShapeQueryInterface {
    static __forceinline void queryPoint(hknpCollisionQueryContext *context, const hknpPointQuery &query,
                                         const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData,
                                         const hknpShapeQueryInfo &targetShapeInfo,
                                         hknpCollisionQueryCollector *collector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer(string_176);
        hknpShapeQueryInfo info(targetShapeInfo);
        info.m_shapeConvexRadius = targetShape->m_convexRadius;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              hkSimdFloat32::fromFloat(query.m_maxDistance));
        targetShape->vtable->queryPoint(targetShape, context, query, targetShapeFilterData, info, collector);
        monitor.timer(string_92);
    }
};
class PointQueryVisitor {
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    const hknpPointQuery *m_query;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    PointQueryVisitor(const hknpPointQuery &query, const hknpBody *bodies, const hknpWorld &world,
                      const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector)
        : m_queryTriangle(0.0f), m_targetTriangle(0.0f), m_query(&query), m_bodies(bodies),
          m_collector(collector), m_intSpaceUtil(&intSpaceUtil) {
        m_queryContext.m_queryTriangle = m_queryTriangle.getTriangle();
        m_queryContext.m_targetTriangle = m_targetTriangle.getTriangle();
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
    }
    void setMaxDistance(hkSimdFloat32Parameter distance) { m_maxDistSquared.setMul(distance, distance); }
    __forceinline hkSimdFloat32 distanceToNode(const hkAabb &box, const hkVector4f &point,
                                               const hkVector4f &radius) const {
        hkVector4f lo, hi, closest;
        lo.setSub(box.m_min, radius);
        hi.setAdd(box.m_max, radius);
        closest.setMin(hi, point);
        closest.setMax(lo, closest);
        closest.sub(point);
        return closest.lengthSquared<3>();
    }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point);
};
__forceinline void PointQueryVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        hkVector4f closest;
        closest.setMin(box.m_max, m_query->m_point);
        closest.setMax(box.m_min, closest);
        closest.sub(m_query->m_point);
        if (!closest.lengthSquared<3>().isLessEqual(m_maxDistSquared))
            continue;
        const hknpBody &body = m_bodies[(unsigned(packed.m_key1) << 16) | packed.m_key];
        if (m_query->m_filter &&
            !m_query->m_filter->vtable->isCollisionEnabled(m_query->m_filter, 3, m_query->m_filterData, body))
            continue;
        const hknpShape *targetShape = body.m_shape;
        targetShapeFilterData.m_materialId = body.m_materialId;
        targetShapeFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        targetShapeFilterData.m_userData = body.m_userData;
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec *codec = m_queryContext.m_shapeTagCodec;
        codec->vtable->overrideBodyCollisionFilterInfo(codec, 3, body, *targetShape, targetShapeFilterData);
        hknpShapeQueryInterface::queryPoint(&m_queryContext, *m_query, targetShape, targetShapeFilterData,
                                            targetShapeInfo, m_collector);
        m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
    }
}

__forceinline void PointQueryVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point) {
    const hkVector4f radius = g_vectorfConstants_2_m128_f32_0;
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int left = node.m_children[0];
            const BroadPhaseTree::Node &leftNode = tree->m_nodeManager.m_nodes[left];
            const BroadPhaseTree::Node &rightNode = tree->m_nodeManager.m_nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = distanceToNode(leftBox, point, radius);
            const hkSimdFloat32 rightDist = distanceToNode(rightBox, point, radius);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}

class hknpHybridBroadPhaseUtils {
  public:
    static void queryPoint(const BroadPhaseTree *, unsigned, const hknpPointQuery &, const hknpBody *,
                           const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x14179e6e0
void hknpHybridBroadPhaseUtils::queryPoint(const BroadPhaseTree *tree, unsigned rootIdx,
                                           const hknpPointQuery &query, const hknpBody *bodies,
                                           const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                                           hknpCollisionQueryCollector *collector) {
    hkSimdFloat32 maxDistance;
    maxDistance.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    PointQueryVisitor visitor(query, bodies, world, intSpaceUtil, collector);
    visitor.setMaxDistance(maxDistance);
    visitor.traverse(tree, rootIdx, intSpaceUtil, query.m_point);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_queryPoint
