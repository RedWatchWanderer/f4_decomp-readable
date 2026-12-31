#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"

namespace hkcdDynamicTree {
struct CodecRawUlong {
  hkAabb m_aabb;
  hkUlong m_parent, m_children[2];
};
struct DynamicStoragePtr {
  hkArray<CodecRawUlong> m_nodes;
  hkUlong m_firstFree;
  DynamicStoragePtr() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
};
} // namespace hkcdDynamicTree
template <class Key, class Data, int SubTreeBits, int PrimitiveBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun;
template <class Config, class Run> struct hkcdStaticMeshTree {
  struct DynamicTree
      : hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};
};
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
  static void pack(const hkAabb &, const hkAabb &, Codec3Axis &);
  static void unpack(const hkAabb &, const Codec3Axis &, hkAabb &);
};
struct Codec3Axis5 : Codec3Axis {
  unsigned char m_hiData;
  unsigned char m_loData;
  void setData(int data) {
    m_hiData = static_cast<unsigned char>((data >> 8) & 0x7f);
    m_loData = static_cast<unsigned char>(data);
  }
  void setDelta(int delta) {
    int data = delta >> 1;
    m_hiData = static_cast<unsigned char>((data >> 8) | 0x80);
    m_loData = static_cast<unsigned char>(data);
  }
};
class DynamicStorage5 {
public:
  hkArray<Codec3Axis5> m_nodes;
};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  template <class DynamicTree>
  void convertFromDynamicTree(const DynamicTree &dTree);
};

typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned, hkUlong, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun>::DynamicTree DynamicTree;
template <>
template <>
// src: PC_PDB_2019 0x141599600
void Tree<DynamicStorage5>::convertFromDynamicTree<DynamicTree>(
    const DynamicTree &dTree) {
  m_nodes.clear();
  m_domain.setEmpty();
  if (!dTree.m_numLeaves)
    return;
  DynamicTree compactedTree;
  dTree.copyTo(compactedTree);
  const int numNodes = compactedTree.m_numLeaves * 2 - 1;
  hkArray<hkAabb> bounds(numNodes + 1);
  bounds[0] = compactedTree.m_nodes[1].m_aabb;
  m_nodes.setSize(numNodes);
  m_domain = bounds[0];
  Codec3Axis5 *nodes = m_nodes.begin();
  const hkcdDynamicTree::CodecRawUlong *next = compactedTree.m_nodes.begin();
  for (int dstIndex = 0; dstIndex < numNodes; ++dstIndex) {
    const hkcdDynamicTree::CodecRawUlong &node = next[dstIndex + 1];
    hkAabb childAabb = node.m_aabb;
    const hkAabb &parentAabb = bounds[static_cast<int>(node.m_parent)];
    hkUlong srcData = node.m_children[1];
    Codec3Axis::pack(parentAabb, childAabb, nodes[dstIndex]);
    Codec3Axis::unpack(parentAabb, nodes[dstIndex], bounds[dstIndex + 1]);
    if (static_cast<int>(node.m_children[0]))
      nodes[dstIndex].setDelta(static_cast<int>(srcData - dstIndex - 1));
    else
      nodes[dstIndex].setData(static_cast<int>(srcData));
  }
}
} // namespace hkcdStaticTree
