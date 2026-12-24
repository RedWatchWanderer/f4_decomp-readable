// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141f3c010
namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkcdDynamicAabbTree_2 {
// src: PC_PDB_2019 0x141f3c010
// Passes the leaf to the raycast collector with the ray's current fraction (direction.w), then writes the
// (possibly shortened) fraction back into direction.w.
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

template void WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&, hkcdRay&, hkSimdFloat32&);
}   // namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkcdDynamicAabbTree_2

// @f4 0x141f3c070
namespace ns_WrappedAllPairsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaves {
typedef unsigned int hkUint32;

// Axis-aligned bounding box: min and max corners, each padded to a 16-byte lane.
struct hkAabb
{
    float m_min[4];
    float m_max[4];
};

namespace hkcdDynamicTree
{
    // Storage node of the dynamic tree: a bounding box followed by the packed payload
    // (child indices for internal nodes, the caller's key for leaves).
    class CodecRawUint
    {
    public:
        hkAabb m_aabb;          // 0x00
        hkUint32 m_index;       // 0x20
        hkUint32 m_flags;       // 0x24
        hkUint32 m_key;         // 0x28
    };

    struct DynamicStorage32
    {
    };

    struct DefaultTree48Storage
    {
    };

    template <class STORAGE>
    class Tree
    {
    public:
        // A node visited by a query, with the box and index it was reached with.
        struct NodeContext
        {
            hkAabb m_aabb;              // 0x00
            const CodecRawUint* m_node; // 0x20
            hkUint32 m_index;           // 0x28
        };
    };
}

namespace hkcdAabbTreeQueries
{
    // Receives every pair of leaves whose boxes the tree visits together.
    class AllPairsCollector
    {
    public:
        virtual ~AllPairsCollector() {}

        virtual void addPair(hkUint32 keyA, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a,
                             hkUint32 keyB, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b) = 0;
    };
}

// src: PC_PDB_2019 0x141f3c070
template <class TREE>
class WrappedAllPairsQuery
{
public:
    hkcdAabbTreeQueries::AllPairsCollector* m_collector; // 0x00

    void processLeaves(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b)
    {
        m_collector->addPair(a.m_node->m_key, a, b.m_node->m_key, b);
    }
};

template class WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage>;
}   // namespace ns_WrappedAllPairsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaves

