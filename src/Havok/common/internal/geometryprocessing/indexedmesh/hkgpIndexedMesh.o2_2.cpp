// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141978040
namespace ns_hkgpIndexedMesh_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
    int m70; // +0x70
    unsigned int m74; // +0x74
    uint8_t pad78[0x8];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
};

extern unsigned char hkgpIndexedMesh_vftable[];
void hkgpIndexedMesh_reset(void*);

void* hkgpIndexedMesh_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m0)[0] = hkgpIndexedMesh_vftable;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0xffffffff;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    (&apArg1->m74)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0x80000000;
    hkgpIndexedMesh_reset(apArg1);
    return apArg1;
}
}   // namespace ns_hkgpIndexedMesh_ctor

// @f4 0x1419780d0
namespace ns_hkgpIndexedMesh_reset {
extern void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(void *);
extern void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(void *);
extern void hkMapBase_clear_hkMap(void *);
extern void hkMapBase_reserve_hkMap(void *, hkMemoryAllocator &, int);
struct EdgeRecord {
  hkUlong key, value;
};
struct EdgeMap {
  hkArray<hkArray<EdgeRecord>> m_buckets;
  int m_numItems;
  __forceinline void clear() {
    m_buckets.clear();
    m_numItems = 0;
  }
  __forceinline void setBucketsCount(int count) {
    clear();
    m_buckets.setSize(count);
    for (int i = 0; i < count; ++i)
      m_buckets[i].clear();
  }
};
class hkgpIndexedMesh {
public:
  virtual void reset();
  char m_header[8];
  char m_vertices[24], m_triangles[24];
  char m_vMap[16];
  EdgeMap m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;
  struct SetInfos {
    hkArray<int> m_indices;
  };
  hkArray<SetInfos> m_sets;
};
// src: PC_PDB_2019 0x1419780d0
void hkgpIndexedMesh::reset() {
  hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(m_vertices);
  hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(m_triangles);
  hkMapBase_clear_hkMap(m_vMap);
  m_eMap.clear();
  hkMapBase_reserve_hkMap(m_vMap, hkContainerHeapAllocator::s_alloc, 1031);
  m_eMap.setBucketsCount(1031);
  m_nakedEdges = 0;
  m_invalidTriangles.clear();
  m_sets.clear();
}
}   // namespace ns_hkgpIndexedMesh_reset

// @f4 0x1419783a0
namespace ns_hkgpIndexedMesh_appendFromMesh {
struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    void* pointer;
};

struct Node
{
    Node* __restrict next;
    uint64_t unk08;
    Inner* first;
    Inner* second;
    Inner* third;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* arg3;
    uint32_t unk44;
    uint32_t arg4;
    uint64_t unk48;
};

struct Info
{
    void* first;
    void* second;
    void* third;
};

struct Source
{
    uint64_t unk00;
    int64_t unk08;
    uint32_t unk10;
    uint64_t unk20;
    uint64_t unk18;
    uint64_t unk28;
    Node* head;
};

extern void hkgpIndexedMesh_appendTriangle_u_int64_u_int64_int_int(void* owner, Info* info, void* arg3, uint64_t arg4, uint32_t arg5) throw();
void hkgpIndexedMesh_appendFromMesh(void* __restrict owner, Source* __restrict source)
{
    uint8_t marker;
    Node* __restrict node = (&source->head)[0];
    void* active;
    active = node ? &marker : 0;
    while (active)
    {
        uint32_t arg4;
        arg4 = node->arg4;
        void* arg3;
        arg3 = (&node->arg3)[0];
        Info info;
        info.first = (((node->first)))->pointer;
        (&info.second)[0] = node->second->pointer;
        info.third = node->third->pointer;
        hkgpIndexedMesh_appendTriangle_u_int64_u_int64_int_int(owner, &info, arg3, arg4, 0);
        node = node->next;
        active = node ? &marker : 0;
    }
}
}   // namespace ns_hkgpIndexedMesh_appendFromMesh

// @f4 0x141978440
namespace ns_hkgpIndexedMesh_appendFromGeometry {
void hkgpIndexedMesh_appendTriangle_hkGeometry_Triangle_u_int64(void* mesh, const void* triangle, long long index);  // hkgpIndexedMesh::appendTriangle

struct Triangle {
    int a;
    int b;
    int c;
    int material;
};

struct Geometry {
    char unk00[0x20];
    Triangle* m_triangles;  // 20 (an hkArray)
    int m_trianglesSize;              // 28
};

// src: PC_PDB_2019 0x141978440 (hkgpIndexedMesh::appendFromGeometry)
// Appends every triangle of the geometry.
void hkgpIndexedMesh_appendFromGeometry(void* mesh, const Geometry* geometry)
{
    for (int i = 0; i < geometry->m_trianglesSize; ++i) {
        hkgpIndexedMesh_appendTriangle_hkGeometry_Triangle_u_int64(mesh, &geometry->m_triangles[i], i);
    }
}
}   // namespace ns_hkgpIndexedMesh_appendFromGeometry

