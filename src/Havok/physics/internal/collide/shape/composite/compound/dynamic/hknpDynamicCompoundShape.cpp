// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141522210
namespace ns_hknpDynamicCompoundShape_optimize {
namespace hkcdDynamicTree {
struct DynamicStorage16;
template <class T>
struct Tree {
    void optimizeIncremental(int, int);
};
}

struct TreeHolder {
    char m_space[0x10];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> tree;
};

struct TreeOwner {
    char m_space[0xc0];
    TreeHolder* m_treeHolder;
};

void hknpDynamicCompoundShape_optimize(void* p) {
    TreeHolder* holder = ((TreeOwner*)p)->m_treeHolder;
    int count = 1;
    holder->tree.optimizeIncremental(count, count + 1);
}
}   // namespace ns_hknpDynamicCompoundShape_optimize

// @f4 0x141522230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicCompoundShape_rebuild {
// hknpDynamicCompoundShape::rebuild: rebuild the instance tree with SAH, compact it, then record each leaf's node
// index in the instance it refers to.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes.begin()[i]; }

        hkArray<Node> m_nodes;
        Index m_firstFree;
        int m_numLeaves;
        hkUint64 m_path;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        hkResult rebuildBranchSAH(Index branch, hkBool updateParents, int maxLeavesPerBranch, int sahLeaves);
        void compactIndices();

        Index m_root;
    };
};

// Private stand-in: only the instance array (+0x60, 0x80-byte instances) is touched here.
struct hknpDynamicCompoundShapeInstanceStandIn
{
    hkUint8 m_pad0[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_pad40[0x40];
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> hkcdDynamicTree16;

// Private stand-in for the referenced object holding the instance bounding volume tree.
struct hknpDynamicCompoundShapeTreeStandIn : public hkReferencedObject
{
    hkcdDynamicTree16 m_tree;
};

class hknpDynamicCompoundShape
{
public:
    void rebuild();

    hkUint8 m_pad0[0x60];
    hknpDynamicCompoundShapeInstanceStandIn* m_instances;
    hkUint8 m_pad68[0x58];
    hknpDynamicCompoundShapeTreeStandIn* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals
{
    // Private stand-in: stores each leaf's node index (tagged 0x3f000000) in the instance the leaf refers to.
    struct UpdateNodeToLeafMapping
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            const hkInt16 instanceId = (hkInt16)tree.getChild(leaf, 1);
            m_shape->m_instances[instanceId].m_leafIndex = leaf | 0x3f000000;
        }

        hknpDynamicCompoundShape* m_shape;
    };
};

// src: PC_PDB_2019 0x141522230
void hknpDynamicCompoundShape::rebuild()
{
    hkcdDynamicTree16& tree = m_boundingVolumeData->m_tree;
    const hkResult result = tree.rebuildBranchSAH(tree.m_root, true, 32, 16);
    if (result == HK_SUCCESS)
    {
        tree.compactIndices();
    }
    hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping mapping;
    mapping.m_shape = this;
    m_boundingVolumeData->m_tree.collectLeavesWithCollector(m_boundingVolumeData->m_tree.m_root, mapping);
}
}   // namespace ns_hknpDynamicCompoundShape_rebuild
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141522760
namespace ns_hknpDynamicCompoundShape_getInstanceAabb {
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3c;
    uint16_t unk3e;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct Value {
    __m128 head;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Table {
    uint64_t unk00;
    uint64_t unk08;
    Value* values;
};

struct Source {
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
    Record* records;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    Table* table;
};

void hknpDynamicCompoundShape_getInstanceAabb(Source* source, int16_t index, Value* out)
{
    uint16_t tableIndex = source->records[index].unk3c;
    const Value& value = source->table->values[tableIndex];

    __m128i tail = _mm_load_si128(reinterpret_cast<const __m128i*>(&value.unk10));
    _mm_store_ps(reinterpret_cast<float*>(&out->unk10),
                 _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(tail, 4), 4)));
    out->head = value.head;
}
}   // namespace ns_hknpDynamicCompoundShape_getInstanceAabb

