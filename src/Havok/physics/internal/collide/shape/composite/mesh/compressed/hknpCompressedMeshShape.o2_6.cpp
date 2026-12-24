// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14159c240
namespace ns_hkcdDynamicTree_Tree_insert_hknpCompressedMeshShape {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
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
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> hkUlong insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14159c240
hkUlong Tree<DynamicStoragePtr>::insert<unsigned>(const hkAabb &aabb, unsigned data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, static_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_insert_hknpCompressedMeshShape

// @f4 0x14159c660
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159c660
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int AabbCastWrapperUnscaled::processChildren<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section::NodeContext>(const hkcdStaticMeshTreeBase::Section::NodeContext* children) const
{
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
    const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
    const int result = hit0 | (hit1 ? 2 : 0);
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159c860
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159c860
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0xd0) is read here.
    template <int FLAGS>
    struct RayCastQuery
    {
        hkUint8 m_pad0[0xd0];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
        w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > RayCastWrapperCms;

template <>
template <>
template <>
int RayCastWrapperCms::processChildren<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section::NodeContext>(const hkcdStaticMeshTreeBase::Section::NodeContext* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159c980
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processChildren_hknpCompressedMeshShape {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct TransformHolder {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder* tHolder;
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x14159c980
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processChildren_hknpCompressedMeshShape

// @f4 0x14159caa0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processChildren_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415932b0 (twin 0x14159caa0)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processChildren_hknpCompressedMeshShape(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processChildren_hknpCompressedMeshShape

// @f4 0x14159cb80
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processChildren_hknpCompressedMeshShape {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x14159cb80
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processChildren_hknpCompressedMeshShape

// @f4 0x14159cca0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processChildren_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415932b0 (twin 0x14159cca0)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processChildren_hknpCompressedMeshShape(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processChildren_hknpCompressedMeshShape

// @f4 0x14159cf10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x14159cf10
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int AabbCastWrapperUnscaled::processChildren<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree::NodeContext>(const hknpCompressedMeshShapeTree::NodeContext* children) const
{
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
    const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
    const int result = hit0 | (hit1 ? 2 : 0);
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e86f0
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_initialize_hknpCompressedMeshShape_2 {
struct hknpCollisionQueryContext
{
    const struct hknpCollisionQueryDispatcherBase* m_dispatcher;
    const struct hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_numBitsUsed; // inferred key-path layout
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const struct hknpBody*> m_body;
    hkPadSpu<const class hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const struct hknpShapeKeyMask*> m_shapeKeyMask;
};

struct hknpAabbQuery;
class hknpCollisionQueryCollector;
class hknpCompressedMeshShape;
struct hknpQueryFilterData;

namespace hkcdStaticTree
{
    struct Codec3Axis5;
    class DynamicStorage5
    {
    public:
        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    template <class Storage>
    struct Tree : Storage
    {
        hkAabb m_domain;
    };
}

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    struct Primitive;
    struct Section;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
};

struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hkcdSimdTree
{
    struct LeafCollector
    {
        virtual ~LeafCollector();
    };
};

extern const __declspec(align(16)) float hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer[4]; // invBitScalesBuffer

template <class Config, class DataRun>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
    // Decoder member names inferred from their use when entering a mesh section.
    struct Decoder
    {
        CodecParameters m_meshParams;
        CodecParameters m_sectionParams;
        const hkcdStaticMeshTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_cachedSectionIndex;
        int m_sectionIndex;

        // Name inferred from the mesh bounds and quantization factors.
        static void getCodecParameters(const hkAabb& domain, CodecParameters& params)
        {
            hkVector4f invBitScales;
            invBitScales.load<4>(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer);
            domain.getExtents(params.m_scale);
            params.m_offset = domain.m_min;
            params.m_scale.mul(invBitScales);
        }

        void initialize(const hkcdStaticMeshTree* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_dataRuns = 0;
            m_numPackedVertices = 0;
            m_cachedSectionIndex = m_sectionIndex = -1;
            getCodecParameters(mesh->m_domain, m_meshParams);
        }
    };

    struct BaseUnaryQuery : Decoder {};
};

template <class Packed, class Shared, int X, int Y> struct hkcdStaticMeshTreeCommonConfig;
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : MeshTree {};

struct hknpCompressedMeshShapeInternals
{
    struct BaseUnaryQuery : MeshTree::BaseUnaryQuery
    {
        int m_keyShift;
        const hknpShapeKeyMask* m_shapeKeyMask;

        void initialize(const hknpCompressedMeshShapeTree* mesh, const hknpShapeKeyMask* mask)
        {
            MeshTree::BaseUnaryQuery::initialize(mesh);
            m_keyShift = 32 - mesh->m_bitsPerKey;
            m_shapeKeyMask = mask;
        }
    };

    template <class T>
    struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpCompressedMeshShape* m_targetShape;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkPadSpu<T*> m_collector;

        void initialize(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                        const hknpCompressedMeshShape&, const hknpCompressedMeshShapeTree*,
                        const hknpShapeQueryInfo&, const hknpQueryFilterData&, T*);
    };

    typedef hkArray<unsigned int, hkContainerHeapAllocator> KeyArray;
};

// src: PC_PDB_2019 0x1415e86f0
template <>
void hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::initialize(
    hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpCompressedMeshShape& targetShape, const hknpCompressedMeshShapeTree* mesh,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector)
{
    BaseUnaryQuery::initialize(mesh, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShape = &targetShape;
    m_targetShapeInfo = &targetShapeInfo;
    m_shapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_collector = collector;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_initialize_hknpCompressedMeshShape_2

// @f4 0x1415e8980
namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_initialize {
extern __declspec(align(16)) __m128 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer;

int hknpCompressedMeshShapeInternals_RayCastQueryBase_initialize(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;

    unsigned int v1006;
    unsigned int v1012;
    __int64 v1013;
    __int64 v1015;
    __int64 v1016;

    v1002 = (__int64)((__int64)(a4));
    v1004 = (unsigned int)((unsigned int)0);
    v1003 = (__int64)((__int64)(a5));
    __int64 v1005;
    v1005 = (__int64)(*(__int64*)((char*)(v1003) + 40));
    *(__int64*)((char*)((__int64)(a0)) + 72) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 80) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 88) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 96) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 104) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 112) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 64) = (__int64)(v1002);
    *(int*)((char*)((__int64)(a0)) + 120) = (int)((unsigned int)(v1004));
    *(__int64*)((char*)((__int64)(a0)) + 124) = (__int64)((__int64)(-1));
    v1006 = (unsigned int)((int)32);
    __m128 scale = (__m128)((__m128)(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer));
    *(__m128*)((char*)((__int64)(a0)) + 16) = _mm_sub_ps(*(__m128*)((char*)(v1002) + 32), *(__m128*)((char*)(v1002) + 16));
    *(__m128*)((char*)((__int64)(a0))) = *(__m128*)((char*)(v1002) + 16);
    *(__m128*)((char*)((__int64)(a0)) + 16) = _mm_mul_ps(scale, *(__m128*)((char*)((__int64)(a0)) + 16));
    v1012 = (unsigned int)(v1006 - (unsigned int)*(int*)((char*)(v1002) + 52));
    *(__int64*)((char*)((__int64)(a0)) + 152) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)(a0)) + 0xa0) = (__int64)((__int64)(a1));
    *(int*)((char*)((__int64)(a0)) + 144) = (int)(v1012);
    *(__int64*)((char*)((__int64)(a0)) + 168) = (__int64)((__int64)(a2));
    *(__int64*)((char*)((__int64)(a0)) + 176) = (__int64)((__int64)(a3));
    v1013 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    *(__int64*)((char*)((__int64)(a0)) + 192) = (__int64)(v1003);
    *(__int64*)((char*)((__int64)(a0)) + 184) = (__int64)(v1013);
    v1015 = (__int64)((__int64)(a6));
    *(__int64*)((char*)((__int64)(a0)) + 200) = (__int64)(v1015);
    v1016 = (__int64)((__int64)(a7));
    *(__int64*)((char*)((__int64)(a0)) + 208) = (__int64)(v1016);
    unsigned int v1017;
    v1017 = (unsigned int)(*(int*)((char*)((__int64)(a2)) + 80));
    *(int*)((char*)((__int64)(a0)) + 216) = (int)(v1017);
    return (int)((int)(v1017));
}
}   // namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_initialize