// @f4 0x1419784a0
namespace ns_hkgpIndexedMesh_appendTriangle_hkGeometry_Triangle_u_int64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometry
{
    struct Triangle
    {
        int32_t vertices[3];
        int32_t unknown00c;
    };
}

struct hkgpIndexedMesh
{
    struct hkgpIndexedMeshDefinitions::Triangle* appendTriangle(uint64_t const* const indices, uint64_t material, int indexA, int indexB);
};

struct hkgpIndexedMeshDefinitions::Triangle* hkgpIndexedMesh_appendTriangle_hkGeometry_Triangle_u_int64(hkgpIndexedMesh* object, const hkGeometry::Triangle& triangle, uint64_t material)
{
    const uint64_t indices[3] = { triangle.vertices[0], triangle.vertices[1], triangle.vertices[2] };
    return object->appendTriangle(indices, material, triangle.unknown00c, 0);
}
}   // namespace ns_hkgpIndexedMesh_appendTriangle_hkGeometry_Triangle_u_int64

// @f4 0x1419784e0
namespace ns_hkgpIndexedMesh_appendTriangle_u_int64_u_int64_int_int {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
  Vertex *m_next, *m_prev;
  hkUlong m_index;
  int m_lidx, m_numRefs;
};

struct Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
  int m_set, m_material, m_flags, m_lidx;

  void setVertices(Vertex *a, Vertex *b, Vertex *c) {
    m_vertices[0] = a;
    m_vertices[1] = b;
    m_vertices[2] = c;
  }
};

struct Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}
  Edge(Triangle *triangle, unsigned index = 0) : m_triangle(triangle), m_index(index) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  // Each pair of bits in 9 selects the next corner in cyclic order.
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3]; }
  hkUlong packed() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }

  void bind(const Edge &other) const {
    m_triangle->m_links[int(m_index)] = other.packed();
    if (other.m_triangle)
      other.m_triangle->m_links[int(other.m_index)] = packed();
  }

  static __forceinline hkUlong hashPair(hkUlong a, hkUlong b) {
    return (a * 0x3442a5) ^ (b * 0x1958e9);
  }
  __forceinline unsigned hashWithEnd(hkUlong b) const {
    const hkUlong a = start()->m_index;
    return unsigned(a < b ? hashPair(a, b) : hashPair(b, a));
  }
  unsigned hash() const { return hashWithEnd(end()->m_index); }
};
} // namespace hkgpIndexedMeshDefinitions

using namespace hkgpIndexedMeshDefinitions;

template <typename T> struct MeshList {
  void *m_allocator;
  T *m_first;
  int m_size;
};

// Each allocator receives its mesh list and returns a pointer to the new item.
extern Vertex *hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh_2(MeshList<Vertex> *);
extern Triangle *hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh(MeshList<Triangle> *);
extern unsigned hkgpTopology_Edge_local_static_guard_4;
extern Edge hkgpTopology_Edge_e_4;
namespace hkGeometryProcessing {
template <class T, class A = hkContainerHeapAllocator> struct HashTable {
  hkArray<hkArray<T, A>, A> m_buckets;
  int m_numItems;

  __forceinline T *find(unsigned key, const T &item) {
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    int i = bucket.indexOf(item);
    return i == -1 ? 0 : &bucket[i];
  }

  __forceinline void remove(unsigned key, const T &item) {
    --m_numItems;
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    // The presence check and the removal each search the bucket.
    if (bucket.indexOf(item) >= 0)
      bucket.removeAt(bucket.indexOf(item));
  }

  __forceinline T *insert(unsigned key, const T &item) {
    ++m_numItems;
    hkArray<T, A> &bucket = m_buckets[key % m_buckets.getSize()];
    T &entry = bucket.expandOne();
    entry = item;
    return &entry;
  }
};
} // namespace hkGeometryProcessing

class hkgpIndexedMesh : public hkReferencedObject {
public:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
  hkMapBase<hkUlong, hkUlong, hkMapOperations<hkUlong>> m_vMap;

