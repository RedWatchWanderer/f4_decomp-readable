// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141803a50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkGeometryProcessing_SurfaceSampler_addElement {
// src: rebuilt from the listing and PDB layouts (hkGeometryProcessing.cpp is not in the SDK)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometryProcessing;
struct hkGeometryProcessing
{
    struct SurfaceSampler;
    struct SurfaceSampler
    {
        struct Element;
        struct Element
        {
            float m_value;   // 0x0
            int m_index;   // 0x4
        };
        void addElement(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, int index);   // the target
        hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator> m_elements;   // 0x0
        float m_domain;   // 0x10
    };
};

void hkGeometryProcessing::SurfaceSampler::addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index)
{
    Element& e = m_elements.expandOne();
    e.m_index = index;
    e.m_value = m_domain;
    hkVector4f ab = b; hkVector4f ac = c;
    ac.sub(a); ab.sub(a);
    hkVector4f n; n.setCross(ab, ac);    m_domain += n.length<3>().getReal();
}
}   // namespace ns_hkGeometryProcessing_SurfaceSampler_addElement
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141803c10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessing_SurfaceSampler_getSample {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkGeometryProcessing {
struct Prng {
    unsigned m_x, m_y, m_z, m_w, m_c;

    __forceinline float nextFloat() {
        m_y ^= m_y << 5;
        m_y ^= m_y >> 7;
        m_y ^= m_y << 22;
        int sum = static_cast<int>(m_z + m_w + m_c);
        m_z = m_w;
        m_c = sum < 0;
        m_w = sum & 0x7fffffff;
        m_x += 0x542023ab;
        return static_cast<float>(m_x + m_y + m_w) * 2.3283064365386963e-10f;
    }
};

struct SurfaceSampler {
    struct Element {
        float m_value;
        int m_index;
    };
    hkArray<Element> m_elements;
    float m_domain;
    int getSample(Prng& prng, hkVector4f& baryCenter) const;
};

// The search receives the sampler as its first argument and the scaled value as its second.
// @f4-second-body 0x141803b90
int hkGeometryProcessing_SurfaceSampler_searchElement(const SurfaceSampler* sampler, float value) {
    int lo = 0;
    int hi = sampler->m_elements.getSize() - 1;
    int found = -1;
    if (hi >= 0) {
        do {
            int mid = (lo + hi) >> 1;
            if (lo < hi && sampler->m_elements[mid].m_value > value)
                hi = mid;
            else if (lo < hi && sampler->m_elements[mid].m_value < value)
                lo = mid + 1;
            else
                found = mid;
        } while (found < 0);
        while (value < sampler->m_elements[found].m_value && found)
            --found;
    }
    return found;
}

// src: PC_PDB_2019 0x141803c10
int SurfaceSampler::getSample(Prng& prng, hkVector4f& baryCenter) const {
    const Element& element = m_elements[hkGeometryProcessing_SurfaceSampler_searchElement(this, prng.nextFloat() * m_domain)];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(prng.nextFloat()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 s = hkSimdFloat32::fromFloat(prng.nextFloat());
    hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    baryCenter.set(one - r, (one - s) * r, r * s, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    return element.m_index;
}
}
}   // namespace ns_hkGeometryProcessing_SurfaceSampler_getSample
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141804100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkGeometryProcessing_squaredDistanceFromPointToTriangle {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

class hkGeometryProcessing {
public:
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f &p,
        const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
        hkVector4f &normalOut, hkVector4f *baryOut);
};

// src: PC_PDB_2019 0x141804100
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToTriangle(
    const hkVector4f &p, const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
    hkVector4f &normalOut, hkVector4f *baryOut) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 distance;
    hkVector4f point;
    point.setXYZ_W(p, one);
    hkVector4f edge01, edge02, plane;
    edge01.setSub(p1, p0);
    edge02.setSub(p2, p0);
    hkVector4f face;
    face.setCross(edge01, edge02);
    plane.setMul(face, face.lengthInverse<3>());
    hkVector4f facePoint = p0;
    facePoint.mul(plane);
    plane.setW(-facePoint.horizontalAdd<3>());
    distance = plane.dot<4>(point);
    hkVector4f projected, orientedNormal;
    projected.setSubMul(point, plane, distance);
    orientedNormal.setFlipSign(plane, distance);
    hkVector4f areaTolerance;
    areaTolerance.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(p0, projected);
    offset1.setSub(p1, projected);
    offset2.setSub(p2, projected);
    hkVector4f cross0, cross1, cross2, areas;
    hkVector4UtilImpl<float>::cross_3vs1(offset0, offset1, offset2, plane, cross0, cross1, cross2);
    hkVector4UtilImpl<float>::dot3_3vs3(cross2, offset1, cross0, offset2, cross1, offset0, areas);
    if (baryOut) {
        baryOut->setMul(areas, areas.horizontalAdd<3>().reciprocal());
    }
    const hkVector4f &epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    if (areas.greater(areaTolerance).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        normalOut = orientedNormal;
        return distance * distance;
    }
    hkVector4f edge12, edge20;
    edge01.setSub(p1, p0);
    edge12.setSub(p2, p1);
    edge20.setSub(p0, p2);
    hkVector4f from0, from1, from2;
    from0.setSub(point, p0);
    from1.setSub(point, p1);
    from2.setSub(point, p2);
    hkVector4f projections, lengths, fractions;
    hkVector4UtilImpl<float>::dot3_3vs3(from0, edge01, from1, edge12, from2, edge20, projections);
    hkVector4UtilImpl<float>::dot3_3vs3(edge01, edge01, edge12, edge12, edge20, edge20, lengths);
    lengths.setMax(lengths, epsilon);
    hkVector4f invLengths;
    invLengths.setReciprocal(lengths);
    fractions.setMul(invLengths, projections);
    fractions.setClampedZeroOne(fractions);
    hkVector4f squared;
    hkVector4f residual[3] = {from0, from1, from2};
    residual[0].subMul(edge01, fractions.getComponent<0>());
    residual[1].subMul(edge12, fractions.getComponent<1>());
    residual[2].subMul(edge20, fractions.getComponent<2>());

    hkVector4UtilImpl<float>::dot3_3vs3(residual[0], residual[0], residual[1], residual[1], residual[2], residual[2], squared);
    hkSimdFloat32 closest = squared.horizontalMin<3>();
    int edge = squared.findComponent<3>(closest);
    hkVector4f direction = residual[edge];
    if (baryOut) {
        hkVector4f complement, zero;
        complement.setSub(one, fractions);
        zero.setZero();
        hkMatrix3f weights;
        weights.setRows(complement, fractions, zero);
        hkVector4f edge1Weights, edge2Weights;
        edge1Weights.setPermutation<hkVectorPermutation::ZXYZ>(weights.getColumn<1>());
        edge2Weights.setPermutation<hkVectorPermutation::YZXZ>(weights.getColumn<2>());
        const hkVector4f result[3] = {weights.getColumn<0>(), edge1Weights, edge2Weights};
        *baryOut = result[edge];
    }
    normalOut = direction;
    return closest;
}
}   // namespace ns_hkGeometryProcessing_squaredDistanceFromPointToTriangle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141804590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessing_nearestDistanceBetweenLines {
// rebuilt from the listing and PDB layouts (hkGeometryProcessing::nearestDistanceBetweenLines)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: PC_PDB_2019 0x141804590
hkSimdFloat32 hkGeometryProcessing_nearestDistanceBetweenLines(hkVector4f const & a0, hkVector4f const & a1, hkVector4f const & b0, hkVector4f const & b1, hkSimdFloat32 & u, hkSimdFloat32 & v)
{
	hkVector4f d2; d2.setSub(b1, b0);
	hkVector4f d1; d1.setSub(a1, a0);
	hkVector4f r = b0; r.sub(a0);
	const hkSimdFloat32 b = d2.dot<3>(d1);
	const hkSimdFloat32 d = r.dot<3>(d1);
	const hkSimdFloat32 e = r.dot<3>(d2);
	const hkSimdFloat32 a = d1.dot<3>(d1);
	const hkSimdFloat32 c = d2.dot<3>(d2);
	hkSimdFloat32 det = c * a + (-(b * b));
	hkSimdFloat32 absDet; absDet.setAbs(det);
	hkSimdFloat32 res;
	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
	if (absDet.isGreater(eps))
	{
		hkSimdFloat32 num = d * (-b) + e * a;
		hkSimdFloat32 vv; vv.setDiv(-num, det);
		vv.setClampedZeroOne(vv);
		v = vv;
		hkVector4f pB; pB.setAddMul(b0, d2, vv);
		hkVector4f t; t.setSub(a0, pB);
		hkSimdFloat32 q; q.setDiv(t.dot<3>(d1), d1.dot<3>(d1));
		hkSimdFloat32 uu; uu.setZero(); uu.setMax(uu, uu); uu = -q;
		uu.setClampedZeroOne(uu);
		u = uu;
		hkVector4f pA; pA.setAddMul(a0, d1, uu);
		hkVector4f dd; dd.setSub(pA, pB);
		res = dd.lengthSquared<3>().sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	}
	else
	{
		u.setZero();
		v.setZero();
		res = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	}
	return res;
}
}   // namespace ns_hkGeometryProcessing_nearestDistanceBetweenLines
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180b920
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkGeometryProcessing_4 {
// src: PC_PDB_2019 0x14180b920 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const hkcdDynamicTree::CodecRawUlong* m_node;
            unsigned __int64 m_index;
        };
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy
    {
        const hkcdDynamicTree::CodecRawUlong* m_leaf;
        template<class NodeContext> inline void processLeaf(const hkVector4f& point, const NodeContext& leaf, hkSimdFloat32& distanceSquared)
        {
            hkVector4f center;
            leaf.m_aabb.getCenter(center);
            hkVector4f d;
            d.setSub(point, center);
            const hkSimdFloat32 distance = d.lengthSquared<3>();
            if (distance < distanceSquared)
            {
                distanceSquared = distance;
                m_leaf = leaf.m_node;
            }
        }
    };
}

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct ClosestFromPointWrapper : public BaseWrapper<T0>
    {
        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        hkSimdFloat32 distanceSquared(const hkAabb& box) const
        {
            hkVector4f closest;
            closest.setMax(box.m_min, m_point);
            closest.setMin(box.m_max, closest);
            hkVector4f d;
            d.setSub(m_point, closest);
            return d.lengthSquared<3>();
        }
        template<class NodeContext> inline void processLeaf(const NodeContext& leaf)
        {
            this->m_query.processLeaf(m_point, leaf, m_distanceSquared);
        }
    };

    template<class Tree, class Stack, class Query> static void unary(Tree const & tree, Stack & stackInstance, Query & query)
    {
        typedef typename Tree::NodeContext NodeContext;
        if (tree.m_root)
        {
            const int base = stackInstance.m_stack.getSize();
            NodeContext current;
            current.m_index = tree.m_root;
            current.m_node = tree.m_nodes.begin() + current.m_index;
            current.m_aabb = current.m_node->m_aabb;
            if (query.distanceSquared(current.m_aabb) <= query.m_distanceSquared)
            {
                for (;;)
                {
                    if ((unsigned int)current.m_node->m_children[0] != 0)
                    {
                        NodeContext children[2];
                        children[0].m_index = current.m_node->m_children[0];
                        children[1].m_index = current.m_node->m_children[1];
                        children[0].m_node = tree.m_nodes.begin() + children[0].m_index;
                        children[1].m_node = tree.m_nodes.begin() + children[1].m_index;
                        children[0].m_aabb = children[0].m_node->m_aabb;
                        children[1].m_aabb = children[1].m_node->m_aabb;
                        const hkSimdFloat32 d0 = query.distanceSquared(children[0].m_aabb);
                        int h0 = (d0 <= query.m_distanceSquared) ? 1 : 0;
                        const hkSimdFloat32 d1 = query.distanceSquared(children[1].m_aabb);
                        int hit = 0;
                        if (d1 <= query.m_distanceSquared) hit = 2;
                        hit |= h0;
                        if (hit == 3)
                        {
                            query.m_selectResult = d1 < d0 ? 1 : 0;
                        }
                        switch (hit)
                        {
                        case 0:
                            if (stackInstance.m_stack.getSize() <= base)
                            {
                                return;
                            }
                            {
                                const unsigned __int64& top = stackInstance.m_stack.back();
                                stackInstance.m_stack.popBack();
                                current.m_index = top;
                                current.m_node = tree.m_nodes.begin() + current.m_index;
                                current.m_aabb = current.m_node->m_aabb;
                            }
                            continue;
                        case 1:
                            current = children[0];
                            continue;
                        case 2:
                            current = children[1];
                            continue;
                        case 3:
                            {
                                const hkLong first = query.m_selectResult;
                                stackInstance.m_stack.expandOne() = children[1 - (int)first].m_index;
                                current = children[first];
                            }
                            continue;
                        }
                    }
                    else
                    {
                        query.processLeaf(current);
                    }
                    if (stackInstance.m_stack.getSize() <= base)
                    {
                        break;
                    }
                    const unsigned __int64& top = stackInstance.m_stack.back();
                    stackInstance.m_stack.popBack();
                    current.m_index = top;
                    current.m_node = tree.m_nodes.begin() + current.m_index;
                    current.m_aabb = current.m_node->m_aabb;
                }
            }
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace ns_hkcdTreeQueries_unary_hkGeometryProcessing_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180dfd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTriangleUtil_calcUnitPlaneEquation {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdTriangleUtil
{
// src: PC_PDB_2019 0x14180dfd0
void calcUnitPlaneEquation(hkVector4f const& vA, hkVector4f const& vB, hkVector4f const& vC, hkVector4f& planeOut)
{
    hkVector4f ba;
    ba.setSub(vB, vA);
    hkVector4f ca;
    ca.setSub(vC, vA);
    hkVector4f cross;
    cross.setCross(ba, ca);
    hkSimdFloat32 lenSq = cross.lengthSquared<3>();
    hkVector4f normal;
    normal.setMul(lenSq.sqrtInverse(), cross);
    hkSimdFloat32 negD = -normal.dot<3>(vA);
    planeOut.setXYZ_W(normal, negD);
}
}
}   // namespace ns_hkcdTriangleUtil_calcUnitPlaneEquation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180fac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_u_int64 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex) {
    PtrTree* t = this;
    hkAabb aabb;
    aabb = getNode(t, leafIndex)->m_aabb;
    Node* leaf = getNode(t, leafIndex);
    if (leafIndex != m_root) {
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_u_int64
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180fc60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_u_int64_hkAabb {
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex, hkAabb const & aabb);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex, const hkAabb& aabb) {
    PtrTree* t = this;
    if (leafIndex != m_root) {
        Node* leaf = getNode(t, leafIndex);
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_u_int64_hkAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418105a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_processLeaf {
// src: PC_PDB_2019 0x1418105a0
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

struct hkGeometry : hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
	struct Triangle
	{
		hkUint8 m_pad0[0x40];
		hkUlong m_index;
		int m_set;
		int m_material;
		int m_flags;
		int m_lidx;
	};
	struct Edge
	{
		Triangle* m_triangle;
		hkUint32 m_index;
	};
}

namespace hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad0[0x10];
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};
	struct Triangle
	{
		hkUint8 m_pad0[0x10];
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};
}

struct hkGeometryProcessing
{
	static hkSimdFloat32 __cdecl squaredDistanceFromPointToTriangle(const hkVector4f& point, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& normalOut, hkVector4f* coordsOut);
};

namespace hkGeometryProcessingInternals
{
	struct TJunctionsQuery
	{
		bool m_found;
		hkSimdFloat32 m_distanceSq;
		hkGeometry& m_geometry;
		hkgpIndexedMeshDefinitions::Edge m_edge;
		int m_verticesIndex[3];
		hkVector4f m_verticesPosition[3];

		bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
	};

	struct NearestFeaturePolicy
	{
		const hkcdDynamicTree::CodecRawUlong* m_leaf;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
		{
			hkVector4f center;
			context.m_aabb.getCenter(center);
			const hkSimdFloat32 dSq = point.distanceToSquared3(center);
			if (dSq < maxDistanceSquaredInOut)
			{
				maxDistanceSquaredInOut = dSq;
				m_leaf = context.m_node;
			}
			return 1;
		}
	};
}

struct NearestFeaturePolicy
{
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase::Triangle* m_nearestTriangle;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		hkVector4f v0 = tri->m_vertices[0]->m_position;
		hkVector4f v1 = tri->m_vertices[1]->m_position;
		hkVector4f v2 = tri->m_vertices[2]->m_position;
		hkVector4f normal;
		hkVector4f coords;
		const hkSimdFloat32 distSq = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v0, v1, v2, normal, &coords);
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_normal = normal;
			m_coordinates = coords;
			m_nearestTriangle = tri;
		}
		return 1;
	}
};