// @f4 0x141527590
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpDynamicCompoundShape {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141527590
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpDynamicCompoundShape

// @f4 0x141527670
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpDynamicCompoundShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141527670
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpDynamicCompoundShape_2

// @f4 0x141527a60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpDynamicCompoundShape {
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpDynamicCompoundShape(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpDynamicCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141527c60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpDynamicCompoundShape_2 {
// src: PC_PDB_2019 0x141527c60
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>>,
// hknpDynamicCompoundShapeTree>::Member::call (processChildren forced inline).
// Havok 2014.1 unit (hknpDynamicCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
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

struct hknpDynamicCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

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

class hkcdDynamicTree
{
public:
    class Codec32;
    struct DynamicStorage16
    {
    public:
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint16 m_index;
        };
    };
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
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
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
            hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(exit0);
            const bool hit1 = entry1.isLessEqual(exit1);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpDynamicCompoundShapeTree>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* children)
{
    return q.processChildren<hknpDynamicCompoundShapeTree>(children);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpDynamicCompoundShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14152a240
namespace ns_hkcdDynamicTree_Tree_insert_hkAabb_u_short {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; ay.m_max.setZero(); // Q14: dead early store, kept for the bytes (sets the operand order of the second centre sum)
			y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};


	// Modelled body of the real same-unit DynamicStorage::reserveNodes (0x1415419a0): it gives c2 the callee summary
	// (result written through its pointer, never kept). It is not the compared function.
	template <int N, typename METRIC, typename CODEC>
	hkResult DynamicStorage<N, METRIC, CODEC>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			const int firstNode = hkMath::max2(m_nodes.getSize(), 1);
			if (m_nodes.reserve(m_nodes.getSize() + numNodes + 1) != HK_SUCCESS)
			{
				return HK_FAILURE;
			}
			const int oldSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
			hkString::memSet(m_nodes.begin() + oldSize, 0, (m_nodes.getSize() - oldSize) * int(sizeof(Node)));
			const int lastNode = m_nodes.getSize() - 1;
			for (int i = firstNode; i <= lastNode; ++i)
			{
				*reinterpret_cast<Index*>(&m_nodes[i]) = (i < lastNode) ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = Index(firstNode);
		}
		return HK_SUCCESS;
	}

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	public:
		template <typename T> Index insert(const hkAabb& aabb, T data);
	protected:
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint)
		{
			hkAabb leafAabb; leafAabb.m_min.setZero(); // Q14: dead early store, kept for the bytes (sets the operand order of the leaf centre sum)
			this->getNode(leafIndex).getAabb(leafAabb);
			internalInsert(leafIndex, insertionPoint, leafAabb);
		}
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = &this->getNode(this->allocateNode());
				Node* sibling = &this->getNode(insertionPoint);
				if (sibling->isInternal())
				{
					AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
					do
					{
						Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					} while (sibling->isInternal());
				}
				const Index newParentIndex = this->getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, this->getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				this->getNode(leafIndex).setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				this->getNode(leafIndex).setParent(0);
			}
		}

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14152a240
	template <>
	template <>
	Tree<DynamicStorage16>::Index Tree<DynamicStorage16>::insert<hkUint16>(const hkAabb& aabb, hkUint16 data)
	{
		const Index leaf = this->allocateNode();
		Node& node = this->getNode(leaf);
		node.setChild(0, 0);
		node.setChild(1, data);
		node.setAabb(aabb);
		internalInsert(leaf, m_root);
		m_numLeaves++;
		return leaf;
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_insert_hkAabb_u_short

// @f4 0x14152a630
namespace ns_hkcdDynamicTree_AnisotropicMetric_metricSelect_hkcdDynamicTree_Codec32 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdRealf, SSE)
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
    __forceinline void setXYZ_0(const hkVector4& xyz) { m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(xyz.m_quad), 4), 4)); }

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
struct hkAabb
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree, Havok/Physics/Internal/Collide/Shape/Composite/Compound/Dynamic/hknpDynamicCompoundShape.cpp)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::Codec32: the w lanes of the box hold node links)
    struct Codec32
    {
        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_min = m_aabb.m_min;
            aabb.m_max.setXYZ_0(m_aabb.m_max);
        }

        hkAabb m_aabb;    // 00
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

// src: PC_PDB_2019 0x14152a630
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    hkAabb xAabb; x->getAabb(xAabb);
    hkAabb yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd3()) > (cy.lengthSquared3() * ey.horizontalAdd3()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::Codec32>(const MetricData& metricData, const hkcdDynamicTree::Codec32* __restrict x, const hkcdDynamicTree::Codec32* __restrict y) const;
}   // namespace ns_hkcdDynamicTree_AnisotropicMetric_metricSelect_hkcdDynamicTree_Codec32