// @f4 0x1415e8cb0
namespace ns_hkcdStaticMeshTree_CustomGeometryConverter_isKeyConvertionAllowed {
// Always true (a trivial override).
bool hkcdStaticMeshTree_CustomGeometryConverter_isKeyConvertionAllowed()
{
    return true;
}
}   // namespace ns_hkcdStaticMeshTree_CustomGeometryConverter_isKeyConvertionAllowed

// @f4 0x1415e8cc0
namespace ns_hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad {
// One primitive of a compressed mesh: up to four vertex indices.  A triangle repeats its last index, a custom
// primitive repeats it twice, and the bytes DE AD DE AD mark an unused slot.
struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };

    Type getType() const
    {
        const int b = m_indices[1];
        const int c = m_indices[2];
        const int d = m_indices[3];
        if (d == c) {
            return c == b ? CUSTOM : TRIANGLE;
        }
        if (m_indices[0] == 0xDE && b == 0xAD && c == 0xDE && d == 0xAD) {
            return INVALID;
        }
        return QUAD;
    }

    uint8_t m_indices[4];
};

// The part of a compressed mesh that holds its primitives.
struct MeshSection {
    bool hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad(int32_t index) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Primitive* m_primitives;
};

// Whether the primitive at the index is a triangle or a quad: the two types that follow INVALID.
bool MeshSection::hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad(int32_t index) const
{
    return static_cast<uint32_t>(m_primitives[index].getType() - Primitive::TRIANGLE) <= 1;
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad

// @f4 0x1415e8d30
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_isShapeKeyEnabled {
class hkcdStaticMeshTreeBase {
public:
    bool getKeyFilter(const hkArray<hkUint32, hkContainerHeapAllocator>& filter, hkUint32 key) const;
};

struct hknpCompressedMeshShapeTree {
    unsigned char treeStoragePrefix[0x10];
    hkcdStaticMeshTreeBase m_meshTree;
};

class hknpShape : public hkReferencedObject {
public:
    unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
};

class hknpCompositeShape : public hknpShape {};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    unsigned char precedingTree[0x60 - sizeof(hknpCompositeShape)];
    const hknpCompressedMeshShapeTree* m_tree;
};

struct hknpShapeKeyMask : hkBaseObject {
    virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
    virtual int calcSize() const = 0;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask : hknpShapeKeyMask {
    bool isShapeKeyEnabled(hkUint32 key) const override;

    const hknpCompressedMeshShape* m_shape;
    hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
};
}

// src: PC_PDB_2019 0x1415e8d30
bool hknpCompressedMeshShapeInternals::KeyMask::isShapeKeyEnabled(hkUint32 key) const
{
    const hknpCompressedMeshShapeTree* tree = m_shape->m_tree;
    const unsigned char shift = static_cast<unsigned char>(32 - m_shape->getNumShapeKeyBits());
    const hkUint32 index = (key >> shift) & ((1u << m_shape->getNumShapeKeyBits()) - 1);
    return tree->m_meshTree.getKeyFilter(m_filter, index);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_isShapeKeyEnabled

// @f4 0x1415e8d70
namespace ns_hkSimdFloat32_isSignBitSet {
// src: PC_PDB_2019 0x1415e8d70
struct hkSimdFloat32
{
    __m128 m_real;
};

unsigned int hkSimdFloat32_isSignBitSet(hkSimdFloat32 const* this_ptr)
{
    return _mm_movemask_ps(this_ptr->m_real);
}
}   // namespace ns_hkSimdFloat32_isSignBitSet

// @f4 0x1415e8d80
namespace ns_hknpCompressedMeshShape_isTriangleInterior {
// src: PC_PDB_2019 0x1415e8d80

class BitSetOwner
{
public:
    char cPad0[0x80];
    unsigned int* pBits;         // 0x80
    char cPad1[8];
    unsigned int uiCount;        // 0x90

    int IsSet(int aiIndex) const;
};

int BitSetOwner::IsSet(int aiIndex) const
{
    if (this->uiCount != 0)
    {
        if (((this->pBits[aiIndex >> 5] >> (aiIndex & 0x1F)) & 1) != 0)
            return 1;
    }

    return 0;
}
}   // namespace ns_hknpCompressedMeshShape_isTriangleInterior

// @f4 0x1415e8dc0
namespace ns_hknpCompressedMeshShapeInternals_isTriangleInterior {
// src: PC_PDB_2019 0x1415e8dc0
struct BitWords { unsigned int m_words[8]; };
struct Shape {
    char m_gap0[0x80];
    BitWords* m_data;
    char m_gap1[8];
    unsigned int m_count;
};

unsigned int isTriangleInterior(Shape const* s, unsigned int k)
{
    if (s->m_count != 0)
    {
        unsigned int bit = k & 0x1f;
        __int64 idx = (__int64)(int)k >> 5;
        unsigned int w = s->m_data->m_words[idx];
        w >>= bit;
        if (w & 1) return 1;
    }
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_isTriangleInterior

// @f4 0x1415e8e00
namespace ns_hknpCompressedMeshShape_isTrianglePartOfQuad {
// src: PC_PDB_2019 0x1415e8e00

class BitSetOwner
{
public:
    char cPad0[0x68];
    unsigned int* pBits;         // 0x68
    char cPad1[8];
    unsigned int uiCount;        // 0x78

    int IsSet(unsigned int auiIndex) const;
};

int BitSetOwner::IsSet(unsigned int auiIndex) const
{
    if (this->uiCount != 0)
    {
        int iBit = auiIndex >> 1;

        if (((this->pBits[iBit >> 5] >> (iBit & 0x1F)) & 1) != 0)
            return 1;
    }

    return 0;
}
}   // namespace ns_hknpCompressedMeshShape_isTrianglePartOfQuad

// @f4 0x1415e8e30
namespace ns_hknpCompressedMeshShapeInternals_isTrianglePartOfQuad {
class hkBitField {
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 0x1f)) & 1; }
    struct { uint32_t* m_data; int m_size; int m_capacityAndFlags; } m_words;   // 00
    int m_numBits;                                                             // 10
};
class hknpCompressedMeshShape {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hkBitField m_quadIsFlat;   // 68
};
namespace hknpCompressedMeshShapeInternals {
    unsigned isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, unsigned key);
}

// src: PC_PDB_2019 0x1415e8e30
unsigned hknpCompressedMeshShapeInternals::isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, unsigned key) {
    if (shape->m_quadIsFlat.m_numBits != 0 && shape->m_quadIsFlat.get(key >> 1))
        return 1;
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_isTrianglePartOfQuad

// @f4 0x1415e8e60
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_isValid {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BuildGeometryProvider
{
public:
    int isValid(int index) const;

    unsigned char unknown000[0x20];
    uint32_t* bits;
};

int BuildGeometryProvider::isValid(int index) const
{
    return (bits[index >> 5] >> (index & 31)) & 1;
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_isValid

// @f4 0x1415e8e80
namespace ns_hkcdStaticMeshTreeBase_Edge_isValid {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool hkcdStaticMeshTreeBase_Edge_isValid(Object* apArg1)
{
    return ((apArg1->m0 & 0xc0000000) != 0xc0000000);
}
}   // namespace ns_hkcdStaticMeshTreeBase_Edge_isValid

// @f4 0x1415e8ea0
namespace ns_hkcdStaticMeshTree_Iterator_isValid {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x9c];
    unsigned char m9c; // +0x9c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkcdStaticMeshTree_Iterator_isValid(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m9c;
    return apArg2;
}
}   // namespace ns_hkcdStaticMeshTree_Iterator_isValid

// @f4 0x1415e8eb0
namespace ns_hkGeometryUtils_IVertices_isWeldingAllowed {
// A query that always answers "nothing went wrong".
// src: PC_PDB_2019 0x1415e8eb0
extern "C" bool hkGeometryUtils_IVertices_isWeldingAllowed()
{
    return true;
}
}   // namespace ns_hkGeometryUtils_IVertices_isWeldingAllowed

// @f4 0x1415e8ec0
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_keyToIndex {
// addr: 0x1415e8ec0
// src: Fallout 4 PC compressed mesh data layout

// The key mask object holds a pointer to its data at offset 8. The data byte at
// offset 0x12 is the number of bits used by the key part; the remaining high
// bits of the key select the mask part.
int hknpCompressedMeshShapeInternals_KeyMask_keyToIndex(const unsigned char* self, unsigned int key)
{
    const unsigned char* data = *reinterpret_cast<const unsigned char* const*>(self + 8);
    const unsigned char shift = static_cast<unsigned char>(32u - data[0x12]);
    return static_cast<int>((key >> shift) & ((1u << data[0x12]) - 1u));
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_keyToIndex

// @f4 0x1415e8ee0
namespace ns_hkcdStaticMeshTree_BaseUnaryQuery_leaveSubTree {
namespace hkcdStaticMeshTreeBase { struct Section; }
struct hknpCompressedMeshShapeTree;

namespace hknpCompressedMeshShapeInternals {
struct ShapeCastQueryBase
{
    void leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to) const;
};

// src: PC_PDB_2019 0x1415e8ee0
void ShapeCastQueryBase::leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to) const
{
}
}
}   // namespace ns_hkcdStaticMeshTree_BaseUnaryQuery_leaveSubTree

// @f4 0x1415e8ef0
namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_leaveSubTree {
namespace hkcdStaticMeshTreeBase { struct Section; }
struct hknpCompressedMeshShapeTree;
struct hkcdRay;

namespace hknpCompressedMeshShapeInternals {
struct RayCastQueryBase
{
    void leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to, const hkcdRay& ray) const;
};

// src: PC_PDB_2019 0x1415e8ef0
void RayCastQueryBase::leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to, const hkcdRay& ray) const
{
}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_leaveSubTree

// @f4 0x1415e8f00
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_leaveSubTree {
// Closing a binary-query section leaves the shared subtree state alone.
// src: PC_PDB_2019 0x1415e8f00
extern "C" void hknpCompressedMeshShapeInternals_ShapeCastQueryBase_leaveSubTree()
{
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_leaveSubTree

// @f4 0x1415e8f10
namespace ns_hkcdStaticMeshTree_BaseBinaryQuery_leaveSubTrees {
struct MeshTreeSection;
struct MeshTreeBinaryQuery
{
    void hkcdStaticMeshTree_BaseBinaryQuery_leaveSubTrees(const MeshTreeSection& sectionA, const void* meshA, const MeshTreeSection& sectionB, const void* meshB) const;
};

void MeshTreeBinaryQuery::hkcdStaticMeshTree_BaseBinaryQuery_leaveSubTrees(const MeshTreeSection&, const void*, const MeshTreeSection&, const void*) const
{
}
}   // namespace ns_hkcdStaticMeshTree_BaseBinaryQuery_leaveSubTrees

// @f4 0x1415e8f20
namespace ns_hkcdStaticMeshTreeBase_CodecParameters_load {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CodecParameters
{
    __m128 unknown000;
    __m128 unknown010;
};

void hkcdStaticMeshTreeBase_CodecParameters_load(CodecParameters* object, const float* const source)
{
    object->unknown000 = _mm_loadu_ps(source);
    __m128 lo = _mm_castpd_ps(_mm_load_sd((const double*)(source + 3)));
    __m128 hi = _mm_load_ss(source + 5);
    object->unknown010 = _mm_movelh_ps(lo, hi);
    _mm_store_si128((__m128i*)&object->unknown010, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(object->unknown010), 4), 4));
}
}   // namespace ns_hkcdStaticMeshTreeBase_CodecParameters_load
