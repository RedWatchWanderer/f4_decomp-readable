// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14179c6f0
namespace ns_hknpHybridBroadPhaseInternals_fullRebuild {
class hknpBody;
struct hknpBodyId {
    unsigned serialAndIndex;
};
struct HybridNode {
    unsigned short bounds[8];
    int leaf;
    unsigned links[3];
};
struct PackedBodyBounds {
    unsigned short min[4], max[4];
};
struct HybridLeaf {
    int count;
    unsigned header[3];
    PackedBodyBounds bounds[31];
};
struct HybridTree {
    HybridNode *nodes;
    char nodeStorage[24];
    unsigned root;
    int leafCount;
    char state[8];
    hkArray<HybridLeaf, hkContainerHeapAllocator> leaves;
    char leafStorage[16];
    int objectsPerLeaf;
};

template <class T> class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
    T *stackBuffer;
    int requested;

  public:
    explicit hkLocalArray(int size) : requested(size) {
        this->m_data = size ? hkAllocateStack<T>(size) : 0;
        this->m_capacityAndFlags = size | this->DONT_DEALLOCATE_FLAG;
        stackBuffer = this->m_data;
    }
    ~hkLocalArray() {
        if (stackBuffer == this->begin())
            this->clear();
        hkDeallocateStack(stackBuffer, requested);
    }
};
extern void hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves(unsigned, void *, void *);
extern void hknpHybridBroadPhaseUtils_build(void *, hknpBody *, hknpBodyId *, int);

class hknpHybridBroadPhaseInternals {
    char base[16];
    HybridTree *layers[256];

  public:
    void fullRebuild(hknpBody *bodies, unsigned char layerIndex);
};

// src: PC_PDB_2019 0x14179c6f0
void hknpHybridBroadPhaseInternals::fullRebuild(hknpBody *bodies, unsigned char layerIndex) {
    HybridTree *tree = layers[layerIndex];
    hkLocalArray<unsigned> leafIndices(tree->leafCount);
    hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves(tree->root, tree, &leafIndices);
    hkLocalArray<hknpBodyId> ids(tree->objectsPerLeaf * leafIndices.getSize());
    for (int i = 0; i < leafIndices.getSize(); ++i) {
        unsigned leaf = tree->nodes[static_cast<int>(leafIndices[i])].leaf;
        int j = 0;
        if (tree->leaves[static_cast<int>(leaf)].count <= 0) continue;
        do {
            const PackedBodyBounds &bounds = tree->leaves[leaf].bounds[j];
            hknpBodyId id = {(unsigned(bounds.max[3]) << 16) | bounds.min[3]};
            ids.pushBackUnchecked(id);
        } while (++j < tree->leaves[leaf].count);
    }
    hknpHybridBroadPhaseUtils_build(tree, bodies, ids.begin(), ids.getSize());
}
}   // namespace ns_hknpHybridBroadPhaseInternals_fullRebuild

// @f4 0x14179df10
namespace ns_hknpHybridBroadPhaseUtils_queryAabb {
struct hkAabb16 {
    union {
        struct { unsigned short m_min[3], m_key, m_max[3], m_key1; };
        unsigned int m_packed[4];
    };
    bool overlaps(const hkAabb16 &other) const {
        unsigned int delta = (m_max[2] - other.m_min[2]) | (other.m_max[2] - m_min[2]) |
            (other.m_packed[2] - m_packed[0]) | (m_packed[2] - other.m_packed[0]);
        return !(delta & 0x80008000u);
    }
};
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpBody { hkTransformf m_transform; char m_properties[80]; };
struct hknpCollisionFilter : hkReferencedObject {
    virtual void filterBodyPairs();
    virtual void filterBodyPair();
    virtual bool isCollisionEnabled(int type, const hknpQueryFilterData& filterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(int type, unsigned char layer) const;
};
struct hknpBroadPhase {
    struct AabbQuery {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter *m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody *m_bodies;
    };
};
template<class Index, class Data, class Bounds>
class hknpHybridAabbTree {
public:
    struct Node { Bounds m_volume; int m_children[2]; int m_totalNumberOfLeafs; int m_parent; };
    struct LeafData { int m_numAabbs; unsigned m_age; unsigned m_reserved[2]; Bounds m_aabbs[31]; };
    struct NodeManager { hkArray<Node> m_nodes; hkArray<Index> m_freeNodes; } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void queryAabb(const hknpBroadPhase::AabbQuery &, const BroadPhaseTree *, unsigned, hkArray<hknpBodyId> &);
};

// src: PC_PDB_2019 0x14179df10
void hknpHybridBroadPhaseUtils::queryAabb(const hknpBroadPhase::AabbQuery &query, const BroadPhaseTree *tree,
        unsigned rootIdx, hkArray<hknpBodyId> &hits) {
    hkInplaceArray<int,128> leaves;
    if (tree->m_rootNodeIdx != 0x7fffffff) {
        int index = rootIdx;
        hkInplaceArray<int,128> stack;
        for (;;) {
            const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
            if (query.m_aabb16.overlaps(node.m_volume)) {
                if (node.m_children[1] != 0x7fffffff) {
                    int left = node.m_children[0];
                    index = node.m_children[1];
                    stack.pushBack(left);
                    continue;
                }
                leaves.pushBack(node.m_children[0]);
            }
            if (stack.getSize() == 0) break;
            index = stack.back();
            stack.popBack();
        }
    }
    for (int i = 0; i < leaves.getSize(); ++i) {
        const BroadPhaseTree::LeafData &leafData = tree->m_leafDatas[leaves[i]];
        const int count = leafData.m_numAabbs;
        for (int j = 0; j < count; ++j) {
            const hkAabb16 &aabb = leafData.m_aabbs[j];
            if (aabb.overlaps(query.m_aabb16)) {
                const unsigned bodyId = (unsigned(aabb.m_key1) << 16) | aabb.m_key;
                if (!query.m_collisionFilter || query.m_collisionFilter->isCollisionEnabled(5, query.m_filterData, query.m_bodies[bodyId]))
                    hits.pushBack(hknpBodyId(bodyId));
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_queryAabb
