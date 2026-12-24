// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415d4f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_ctor {
// src: PC_PDB_2019 0x1415d4f10
// hkcdStaticMeshTree<...>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> constructor:
// keeps the source geometry, starts with the identity triangle remap and marks every vertex as used.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-in for hkBitField (hkArray<hkUint32> words + bit count).
class hkBitFieldStandIn
{
public:
    __forceinline hkBitFieldStandIn() : m_numBits(0) {}

    __forceinline int getNumWords() const { return (m_numBits + 31) >> 5; }

    __forceinline void setSizeAndFill(int numBits, int value)
    {
        m_numBits = numBits;
        const int numWords = getNumWords();
        m_words.setSize(numWords);
        const hkUint32 fill = value ? 0xffffffff : 0;
        hkUint32* words = m_words.begin();
        for (int i = numWords - 1; i >= 0; i--)
        {
            *words++ = fill;
        }
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

// Private stand-in: the source geometry interface (triangle count in slot 1, vertex count in slot 2).
class hknpCompressedMeshShapeGeometryStandIn
{
public:
    virtual ~hknpCompressedMeshShapeGeometryStandIn();
    virtual int getNumTriangles() const = 0;
    virtual int getNumVertices() const = 0;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        hknpCompressedMeshShapeGeometryStandIn* m_geometry;
    };
}

struct hknpCompressedMeshShapeTreeDataRun;

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree
{
    struct GeometryProvider
    {
        virtual ~GeometryProvider() {}
        virtual int getNumTriangles() const = 0;
    };

    template <typename GEOMETRY>
    struct BuildGeometryProvider : public GeometryProvider
    {
        BuildGeometryProvider(const GEOMETRY& geometry);
        virtual ~BuildGeometryProvider();
        virtual int getNumTriangles() const;

        const GEOMETRY* m_geometry;
        hkArray<int> m_triangleRemap;
        hkBitFieldStandIn m_usedVertices;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> CmsMeshTree;

template <>
template <>
CmsMeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider>::BuildGeometryProvider(
    const hknpCompressedMeshShapeInternals::GeometryProvider& geometry)
    : m_geometry(&geometry)
{
    const int numTriangles = geometry.m_geometry->getNumTriangles();
    m_triangleRemap.setSize(numTriangles);
    for (int i = 0; i < m_triangleRemap.getSize(); i++)
    {
        m_triangleRemap[i] = i;
    }
    m_usedVertices.setSizeAndFill(geometry.m_geometry->getNumVertices(), 1);
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dd840
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_attachBranch {
// src: Havok hkcdDynamicTree (names, layouts and inlined helpers from the game's PDB records)

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

// Node with a 64-bit index codec: bounding box, parent index and two child indices.
template<> struct CodecRaw<unsigned __int64>
{
    void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
    void setAabb(const hkAabb& aabb) { m_aabb.m_min = aabb.m_min; m_aabb.m_max = aabb.m_max; }
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;                     // 0x00
    unsigned __int64 m_parent;         // 0x20
    unsigned __int64 m_children[2];    // 0x28
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);

    // Free nodes form a list threaded through the first word of each node.
    __forceinline unsigned __int64 allocateNode()
    {
        if (!m_firstFree) reserveNodes(1);
        unsigned __int64 newNode = m_firstFree;
        m_firstFree = *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)newNode]);
        return newNode;
    }

    __forceinline void releaseNode(unsigned __int64 i)
    {
        *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)i]) = m_firstFree;
        m_firstFree = i;
    }

    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;   // 0x00
    unsigned __int64 m_firstFree;                               // 0x10
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<> struct Tree<DynamicStoragePtr> : public DynamicStoragePtr
{
    void attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf);

    CodecRawUlong* getNode(unsigned __int64 i) { return m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return m_nodes.begin() + i; }

    int internalIndex(unsigned __int64 parent, unsigned __int64 child) const { return getNode(parent)->getChild(1) == child; }

    __forceinline unsigned __int64 nextRightNode(unsigned __int64 root, unsigned __int64 node) const
    {
        unsigned __int64 parent = getNode(node)->getParent();
        unsigned __int64 rightNode = node;
        while (parent != root && internalIndex(parent, rightNode))
        {
            rightNode = parent;
            parent = getNode(parent)->getParent();
        }
        unsigned __int64 next = parent ? getNode(parent)->getChild(1) : rightNode;
        if (parent == root && next == rightNode) return 0;
        return next;
    }

    __forceinline unsigned __int64 nextLeftNode(unsigned __int64 root, unsigned __int64 node) const
    {
        if (node)
        {
            if (getNode(node)->isInternal()) return getNode(node)->getChild(0);
            return nextRightNode(root, node);
        }
        return 0;
    }

    __forceinline void collectNodes(unsigned __int64 parent, hkArray<unsigned __int64, hkContainerHeapAllocator>& nodes) const
    {
        if (parent)
        {
            nodes.pushBack(parent);
            if (getNode(parent)->isInternal())
            {
                for (unsigned __int64 i = getNode(parent)->getChild(0); i; i = nextLeftNode(parent, i)) nodes.pushBack(i);
            }
        }
    }

    unsigned int m_numLeaves;   // 0x18
    unsigned int m_path;        // 0x1c
    unsigned __int64 m_root;    // 0x20
};

template <typename NODE>
static __forceinline void cloneNode(const NODE* src, NODE* dst)
{
    hkAabb aabb;
    src->getAabb(aabb);
    const unsigned __int64 parent = src->getParent();
    const unsigned __int64 child0 = src->getChild(0);
    const unsigned __int64 child1 = src->getChild(1);
    dst->setAabb(aabb);
    dst->setParent(parent);
    dst->setChild(0, child0);
    dst->setChild(1, child1);
}

// Replaces the leaf with a copy of every node of the branch, remapping parent and child indices into this tree.
void Tree<DynamicStoragePtr>::attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf)
{
    hkArray<unsigned __int64, hkContainerHeapAllocator> nodes;
    branch.collectNodes(branch.m_root, nodes);
    hkArray<unsigned __int64, hkContainerHeapAllocator> newNodes;
    newNodes.setSize(nodes.getSize());
    hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator> indexMap;
    indexMap.reserve(nodes.getSize() + 1);
    indexMap.insert(0, getNode(leaf)->getParent());
    releaseNode(leaf);
    m_numLeaves += branch.m_numLeaves - 1;
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        newNodes[i] = allocateNode();
        cloneNode(branch.getNode(nodes[i]), getNode(newNodes[i]));
        indexMap.insert(nodes[i], newNodes[i]);
    }
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        CodecRawUlong* nodePtr = getNode(newNodes[i]);
        nodePtr->setParent(indexMap.getValue(indexMap.findKey((int)nodePtr->getParent())));
        if (nodePtr->isInternal())
        {
            nodePtr->setChild(0, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(0))));
            nodePtr->setChild(1, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(1))));
        }
    }
}

}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_attachBranch