  struct EdgeMatch : Edge {
    EdgeMatch() {}
    EdgeMatch(const Edge &edge) : Edge(edge.m_triangle, edge.m_index) {}
    bool operator==(const EdgeMatch &query) const {
      return !query.m_triangle || (start() == query.end() && end() == query.start());
    }
  };
  hkGeometryProcessing::HashTable<EdgeMatch> m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;

  __forceinline void attach(Edge edge) {
    EdgeMatch key(edge);
    EdgeMatch *opposite = m_eMap.find(key.hash(), key);
    if (opposite) {
      opposite->m_triangle->m_links[int(opposite->m_index)] = edge.packed();
      edge.m_triangle->m_links[int(edge.m_index)] = opposite->packed();
      m_eMap.remove(key.hash(), key);
      m_nakedEdges -= 2;
    } else {
      if (!(hkgpTopology_Edge_local_static_guard_4 & 1)) {
        hkgpTopology_Edge_local_static_guard_4 |= 1;
        hkgpTopology_Edge_e_4.m_triangle = 0;
        hkgpTopology_Edge_e_4.m_index = 0;
      }
      edge.bind(hkgpTopology_Edge_e_4);
      const hkUlong endIndex = edge.end()->m_index;
      m_eMap.insert(key.hashWithEnd(endIndex), key);
    }
  }

  Triangle *appendTriangle(const hkUlong indices[3], hkUlong index, int material, int flags);
};

// src: PC_PDB_2019 0x1419784e0
Triangle *hkgpIndexedMesh::appendTriangle(const hkUlong indices[3], hkUlong index, int material,
                                          int flags) {
  Vertex *vertices[3] = {0, 0, 0};
  if (indices[0] == indices[1] || indices[1] == indices[2] || indices[2] == indices[0]) {
    m_invalidTriangles.pushBack(index);
    return 0;
  }

  for (int i = 0; i < 3; ++i) {
    vertices[i] = reinterpret_cast<Vertex *>(m_vMap.getWithDefault(indices[i], 0));
    if (!vertices[i]) {
      vertices[i] = hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh_2(&m_vertices);
      vertices[i]->m_lidx = m_vertices.m_size - 1;
      vertices[i]->m_index = indices[i];
      vertices[i]->m_numRefs = 0;
      m_vMap.insert(hkContainerHeapAllocator::s_alloc, indices[i],
                    reinterpret_cast<hkUlong>(vertices[i]));
    }
    ++vertices[i]->m_numRefs;
  }

  Triangle *triangle = hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh(&m_triangles);
  triangle->setVertices(vertices[0], vertices[1], vertices[2]);
  triangle->m_material = material;
  triangle->m_flags = flags;
  triangle->m_index = index;
  triangle->m_lidx = m_triangles.m_size - 1;
  triangle->m_set = -1;

  m_nakedEdges += 3;
  for (int i = 0; i < 3; ++i)
    attach(Edge(triangle, i));
  return triangle;
}
}   // namespace ns_hkgpIndexedMesh_appendTriangle_u_int64_u_int64_int_int

// @f4 0x141978f30
namespace ns_hkgpIndexedMesh_canFlipEdge {
// Havok geometry processing: tests whether the edge shared by two triangles can be flipped.

// src: Havok (class name)
class hkBool {
public:
    hkBool(bool b) { m_bool = (char)b; }

    char m_bool;
};

// src: Havok (namespace name)
namespace hkgpIndexedMeshDefinitions
{
    struct Vertex;

    // src: Havok (class name)
    struct Triangle {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];  // src: reasoned name
        uintptr_t m_links[3];   // src: reasoned name (neighbour triangle | neighbour edge index)
    };

    // src: Havok (class name)
    struct Edge {
        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        bool isValid() const { return m_triangle != 0; }
        Vertex* apex() const { return m_triangle->m_vertices[prev(m_index)]; }
        Edge link() const
        {
            uintptr_t value = m_triangle->m_links[m_index];
            Edge e;
            e.m_index = (int)(value & 3);
            e.m_triangle = (Triangle*)(value & ~(uintptr_t)3);
            return e;
        }
        Edge next() const
        {
            Edge e;
            e.m_triangle = m_triangle;
            e.m_index = next(m_index);
            return e;
        }
        Edge prev() const
        {
            Edge e;
            e.m_triangle = m_triangle;
            e.m_index = prev(m_index);
            return e;
        }

        Triangle* m_triangle;  // src: reasoned name
        int m_index;           // src: reasoned name
    };
}

