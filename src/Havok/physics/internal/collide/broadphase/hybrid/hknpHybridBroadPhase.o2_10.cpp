// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417907a0
namespace ns_hknpHybridBroadPhaseUtils_addBody {
struct hknpBodyId {
  hkUint32 m_value;
};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  hkUint32 m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  hkUint32 m_motionId, m_broadPhaseId;
  hkUint16 m_materialId;
  hkUint8 m_qualityId, m_timAngle;
  hkUint16 m_maxTimDistance, m_maxContactDistance;
  hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  hkUint8 m_spuFlags, m_shapeSizeDiv16;
  hkInt16 m_motionToBodyRotation[4];
  hkUint64 m_userData;
};

template <class Key, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    __declspec(align(16)) Volume m_volume;
    struct NodeLeafType {
      Index m_leafArrayIdx, m_leafFlg;
    } m_leafData;
    int m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    void clear() {
      m_numAabbs = 0;
      m_age = 0;
    }
    __declspec(align(16)) Volume m_aabbs[31];
  };
  class NodeManager {
  public:
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeNodes;
    Node *newNode(Index &newNodeIdx);
  } m_nodeManager;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
  hkArray<Index> m_freeLeafDataIdx;
  int m_numObjPerLeaf;
  __forceinline unsigned allocateLeafDataIdx() {
    ++m_numLeaves;
    if (m_freeLeafDataIdx.getSize()) {
      int freeIdx = m_freeLeafDataIdx.back();
      m_freeLeafDataIdx.popBack();
      m_leafDatas[freeIdx].clear();
      return freeIdx;
    }
    int freeIdx = m_leafDatas.getSize();
    m_leafDatas.expandOne();
    m_leafDatas[freeIdx].clear();
    return freeIdx;
  }
  static unsigned queryClosestLeaf(const Node *, const hknpHybridAabbTree *,
                                   unsigned *const, unsigned);
  int fixupVolume(Node *);
};

typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
class hknpHybridBroadPhaseUtils {
  static void insertToLeaf(hknpBodyId *, int, hknpBody *, Tree *, unsigned);

public:
  static void addBody(Tree *, hknpBodyId, hknpBody *);
};

// src: PC_PDB_2019 0x1417907a0
void hknpHybridBroadPhaseUtils::addBody(Tree *tree, hknpBodyId idx,
                                        hknpBody *bodies) {
  ++tree->m_numObjects;
  unsigned center[3];
  const hkAabb16 &aabb = bodies[idx.m_value].m_aabb;
  for (int axis = 0; axis < 3; ++axis)
    center[axis] =
        (unsigned(aabb.m_min[axis]) >> 1) + (unsigned(aabb.m_max[axis]) >> 1);

  unsigned closestNodeIdx;
  if (tree->m_rootNodeIdx != 0x7fffffff) {
    const Tree::Node *rootNode =
        &tree->m_nodeManager.m_nodes[tree->m_rootNodeIdx];
    closestNodeIdx = Tree::queryClosestLeaf(rootNode, tree, center, ~0u);
  } else {
    Tree::Node *rootNode = tree->m_nodeManager.newNode(tree->m_rootNodeIdx);
    hkAabb16 &volume = rootNode->m_volume;
    volume.m_min[0] = volume.m_min[1] = volume.m_min[2] = 0xffff;
    volume.m_max[0] = volume.m_max[1] = volume.m_max[2] = 0;
    volume.m_key = volume.m_key1 = 0;
    int thisLeafIdx = tree->allocateLeafDataIdx();
    rootNode->m_leafData.m_leafArrayIdx = thisLeafIdx;
    rootNode->m_leafData.m_leafFlg = 0x7fffffff;
    tree->m_leafDatas[thisLeafIdx].m_numAabbs = 0;
    closestNodeIdx = tree->m_rootNodeIdx;
  }
  insertToLeaf(&idx, 1, bodies, tree, closestNodeIdx);
  tree->fixupVolume(&tree->m_nodeManager.m_nodes[tree->m_rootNodeIdx]);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_addBody

// @f4 0x141790940
namespace ns_hknpHybridBroadPhaseUtils_removeBody {
struct Record
{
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
    uint32_t unk68;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

void hknpHybridBroadPhaseUtils_removeFromLeaf(uint32_t* index, int mode, Record* records, void* context, uint32_t value);

void hknpHybridBroadPhaseUtils_removeBody(void* context, uint32_t index, Record* records)
{
    uint32_t value = records[index].unk6c & 0x1fffffff;
    hknpHybridBroadPhaseUtils_removeFromLeaf(&index, 1, records, context, value);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_removeBody