namespace hkgpMesh
{
	class IConvexOverlap
	{
	public:
		class IConvexShape
		{
		public:
			virtual ~IConvexShape() {}
			virtual int getMaxIndex() const { return 0; }
			virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const = 0;
			virtual hkAabb getBoundingBox() const = 0;
		};
		virtual ~IConvexOverlap() {}
		virtual hkFloat32 distance(const IConvexShape* a, const IConvexShape* b, bool allowPenetration) const = 0;
		virtual bool checkOverlap(const IConvexShape* a, const IConvexShape* b, hkFloat32 minDist) const = 0;
	};

	struct TriangleShape : IConvexOverlap::IConvexShape
	{
		__forceinline TriangleShape(hkgpMeshBase::Triangle* tri) : m_triangle(tri) {}
		virtual ~TriangleShape() {}
		virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const { (void)dir; (void)vertexOut; }
		virtual hkAabb getBoundingBox() const { hkAabb a; return a; }
		hkgpMeshBase::Triangle* m_triangle;
	};
}

struct CollideShapeTriangle
{
	hkSimdFloat32 m_minDist;
	const hkgpMesh::IConvexOverlap* m_ioverlap;
	hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
	bool m_overlapping;
	bool m_allowPenetration;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		const hkVector4f& plane = tri->m_plane;
		hkVector4f negPlane; negPlane.setNeg<4>(plane);
		const hkFloat32 thresh = hkMath::max2(1e-5f, 0.0f - m_minDist.getReal());
		hkVector4f sup;
		m_shape->getSupportingVertex(plane, sup);
		if (plane.dot4xyz1(sup).getReal() < thresh)
		{
			return 1;
		}
		m_shape->getSupportingVertex(negPlane, sup);
		if (plane.dot4xyz1(sup).getReal() > (0.0f - thresh))
		{
			return 1;
		}
		hkgpMesh::TriangleShape triShape(tri);
		const hkFloat32 dist = m_ioverlap->distance(m_shape, &triShape, m_allowPenetration);
		if (hkSimdFloat32::fromFloat(dist) > m_minDist)
		{
			return 1;
		}
		m_overlapping = true;
		if (m_triangles != 0)
		{
			m_triangles->pushBack(tri);
			return 1;
		}
		return 0;
	}
};