// src: Havok (class name)
class hkgpIndexedMesh {
public:
    typedef hkgpIndexedMeshDefinitions::Edge Edge;
    typedef hkgpIndexedMeshDefinitions::Triangle Triangle;

    hkBool canFlipEdge(Edge edge) const;
};

// src: PC_PDB_2019 0x141978f30
hkBool hkgpIndexedMesh::canFlipEdge(Edge edge) const
{
    Edge other = edge.link();
    if (!other.isValid())
    {
        return false;
    }
    if (edge.apex() == other.apex())
    {
        return false;
    }
    Triangle* t0 = edge.next().link().m_triangle;
    Triangle* t1 = edge.prev().link().m_triangle;
    Triangle* t2 = other.next().link().m_triangle;
    Triangle* t3 = other.prev().link().m_triangle;
    if ((t0 && t1 && t0 == t1) || (t2 && t3 && t2 == t3) || (t0 && t3 && t0 == t3) || (t1 && t2 && t1 == t2))
    {
        return false;
    }
    return true;
}
}   // namespace ns_hkgpIndexedMesh_canFlipEdge

// @f4 0x141979050
namespace ns_hkgpIndexedMesh_flipEdge {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
    int m_lidx, m_numRefs;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    Triangle *neighbor(int edgeIndex, unsigned &oppositeIndex) const {
        hkUlong link = m_links[edgeIndex];
        oppositeIndex = static_cast<unsigned>(link) & 3;
        return reinterpret_cast<Triangle *>(link & ~hkUlong(3));
    }
    void setVertices(Vertex *a, Vertex *b, Vertex *c) {
        m_vertices[0] = a;
        m_vertices[1] = b;
        m_vertices[2] = c;
    }
};
struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *triangle = 0, unsigned index = 0) : m_triangle(triangle), m_index(index) {}
    Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
    Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> hkLong(2 * m_index)) & 3]; }
    Edge link() const {
        Edge other;
        other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
        return other;
    }
    hkUlong packed() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }
    void bind(const Edge &other) const {
        m_triangle->m_links[int(m_index)] = other.packed();
        if (other.m_triangle) other.m_triangle->m_links[int(other.m_index)] = packed();
    }
};
}
using namespace hkgpIndexedMeshDefinitions;
class hkgpIndexedMesh {
public:
    Edge flipEdge(Edge edge);
};

// src: PC_PDB_2019 0x141979050
Edge hkgpIndexedMesh::flipEdge(Edge edge) {
    Edge opposite = edge.link();
    Triangle *left = edge.m_triangle, *right = opposite.m_triangle;
    Edge leftNext = edge.next().link(), leftPrev = edge.prev().link();
    Edge rightNext = opposite.next().link(), rightPrev = opposite.prev().link();
    Vertex *a = edge.start(), *b = opposite.start();
    Vertex *c = edge.apex(), *d = opposite.apex();
    --a->m_numRefs;
    --b->m_numRefs;
    ++c->m_numRefs;
    ++d->m_numRefs;
    left->setVertices(d, c, a);
    right->setVertices(c, d, b);
    Edge(left, 0).bind(Edge(right, 0));
    Edge(left, 1).bind(leftPrev);
    Edge(left, 2).bind(rightNext);
    Edge(right, 1).bind(rightPrev);
    Edge(right, 2).bind(leftNext);
    return Edge(left, 0);
}
}   // namespace ns_hkgpIndexedMesh_flipEdge

// @f4 0x141979670
namespace ns_hkgpIndexedMesh_getBothRings {
// src: PC_PDB_2019 0x141979670

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;

    struct Vertex
    {
        char  m_pad00[0x1c];
        int   m_numTriangles;      // +0x1c
    };

    struct Triangle
    {
        Triangle* m_next;          // +0x00
        char      m_pad08[0x08];
        Vertex*   m_vertices[3];   // +0x10
    };

    struct Edge
    {
        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}
        Edge next() const { return Edge(m_triangle, (9 >> (m_index + m_index)) & 3); }
        Triangle* m_triangle;      // +0x00
        int       m_index;         // +0x08
    };
}

namespace hkgpIndexedMeshInternals
{
    class TriangleSortLess
    {
    public:
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle*,
                        const hkgpIndexedMeshDefinitions::Triangle*) const;
    };
}

namespace hkAlgorithm
{
    template <typename T, typename LESS>
    void quickSortRecursive(T* elems, int first, int last, LESS less);
}

struct TriIter
{
    TriIter(hkgpIndexedMeshDefinitions::Triangle* t) : m_t(t) {}
    operator const void*() const { return m_t ? this : 0; }
    hkgpIndexedMeshDefinitions::Triangle* m_t;
};

