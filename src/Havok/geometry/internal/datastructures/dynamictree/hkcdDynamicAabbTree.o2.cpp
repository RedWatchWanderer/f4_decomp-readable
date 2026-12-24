// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f35040
namespace ns_hkcdDynamicAabbTree_ctor_void {
// src: PC_PDB_2019 0x141f35040
// hkcdDynamicAabbTree::hkcdDynamicAabbTree

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject() {}

    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        uint32_t m_memSizeAndRefCount;
    };
};

class hkLifoAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkLifoAllocator* m_lifoAllocator;
};

namespace hkcdDynamicTree
{
class DefaultTree48Storage
{
public:
    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkLifoAllocator* allocator = tls->m_lifoAllocator;
        return allocator->allocate(0x28);
    }
    DefaultTree48Storage();
};
}

class hkcdDynamicAabbTree : public hkReferencedObject
{
public:
    hkcdDynamicAabbTree() throw();

private:
    bool m_shouldDeleteTree;
    hkcdDynamicTree::DefaultTree48Storage* m_treePtr;
};

hkcdDynamicAabbTree::hkcdDynamicAabbTree() throw()
{
    m_treePtr = new hkcdDynamicTree::DefaultTree48Storage();
    bool& flag = m_shouldDeleteTree;
    flag = true;
}
}   // namespace ns_hkcdDynamicAabbTree_ctor_void

// @f4 0x141f350b0
namespace ns_hkcdDynamicAabbTree_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hkcdDynamicAabbTree_vftable[];

Object* hkcdDynamicAabbTree_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkcdDynamicAabbTree_vftable;
    if (apArg2 != 0)
    {
        apArg1->m10 = (apArg1->ma != 0);
    }
    return apArg1;
}
}   // namespace ns_hkcdDynamicAabbTree_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f350e0
namespace ns_hkcdDynamicAabbTree_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdDynamicAabbTree_vftable[];
void hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor(void*, int);

void* hkcdDynamicAabbTree_dtor(Object* apArg1)
{
    apArg1->m0 = hkcdDynamicAabbTree_vftable;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m10 != 0)
        {
            hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor(apArg1->m18, 1);
        }
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdDynamicAabbTree_dtor

// @f4 0x141f35130
namespace ns_hkcdDynamicAabbTree_reserveLeaves {
uint32_t hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(uint32_t* holder, uint32_t* result, uint32_t value);

struct State
{
    char unk00[0x18];
    uint32_t* holder;
};

uint32_t* hkcdDynamicAabbTree_reserveLeaves(State* state, uint32_t* result, uint32_t value)
{
    uint32_t* holder = state->holder;
    if (!holder) {
        *result = 1;
        return result;
    }
    hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(holder, result, value + value);
    return result;
}
}   // namespace ns_hkcdDynamicAabbTree_reserveLeaves

// @f4 0x141f35170
namespace ns_hkcdDynamicAabbTree_insert {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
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
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  public:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <class Storage>
template <class T>
__forceinline unsigned Tree<Storage>::insert(const hkAabb &aabb, T data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}

class hkcdDynamicAabbTree : public hkReferencedObject {
public:
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> Tree;
    hkUint32 insert(const hkAabb& aabb, hkUint32 id);

    hkBool m_shouldDeleteTree;
    Tree* m_treePtr;
};

// src: PC_PDB_2019 0x141f35170
hkUint32 hkcdDynamicAabbTree::insert(const hkAabb& aabb, hkUint32 id)
{
    Tree* tree = m_treePtr;
    unsigned leaf = tree->allocateNode();
    hkcdDynamicTree::CodecRawUint* added = tree->node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = id;
    added->m_aabb = aabb;
    tree->internalInsert(leaf, tree->m_root);
    ++tree->m_numLeaves;
    return leaf;
}
}   // namespace ns_hkcdDynamicAabbTree_insert

// @f4 0x141f35480
namespace ns_hkcdDynamicAabbTree_insertPoint {
// Havok compressed-dispatch dynamic tree types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141f35480

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

class hkAabb
{
public:
    hkVector4f m_min; // 0x00
    hkVector4f m_max; // 0x10
};

class hkcdDynamicAabbTree
{
public:
    unsigned int insertPoint(const hkVector4f& point, unsigned int key);
    unsigned int insert(const hkAabb& aabb, unsigned int key);
};

unsigned int hkcdDynamicAabbTree::insertPoint(const hkVector4f& point, unsigned int key)
{
    hkAabb aabb;
    aabb.m_min.m_quad = point.m_quad;
    aabb.m_max.m_quad = point.m_quad;
    return insert(aabb, key);
}
}   // namespace ns_hkcdDynamicAabbTree_insertPoint