struct ProjRes
{
	hkVector4f proj;
	hkSimdFloat32 d2;
};

static __forceinline ProjRes projectPointOnEdge(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b)
{
	ProjRes r;
	hkVector4f ab; ab.setSub(a, b);
	r.proj.setSub(a, p);
	hkSimdFloat32 t; t.setClampedZeroOne(ab.dot<3>(r.proj) / ab.lengthSquared<3>());
	r.proj.subMul(ab, t);
	r.d2 = r.proj.lengthSquared<3>();
	r.proj.add(p);
	r.proj.setW(t);
	return r;
}

bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
	if (!m_found)
	{
		const int vIdx = (int)context.m_node->getData();
		if (vIdx != m_verticesIndex[0] && vIdx != m_verticesIndex[1] && vIdx != m_verticesIndex[2])
		{
			const hkVector4f p = m_geometry.m_vertices[vIdx];
			const ProjRes r = projectPointOnEdge(p, m_verticesPosition[0], m_verticesPosition[1]);
			if (r.d2 <= m_distanceSq
				&& r.proj.distanceToSquared3(m_verticesPosition[0]) > m_distanceSq
				&& r.proj.distanceToSquared3(m_verticesPosition[1]) > m_distanceSq)
			{
				hkGeometry::Triangle& newTri = m_geometry.m_triangles.expandOne();
				hkGeometry::Triangle& oldTri = m_geometry.m_triangles[(int)m_edge.m_triangle->m_index];
				newTri = oldTri;
				newTri.m_a = m_verticesIndex[1];
				newTri.m_b = m_verticesIndex[2];
				newTri.m_c = vIdx;
				oldTri.m_a = m_verticesIndex[2];
				oldTri.m_b = m_verticesIndex[0];
				oldTri.m_c = vIdx;
				m_found = true;
			}
		}
	}
	return !m_found;
}
}   // namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_processLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