class hkgpIndexedMesh
{
public:
    int  getReachableRing(hkgpIndexedMeshDefinitions::Edge edge,
                          hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const;

    void getBothRings(hkgpIndexedMeshDefinitions::Edge edge,
                      hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const;

private:
    char m_pad00[0x30];
    hkgpIndexedMeshDefinitions::Triangle* m_triangles;   // +0x30
};

void hkgpIndexedMesh::getBothRings(hkgpIndexedMeshDefinitions::Edge edge,
                                   hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& ring) const
{
    hkgpIndexedMeshInternals::TriangleSortLess sortLess;

    hkgpIndexedMeshDefinitions::Triangle* tri = edge.m_triangle;
    hkgpIndexedMeshDefinitions::Vertex* v0 = tri->m_vertices[edge.m_index];
    hkgpIndexedMeshDefinitions::Vertex* v1 = tri->m_vertices[(9 >> (edge.m_index + edge.m_index)) & 3];

    ring.clear();
    ring.reserve(v1->m_numTriangles + v0->m_numTriangles);

    bool ok0 = (v0->m_numTriangles == getReachableRing(edge, ring));

    bool ok1 = (v1->m_numTriangles == getReachableRing(edge.next(), ring));

    if (!ok0 || !ok1)
    {
        for (TriIter it(m_triangles); it; it.m_t = it.m_t->m_next)
        {
            hkgpIndexedMeshDefinitions::Triangle* t = it.m_t;
            if (t->m_vertices[0] == v0 || t->m_vertices[0] == v1 ||
                t->m_vertices[1] == v0 || t->m_vertices[1] == v1 ||
                t->m_vertices[2] == v0 || t->m_vertices[2] == v1)
            {
                ring.pushBack(t);
            }
        }
    }

    if (ring.getSize() > 1)
        hkAlgorithm::quickSortRecursive(ring.begin(), 0, ring.getSize() - 1, sortLess);

    for (int ti = 0; ti < ring.getSize() - 1; ++ti)
    {
        if (ring[ti] == ring[ti + 1])
        {
            ring.removeAtAndCopy(ti);
            --ti;
        }
    }
}
}   // namespace ns_hkgpIndexedMesh_getBothRings

// @f4 0x141979a20
namespace ns_hkgpIndexedMesh_removeTriangle {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkGeometryProcessing
{
template <typename T, const int N, typename Allocator = hkContainerHeapAllocator>
struct PoolAllocator
{
    struct Item
    {
        uint8_t m_data[sizeof(T)];
        __declspec(align(16)) void* m_pool;
    };
    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };
    PoolAllocator() : m_firstPool(0) {}
    void release(T* object)
    {
        if (object)
        {
            Item* item = (Item*)object;
            Pool* pool = (Pool*)item->m_pool;
            if (0 == --pool->m_used)
                releasePool(pool);
        }
    }
    void releasePool(Pool* pool)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        if (pool->m_links[0])
            pool->m_links[0]->m_links[1] = pool->m_links[1];
        else
            m_firstPool = pool->m_links[1];
        if (pool->m_links[1])
            pool->m_links[1]->m_links[0] = pool->m_links[0];
        allocator.blockFree(pool, sizeof(Pool));
    }
    Pool* m_firstPool;
};
}