// @f4 0x141f354b0
namespace ns_hkcdDynamicAabbTree_tryInsert {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
    explicit MetricData(const hkAabb &box) {
      m_center.setAdd(box.m_max, box.m_min);
      m_extent.setSub(box.m_max, box.m_min);
    }
  };
  template <class Codec>
  int metricSelect(const MetricData &leaf, const Codec *a,
                   const Codec *b) const {
    hkVector4f cx, cy, ex, ey;
    const hkAabb ax = a->m_aabb, ay = b->m_aabb;
    ax.getCenter2(cx);
    ax.getExtents(ex);
    ay.getCenter2(cy);
    ay.getExtents(ey);
    cx.sub(leaf.m_center);
    ex.add(leaf.m_extent);
    cy.sub(leaf.m_center);
    ey.add(leaf.m_extent);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) >
           (ey.horizontalAdd<3>() * cy.lengthSquared<3>());
  }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent;
  Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
  hkArray<Codec> m_nodes;
  NodeId m_firstFree;
  hkResult reserveNodes(int count);
  NodeId allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    NodeId result = m_firstFree;
    m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
    return result;
  }
  Codec &node(NodeId id) { return m_nodes.begin()[id]; }
  NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Key>
  NodeId tryInsert(const hkAabb &bounds, Key key, hkResult &result);
};
template <>
template <>
__forceinline NodeId
Tree<DynamicStorage32>::tryInsert<unsigned>(const hkAabb &aabb, unsigned data,
                                            hkResult &res) {
  if (!m_firstFree && reserveNodes(1) != HK_SUCCESS) {
    res = HK_FAILURE;
    return ~NodeId(0);
  }
  NodeId leaf = m_firstFree;
  m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(leaf)]);
  res = HK_SUCCESS;
  Node &entry = node(leaf);
  entry.m_children[0] = 0;
  entry.m_children[1] = data;
  entry.m_aabb = aabb;
  hkAabb bounds = node(leaf).m_aabb;
  NodeId root = m_root;
  if (root) {
    NodeId branch = allocateNode();
    Node *sibling = &node(root);
    Node *parent = &node(branch);
    NodeId left;
    while ((left = sibling->m_children[0]) != 0) {
      Node *children[2] = {&node(left), &node(sibling->m_children[1])};
      sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
      AnisotropicMetric::MetricData metric(bounds);
      sibling = children[metricSelect(metric, children[0], children[1]) != 0];
    }
    NodeId parentId = id(parent);
    if (sibling->m_parent) {
      NodeId old = sibling->m_parent;
      const bool right = node(old).m_children[1] == id(sibling);
      node(old).m_children[right] = parentId;
    } else {
      m_root = parentId;
    }
    parent->m_parent = sibling->m_parent;
    parent->m_children[0] = id(sibling);
    parent->m_children[1] = leaf;
    sibling->m_parent = parentId;
    node(leaf).m_parent = parentId;
    const hkAabb siblingBounds = sibling->m_aabb;
    parent->m_aabb.setUnion(siblingBounds, bounds);
  } else {
    m_root = leaf;
    node(leaf).m_parent = 0;
  }
  ++m_numLeaves;
  return leaf;
}
} // namespace hkcdDynamicTree
class hkcdDynamicAabbTree : public hkReferencedObject {
public:
  hkBool m_shouldDeleteTree;
  void *m_treePtr;
  unsigned tryInsert(const hkAabb &, unsigned, hkResult &);
};
// src: PC_PDB_2019 0x141f354b0
unsigned hkcdDynamicAabbTree::tryInsert(const hkAabb &aabb, unsigned key,
                                        hkResult &res) {
  hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> *tree =
      static_cast<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> *>(
          m_treePtr);
  if (!tree) {
    res = HK_FAILURE;
    return 0;
  }
  return tree->tryInsert(aabb, key, res);
}
}   // namespace ns_hkcdDynamicAabbTree_tryInsert

// @f4 0x141f35810
namespace ns_hkcdDynamicAabbTree_tryInsertPoint {
// Havok compressed-dispatch dynamic tree types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141f35810

class hkVector4f
{
public:
    __m128 m_quad; // 0x00
};

class hkAabb
{
public:
    hkVector4f m_min; // 0x00
    hkVector4f m_max; // 0x10
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum; // 0x00
};

class hkcdDynamicAabbTree
{
public:
    unsigned int tryInsertPoint(const hkVector4f& point, unsigned int key, hkResult& res);
    unsigned int tryInsert(const hkAabb& aabb, unsigned int key, hkResult& res);
};

unsigned int hkcdDynamicAabbTree::tryInsertPoint(const hkVector4f& point, unsigned int key, hkResult& res)
{
    hkAabb aabb;
    aabb.m_min.m_quad = point.m_quad;
    aabb.m_max.m_quad = point.m_quad;
    return tryInsert(aabb, key, res);
}
}   // namespace ns_hkcdDynamicAabbTree_tryInsertPoint

// @f4 0x141f35ed0
namespace ns_hkcdDynamicAabbTree_rebuild {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


extern int hkMonitorStream_m_instance;
void* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(void*, void*, int, unsigned char, int, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkcdDynamicAabbTree_rebuild(Object3* apArg1, Object5* apArg2)
{
    int tmp;
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtREBUILD";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(apArg1->m18, &tmp, apArg1->m18->m20, 1, 0x20, 0x10);
    Object6* value6;
    if (tmp != 0)
    {
        void* value4 = result->m8;
        apArg2->m0 = 1;
        value6 = (Object6*)value4;
    }
    else
    {
        void* value5 = result->m8;
        apArg2->m0 = 0;
        value6 = (Object6*)value5;
    }
    if ((void*)value6 < (void*)result->m18)
    {
        value6->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value6->m10;
    }
    return apArg2;
}
}   // namespace ns_hkcdDynamicAabbTree_rebuild

// @f4 0x141f35fd0
namespace ns_hkcdDynamicAabbTree_clear {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct Inner {
    void* data;
    uint32_t size;
    int32_t count;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Inner* inner;
};

void hkcdDynamicAabbTree_clear(Outer* outer)
{
    Inner* inner = outer->inner;
    int32_t count = inner->count;
    inner->size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(inner->data, bytes);
    }
    inner->data = 0;
    inner->count = static_cast<int32_t>(0x80000000u);
    inner->unk10 = 0;
    inner->unk1c = 0;
    inner->unk20 = 0;
    inner->unk18 = 0;
}
}   // namespace ns_hkcdDynamicAabbTree_clear