// @f4 0x141f3c0a0
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hkcdDynamicAabbTree {
struct QwordArray_141f3b360;

struct QwordArray_141f3c0a0 {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_141f3b360*,uint32_t);

uint64_t* hkcdTreeQueriesStacks_Dynamic_push_hkcdDynamicAabbTree(QwordArray_141f3c0a0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_141f3b360*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hkcdDynamicAabbTree

// @f4 0x141f3c350
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_update {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

namespace hkcdDynamicTree {

struct AnisotropicMetric {
    static int selectBranch(hkVector4fParameter extent, hkVector4fParameter center,
                            const hkAabb& aabbA, const hkAabb& aabbB) {
        hkAabb boxA = aabbA; hkAabb boxB = aabbB;
        hkVector4f sumA; sumA.setAdd(boxA.m_max, boxA.m_min); sumA.sub(center);
        hkVector4f extA; extA.setSub(boxA.m_max, boxA.m_min); extA.add(extent);
        hkVector4f sumB; sumB.setAdd(boxB.m_max, boxB.m_min); sumB.sub(center);
        hkVector4f extB; extB.setSub(boxB.m_max, boxB.m_min); extB.add(extent);
        hkSimdFloat32 costA = extA.horizontalAdd<3>() * sumA.lengthSquared<3>();
        hkSimdFloat32 costB = extB.horizontalAdd<3>() * sumB.lengthSquared<3>();
        return costA.isGreater(costB) ? 1 : 0;
    }
};

template <typename T>
struct CodecRaw {
    hkAabb m_aabb;
    hkUint32 m_parent;
    hkUint32 m_children[2];
};

struct CodecRawUint : public CodecRaw<unsigned int> {};

template <int N, typename Metric, typename Codec>
struct DynamicStorage : public Metric {
    hkArray<Codec, hkContainerHeapAllocator> m_nodes;
    hkUint32 m_firstFree;

    hkResult reserveNodes(int numNodes);

    hkUint32 getHandle(const Codec* node) const {
        return static_cast<hkUint32>(node - m_nodes.begin());
    }

    Codec* getNode(hkUint32 handle) {
        return m_nodes.begin() + handle;
    }

    void freeNode(int handle) {
        *reinterpret_cast<hkUint32*>(&m_nodes[handle]) = m_firstFree;
        m_firstFree = static_cast<hkUint32>(handle);
    }

    hkUint32 allocNode() {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        hkUint32 handle = m_firstFree;
        m_firstFree = *reinterpret_cast<hkUint32*>(&m_nodes[static_cast<int>(handle)]);
        return handle;
    }
};

template <typename Codec>
struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, Codec> {};

struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint> {};

template <typename Storage>
struct Tree : public Storage {
    void update(hkUint32 leaf, const hkAabb& aabb);

    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;
};

} // namespace hkcdDynamicTree

// src: PC_PDB_2019 0x141f3c350
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::update(hkUint32 handle, const hkAabb& aabb)
{
    Tree* tree = this;
    hkcdDynamicTree::CodecRawUint* nodes = tree->m_nodes.begin();
    int rootHandle = static_cast<int>(tree->m_root);
    hkAabb oldAabb = nodes[handle].m_aabb;

    if (handle != static_cast<unsigned int>(rootHandle)) {
        hkcdDynamicTree::CodecRawUint* parent = nodes + nodes[handle].m_parent;
        hkUint32 siblingHandle = parent->m_children[1 - (parent->m_children[1] == handle)];
        hkcdDynamicTree::CodecRawUint* sibling = nodes + siblingHandle;
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            hkUint32 gpHandle = parent->m_parent;
            hkUint32 sibIdx = tree->getHandle(sibling);
            tree->m_nodes.begin()[gpHandle].m_children[tree->m_nodes.begin()[gpHandle].m_children[1] == nodes[handle].m_parent] = sibIdx;
            tree->freeNode(static_cast<int>(nodes[handle].m_parent));

            hkcdDynamicTree::CodecRawUint* p = tree->getNode(sibling->m_parent);
            do {
                hkUint32 parentHandle = p->m_parent;
                hkUint32 curHandle = tree->getHandle(p);
                hkcdDynamicTree::CodecRawUint* cur = tree->getNode(curHandle);
                hkAabb combined = tree->getNode(cur->m_children[0])->m_aabb;
                combined.includeAabb(tree->getNode(cur->m_children[1])->m_aabb);
                cur->m_aabb = combined;
                hkVector4fComparison maxOk = oldAabb.m_max.lessEqual(combined.m_max);
                hkVector4fComparison minOk = combined.m_min.lessEqual(oldAabb.m_min);
                hkVector4fComparison both;
                both.setAnd(minOk, maxOk);
                if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                    break;
                }
                p = parentHandle ? tree->getNode(parentHandle) : 0;
            } while (p);
        } else {
            tree->freeNode(rootHandle);
            tree->m_root = tree->getHandle(sibling);
            sibling->m_parent = 0;
        }
    } else {
        tree->m_root = 0;
    }

    tree->m_nodes.begin()[handle].m_aabb = aabb;
    hkAabb leafAabb = tree->m_nodes.begin()[handle].m_aabb;

    hkUint32 curRoot = tree->m_root;
    if (curRoot) {
        hkUint32 newParentHandle = tree->allocNode();
        hkcdDynamicTree::CodecRawUint* newParent = tree->getNode(newParentHandle);

        hkcdDynamicTree::CodecRawUint* node = tree->getNode(curRoot);
        hkUint32 child0 = node->m_children[0];
        if (child0) {
            hkVector4f center;
            center.setAdd(leafAabb.m_max, leafAabb.m_min);
            hkVector4f extent;
            extent.setSub(leafAabb.m_max, leafAabb.m_min);
            do {
                hkcdDynamicTree::CodecRawUint* children[2];
                children[0] = tree->getNode(child0);
                children[1] = tree->getNode(node->m_children[1]);
                node->m_aabb.includeAabb(leafAabb);
                node = children[hkcdDynamicTree::AnisotropicMetric::selectBranch(extent, center, children[0]->m_aabb, children[1]->m_aabb)];
                child0 = node->m_children[0];
            } while (child0);
        }

        hkUint32 npHandle = tree->getHandle(newParent);
        if (node->m_parent) {
            hkUint32 pHandle = node->m_parent;
            hkUint32 nodeHandle = tree->getHandle(node);
            tree->m_nodes.begin()[pHandle].m_children[tree->m_nodes.begin()[pHandle].m_children[1] == nodeHandle] = npHandle;
        } else {
            tree->m_root = npHandle;
        }
        newParent->m_parent = node->m_parent;
        newParent->m_children[0] = tree->getHandle(node);
        newParent->m_children[1] = handle;
        node->m_parent = npHandle;
        tree->m_nodes.begin()[handle].m_parent = npHandle;
        hkAabb newAabb = node->m_aabb;
        newAabb.includeAabb(leafAabb);
        newParent->m_aabb = newAabb;
    } else {
        tree->m_root = handle;
        tree->m_nodes.begin()[handle].m_parent = 0;
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_update