namespace hkgpAbstractMeshDefinitions
{
typedef unsigned __int64 Uid;

template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
struct List
{
    struct Item : public BASE
    {
        T* next() const { return m_next; }
        T*& next() { return m_next; }
        T* prev() const { return m_prev; }
        T*& prev() { return m_prev; }
        Item() : BASE() {}
    protected:
        Item(const Item& other) : BASE(other) {}
    private:
        T* m_next;
        T* m_prev;
    };
    List() : m_allocator(), m_used(0), m_numUsed(0), m_uid(0) {}
    void release(T* item)
    {
        T* n = item->next();
        T* p = item->prev();
        if (n)
            n->prev() = p;
        if (p)
            p->next() = n;
        else
            m_used = n;
        --m_numUsed;
        m_allocator.release(item);
    }
    ALLOCATOR m_allocator;
    T* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

template <typename VERTEX, typename BASE>
struct Vertex : public List<VERTEX, BASE>::Item
{
    typedef typename List<VERTEX, BASE>::Item tBase;
};

template <typename TRIANGLE, typename BASE, typename VERTEX>
struct Triangle : public List<TRIANGLE, BASE>::Item
{
    typedef typename List<TRIANGLE, BASE>::Item tBase;
    VERTEX vertex(int i) const { return m_vertices[i]; }
    VERTEX& vertex(int i) { return m_vertices[i]; }
    Uid link(int i) const { return m_links[i]; }
    Uid& link(int i) { return m_links[i]; }
private:
    VERTEX m_vertices[3];
    Uid m_links[3];
};
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef ALLOCATOR Allocator;
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase, TrianglePoolAllocator> TriangleList;
    VertexList m_vertices;
    TriangleList m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
struct VertexBase
{
};
struct BaseTriangle
{
};
struct Vertex;
struct Triangle;
struct Edge;
}

namespace hkgpIndexedMeshDefinitions
{
struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
{
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
{
    unsigned __int64 m_index;
    int m_set;
    int m_material;
    int m_flags;
    int m_lidx;
};

struct Edge
{
    Edge(Triangle* triangle, int index) : m_index(index), m_triangle(triangle) {}
    Edge(unsigned __int64 uid) : m_index((int)(uid & 3)), m_triangle((Triangle*)(uid & ~(unsigned __int64)3)) {}
    Edge link() const { return Edge(m_triangle->link(m_index)); }
    bool isNaked() const { return (m_triangle->link(m_index) & ~(unsigned __int64)3) == 0; }
    void unbind()
    {
        if (!isNaked())
        {
            Edge l = link();
            l.m_triangle->link(l.m_index) = 0;
        }
        m_triangle->link(m_index) = 0;
    }
    int m_index;
    Triangle* m_triangle;
};
}

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
    struct IVertexRemoval
    {
        virtual ~IVertexRemoval() {}
        virtual void vertexRemoved(hkgpIndexedMeshDefinitions::Vertex*) {}
    };
    struct ITriangleRemoval : public IVertexRemoval
    {
        virtual void triangleRemoved(hkgpIndexedMeshDefinitions::Triangle*) {}
    };
    void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf);
};

// src: PC_PDB_2019 0x141979a20
void hkgpIndexedMesh::removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf)
{
    if (itrf)
        itrf->triangleRemoved(triangle);

    for (int i = 0; i < 3; ++i)
    {
        Edge(triangle, i).unbind();

        if (--triangle->vertex(i)->m_numRefs == 0)
        {
            if (itrf)
                itrf->vertexRemoved(triangle->vertex(i));
            m_vertices.release(triangle->vertex(i));
        }
    }

    m_triangles.release(triangle);
}
}   // namespace ns_hkgpIndexedMesh_removeTriangle

// @f4 0x141979bf0
namespace ns_hkgpIndexedMesh_growStrip {
namespace hkgpIndexedMeshDefinitions
{
struct Vertex;
struct Triangle
{
    // src: reasoned names from the mesh adjacency layout
    Vertex* m_vertices[3];
    Triangle* m_prev;
    Triangle* m_next;
    hkUlong m_neighbors[3];
    hkUlong m_userData;
    int m_material;
    int m_set;
    unsigned int m_flags;

    enum { STRIP_VISITED = 0x10 };
};

struct Edge
{
    // src: reasoned names from the triangle pointer and local edge index
    Triangle* m_triangle;
    int m_index;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    explicit Edge(hkUlong neighbor)
    {
        m_index = static_cast<int>(neighbor) & 3;
        m_triangle = reinterpret_cast<Triangle*>(neighbor & ~hkUlong(3));
    }

    Edge next() const
    {
        return Edge(m_triangle, (9 >> (2 * m_index)) & 3);
    }

    Edge prev() const
    {
        return Edge(m_triangle, (0x12 >> (2 * m_index)) & 3);
    }

    Edge link() const
    {
        return Edge(m_triangle->m_neighbors[m_index]);
    }
};
}

class hkgpIndexedMesh
{
public:
    // src: PC_PDB_2019 0x141979bf0
    struct StripConfig
    {
        int m_minLength;
        int m_maxLength;
        int m_searchPasses;
    };

    void growStrip(hkgpIndexedMeshDefinitions::Edge root,
                   hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>& strip,
                   const StripConfig& config) const;
};

// src: PC_PDB_2019 0x141979bf0
void hkgpIndexedMesh::growStrip(
    hkgpIndexedMeshDefinitions::Edge root,
    hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>& strip,
    const StripConfig& config) const
{
    using hkgpIndexedMeshDefinitions::Triangle;

    const int set = root.m_triangle->m_set;
    strip.clear();
    strip.pushBack(root);
    root.m_triangle->m_flags |= Triangle::STRIP_VISITED;

    while (strip.getSize() + 2 < config.m_maxLength)
    {
        if (strip.getSize() & 1)
        {
            root = root.next().link();
        }
        else
        {
            root = root.prev().link();
        }
        if (!root.m_triangle || (root.m_triangle->m_flags & Triangle::STRIP_VISITED) ||
            root.m_triangle->m_set != set)
        {
            break;
        }

        strip.pushBack(root);
        root.m_triangle->m_flags |= Triangle::STRIP_VISITED;
    }
}
}   // namespace ns_hkgpIndexedMesh_growStrip