// @f4 0x14152a760
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpDynamicCompoundShape {
// twin propagate: copied from matched 0x141527a60 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpDynamicCompoundShape(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpDynamicCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14152a960
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpDynamicCompoundShape {
// src: PC_PDB_2019 0x14152a960
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>>
// ::processChildren<hknpDynamicCompoundShapeTree> (out of line).
// Havok 2014.1 unit (hknpDynamicCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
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

struct hknpDynamicCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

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

class hkcdDynamicTree
{
public:
    class Codec32;
    struct DynamicStorage16
    {
    public:
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint16 m_index;
        };
    };
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hknpDynamicCompoundShapeTree, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpDynamicCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14153d010
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpDynamicCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpDynamicCompoundShape: calls virtual function 6 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpDynamicCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpDynamicCompoundShape()
{
    inner->Unk06();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpDynamicCompoundShape

// @f4 0x14153d020
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getIndex {
struct Unk14153D020 {
    int unk00;
};

unsigned short hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getIndex(Unk14153D020* table, __int64 key)
{
    __int64 d = (int)key - table->unk00;
    return (unsigned short)(d >> 5);
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getIndex

// @f4 0x14153d030
namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstance_hknpDynamicCompoundShape {
// src: reasoned; a 128-byte entry
struct Entry {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table {
    char unk00[0x60];
    Entry* entries;  // 60
};

struct Handle {
    Table* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table. Name unknown.
Entry* hknpCompoundShapeInternals_Accessor_0_getInstance_hknpDynamicCompoundShape(const Handle* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstance_hknpDynamicCompoundShape

// @f4 0x14153d040
namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstanceMask_hknpDynamicCompoundShape {
int hknpCompoundShapeInternals_Accessor_0_getInstanceMask_hknpDynamicCompoundShape() { return 0; }
}   // namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstanceMask_hknpDynamicCompoundShape

// @f4 0x14153d050
namespace ns_hknpCompoundShapeInternalsKeyMask_getInstanceMask {
// src: reasoned layout: a pointer array at +0x10
struct List {
    void* unk00;    // 00
    void* unk08;    // 08
    void** items;   // 10
};

// src: reasoned; item i. Name unknown.
void* hknpCompoundShapeInternalsKeyMask_getInstanceMask(const List* list, int i)
{
    return list->items[i];
}
}   // namespace ns_hknpCompoundShapeInternalsKeyMask_getInstanceMask

// @f4 0x14153d060
namespace ns_hknpShapeInstance_getLeafIndex {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt3CByC0FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[15]) & 0xc0ffffff;
}
}   // namespace ns_hknpShapeInstance_getLeafIndex

// @f4 0x14153d070
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short {
// One 0x20-byte slot of the table below (its contents are not known here).
struct TableSlot
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// A table whose slots start at the pointer at +0x0, indexed by a 16-bit slot number.
struct SlotTable
{
	TableSlot* m_slots;  // 00

	TableSlot* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short(unsigned short a_index);
	const TableSlot* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short_bool(unsigned short a_index) const;
};

// Address of slot a_index.
TableSlot* SlotTable::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short(unsigned short a_index)
{
	return &m_slots[a_index];
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short

// @f4 0x14153d080
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short_bool {
// One 0x20-byte slot of the table below (its contents are not known here).
struct TableSlot
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// A table whose slots start at the pointer at +0x0, indexed by a 16-bit slot number.
struct SlotTable
{
	TableSlot* m_slots;  // 00

	TableSlot* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short(unsigned short a_index);
	const TableSlot* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short_bool(unsigned short a_index) const;
};


// Address of slot a_index (read-only).
const TableSlot* SlotTable::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short_bool(unsigned short a_index) const
{
	return &m_slots[a_index];
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNode_u_short_bool

// @f4 0x14153d090
namespace ns_hkcdDynamicTree_DynamicStorage_getNodeCapacity {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdDynamicTree_DynamicStorage_getNodeCapacity(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_getNodeCapacity

// @f4 0x14153d0a0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNodeCapacity {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNodeCapacity(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getNodeCapacity

// @f4 0x14153d0b0
namespace ns_hkcdDynamicTree_DynamicStorage_getNodesBuffer_hknpDynamicCompoundShape {
__int64 hkcdDynamicTree_DynamicStorage_getNodesBuffer_hknpDynamicCompoundShape(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_getNodesBuffer_hknpDynamicCompoundShape

// @f4 0x14153d0c0
namespace ns_hkcdDynamicTree_DynamicStorage_getNodesBuffer_hknpDynamicCompoundShape_2 {
__int64 hkcdDynamicTree_DynamicStorage_getNodesBuffer_hknpDynamicCompoundShape_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_getNodesBuffer_hknpDynamicCompoundShape_2

// @f4 0x14153d0d0
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpDynamicCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpDynamicCompoundShape: calls virtual function 5 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpDynamicCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpDynamicCompoundShape()
{
    inner->Unk05();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpDynamicCompoundShape

// @f4 0x14153d0e0
namespace ns_hkcdDynamicTree_Codec32_getParent {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int hkcdDynamicTree_Codec32_getParent(UnkObject* self) {
    return self->unk0C;
}
}   // namespace ns_hkcdDynamicTree_Codec32_getParent

// @f4 0x14153d0f0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getRoot {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getRoot(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_getRoot

// @f4 0x14153d100
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_getSize

// @f4 0x14153d110
namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkcdDynamicTree_Codec32_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_getSize

// @f4 0x14153d120
namespace ns_hkArrayBase_getSize_hknpDynamicCompoundShape {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hknpDynamicCompoundShape(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hknpDynamicCompoundShape

// @f4 0x14153d130
namespace ns_hkArrayBase_getSize_hknpDynamicCompoundShape_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hknpDynamicCompoundShape_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hknpDynamicCompoundShape_2

// @f4 0x14153d140
namespace ns_hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape {
// hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part part;  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner* inner;  // C0

    Part* hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape();
};

Part* Object::hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape()
{
    return &inner->part;
}
}   // namespace ns_hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape

// @f4 0x14153d150
namespace ns_hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape_2 {
// hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape_2: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part part;  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner* inner;  // C0

    Part* hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape_2();
};

Part* Object::hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape_2()
{
    return &inner->part;
}
}   // namespace ns_hknpDynamicCompoundShapeInternals_getTree_hknpDynamicCompoundShape_2

// @f4 0x14153d160
namespace ns_hkIntVector_getU32 {
// src: REASONED reads a 32-bit element at a signed index.
uint32_t ReadSignedIndexDword(const uint32_t* values, int32_t index) {
    return values[index];
}
}   // namespace ns_hkIntVector_getU32

// @f4 0x14153d170
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpDynamicCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpDynamicCompoundShape: calls virtual function 4 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpDynamicCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpDynamicCompoundShape()
{
    inner->Unk04();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpDynamicCompoundShape

// @f4 0x14153d180
namespace ns_hkcdDynamicTree_Codec32_include {
struct hkVector4f {
    __m128 m_quad;

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setXYZ_0(const hkVector4f& v) {
        m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4));
    }

    void setXYZ(const hkVector4f& v) {
        __m128 hi = _mm_unpackhi_ps(v.m_quad, m_quad);
        m_quad = _mm_shuffle_ps(v.m_quad, hi, _MM_SHUFFLE(3, 0, 1, 0));
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree {

struct Codec32 {
    hkAabb m_aabb;

    void setAabb(const hkAabb& aabb) {
        m_aabb.m_min.setXYZ(aabb.m_min);
        m_aabb.m_max.setXYZ(aabb.m_max);
    }

    void include(const hkAabb& x);
};

// src: PC_PDB_2019 0x14153d180
void Codec32::include(const hkAabb& x) {
    hkAabb aabb;
    aabb.m_min.setMin(x.m_min, m_aabb.m_min);
    hkVector4f maxClean;
    maxClean.setXYZ_0(m_aabb.m_max);
    aabb.m_max.setMax(x.m_max, maxClean);
    setAabb(aabb);
}

} // namespace hkcdDynamicTree
}   // namespace ns_hkcdDynamicTree_Codec32_include

// @f4 0x14153d1c0
namespace ns_hkcdDynamicTree_Tree_SAHTask_init_u_short_int {
struct Record
{
    unsigned __int64 field00, field08;
    unsigned short first;
    unsigned short field12;
    unsigned int second;
};

// src: reasoned - assigns the record's 16-bit and 32-bit values.
void SetRecordValuePair(Record* record, unsigned short first, unsigned int second)
{
    record->first = first;
    record->second = second;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_init_u_short_int

// @f4 0x14153d1d0
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_init_hknpDynamicCompoundShape {
uint32_t hknpCompoundShapeInternals_ScaleAndTransformCollector_init_hknpDynamicCompoundShape(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg3));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg4));
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value3);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg5 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    return value7;
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_init_hknpDynamicCompoundShape

// @f4 0x14153d200
namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape {
void hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  uint64_t argument5,int64_t argument6,uint64_t argument7,uint64_t argument8)

{

  uint64_t value1;

  value1 = *(uint64_t *)(argument6 + 0x28);

  *argument1 = argument5;

  argument1[0xb] = argument7;

  argument1[1] = value1;

  argument1[8] = argument2;

  argument1[9] = argument3;

  argument1[10] = argument4;

  argument1[0xc] = argument6;

  argument1[0xd] = *(uint64_t *)(argument2 + 8);

  argument1[2] = argument8;

  return;

}
}   // namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape

// @f4 0x14153d240
namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape_2 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpDynamicCompoundShape_2

// @f4 0x14153d280
namespace ns_hknpCompoundShapeInternals_Accessor_0_initialize_hknpDynamicCompoundShape_hknpShapeKeyMask {
struct Object
{
    void hknpCompoundShapeInternals_Accessor_0_initialize_hknpDynamicCompoundShape_hknpShapeKeyMask(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object::hknpCompoundShapeInternals_Accessor_0_initialize_hknpDynamicCompoundShape_hknpShapeKeyMask(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_0_initialize_hknpDynamicCompoundShape_hknpShapeKeyMask

// @f4 0x14153d310
namespace ns_hknpCompoundShapeInternals_RayCast_0_initialize_hknpDynamicCompoundShape {
void hknpCompoundShapeInternals_RayCast_0_initialize_hknpDynamicCompoundShape(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)

{

  uint64_t value1;

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace ns_hknpCompoundShapeInternals_RayCast_0_initialize_hknpDynamicCompoundShape

// @f4 0x14153d350
namespace ns_hknpCompoundShapeInternals_ShapeCast_0_initialize_hknpDynamicCompoundShape {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void hknpCompoundShapeInternals_ShapeCast_0_initialize_hknpDynamicCompoundShape(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace ns_hknpCompoundShapeInternals_ShapeCast_0_initialize_hknpDynamicCompoundShape

// @f4 0x14153d3b0
namespace ns_hkcdDynamicTree_Tree_initializeRootContext {
struct __declspec(align(16)) Entry
{
    __m128 first;       // 0x00
    __m128 second;      // 0x10
};

struct Cursor
{
    __m128 first;               // 0x00
    __m128 second;              // 0x10
    Entry* entry;     // 0x20
    uint16_t index;             // 0x28
};

struct Array
{
    Entry* entries;   // 0x00
    char pad[0x18];
    uint16_t current;           // 0x20

    void hkcdDynamicTree_Tree_initializeRootContext(Cursor* out) const;
};

void Array::hkcdDynamicTree_Tree_initializeRootContext(Cursor* out) const
{
    out->index = current;
    Entry* entry = out->entry = &entries[current];
    out->second = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(entry->second), 4), 4));
    out->first = entry->first;
}
}   // namespace ns_hkcdDynamicTree_Tree_initializeRootContext

// @f4 0x14153d3f0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalIndex {
struct Entry
{
    char pad[0x1e];
    uint16_t value;     // 0x1e
};

struct Table
{
    Entry* entries;   // 0x00

    int hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalIndex(uint16_t index, uint16_t expected);
};

int Table::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalIndex(uint16_t index, uint16_t expected)
{
    return entries[index].value == expected;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalIndex

// @f4 0x14153d700
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalInsert_u_short_u_short_hkAabb {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d700
	template <>
	void Tree<DynamicStorage16>::internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &this->getNode(this->allocateNode());
			Node* sibling = &this->getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
					sibling->include(leafAabb);
					sibling = children[this->metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const Index newParentIndex = this->getIndex(newParent);
			if (sibling->getParent())
			{
				replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->getParent());
			newParent->setChild(0, this->getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			this->getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			this->getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalInsert_u_short_u_short_hkAabb

// @f4 0x14153d9d0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalRemove_u_short {
// Layouts: PC_PDB_2019 class records for hkcdDynamicTree (Tree, DynamicStorage, Codec32); hkAabb from the shared header
namespace hkcdDynamicTree
{
	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline Index getParent() const { return (Index)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(Index i) { m_aabb.m_min.setInt24W(i); }
		__forceinline Index getChild(int i) const { return (reinterpret_cast<const Index*>(&m_aabb.m_max))[6 + i]; }
		__forceinline void setChild(int i, Index c) { (reinterpret_cast<Index*>(&m_aabb.m_max))[6 + i] = c; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }
		__forceinline void setNext(Index i) { *reinterpret_cast<Index*>(this) = i; }
		__forceinline void getAabb(hkAabb& aabbOut) const { aabbOut.m_max.setXYZ_0(m_aabb.m_max); aabbOut.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		__forceinline Node& getNode(Index i) { return m_nodes[i]; }
		__forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline void releaseNode(Index i) { getNode(i).setNext(m_firstFree); m_firstFree = i; }

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		hkUint16 m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		Index internalRemove(Index leafIndex);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d9d0
	template <>
	hkUint16 Tree<DynamicStorage16>::internalRemove(hkUint16 leafIndex)
	{
		hkAabb aabb; getNode(leafIndex).getAabb(aabb);
		if (leafIndex != m_root)
		{
			Node& leaf = getNode(leafIndex);
			Node& parent = getNode(leaf.getParent());
			Node& sibling = getNode(parent.getChild(1 - (parent.getChild(1) == leafIndex)));
			if (parent.getParent())
			{
				sibling.setParent(parent.getParent());
				Index grand = parent.getParent();
				getNode(grand).setChild(getNode(grand).getChild(1) == leaf.getParent(), getIndex(sibling));
				releaseNode(leaf.getParent());
				Node* node = &getNode(sibling.getParent());
				do
				{
					Index next = node->getParent();
					Index idx = getIndex(*node);
					hkAabb a, b, merged;
					getNode(getNode(idx).getChild(0)).getAabb(a);
					getNode(getNode(idx).getChild(1)).getAabb(b);
					merged.setUnion(a, b);
					hkVector4Comparison minComp = merged.m_min.lessEqual(aabb.m_min);
					getNode(idx).setAabb(merged);
					hkVector4Comparison maxComp = aabb.m_max.lessEqual(merged.m_max);
					hkVector4Comparison both; both.setAnd(minComp, maxComp);
					if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
					{
						return idx;
					}
					node = next ? &getNode(next) : 0;
				} while (node);
			}
			else
			{
				releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling.setParent(0);
			}
		}
		else
		{
			m_root = 0;
		}
		return m_root;
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_internalRemove_u_short

// @f4 0x141541500
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_rebuildSAH {
// Stand-in for the object whose 16-bit field at +0x20 is consulted here.
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_rebuildBranchSAH(TargetObject* self, int* out, uint32_t field, bool flag,
                   uint32_t arg4, uint32_t arg5);
void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_compactIndices(TargetObject* self);

// hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_rebuildSAH
int* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_rebuildSAH(TargetObject* self, int* result, uint32_t flags,
                   uint32_t arg4, uint32_t arg5)
{
    int out;
    hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_rebuildBranchSAH(self, &out, self->unk20, (uint8_t)flags & 1, arg4, arg5);
    if (out != 0) {
        *result = 1;
    } else {
        if ((uint8_t)flags & 2)
            hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_compactIndices(self);
        *result = 0;
    }
    return result;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_rebuildSAH

// @f4 0x141541590
namespace ns_hkcdDynamicTree_DynamicStorage_releaseAll_hknpDynamicCompoundShape {
// A dynamic array of 32-byte records: block pointer at +0x0, size at +0x8, a capacity word
// at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block),
// and a short tail field at +0x10.
struct Container {
    void* elements;         // +0x00
    unsigned int size;      // +0x08
    int capacity;           // +0x0C
    unsigned short field10; // +0x10
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager hkContainerHeapAllocator_s_alloc;

// Empties the array: releases the record block when the capacity word says one was
// allocated, then resets the array to the empty state.
void hkcdDynamicTree_DynamicStorage_releaseAll_hknpDynamicCompoundShape(Container* a1) {
    a1->size = 0;
    if (a1->capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vfptr->Free(&hkContainerHeapAllocator_s_alloc, a1->elements, (a1->capacity & 0x3FFFFFFF) * 32);
    }
    a1->elements = 0;
    a1->capacity = (int)0x80000000;
    a1->field10 = 0;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_releaseAll_hknpDynamicCompoundShape

// @f4 0x141541610
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_remove {
// Source: disassembly of 0x141541610 (and of its same-unit callee 0x14153d9d0) + pdb_class hkcdDynamicTree Tree/DynamicStorage/Codec32 layouts; hkPlanarPrelude.h

// Layouts: PC_PDB_2019 class records for hkcdDynamicTree (Tree, DynamicStorage, Codec32); hkAabb from the shared header
namespace hkcdDynamicTree
{
	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline Index getParent() const { return (Index)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(Index i) { m_aabb.m_min.setInt24W(i); }
		__forceinline Index getChild(int i) const { return (reinterpret_cast<const Index*>(&m_aabb.m_max))[6 + i]; }
		__forceinline void setChild(int i, Index c) { (reinterpret_cast<Index*>(&m_aabb.m_max))[6 + i] = c; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }
		__forceinline void setNext(Index i) { *reinterpret_cast<Index*>(this) = i; }
		__forceinline void getAabb(hkAabb& aabbOut) const { aabbOut.m_max.setXYZ_0(m_aabb.m_max); aabbOut.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		__forceinline Node& getNode(Index i) { return m_nodes[i]; }
		__forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline void releaseNode(Index i) { getNode(i).setNext(m_firstFree); m_firstFree = i; }

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		hkUint16 m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		Index internalRemove(Index leafIndex);

	public:
		void remove(Index leafIndex);

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// @f4-second-body 0x14153d9d0
	template <typename STORAGE>
	__forceinline typename Tree<STORAGE>::Index Tree<STORAGE>::internalRemove(Index leafIndex)
	{
		hkAabb aabb; getNode(leafIndex).getAabb(aabb);
		if (leafIndex != m_root)
		{
			Node& leaf = getNode(leafIndex);
			Node& parent = getNode(leaf.getParent());
			Node& sibling = getNode(parent.getChild(1 - (parent.getChild(1) == leafIndex)));
			if (parent.getParent())
			{
				sibling.setParent(parent.getParent());
				Index grand = parent.getParent();
				getNode(grand).setChild(getNode(grand).getChild(1) == leaf.getParent(), getIndex(sibling));
				releaseNode(leaf.getParent());
				Node* node = &getNode(sibling.getParent());
				do
				{
					Index next = node->getParent();
					Index idx = getIndex(*node);
					Node& current = getNode(idx);
					hkAabb a, b, merged;
					getNode(current.getChild(0)).getAabb(a);
					getNode(current.getChild(1)).getAabb(b);
					merged.setUnion(a, b);
					current.setAabb(merged);
					hkVector4Comparison maxComp = aabb.m_max.lessEqual(merged.m_max);
					hkVector4Comparison minComp = merged.m_min.lessEqual(aabb.m_min);
					hkVector4Comparison both; both.setAnd(minComp, maxComp);
					if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
					{
						return idx;
					}
					node = next ? &getNode(next) : 0;
				} while (node);
			}
			else
			{
				releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling.setParent(0);
			}
		}
		else
		{
			m_root = 0;
		}
		return m_root;
	}

	// src: PC_PDB_2019 0x141541610
	template <>
	void Tree<DynamicStorage16>::remove(hkUint16 leafIndex)
	{
		internalRemove(leafIndex);
		releaseNode(leafIndex);
		m_numLeaves--;
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_remove

// @f4 0x141541870
namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserve

// @f4 0x1415418d0
namespace ns_hkArray_reserve_hknpDynamicCompoundShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_hknpDynamicCompoundShape(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserve_hknpDynamicCompoundShape

// @f4 0x141541930
namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserveExactly {
extern "C" void hkArrayUtil_reserve(void* self, const float* value, void* param_r8, uint32_t param_r9d, uint32_t param_stack);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserveExactly_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserveExactly(hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserveExactly_Struct* self, void* out, int32_t count)
{
    int32_t value = (int32_t)(self->unk0c & 0x3FFFFFFF);
    if (value < count) {
        hkArrayUtil_reserve(out, &hkContainerHeapAllocator_s_alloc, self, (uint32_t)count, 0x20);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_reserveExactly

// @f4 0x141541980
namespace ns_hkcdDynamicTree_DynamicStorage_reserveLeaves_hknpDynamicCompoundShape {
void hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves_hknpDynamicCompoundShape(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape(object, result, count * 2);
    return result;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_reserveLeaves_hknpDynamicCompoundShape

// @f4 0x1415419a0
namespace ns_hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape {
void hkString_memSet(void* destination, int value, int byteCount); // src: reasoned hkMemUtil::memSet

namespace hkcdDynamicTree
{
    struct AnisotropicMetric;

    struct __declspec(align(16)) Codec32
    {
        typedef hkUint16 Index;
        union {
            Index m_nextFreeNode;
            float m_min[4];
        };
        float m_max[4];
    };

    template <class Codec>
    class NodeArray : public hkArray<Codec, hkContainerHeapAllocator>
    {
    public:
        __forceinline void expandAndClear(int count)
        {
            const int oldSize = this->m_size;
            const int requestedSize = this->m_size + count;
            const int capacity = this->getCapacity();
            if (capacity < requestedSize) {
                const int doubledCapacity = capacity * 2;
                const int newCapacity = requestedSize < doubledCapacity ? doubledCapacity : requestedSize;
                hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, this, newCapacity, sizeof(Codec));
            }
            this->m_size += count;
            hkString_memSet(this->m_data + oldSize, 0, (this->m_size - oldSize) * sizeof(Codec));
        }
    };

    template <int Mode, class Metric, class Codec>
    class DynamicStorage
    {
    public:
        hkResult reserveNodes(int additionalNodes);

    private:
        NodeArray<Codec> m_nodes;
        typename Codec::Index m_firstFreeNode;
    };

    // src: PC_PDB_2019
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, Codec32>::reserveNodes(int additionalNodes)
    {
        if (additionalNodes) {
            const int firstNewNode = hkMath::max2(1, m_nodes.getSize());
            if (m_nodes.reserve(additionalNodes + 1 + m_nodes.getSize()) != HK_SUCCESS) {
                return HK_FAILURE;
            }

            m_nodes.expandAndClear(m_nodes.getCapacity() - m_nodes.getSize());

            const int lastNewNode = m_nodes.getSize() - 1;
            for (int node = firstNewNode; node <= lastNewNode; ++node) {
                m_nodes[node].m_nextFreeNode = node < lastNewNode ? static_cast<Codec32::Index>(node + 1) : m_firstFreeNode;
            }
            m_firstFreeNode = static_cast<Codec32::Index>(firstNewNode);
        }
        return HK_SUCCESS;
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape

// @f4 0x141541b10
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_reset_hknpDynamicCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_reset_hknpDynamicCompoundShape: calls virtual function 2 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_reset_hknpDynamicCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_reset_hknpDynamicCompoundShape()
{
    inner->Unk02();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_reset_hknpDynamicCompoundShape

// @f4 0x141541b20
namespace ns_hkcdDynamicTree_Codec32_setAabb {
struct hkVector4f
{
    __m128 v;

    void setXYZ(const hkVector4f& value)
    {
        __m128 hi = _mm_unpackhi_ps(value.v, v);
        v = _mm_shuffle_ps(value.v, hi, 0xc4);
    }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct Codec32
{
    hkAabb m_aabb;
    void setAabb(const hkAabb& aabb);
};

void Codec32::setAabb(const hkAabb& aabb)
{
    m_aabb.m_min.setXYZ(aabb.m_min);
    m_aabb.m_max.setXYZ(aabb.m_max);
}
}   // namespace ns_hkcdDynamicTree_Codec32_setAabb

// @f4 0x141541b50
namespace ns_hkcdDynamicTree_Codec32_setChild {
// src: reasoned - writes an indexed 16-bit slot after fourteen leading slots.
void SetIndexedWord(unsigned short* values, int index, unsigned short value)
{
    values[static_cast<__int64>(index) + 14] = value;
}
}   // namespace ns_hkcdDynamicTree_Codec32_setChild

// @f4 0x141541b60
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_setContextFromSlot {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Node
{
    __m128 unknown000;
    __m128 unknown010;
};

struct NodeContext
{
    __m128 unknown000;
    __m128 unknown010;
    const Node* node;
    uint16_t slot;
};

struct Tree
{
    const Node* nodes;
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_setContextFromSlot(const Tree* tree, const uint16_t& slot, NodeContext& context, bool)
{
    context.slot = slot;
    context.node = &tree->nodes[slot];
    context.unknown010 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(context.node->unknown010), 4), 4));
    context.unknown000 = context.node->unknown000;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_setContextFromSlot

// @f4 0x141541ba0
namespace ns_hknpShapeInstance_setLeafIndex {
struct Object;

struct Object
{
	char pad00[0x3c];
	unsigned int u3c;
};

void hknpShapeInstance_setLeafIndex(Object* apThis, unsigned int auiArg1)
{
	apThis->u3c = (unsigned int)auiArg1 | 0x3f000000;
}
}   // namespace ns_hknpShapeInstance_setLeafIndex

// @f4 0x141541bb0
namespace ns_hkcdDynamicTree_Codec32_setParent {
// src: reasoned layout: a packed 32-bit value at +0xc
struct Packed {
    void* unk00;          // 00
    unsigned int unk08;   // 08
    unsigned int packed;  // 0c
};

// src: reasoned; stores the 16-bit value with 0x3f000000 in the upper bits. Name unknown.
void hkcdDynamicTree_Codec32_setParent(Packed* object, unsigned short value)
{
    object->packed = value | 0x3f000000;
}
}   // namespace ns_hkcdDynamicTree_Codec32_setParent

// @f4 0x141541bc0
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_setSize_int_u_short {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141541bc0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int n, unsigned short const& fill);
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_setSize_int_u_short

// @f4 0x141541d60
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_swap {
struct Data
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
};

void hkArray_unsigned_short_hkContainerHeapAllocator_swap(Data* firstObject, Data* secondObject)
{
    uint64_t savedQwordFromSecond = secondObject->unknown000;
    uint64_t savedQwordFromFirst = firstObject->unknown000;
    firstObject->unknown000 = savedQwordFromSecond;
    secondObject->unknown000 = savedQwordFromFirst;

    uint32_t savedDword8FromSecond = secondObject->unknown008;
    uint32_t savedDword8FromFirst = firstObject->unknown008;
    firstObject->unknown008 = savedDword8FromSecond;
    secondObject->unknown008 = savedDword8FromFirst;

    uint32_t savedDwordCFromSecond = secondObject->unknown00c;
    uint32_t savedDwordCFromFirst = firstObject->unknown00c;
    firstObject->unknown00c = savedDwordCFromSecond;
    secondObject->unknown00c = savedDwordCFromFirst;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_swap

// @f4 0x141541d90
namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_swap

// @f4 0x141541dc0
namespace ns_hkcdDynamicTree_DynamicStorage_tryAllocateNode_hknpDynamicCompoundShape {
uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape(uint64_t, uint64_t, uint64_t);

uint16_t hkcdDynamicTree_DynamicStorage_tryAllocateNode_hknpDynamicCompoundShape(int64_t *argument1,int *argument2)

{

  uint16_t value1;

  int value2;

  int *value3;

  uint8_t auStackX_8 [8];

  if ((short)argument1[2] == 0) {

    value3 = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes_hknpDynamicCompoundShape((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value2 = *value3;

    *argument2 = value2;

    if (value2 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value1 = *(uint16_t *)(argument1 + 2);

  *(uint16_t *)(argument1 + 2) = *(uint16_t *)((uint64_t)value1 * 0x20 + *argument1);

  return value1;

}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_tryAllocateNode_hknpDynamicCompoundShape
