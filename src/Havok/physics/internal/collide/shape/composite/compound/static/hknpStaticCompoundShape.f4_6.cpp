// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141543740
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpStaticCompoundShape_buildBoundingVolume {
#define g_vectorfConstants g_vectorfConstants_2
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
    hkAabb xAabb, yAabb;
    x->getAabb(xAabb);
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
        // A free node stores its next link in the first word of the bounds.
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const { return static_cast<hkUlong>(n - m_nodes.begin()); }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint, const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *left = getNode(sibling->getChild(0)), *right = getNode(sibling->getChild(1));
                CodecRawUlong *children[2] = {left, right};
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
    Tree() { clear(); }
    void clear() {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
        m_root = 0;
        m_path = 0;
        m_numLeaves = 0;
    }
    void compactIndices();
    hkResult rebuildBranchSAH(hkUlong, hkBool, int, int);
    hkResult rebuildSAH(hkBool minimize = true, int bins = 32, int threshold = 16) {
        return rebuildBranchSAH(m_root, minimize, bins, threshold);
    }
    void rebuild() {
        if (rebuildSAH() == HK_SUCCESS)
            compactIndices();
    }
    template <class T> __forceinline hkUlong insert(const hkAabb &aabb, T data) {
        hkUlong leaf = allocateNode();
        CodecRawUlong *added = getNode(leaf);
        added->setChild(0, 0);
        added->setChild(1, static_cast<hkUlong>(data));
        added->setAabb(aabb);
        internalInsert(leaf, m_root);
        ++m_numLeaves;
        return leaf;
    }
};
}
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> DynamicTree;
namespace hkcdStaticTree {
struct Codec3Axis6 {
    hkUint8 m_xyz[3], m_hiData;
    hkUint16 m_loData;
    int getData() const { return m_loData | (m_hiData << 16); }
};
class DynamicStorage6 {
  public:
    hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> class Tree : public Storage {
  public:
    hkAabb m_domain;
    Tree() { m_domain.setEmpty(); }
    template <class Dynamic> void convertFromDynamicTree(const Dynamic &);
};
class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}
class __declspec(align(16)) hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties *m_properties;
};
template <class T> struct hknpSparseCompactMap {
    hkUint32 m_secondaryKeyMask, m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 tagData[4];
    hkUint8 m_isFree;
    hkUint8 m_padding[25];
    void calculateAabb(hkAabb &) const;
    __forceinline void setLeafIndex(int leaf) { m_transform.getTranslation().setInt24W(leaf); }
};
template <class T> struct hkFreeListArrayElement {
    T m_pod;
};
template <class T, class Handle, int Growth, class Operations> struct hkFreeListArray {
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};
struct hknpShapeSignals {
    struct ShapeMutatedSignal {
        void *m_slots;
    } m_shapeMutated;
    struct ShapeDestroyedSignal {
        void *m_slots;
    } m_shapeDestroyed;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape {
  protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {};
struct hknpStaticCompoundShapeData : hkReferencedObject {
    hknpStaticCompoundShapeTree m_aabbTree;
};
class hknpStaticCompoundShape : public hknpCompoundShape {
    hknpStaticCompoundShapeData *m_boundingVolumeData;

  protected:
    void buildBoundingVolume();
    struct Iterator {
        const hknpStaticCompoundShape &shape;
        int index;
        Iterator(const hknpStaticCompoundShape &s) : shape(s), index(-1) { next(); }
        void next() {
            while (++index < shape.m_instances.m_elements.getSize())
                if (!shape.m_instances.m_elements[static_cast<short>(index)].m_pod.m_isFree)
                    return;
            index = -1;
        }
        short getIndex() const { return static_cast<short>(index); }
        const hknpShapeInstance &get() const { return shape.m_instances.m_elements[getIndex()].m_pod; }
    };
};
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

static_assert(sizeof(hknpCompoundShape) == 192, "compound shape size");
static_assert(sizeof(hknpShapeInstance) == 128, "instance stride");
static_assert(sizeof(hknpStaticCompoundShapeData) == 64, "bounding volume data size");

// src: PC_PDB_2019 0x141543740
void hknpStaticCompoundShape::buildBoundingVolume() {
    m_boundingVolumeData = new hknpStaticCompoundShapeData;
    hknpStaticCompoundShapeTree &tree = m_boundingVolumeData->m_aabbTree;
    if (m_instances.m_elements.getSize() > 0) {
        DynamicTree dTree;
        dTree.reserveNodes(2 * m_instances.m_elements.getSize());
        int numInstances = 0;
        for (Iterator it(*this); it.index != -1; it.next()) {
            hkAabb aabb;
            it.get().calculateAabb(aabb);
            dTree.insert(aabb, it.getIndex());
            ++numInstances;
        }
        dTree.rebuild();
        tree.convertFromDynamicTree(dTree);
        hkLocalArray<int> leaves(numInstances);
        for (int i = 0, last = 0; i <= last; ++i) {
            const hkcdStaticTree::Codec3Axis6 &node = tree.m_nodes[i];
            if (node.m_hiData & 128) {
                int child = i + 2 * (((node.m_hiData & 127) << 16) | node.m_loData);
                last = hkMath::max2(last, child);
            } else
                leaves.pushBack(i);
        }
        for (int i = 0, count = leaves.getSize(); i < count; ++i) {
            int leaf = leaves[i];
            const hkcdStaticTree::Codec3Axis6 &node = tree.m_nodes[leaf];
            m_instances.m_elements[static_cast<short>(node.getData())].m_pod.setLeafIndex(leaf);
        }
    }
}
}   // namespace ns_hknpStaticCompoundShape_buildBoundingVolume
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14156f960
namespace ns_hknpStaticCompoundShapeKeyMask_ctor {
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  enum ScaleMode { Surface, Vertices };
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>
    hknpShapeInstanceId;
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  hkUint16 m_shapeTag, m_destructionTag;
  hkUint8 m_padding[30];
  bool isFree() const { return m_padding[4] != 0; }
};
struct InstanceArray {
  struct Element {
    hknpShapeInstance m_pod;
  };
  hkArray<Element> m_elements;
  int m_firstFree;
  const hknpShapeInstance &operator[](hknpShapeInstanceId index) const {
    return m_elements[index.value()].m_pod;
  }
  int getSize() const { return m_elements.getSize(); }
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  InstanceArray m_instances;
  const hknpShapeInstance &getInstance(hknpShapeInstanceId id) const {
    return m_instances[id];
  }
  void getAllInstanceIds(hkArray<hknpShapeInstanceId> &ids) const {
    const int count = m_instances.getSize();
    ids.reserve(count);
    for (int i = 0; i < count; ++i) {
      hknpShapeInstanceId id(i);
      if (!m_instances[id].isFree())
        ids.pushBackUnchecked(id);
    }
  }
  hkAabb m_aabb;
  hkBool m_isMutable;
  void *m_mutationSignals[3];
};
struct hknpStaticCompoundShapeData : hkReferencedObject {
  struct AabbTree {
    hkArray<hkUint64> m_nodes;
  } m_aabbTree;
};
class hknpStaticCompoundShape : public hknpCompoundShape {
public:
  hknpStaticCompoundShapeData *m_boundingVolumeData;
};
struct hknpShapeKeyMask : hkBaseObject {
  virtual bool commitChanges() = 0;
};
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask {
  const hknpCompoundShape *m_shape;
  hkArray<hknpShapeKeyMask *> m_instanceMasks;
  hkArray<unsigned> m_filter;
};
class hknpStaticCompoundShapeKeyMask
    : public hknpCompoundShapeInternalsKeyMask {
public:
  hknpStaticCompoundShapeKeyMask(const hknpStaticCompoundShape *);
  virtual bool commitChanges();
};
// src: PC_PDB_2019 0x14156f960
hknpStaticCompoundShapeKeyMask::hknpStaticCompoundShapeKeyMask(
    const hknpStaticCompoundShape *shape) {
  m_shape = shape;
  m_filter.setSize(
      (shape->m_boundingVolumeData->m_aabbTree.m_nodes.getSize() + 31) / 32,
      ~0u);
  hkArray<hknpShapeInstanceId> ids;
  shape->getAllInstanceIds(ids);
  int maxId = 0;
  for (int i = 0; i < ids.getSize(); ++i)
    maxId = hkMath::max2(maxId, int(ids[i].value()));
  m_instanceMasks.setSize(maxId + 1, 0);
  for (int i = 0; i < ids.getSize(); ++i) {
    const hknpShapeInstanceId id = ids[i];
    const hknpShapeInstance &instance = shape->getInstance(id);
    const hknpShape *subShape = instance.m_shape;
    if (subShape->m_dispatchType == 2)
      m_instanceMasks[id.value()] = instance.m_shape->createShapeKeyMask();
  }
  commitChanges();
}
}   // namespace ns_hknpStaticCompoundShapeKeyMask_ctor