// @f4 0x14197a9d0
namespace ns_hkgpIndexedMesh_getSetTriangles {
// src: PC_PDB_2019 0x14197a9d0
// hkgpIndexedMesh::getSetTriangles: appends every triangle of the given set to the array.

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    Triangle* m_next;
    char pad08[0x48 - 0x8];
    int m_setId;
};
}

template <class T>
class hkgpListIterator
{
public:
    explicit hkgpListIterator(T* first) : m_item(first) {}

    operator const void*() const { return m_item ? this : 0; }
    T* operator()() const { return m_item; }
    void next() { m_item = m_item->m_next; }

    T* m_item;
};

class hkgpIndexedMesh
{
public:
    typedef hkgpListIterator<hkgpIndexedMeshDefinitions::Triangle> TriangleIterator;

    void getSetTriangles(int set, hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& triangles) const;

    TriangleIterator getTriangleIterator() const { return TriangleIterator(m_firstTriangle); }

    char pad00[0x30];
    hkgpIndexedMeshDefinitions::Triangle* m_firstTriangle;
};

void hkgpIndexedMesh::getSetTriangles(int set,
                                      hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& triangles) const
{
    for (TriangleIterator ti = getTriangleIterator(); ti; ti.next())
    {
        if (ti()->m_setId == set)
            triangles.pushBack(ti());
    }
}
}   // namespace ns_hkgpIndexedMesh_getSetTriangles

// @f4 0x14197aa70
namespace ns_hkgpIndexedMesh_deleteSetTriangles {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkgpIndexedMesh_getSetTriangles(void* object, void* arg2, ItemList* list);
void hkgpIndexedMesh_removeTriangle(void* object, void* element, int flags);

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkgpIndexedMesh_deleteSetTriangles(void* object, void* arg2)
{
    ItemList list;
    list.data = 0;
    list.size = 0;
    list.capacity = 0x80000000;
    hkgpIndexedMesh_getSetTriangles(object, arg2, &list);

    for (int i = 0; i < (int)list.size; ++i)
        hkgpIndexedMesh_removeTriangle(object, list.data[i], 0);

    uint32_t capacity = list.capacity;
    list.size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator()->unk20(list.data, (capacity & 0x3fffffff) * 8);
}
}   // namespace ns_hkgpIndexedMesh_deleteSetTriangles

// @f4 0x14197abb0
namespace ns_hkgpTopology_Edge_applyFan_hkgpIndexedMeshInternals_RingCollector {
struct hkgpIndexedMeshDefinitions {
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpIndexedMeshDefinitions::Triangle {
    char data[0x28];
    unsigned long long links[3];
};

namespace hkgpTopology {
template <typename E, typename V, typename T, typename VP>
struct Edge {
    T* triangle;
    int index;

    Edge() {}
    Edge(T* t, int i) : triangle(t), index(i) {}
    explicit Edge(unsigned long long link)
    {
        index = (int)(link & 3);
        triangle = (T*)(link & ~3ull);
    }
    static int nextIndex(int i) { return (9 >> (i * 2)) & 3; }
    static int prevIndex(int i) { return (0x12 >> (i * 2)) & 3; }
    // Edge across the previous side, keeping the stored side index.
    E backLink() const
    {
        E prev(triangle, prevIndex(index));
        unsigned long long link = prev.triangle->links[prev.index];
        return E(link);
    }
    // Edge across this side, turned to the next side of the neighbour.
    E forwardLink() const
    {
        unsigned long long link = triangle->links[index];
        E e(link);
        e.index = nextIndex(e.index);
        return e;
    }
    bool operator==(const Edge& o) const { return (char*)triangle + (unsigned)index == (char*)o.triangle + (unsigned)o.index; }
    template <typename F> bool applyFan(F& fnc) const;
};
}

struct hkgpIndexedMeshDefinitions::Edge : hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex*> {
    Edge() {}
    Edge(unsigned long long link) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(link) {}
    Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
};

namespace hkgpIndexedMeshInternals {
struct RingCollector {
    hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& m_ring;
    int m_cardinality;
    void operator()(const hkgpIndexedMeshDefinitions::Edge& e)
    {
        ++m_cardinality;
        m_ring.pushBack(e.triangle);
    }
};
}

typedef hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex*> EdgeT;

// src: PC_PDB_2019 0x14197abb0
template <>
template <>
bool EdgeT::applyFan<hkgpIndexedMeshInternals::RingCollector>(hkgpIndexedMeshInternals::RingCollector& fnc) const
{
    hkgpIndexedMeshDefinitions::Edge base(triangle, index);
    hkgpIndexedMeshDefinitions::Edge curr = base;
    do {
        fnc(curr);
        curr = curr.backLink();
        if (!curr.triangle) {
            curr = base.forwardLink();
            while (curr.triangle) {
                fnc(curr);
                curr = curr.forwardLink();
            }
            return true;
        }
    } while (!(curr == base));
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpIndexedMeshInternals_RingCollector

// @f4 0x14197aec0
namespace ns_hkAlgorithm_quickSort_hkgpIndexedMesh {
extern "C" void hkAlgorithm_quickSortRecursive_hkgpIndexedMesh(void** arr, int first, int last, unsigned char cmpLess);

struct Triangle;

// src: PC_PDB_2019 0x14197aec0
struct SortLess {
    unsigned char m_state;
};

void hkAlgorithm_quickSort_hkgpIndexedMesh(Triangle** pArr, int iSize, SortLess cmpLess) {
    if (iSize > 1) {
        hkAlgorithm_quickSortRecursive_hkgpIndexedMesh((void**)pArr, 0, iSize - 1, cmpLess.m_state);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpIndexedMesh

// @f4 0x14197aee0
namespace ns_hkAlgorithm_quickSort_hkgpIndexedMesh_2 {
// src: PC_PDB_2019 0x14197aee0
// hkAlgorithm::quickSort<Triangle*, TriangleSortLess>

namespace hkgpIndexedMeshDefinitions { struct Triangle; }
namespace hkgpIndexedMeshInternals { struct TriangleSortLess {}; }

typedef hkgpIndexedMeshDefinitions::Triangle Triangle;
typedef hkgpIndexedMeshInternals::TriangleSortLess TriangleSortLess;

void hkAlgorithm_quickSortRecursive_hkgpIndexedMesh_2(Triangle** pArr, int iBegin, int iEnd, TriangleSortLess cmpLess);

void hkAlgorithm_quickSort_hkgpIndexedMesh_2(Triangle** pArr, int iSize, TriangleSortLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpIndexedMesh_2(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpIndexedMesh_2

// @f4 0x14197af00
namespace ns_hkAlgorithm_quickSortRecursive_hkgpIndexedMesh {
// src: PC_PDB_2019 0x14197af00
// hkAlgorithm::quickSortRecursive<hkgpIndexedMeshDefinitions::Triangle*, hkgpIndexedMesh::SortByAscendingReferences>

namespace hkgpIndexedMeshDefinitions {
struct MeshVertex {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    MeshVertex* m_v0;
    MeshVertex* m_v1;
    MeshVertex* m_v2;
};
}

namespace hkgpIndexedMesh {
struct SortByAscendingReferences {
    bool operator()(const hkgpIndexedMeshDefinitions::Triangle* a, const hkgpIndexedMeshDefinitions::Triangle* b) const {
        return (a->m_v0->m_numRefs + a->m_v1->m_numRefs + a->m_v2->m_numRefs) <
               (b->m_v0->m_numRefs + b->m_v1->m_numRefs + b->m_v2->m_numRefs);
    }
};
}

using namespace hkgpIndexedMeshDefinitions;
namespace hkAlgorithm {
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
{
    for (;;) {
        int i = h;
        int j = d;
        T p = pArr[(d + h) >> 1];
        do {
            while (cmpLess(pArr[j], p)) j++;
            while (cmpLess(p, pArr[i])) i--;
            if (i >= j) {
                if (i != j) {
                    T t = pArr[i];
                    pArr[i] = pArr[j];
                    pArr[j] = t;
                }
                i--;
                j++;
            }
        } while (j <= i);
        if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
        if (j >= h) break;
        d = j;
    }
}
template void quickSortRecursive<hkgpIndexedMeshDefinitions::Triangle*, hkgpIndexedMesh::SortByAscendingReferences>(hkgpIndexedMeshDefinitions::Triangle**, int, int, hkgpIndexedMesh::SortByAscendingReferences);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpIndexedMesh
