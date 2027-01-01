// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/Edge.h"

// @f4 0x141978040  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:49
namespace ns_hkgpIndexedMesh_ctor {
struct hkgpIndexedMesh;

struct hkgpIndexedMesh
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_vertices_m_allocator; // +0x10
    void* m_vertices_m_used; // +0x18
    int m_vertices_m_numUsed; // +0x20
    uint8_t pad24[0x4];
    void* m_triangles_m_allocator; // +0x28
    void* m_triangles_m_used; // +0x30
    int m_triangles_m_numUsed; // +0x38
    uint8_t pad3c[0x4];
    void* m_vMap_m_map_m_elem; // +0x40
    int m_vMap_m_map_m_numElems; // +0x48
    unsigned int m_vMap_m_map_m_hashMod; // +0x4c
    void* m_eMap_m_buckets_m_data; // +0x50
    int m_eMap_m_buckets_m_size; // +0x58
    unsigned int m_eMap_m_buckets_m_capacityAndFlags; // +0x5c
    int m_eMap_m_numItems; // +0x60
    uint8_t pad64[0x4];
    void* m_invalidTriangles_m_data; // +0x68
    int m_invalidTriangles_m_size; // +0x70
    unsigned int m_invalidTriangles_m_capacityAndFlags; // +0x74
    uint8_t pad78[0x8];
    void* m_sets_m_data; // +0x80
    int m_sets_m_size; // +0x88
    unsigned int m_sets_m_capacityAndFlags; // +0x8c
};

extern unsigned char hkgpIndexedMesh_vftable[];
void hkgpIndexedMesh_reset(void*);

void* hkgpIndexedMesh_ctor(hkgpIndexedMesh* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_vertices_m_allocator = 0;
    apArg1->m_vertices_m_used = 0;
    apArg1->m_vertices_m_numUsed = 0;
    apArg1->m_triangles_m_allocator = 0;
    apArg1->m_triangles_m_used = 0;
    apArg1->m_triangles_m_numUsed = 0;
    (&apArg1->m0)[0] = hkgpIndexedMesh_vftable;
    apArg1->m_vMap_m_map_m_elem = 0;
    apArg1->m_vMap_m_map_m_numElems = 0;
    (&apArg1->m_vMap_m_map_m_hashMod)[0] = 0xffffffff;
    apArg1->m_eMap_m_buckets_m_data = 0;
    apArg1->m_eMap_m_buckets_m_size = 0;
    (&apArg1->m_eMap_m_buckets_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_eMap_m_numItems = 0;
    apArg1->m_invalidTriangles_m_data = 0;
    apArg1->m_invalidTriangles_m_size = 0;
    (&apArg1->m_invalidTriangles_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_sets_m_data = 0;
    apArg1->m_sets_m_size = 0;
    apArg1->m_sets_m_capacityAndFlags = 0x80000000;
    hkgpIndexedMesh_reset(apArg1);
    return apArg1;
}
}   // namespace ns_hkgpIndexedMesh_ctor

// @f4 0x1419780d0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:55
namespace ns_hkgpIndexedMesh_reset {
extern void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(void *);
extern void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(void *);
extern void hkMapBase_clear_uint64(void *);
extern void hkMapBase_reserve_uint64(void *, hkMemoryAllocator &, int);
struct EdgeRecord {
  hkUlong key, value;
};
struct hkGeometryProcessing_HashTable_hkgpIndexedMesh_EdgeMatch {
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
  hkGeometryProcessing_HashTable_hkgpIndexedMesh_EdgeMatch m_eMap;
  hkArray<hkUlong> m_invalidTriangles;
  int m_nakedEdges;
  struct SetInfos {
    hkArray<int> m_indices;
  };
  hkArray<SetInfos> m_sets;
};
// src: PC_PDB_2019 0x1419780d0
void hkgpIndexedMesh::reset() {
  hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(m_vertices);
  hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(m_triangles);
  hkMapBase_clear_uint64(m_vMap);
  m_eMap.clear();
  hkMapBase_reserve_uint64(m_vMap, hkContainerHeapAllocator::s_alloc, 1031);
  m_eMap.setBucketsCount(1031);
  m_nakedEdges = 0;
  m_invalidTriangles.clear();
  m_sets.clear();
}
}   // namespace ns_hkgpIndexedMesh_reset

// @f4 0x1419783a0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:68
namespace ns_hkgpIndexedMesh_appendFromMesh {
struct Vertex
{
    uint64_t m_next;
    uint64_t m_prev;
    void* m_index;
};

struct Triangle
{
    Triangle* __restrict m_next;
    uint64_t m_prev;
    Vertex* first;
    Vertex* second;
    Vertex* third;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* m_index;
    uint32_t m_set;
    uint32_t m_material;
    uint64_t unk48;
};

struct Info
{
    void* first;
    void* second;
    void* third;
};

struct hkgpIndexedMesh
{
    uint64_t unk00;
    int64_t unk08;
    uint32_t unk10;
    uint64_t m_vertices_m_used;
    uint64_t unk18;
    uint64_t m_triangles_m_allocator;
    Triangle* m_triangles_m_used;
};

extern void hkgpIndexedMesh_appendTriangle_int(void* owner, Info* info, void* arg3, uint64_t arg4, uint32_t arg5) throw();
void hkgpIndexedMesh_appendFromMesh(void* __restrict owner, hkgpIndexedMesh* __restrict source)
{
    uint8_t marker;
    Triangle* __restrict node = (&source->m_triangles_m_used)[0];
    void* active;
    active = node ? &marker : 0;
    while (active)
    {
        uint32_t arg4;
        arg4 = node->m_material;
        void* arg3;
        arg3 = (&node->m_index)[0];
        Info indices;
        indices.first = (((node->first)))->m_index;
        (&indices.second)[0] = node->second->m_index;
        indices.third = node->third->m_index;
        hkgpIndexedMesh_appendTriangle_int(owner, &indices, arg3, arg4, 0);
        node = node->m_next;
        active = node ? &marker : 0;
    }
}
}   // namespace ns_hkgpIndexedMesh_appendFromMesh

// @f4 0x141978440  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:78
namespace ns_hkgpIndexedMesh_appendFromGeometry {
class hkgpIndexedMesh;
void hkgpIndexedMesh_appendTriangle_hkGeometry(void* mesh, const void* triangle, long long index);  // hkgpIndexedMesh::appendTriangle

struct Triangle {
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};

struct hkGeometry {
    char unk00[0x20];
    Triangle* m_triangles_m_data;  // 20 (an hkArray)
    int m_triangles_m_size;              // 28
};

// src: PC_PDB_2019 0x141978440 (hkgpIndexedMesh::appendFromGeometry)
// Appends every triangle of the geometry.
void hkgpIndexedMesh_appendFromGeometry(hkgpIndexedMesh* mesh, const hkGeometry& geometry)
{
    for (int i = 0; i < geometry.m_triangles_m_size; ++i) {
        hkgpIndexedMesh_appendTriangle_hkGeometry(mesh, &geometry.m_triangles_m_data[i], i);
    }
}
}   // namespace ns_hkgpIndexedMesh_appendFromGeometry

// @f4 0x1419784a0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:87
namespace ns_hkgpIndexedMesh_appendTriangle_hkGeometry {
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
        int32_t m_material;
    };
}

struct hkgpIndexedMesh
{
    struct hkgpIndexedMeshDefinitions::Triangle* appendTriangle(uint64_t const* const indices, uint64_t material, int indexA, int indexB);
};

struct hkgpIndexedMeshDefinitions::Triangle* hkgpIndexedMesh_appendTriangle_hkGeometry(hkgpIndexedMesh* object, const hkGeometry::Triangle& triangle, uint64_t index)
{
    const uint64_t indices[3] = { triangle.vertices[0], triangle.vertices[1], triangle.vertices[2] };
    return object->appendTriangle(indices, index, triangle.m_material, 0);
}
}   // namespace ns_hkgpIndexedMesh_appendTriangle_hkGeometry

// @f4 0x1419784e0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:94
namespace ns_hkgpIndexedMesh_appendTriangle_int {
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
extern Vertex *hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions(MeshList<Vertex> *);
extern Triangle *hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions_Triangle_VertexBase(MeshList<Triangle> *);
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions;
extern Edge hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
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
      if (!(hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions & 1)) {
        hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions |= 1;
        hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_index = 0;
      }
      edge.bind(hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions);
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
      vertices[i] = hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions(&m_vertices);
      vertices[i]->m_lidx = m_vertices.m_size - 1;
      vertices[i]->m_index = indices[i];
      vertices[i]->m_numRefs = 0;
      m_vMap.insert(hkContainerHeapAllocator::s_alloc, indices[i],
                    reinterpret_cast<hkUlong>(vertices[i]));
    }
    ++vertices[i]->m_numRefs;
  }

  Triangle *triangle = hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions_Triangle_VertexBase(&m_triangles);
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
}   // namespace ns_hkgpIndexedMesh_appendTriangle_int

// @f4 0x141978f30  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:237
namespace ns_hkgpIndexedMesh_canFlipEdge {
// Havok geometry processing: tests whether the edge shared by two triangles can be flipped.


// src: Havok (namespace name)
namespace hkgpIndexedMeshDefinitions
{
    struct Vertex;

    // src: Havok (class name)
    struct Triangle {
        uint64_t m_next;
        uint64_t m_prev;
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

// @f4 0x141979050  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:255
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

// @f4 0x141979210  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:282
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hkgpIndexedMesh_splitEdge {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: PC_PDB_2019 0x141979210, 0x14197c100, 0x14197c180 (Mathisto edec9b8).
extern "C" unsigned hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions;
namespace hkgpIndexedMeshDefinitions { struct Edge; }
extern "C" hkgpIndexedMeshDefinitions::Edge hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc> struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };
    template<class T, class Alloc> struct HashTable
    {
        hkArray<hkArray<T,Alloc>,Alloc> m_buckets;
        int m_numItems;
    };
}
namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T,32,hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base { T* m_next; T* m_prev; };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
        T* allocate();
    };
    template<class V, class B> struct Vertex : List<V,B>::Item {};
    template<class T, class B, class P> struct Triangle : List<T,B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}
namespace hkgpTopology
{
    template<class E, class V, class T, class P> struct Edge
    {
        T* m_triangle;
        unsigned m_index;
    };
}
namespace hkgpIndexedMeshDefinitions
{
    struct VertexBase {};
    struct BaseTriangle {};
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex,VertexBase>
    {
        hkUint64 m_index;
        int m_lidx, m_numRefs;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle,BaseTriangle,Vertex*>
    {
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
    };

    struct Edge : hkgpTopology::Edge<Edge,Vertex,Triangle,Vertex*>
    {
        Edge() { m_triangle = 0; m_index = 0; }
        Edge(Triangle* t, unsigned i) { m_triangle = t; m_index = i; }
        Edge(const Edge& e) { m_triangle = e.m_triangle; m_index = e.m_index; }

        int index() const { return int(m_index); }
        Vertex* start() const { return m_triangle->m_vertices[index()]; }
        Vertex* end() const { return m_triangle->m_vertices[(9 >> (m_index * 2)) & 3]; }
        Vertex* apex() const { return m_triangle->m_vertices[(18 >> (m_index * 2)) & 3]; }
        Edge next() const { return Edge(m_triangle,(9 >> (index() * 2)) & 3); }
        Edge prev() const { return Edge(m_triangle,(18 >> (index() * 2)) & 3); }
        Edge link() const
        {
            const hkUlong value = m_triangle->m_links[index()];
            Edge e;
            e.m_index = unsigned(value) & 3;
            e.m_triangle = reinterpret_cast<Triangle*>(value & ~hkUlong(3));
            return e;
        }
        void bind(const Edge& e) const
        {
            m_triangle->m_links[index()] = hkUlong(e.m_triangle) + e.m_index;
            if (e.m_triangle)
                e.m_triangle->m_links[e.index()] = hkUlong(m_triangle) + m_index;
        }
        static const Edge& nullEdge()
        {
            // One-time initialization of the boundary edge sentinel.
            if (!(hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions & 1))
            {
                hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions |= 1;
                hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_triangle = 0;
                hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_index = 0;
            }
            return hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
        }
    };
}

template<class E, class V, class T, class Alloc>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef typename hkgpAbstractMeshDefinitions::List<V,hkgpIndexedMeshDefinitions::VertexBase>::Item Item;
    hkgpAbstractMeshDefinitions::List<V,Item> m_vertices;
    hkgpAbstractMeshDefinitions::List<T,Item> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>
{
public:
    struct EdgeMatch { hkgpIndexedMeshDefinitions::Edge m_edge; };
    struct SetInfos { hkArray<int> m_links; };
    hkPointerMap<hkUint64,hkgpIndexedMeshDefinitions::Vertex*> m_vMap;
    hkGeometryProcessing::HashTable<EdgeMatch,hkContainerHeapAllocator> m_eMap;
    hkArray<hkUint64> m_invalidTriangles;
    int m_nakedEdges;
    hkArray<SetInfos> m_sets;
    hkgpIndexedMeshDefinitions::Edge splitEdge(hkgpIndexedMeshDefinitions::Edge edge);
};

static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle)==88 && sizeof(hkgpIndexedMeshDefinitions::Vertex)==32,"Mesh elements");
static_assert(sizeof(hkgpIndexedMesh)==144 && sizeof(hkgpIndexedMeshDefinitions::Edge)==16,"Mesh and edge");

// src: PC_PDB_2019 0x141979210
hkgpIndexedMeshDefinitions::Edge hkgpIndexedMesh::splitEdge(hkgpIndexedMeshDefinitions::Edge edge)
{
    using namespace hkgpIndexedMeshDefinitions;

    const hkUlong across = edge.m_triangle->m_links[edge.index()];
    const bool paired = (across & ~hkUlong(3)) != 0;
    if (paired)
    {
        Edge link = edge.link();
        Triangle* t = edge.m_triangle;
        Triangle* l = link.m_triangle;

        const Edge& en = edge.next().link();
        const Edge& ep = edge.prev().link();
        const Edge& ln = link.next().link();
        const Edge& lp = link.prev().link();

        Vertex* v0 = edge.start();
        Vertex* v1 = link.start();
        Vertex* v2 = edge.apex();
        Vertex* v3 = link.apex();
        ++v2->m_numRefs;
        ++v3->m_numRefs;

        Vertex* nv = m_vertices.allocate();
        nv->m_numRefs = 4;
        nv->m_index = v0->m_index;

        Triangle* nt1 = m_triangles.allocate();
        Triangle* nt2 = m_triangles.allocate();

        nt1->m_index = t->m_index;
        nt1->m_material = t->m_material;
        nt2->m_index = l->m_index;
        nt2->m_material = l->m_material;

        t->m_vertices[0] = nv;
        t->m_vertices[1] = v2;
        t->m_vertices[2] = v0;
        l->m_vertices[0] = nv;
        l->m_vertices[1] = v0;
        l->m_vertices[2] = v3;
        nt1->m_vertices[0] = nv;
        nt1->m_vertices[1] = v1;
        nt1->m_vertices[2] = v2;
        nt2->m_vertices[0] = nv;
        nt2->m_vertices[1] = v3;
        nt2->m_vertices[2] = v1;

        Edge(t, 1).bind(ep);
        Edge(l, 1).bind(ln);
        Edge(nt1, 1).bind(en);
        Edge(nt2, 1).bind(lp);
        Edge(t, 2).bind(Edge(l, 0));
        Edge(nt1, 0).bind(Edge(nt2, 2));
        Edge(t, 0).bind(Edge(nt1, 2));
        Edge(l, 2).bind(Edge(nt2, 0));

        return Edge(t, 2);
    }

    Triangle* t = edge.m_triangle;
    Edge en = edge.next().link();
    Edge ep = edge.prev().link();
    Vertex* v0 = edge.start();

    Vertex* v1 = edge.end();
    Vertex* v2 = edge.apex();
    ++v2->m_numRefs;

    Vertex* nv = m_vertices.allocate();
    nv->m_numRefs = 2;
    nv->m_index = v0->m_index;

    Triangle* nt = m_triangles.allocate();
    nt->m_index = t->m_index;
    nt->m_material = t->m_material;

    t->m_vertices[0] = nv;
    t->m_vertices[1] = v2;
    t->m_vertices[2] = v0;
    nt->m_vertices[0] = nv;
    nt->m_vertices[1] = v1;
    nt->m_vertices[2] = v2;

    Edge(t, 1).bind(ep);
    Edge(nt, 1).bind(en);
    Edge(t, 0).bind(Edge(nt, 2));
    Edge(t, 2).bind(Edge::nullEdge());
    Edge(nt, 0).bind(Edge::nullEdge());

    return Edge(t, 2);
}
}   // namespace ns_hkgpIndexedMesh_splitEdge
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")

// @f4 0x141979670  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:358
namespace ns_hkgpIndexedMesh_getBothRings {
// src: PC_PDB_2019 0x141979670

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;

    struct Vertex
    {
        char  m_pad00[0x1c];
        int   m_numRefs;      // +0x1c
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
    ring.reserve(v1->m_numRefs + v0->m_numRefs);

    bool ok0 = (v0->m_numRefs == getReachableRing(edge, ring));

    bool ok1 = (v1->m_numRefs == getReachableRing(edge.next(), ring));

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

// @f4 0x141979890  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:392
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpIndexedMesh_getReachableRing {
// src: rebuilt from the listing, PDB layout (hkgpIndexedMesh.cpp:392-395) and Havok 2014 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:59-140 (Edge: ip1mod3/ip2mod3, link, turnCw, turnCcw, operator==) and AbstractMesh/hkgpAbstractMesh.h:103 (Triangle::link). Layout copy: only the fields the function touches.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct Triangle
{
    char m_pad[0x28];
    unsigned __int64 m_links[3];   // 0x28
    inline unsigned __int64 link(int i) const { return m_links[i]; }
};
struct Edge
{
    inline Edge() {}
    inline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    inline Edge(unsigned __int64 uid) { m_index = (unsigned)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
    static inline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
    static inline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
    inline unsigned __int64 uid() const { return (*(const unsigned __int64*)&m_triangle) + (unsigned __int64)m_index; }
    inline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    inline Edge prev() const { return Edge(m_triangle, ip2mod3(m_index)); }
    inline Edge link() const { return Edge(m_triangle->link(m_index)); }
    inline Edge turnCcw() const { return link().next(); }
    inline Edge turnCw() const { return prev().link(); }
    inline bool operator==(const Edge& e) const { return uid() == e.uid(); }
    inline bool operator!=(const Edge& e) const { return uid() != e.uid(); }
    Triangle* m_triangle;   // 0x0
    unsigned m_index;              // 0x8
};

// src: PDB (hkgpIndexedMesh::getReachableRing, PC_PDB_2019); layout copy keeps only the size
struct hkgpIndexedMesh
{
    char m_layout[0x90];
    int getReachableRing(Edge edge, hkArray<Triangle*, hkContainerHeapAllocator>& ring) const;
};

int hkgpIndexedMesh::getReachableRing(Edge edge, hkArray<Triangle*, hkContainerHeapAllocator>& ring) const
{
    int n = 0;
    const Edge start(edge.m_triangle, edge.m_index); Edge e; e = start;
    do
    {
        ++n;
        ring.pushBack(e.m_triangle);
        e = e.turnCw();
    } while (e.m_triangle && e != start);
    if (!e.m_triangle)
    {
        e = start.turnCcw();
        while (e.m_triangle)
        {
            ++n;
            ring.pushBack(e.m_triangle);
            e = e.turnCcw();
        }
    }
    return n;
}

}   // namespace ns_hkgpIndexedMesh_getReachableRing
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141979a20  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:399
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
        virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex*) {}
    };
    struct ITriangleRemoval : public IVertexRemoval
    {
        virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle*) {}
    };
    void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf);
};

// src: PC_PDB_2019 0x141979a20
void hkgpIndexedMesh::removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle, ITriangleRemoval* itrf)
{
    if (itrf)
        itrf->removeTriangle(triangle);

    for (int i = 0; i < 3; ++i)
    {
        Edge(triangle, i).unbind();

        if (--triangle->vertex(i)->m_numRefs == 0)
        {
            if (itrf)
                itrf->removeVertex(triangle->vertex(i));
            m_vertices.release(triangle->vertex(i));
        }
    }

    m_triangles.release(triangle);
}
}   // namespace ns_hkgpIndexedMesh_removeTriangle

// @f4 0x141979bf0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:415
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

// @f4 0x14197a9d0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:592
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
    explicit hkgpListIterator(T* first) : m_triangle(first) {}

    operator const void*() const { return m_triangle ? this : 0; }
    T* operator()() const { return m_triangle; }
    void next() { m_triangle = m_triangle->m_next; }

    T* m_triangle;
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

// @f4 0x14197aa70  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:601
namespace ns_hkgpIndexedMesh_deleteSetTriangles {
class hkgpIndexedMesh;
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr {
    void** m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkgpIndexedMesh_getSetTriangles(void* object, void* arg2, hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* list);
void hkgpIndexedMesh_removeTriangle(void* object, void* element, int flags);

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkgpIndexedMesh_deleteSetTriangles(hkgpIndexedMesh* object, void* set)
{
    hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr triangles;
    triangles.m_data = 0;
    triangles.m_size = 0;
    triangles.m_capacityAndFlags = 0x80000000;
    hkgpIndexedMesh_getSetTriangles(object, set, &triangles);

    for (int i = 0; i < (int)triangles.m_size; ++i)
        hkgpIndexedMesh_removeTriangle(object, triangles.m_data[i], 0);

    uint32_t capacity = triangles.m_capacityAndFlags;
    triangles.m_size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator()->bufFree(triangles.m_data, (capacity & 0x3fffffff) * 8);
}
}   // namespace ns_hkgpIndexedMesh_deleteSetTriangles

// @f4 0x14197abb0  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:103
namespace ns_hkgpTopology_Edge_applyFan_hkgpIndexedMeshDefinitions {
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
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpIndexedMeshDefinitions

// @f4 0x14197aec0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkgpIndexedMesh {
extern "C" void hkAlgorithm_quickSortRecursive_hkgpIndexedMesh(void** arr, int first, int last, unsigned char cmpLess);

struct Triangle;

// src: PC_PDB_2019 0x14197aec0
struct SortByAscendingReferences {
    unsigned char m_state;
};

void hkAlgorithm_quickSort_hkgpIndexedMesh(Triangle** pArr, int iSize, SortByAscendingReferences cmpLess) {
    if (iSize > 1) {
        hkAlgorithm_quickSortRecursive_hkgpIndexedMesh((void**)pArr, 0, iSize - 1, cmpLess.m_state);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpIndexedMesh

// @f4 0x14197aee0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkgpIndexedMeshInternals {
// src: PC_PDB_2019 0x14197aee0
// hkAlgorithm::quickSort<Triangle*, TriangleSortLess>

namespace hkgpIndexedMeshDefinitions { struct Triangle; }
namespace hkgpIndexedMeshInternals { struct TriangleSortLess {}; }

typedef hkgpIndexedMeshDefinitions::Triangle Triangle;
typedef hkgpIndexedMeshInternals::TriangleSortLess TriangleSortLess;

void hkAlgorithm_quickSortRecursive_hkgpIndexedMeshInternals(Triangle** pArr, int iBegin, int iEnd, TriangleSortLess cmpLess);

void hkAlgorithm_quickSort_hkgpIndexedMeshInternals(Triangle** pArr, int iSize, TriangleSortLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpIndexedMeshInternals(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpIndexedMeshInternals

// @f4 0x14197af00  Havok/common/base/algorithm/sort/hkSort.inl:92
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

// @f4 0x14197b070  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkgpIndexedMeshInternals {
namespace hkgpIndexedMeshDefinitions
{
    struct Triangle
    {
        uint64_t         m_next;
        uint64_t         m_prev;
        uint64_t         unk10;
        uint64_t         unk18;
        uint64_t         unk20;
        uint64_t         unk28;
        uint64_t         unk30;
        uint64_t         unk38;
        unsigned __int64 m_index;
        int              m_set;
        int              m_material;
        int              m_flags;
        int              m_lidx;
    };
}

namespace hkgpIndexedMeshInternals
{
    class TriangleSortLess
    {
    public:
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle* a, const hkgpIndexedMeshDefinitions::Triangle* b) const
        {
            return a->m_index < b->m_index;
        }
    };
}

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x14197b070
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkgpIndexedMeshDefinitions::Triangle* TrianglePtr;
    template void quickSortRecursive<TrianglePtr, hkgpIndexedMeshInternals::TriangleSortLess>(
        TrianglePtr* pArr, int d, int h, hkgpIndexedMeshInternals::TriangleSortLess cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpIndexedMeshInternals

// @f4 0x14197b510  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpIndexedMeshDefinitions {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr {
    void** m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_hkgpIndexedMeshDefinitions(hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* array)
{
    int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->m_data, bytes);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hkgpIndexedMeshDefinitions

// @f4 0x14197b570  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpIndexedMeshDefinitions_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14197b570
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkgpIndexedMeshDefinitions
{
	struct Edge
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197b570
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkgpIndexedMeshDefinitions_Edge_hkContainerHeapAllocator_dtor

// @f4 0x14197b5f0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkgpIndexedMeshDefinitions_Triangle_64 {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct hkInplaceArray_hkgpIndexedMeshDefinitions_Triangle_ptr_64 {
    void** m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkInplaceArray_dtor_hkgpIndexedMeshDefinitions_Triangle_64(hkInplaceArray_hkgpIndexedMeshDefinitions_Triangle_ptr_64* array)
{
    int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->m_data, bytes);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_dtor_hkgpIndexedMeshDefinitions_Triangle_64

// @f4 0x14197b650  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkgpIndexedMeshDefinitions_Triangle_128 {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct hkInplaceArray_hkgpIndexedMeshDefinitions_Triangle_ptr_128 {
    void** m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkInplaceArray_dtor_hkgpIndexedMeshDefinitions_Triangle_128(hkInplaceArray_hkgpIndexedMeshDefinitions_Triangle_ptr_128* array)
{
    int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->m_data, bytes);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_dtor_hkgpIndexedMeshDefinitions_Triangle_128

// @f4 0x14197b6b0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkgpIndexedMeshDefinitions_Vertex(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x14197b760  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:151
namespace ns_hkgpIndexedMesh_IEdgeCollapse_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_IEdgeCollapse_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)p, 8);
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_IEdgeCollapse_operator_delete

// @f4 0x14197b7a0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:141
namespace ns_hkgpIndexedMesh_ITriangleRemoval_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_ITriangleRemoval_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)p, 8);
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_ITriangleRemoval_operator_delete

// @f4 0x14197b7e0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:131
namespace ns_hkgpIndexedMesh_IVertexRemoval_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_IVertexRemoval_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)p, 8);
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_IVertexRemoval_operator_delete

// @f4 0x14197b820  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:67
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpIndexedMesh_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14197b960  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:37
namespace ns_hkgpIndexedMeshInternals_RingCollector_operator_call {
struct LocalPtrArray;

struct hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr {
    void** m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

struct hkgpIndexedMeshInternals_RingCollector {
    hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* m_ring;
    uint32_t m_cardinality;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,LocalPtrArray*,uint32_t);

bool hkgpIndexedMeshInternals_RingCollector_operator_call(hkgpIndexedMeshInternals_RingCollector* owner, void** e)
{
    owner->m_cardinality++;
    hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* array = owner->m_ring;
    void* value = *e;

    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalPtrArray*)array, 8);

    array->m_data[(int64_t)(int32_t)array->m_size] = value;
    array->m_size++;
    return true;
}
}   // namespace ns_hkgpIndexedMeshInternals_RingCollector_operator_call

// @f4 0x14197ba10
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_dtor {
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 8);
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_dtor

// @f4 0x14197ba50
namespace ns_hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_dtor {
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 8);
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_dtor

// @f4 0x14197ba90
namespace ns_hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_dtor {
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 8);
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_dtor

// @f4 0x14197bad0
namespace ns_hkgpIndexedMesh_IVertexRemoval_scalar_deleting_dtor {
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_IVertexRemoval_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 8);
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_IVertexRemoval_scalar_deleting_dtor

// @f4 0x14197bb10
namespace ns_hkgpIndexedMesh_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14197bb10
// hkgpIndexedMesh's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkgpIndexedMesh : public hkReferencedObject
{
public:
    virtual ~hkgpIndexedMesh();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkgpIndexedMesh) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkgpIndexedMesh_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x90 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkgpIndexedMesh::hkgpIndexedMesh_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkgpIndexedMesh::~hkgpIndexedMesh();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkgpIndexedMesh_scalar_deleting_dtor

// @f4 0x14197bba0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_append {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

namespace hkgpIndexedMeshDefinitions { struct Triangle; }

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

    // src: PC_PDB_2019 0x14197bba0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>::_append(hkMemoryAllocator& alloc, hkgpIndexedMeshDefinitions::Triangle* const* a, int numtoinsert);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_append

// @f4 0x14197bc40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void bufFree(void* block, uint32_t bytes);
};

void hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->m_capacityAndFlags;
    buffer->m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->bufFree(buffer->m_data, bytes);
    }
    buffer->m_data = 0;
    buffer->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_clearAndDeallocate

// @f4 0x14197bca0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_clearAndDeallocate {
// src: PC_PDB_2019 0x14197bca0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

namespace hkgpIndexedMeshDefinitions
{
	struct Edge
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14197bca0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkgpIndexedMeshDefinitions::Edge>;
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_clearAndDeallocate

// @f4 0x14197bd00  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkgpIndexedMesh_EdgeMatch_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_expandOne

// @f4 0x14197bd50  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_expandOne

// @f4 0x14197bdb0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_expandOne

// @f4 0x14197be10  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpIndexedMeshDefinitions { struct Triangle; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14197be10
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>::_pushBack(hkMemoryAllocator& alloc, hkgpIndexedMeshDefinitions::Triangle* const& t);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_pushBack

// @f4 0x14197be60  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Vertex_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpIndexedMeshDefinitions { struct Vertex; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14197be60
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpIndexedMeshDefinitions::Vertex*>::_pushBack(hkMemoryAllocator& alloc, hkgpIndexedMeshDefinitions::Vertex* const& t);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Vertex_pushBack

// @f4 0x14197beb0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_pushBack {
struct LocalPtrArray;


struct hkArrayBase_hkgpIndexedMeshDefinitions_Edge
{
    Edge* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};
void hkArrayUtil_reserveMore(void*,LocalPtrArray*,uint32_t);

void hkArrayBase_hkgpIndexedMeshDefinitions_Edge_pushBack(hkArrayBase_hkgpIndexedMeshDefinitions_Edge* array, void* alloc, const Edge* t)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (LocalPtrArray*)array, 0x10);

    Edge* slot = array->m_data + array->m_size;
    if (slot != 0)
        *slot = *t;

    array->m_size++;
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_pushBack

// @f4 0x14197bf10  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserve {
struct hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_ptr
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_ptr* table, int capacity, int mode);

HashSlot* hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserve(hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_ptr* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserve

// @f4 0x14197bf60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkgpIndexedMesh {
struct hkArrayBase;
struct hkResult;

struct hkArrayBase
{
    uint8_t pad0[0xc];
    int m_capacityAndFlags; // +0xc
};

struct hkResult
{
    int m_enum; // +0x0
};

void hkArrayUtil_reserve(void*, void*, hkArrayBase*, int, int);

void* hkArrayBase_reserve_hkgpIndexedMesh(hkArrayBase* apArg1, hkResult* apArg2, void* alloc, int n)
{
    if (((int)(apArg1->m_capacityAndFlags & 0x3fffffff)) < n)
    {
        hkArrayUtil_reserve(apArg2, alloc, apArg1, (n < ((int)((apArg1->m_capacityAndFlags & 0x3fffffff) + (apArg1->m_capacityAndFlags & 0x3fffffff))) ? (apArg1->m_capacityAndFlags & 0x3fffffff) + (apArg1->m_capacityAndFlags & 0x3fffffff) : n), 0x10);
        return apArg2;
    }
    apArg2->m_enum = 0;
    return apArg2;
}
}   // namespace ns_hkArrayBase_reserve_hkgpIndexedMesh

// @f4 0x14197bfb0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserveExactly {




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

    // Grows the capacity to exactly n when it is smaller.
    // src: PC_PDB_2019 0x14197bfb0
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpIndexedMeshDefinitions {
struct Triangle;
}

template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>::_reserveExactly(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserveExactly

// @f4 0x14197c000  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkgpIndexedMesh {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x14197c000
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpIndexedMesh
{
public:
    // A 16-byte edge match record.
    struct EdgeMatch
    {
        uint64_t unk00;
        uint64_t unk08;
    };
};

template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_setSize_hkgpIndexedMesh

// @f4 0x14197c100  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions_Triangle_VertexBase {
struct Item { unsigned char m_data[88]; char pad58[0x8]; void* m_pool; };   // the members used here
struct Pool { char pad00[0xe00]; Item* m_free; char pade08[0x10]; int m_used; };   // the members used here
struct hkGeometryProcessing_PoolAllocator { Pool* m_firstPool; };   // the members used here
struct Triangle { char pad00[0x8]; Triangle* m_prev; };   // the members used here
struct hkgpAbstractMeshDefinitions_List { hkGeometryProcessing_PoolAllocator m_allocator; Triangle* m_used; int m_numUsed; };   // the members used here

// src: PC_PDB_2019 0x14197c100 (declaration types; members are read and written at byte offsets)

Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions_Triangle_VertexBase(hkgpAbstractMeshDefinitions_List* self)
{
    Pool* v0;
    Pool* v1;
    Triangle* v2;
    Pool* t0;
    Pool* triangle;
    Pool* triangle2;
    Item* t3;
    Triangle* t4;
    t0 = self->m_allocator.m_firstPool;
    if ((t0 != (uint64_t)0)) {
        if ((t0->m_free == (uint64_t)0)) {
            triangle = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(reinterpret_cast<uint8_t*>(self));
            v0 = triangle;
        } else {
            v0 = t0;
        }
        v1 = v0;
    } else {
        triangle2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(reinterpret_cast<uint8_t*>(self));
        v1 = triangle2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = v1->m_free;
        v1->m_free = reinterpret_cast<Item*>(*(uint64_t*)((uint8_t*)(uint8_t*)t3));
        t3->m_pool = reinterpret_cast<void*>((uint64_t)v1);
        v1->m_used = (v1->m_used + 1);
        t3->m_data[8] = 0;
        t3->m_data[9] = 0;
        t3->m_data[10] = 0;
        t3->m_data[11] = 0;
        t3->m_data[12] = 0;
        t3->m_data[13] = 0;
        t3->m_data[14] = 0;
        t3->m_data[15] = 0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = reinterpret_cast<uint64_t>(self->m_used);
        t4 = self->m_used;
        if ((t4 != (uint64_t)0)) {
            t4->m_prev = reinterpret_cast<Triangle*>(t3);
            v2 = t4;
        } else {
            v2 = nullptr;
        }
        self->m_numUsed = (self->m_numUsed + 1);
        self->m_used = reinterpret_cast<Triangle*>(t3);
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions_Triangle_VertexBase

// @f4 0x14197c180  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions {
struct Item { unsigned char m_data[32]; void* m_pool; };   // the members used here
struct Pool { char pad00[0x600]; Item* m_free; char pad608[0x10]; int m_used; };   // the members used here
struct hkGeometryProcessing_PoolAllocator { Pool* m_firstPool; };   // the members used here
struct Vertex { char pad00[0x8]; Vertex* m_prev; };   // the members used here
struct hkgpAbstractMeshDefinitions_List { hkGeometryProcessing_PoolAllocator m_allocator; Vertex* m_used; int m_numUsed; };   // the members used here

// src: PC_PDB_2019 0x14197c180 (declaration types; members are read and written at byte offsets)

Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions(hkgpAbstractMeshDefinitions_List* self)
{
    Pool* v0;
    Pool* v1;
    Vertex* v2;
    Pool* t0;
    Pool* vertex;
    Pool* vertex2;
    Item* t3;
    Vertex* t4;
    t0 = self->m_allocator.m_firstPool;
    if ((t0 != (uint64_t)0)) {
        if ((t0->m_free == (uint64_t)0)) {
            vertex = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex(reinterpret_cast<uint8_t*>(self));
            v0 = vertex;
        } else {
            v0 = t0;
        }
        v1 = v0;
    } else {
        vertex2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex(reinterpret_cast<uint8_t*>(self));
        v1 = vertex2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = v1->m_free;
        v1->m_free = reinterpret_cast<Item*>(*(uint64_t*)((uint8_t*)(uint8_t*)t3));
        t3->m_pool = reinterpret_cast<void*>((uint64_t)v1);
        v1->m_used = (v1->m_used + 1);
        t3->m_data[8] = 0;
        t3->m_data[9] = 0;
        t3->m_data[10] = 0;
        t3->m_data[11] = 0;
        t3->m_data[12] = 0;
        t3->m_data[13] = 0;
        t3->m_data[14] = 0;
        t3->m_data[15] = 0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = reinterpret_cast<uint64_t>(self->m_used);
        t4 = self->m_used;
        if ((t4 != (uint64_t)0)) {
            t4->m_prev = reinterpret_cast<Vertex*>(t3);
            v2 = t4;
        } else {
            v2 = nullptr;
        }
        self->m_numUsed = (self->m_numUsed + 1);
        self->m_used = reinterpret_cast<Vertex*>(t3);
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMeshDefinitions

// @f4 0x14197c200  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMeshDefinitions_Triangle {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkContainerHeapAllocator;

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometryProcessing
{
    struct Pool;

    struct PoolNode
    {
        PoolNode* next;
        uint8_t unknown008[0x58];
        Pool* m_pool;
    };

    struct Pool
    {
        uint8_t unknown000[0xe00];
        PoolNode* m_free;
        uint8_t unknowne08[0x10];
        uint32_t m_used;
    };

    template <typename T, uint32_t Capacity, typename Allocator>
    class PoolAllocator
    {
    public:
        Pool* m_firstPool;
    };
}

extern hkGeometryProcessing::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object);

hkgpIndexedMeshDefinitions::Triangle* hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMeshDefinitions_Triangle(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object)
{
    hkGeometryProcessing::Pool* pool = object->m_firstPool;
    if (pool == NULL || pool->m_free == NULL)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(object);
    if (pool != NULL)
    {
        hkGeometryProcessing::PoolNode* node = pool->m_free;
        pool->m_free = node->next;
        node->m_pool = pool;
        pool->m_used++;
        return (hkgpIndexedMeshDefinitions::Triangle*)node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14197c250  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMeshDefinitions_Vertex {
struct Node;

struct hkGeometryProcessing_PoolAllocator_Pool
{
    uint8_t unknown000[0x600];
    Node* m_free;
    uint8_t unknown608[0x10];
    uint32_t m_used;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    hkGeometryProcessing_PoolAllocator_Pool* list;
};

struct hkGeometryProcessing_PoolAllocator
{
    hkGeometryProcessing_PoolAllocator_Pool* m_firstPool;
};

extern hkGeometryProcessing_PoolAllocator_Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex();

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMeshDefinitions_Vertex(hkGeometryProcessing_PoolAllocator* object)
{
    hkGeometryProcessing_PoolAllocator_Pool* list = object->m_firstPool;
    if (list == NULL || list->m_free == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex();
    if (list != NULL)
    {
        Node* node = list->m_free;
        list->m_free = node->next;
        node->list = list;
        list->m_used++;
        return node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMeshDefinitions_Vertex

// @f4 0x14197c2a0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMeshDefinitions_Triangle {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkContainerHeapAllocator;

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometryProcessing
{
    struct Pool;

    struct PoolNode
    {
        PoolNode* next;
        uint8_t unknown008[0x58];
        Pool* m_pool;
    };

    struct Pool
    {
        uint8_t unknown000[0xe00];
        PoolNode* m_free;
        uint8_t unknowne08[0x10];
        uint32_t m_used;
    };

    template <typename T, uint32_t Capacity, typename Allocator>
    class PoolAllocator
    {
    public:
        Pool* m_firstPool;
    };
}

extern hkGeometryProcessing::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object);

hkgpIndexedMeshDefinitions::Triangle* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMeshDefinitions_Triangle(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object)
{
    hkGeometryProcessing::Pool* pool = object->m_firstPool;
    if (pool == NULL || pool->m_free == NULL)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle(object);
    if (pool != NULL)
    {
        hkGeometryProcessing::PoolNode* node = pool->m_free;
        pool->m_free = node->next;
        node->m_pool = pool;
        pool->m_used++;
        return (hkgpIndexedMeshDefinitions::Triangle*)node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14197c2f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMeshDefinitions_Vertex {
struct hkGeometryProcessing_PoolAllocator_Item;

struct hkGeometryProcessing_PoolAllocator_Pool
{
    uint8_t unknown000[0x600];
    hkGeometryProcessing_PoolAllocator_Item* m_free;
    uint8_t unknown608[0x10];
    uint32_t m_used;
};

struct hkGeometryProcessing_PoolAllocator_Item
{
    hkGeometryProcessing_PoolAllocator_Item* next;
    uint8_t unknown008[0x18];
    hkGeometryProcessing_PoolAllocator_Pool* m_pool;
};

struct hkGeometryProcessing_PoolAllocator
{
    hkGeometryProcessing_PoolAllocator_Pool* m_firstPool;
};

extern hkGeometryProcessing_PoolAllocator_Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex();

hkGeometryProcessing_PoolAllocator_Item* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMeshDefinitions_Vertex(hkGeometryProcessing_PoolAllocator* object)
{
    hkGeometryProcessing_PoolAllocator_Pool* list = object->m_firstPool;
    if (list == NULL || list->m_free == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex();
    if (list != NULL)
    {
        hkGeometryProcessing_PoolAllocator_Item* node = list->m_free;
        list->m_free = node->next;
        node->m_pool = list;
        list->m_used++;
        return node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMeshDefinitions_Vertex

// @f4 0x14197c340  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle {
// hkContainerHeapAllocator::s_alloc, declared over its placeholder: only the slot this function calls is named.
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void *blockAlloc(int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct PoolSlot {
    PoolSlot *next;
    char data[0x68];
};

struct hkGeometryProcessing_PoolAllocator_Pool {
    PoolSlot m_items[32];
    PoolSlot *m_free;
    hkGeometryProcessing_PoolAllocator_Pool *previous;
    hkGeometryProcessing_PoolAllocator_Pool *next;
    unsigned int m_used;
    char pad[4];
};

struct hkGeometryProcessing_PoolAllocator {
    hkGeometryProcessing_PoolAllocator_Pool *m_firstPool;
    hkGeometryProcessing_PoolAllocator_Pool *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle();
};

// src: PC_PDB_2019 0x14197c340
hkGeometryProcessing_PoolAllocator_Pool *hkGeometryProcessing_PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle()
{
    hkMemoryAllocator &allocator = hkContainerHeapAllocator_s_alloc;
    PoolSlot *free = 0;
    hkGeometryProcessing_PoolAllocator_Pool *page = (hkGeometryProcessing_PoolAllocator_Pool *)allocator.blockAlloc(sizeof(hkGeometryProcessing_PoolAllocator_Pool));
    if (page) {
        for (int index = 31; index >= 0; --index) {
            PoolSlot *slot = &page->m_items[index];
            slot->next = free;
            free = slot;
        }
        page->m_used = 0;
        page->m_free = free;
        page->previous = 0;
        page->next = m_firstPool;
        m_firstPool = page;
        if (page->next)
            page->next->previous = page;
    }
    return page;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14197c3e0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex {
struct Node {
    Node* next;
    uint8_t unk08[0x28];
};

struct hkGeometryProcessing_PoolAllocator_Pool {
    Node m_items[32];
    Node* m_free;
    hkGeometryProcessing_PoolAllocator_Pool* nextPage;
    hkGeometryProcessing_PoolAllocator_Pool* prevPage;
    uint32_t m_used;
};

struct AllocatorTable {
    void (*unk00)();
    hkGeometryProcessing_PoolAllocator_Pool* (*allocate)(void* instance, uint32_t size);
};

struct Allocator {
    AllocatorTable* table;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct hkGeometryProcessing_PoolAllocator {
    hkGeometryProcessing_PoolAllocator_Pool* m_firstPool;
};

hkGeometryProcessing_PoolAllocator_Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex(hkGeometryProcessing_PoolAllocator* owner)
{
    Node* tail = 0;
    hkGeometryProcessing_PoolAllocator_Pool* page = (*reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)).table->allocate(&hkContainerHeapAllocator_s_alloc, 0x620);
    if (page)
    {
        for (int i = 31; i >= 0; --i) {
            Node* node = &page->m_items[i];
            node->next = tail;
            tail = node;
        }

        page->m_used = 0;
        page->m_free = tail;
        page->nextPage = 0;
        page->prevPage = owner->m_firstPool;
        owner->m_firstPool = page;
        if (page->prevPage)
            page->prevPage->nextPage = page;
    }
    return page;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMeshDefinitions_Vertex

// @f4 0x14197c4a0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:38
namespace ns_hkgpIndexedMeshInternals_RingCollector_appendTriangle {
struct hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr {
    void** m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

struct RingCollector {
    hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* m_ring;
    void appendTriangle(void* value);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* array, uint32_t itemSize);

void RingCollector::appendTriangle(void* t)
{
    hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* array = m_ring;

    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->m_data[(int64_t)(int32_t)array->m_size] = t;
    array->m_size++;
}
}   // namespace ns_hkgpIndexedMeshInternals_RingCollector_appendTriangle

// @f4 0x14197c560  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:28
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_bind {
namespace hkgpIndexedMeshDefinitions {
struct Edge {
    unsigned char data[16];
};
}

namespace hkgpIndexedMeshInternals {
struct DefaultEdgeCollapseInterface {
    virtual void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1);
};

// src: PC_PDB_2019 0x14197c560
void DefaultEdgeCollapseInterface::bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1) {}
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_bind

// @f4 0x14197c570  Havok/common/internal/geometryprocessing/topology/hkgpTopology.h:183
struct FieldTable
{
    uint64_t m_next;
    uint64_t m_prev;
    uint64_t values[1];
};

struct FieldHolder
{
    FieldTable* m_triangle;
    int32_t m_index;
};

bool hkgpTopology_Edge_canBind(FieldHolder* left, FieldHolder* right)
{
    FieldTable* rightTable = right->m_triangle;
    if (rightTable != 0)
    {
        int rightIndex = right->m_index;
        int leftIndex = left->m_index;
        FieldTable* leftTable = left->m_triangle;
        int64_t mask = 9;

        uint32_t rightField = (uint32_t)(mask >> (2 * rightIndex)) & 3;
        if (leftTable->values[leftIndex] == rightTable->values[rightField])
        {
            uint32_t leftField = (uint32_t)(mask >> (2 * leftIndex)) & 3;
            if (leftTable->values[leftField] == rightTable->values[rightIndex])
                return true;
        }
        return false;
    }
    return true;
}

// @f4 0x14197c5c0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:107
namespace ns_hkGeometryProcessing_HashTable_clear_hkgpIndexedMesh {
// src: PC_PDB_2019 0x14197c5c0
// Havok/Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.cpp
typedef void (*DeallocateFn)(void* self, void* p, unsigned int bytes);
struct Alloc { DeallocateFn* vtbl; };
extern "C" { extern Alloc hkContainerHeapAllocator_s_alloc; }

namespace hkgpIndexedMesh { struct EdgeMatch { }; }

template <typename T, typename A> struct hkArray {
    T* m_data; int m_size; int m_capacityAndFlags;
    void clearAndDeallocate() {
        m_size = 0;
        if (!(m_capacityAndFlags < 0))
            hkContainerHeapAllocator_s_alloc.vtbl[4](&hkContainerHeapAllocator_s_alloc, m_data, (unsigned int)((m_capacityAndFlags & 0x3fffffff) * 16));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryProcessing {
template <typename T, typename A> class HashTable {
public:
    hkArray< hkArray<T, A>, A > m_buckets;
    int m_numItems;
    void clear();
};
template <typename T, typename A>
void HashTable<T, A>::clear() {
    hkArray<T, A>* data = m_buckets.m_data;
    int n = m_buckets.m_size;
    int i = n - 1;
    for (; i >= 0; --i) { data[i].clearAndDeallocate(); }
    m_numItems = 0;
    m_buckets.m_size = 0;
}
template class HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkgpIndexedMesh

// @f4 0x14197c690  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMeshDefinitions_Triangle {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr {
    void** m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkgpIndexedMeshDefinitions(hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* array)
{
    int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->m_data, bytes);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14197c6f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMeshDefinitions_Edge {
extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkArray_hkgpIndexedMeshDefinitions_Edge
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14197c6f0
void clearAndDeallocate(hkArray_hkgpIndexedMeshDefinitions_Edge* self)
{
    int cap = self->m_capacityAndFlags;
    self->m_size = 0;
    if (cap >= 0)
    {
        void* p = self->m_data;
        ((hkMemoryAllocator *)hkContainerHeapAllocator_s_alloc)->bufFree(p, (unsigned int)(cap & 0x3fffffff) * 16u);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMeshDefinitions_Edge

// @f4 0x14197c750  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_expandOne {
// src: PC_PDB_2019 0x14197c750
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkgpIndexedMesh
{
	struct EdgeMatch
	{
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x14197c750
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_expandOne

// @f4 0x14197c7a0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_expandOne {
struct PtrArray;

struct SetInfos
{
    void* m_links_m_data;
    uint32_t m_links_m_size;
    uint32_t m_links_m_capacityAndFlags;
};

struct hkArray_hkgpIndexedMesh_SetInfos
{
    SetInfos* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray*,uint32_t);

SetInfos* hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_expandOne(hkArray_hkgpIndexedMesh_SetInfos* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray*)array, 0x10);

    SetInfos* entry = array->m_data + array->m_size;
    if (entry != 0)
    {
        entry->m_links_m_capacityAndFlags = 0x80000000;
        entry->m_links_m_data = 0;
        entry->m_links_m_size = 0;
    }

    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_expandOne

// @f4 0x14197c800  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_int_hkContainerHeapAllocator {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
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
    // src: PC_PDB_2019 0x14197c800
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template hkArray<int, hkContainerHeapAllocator>& hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_int_hkContainerHeapAllocator

// @f4 0x14197c860  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:143
namespace ns_hkGeometryProcessing_HashTable_find_hkgpIndexedMesh {
namespace hkgpIndexedMeshDefinitions {

// src: reasoned (the hash reads the vertex's key at +0x10)
struct Vertex {
    Vertex* m_prev;
    Vertex* m_next;
    hkUlong m_key;
};

// src: reasoned (the edges read three vertex pointers from +0x10)
struct Triangle {
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
};

// A triangle and the index of one of its edges.  src: PC_PDB_2019 (EdgeMatch::m_edge, 16 bytes)
struct Edge {
    static int next(int i) { return (9 >> (i << 1)) & 3; }

    Vertex* start() const { return m_triangle->m_vertices[m_index]; }
    Vertex* end() const { return m_triangle->m_vertices[next(m_index)]; }

    Triangle* m_triangle;
    int m_index;
};

}  // namespace hkgpIndexedMeshDefinitions

struct hkgpIndexedMesh {
    // An edge looking for its opposite: two edges match when they join the same vertices the other way round.
    // src: PC_PDB_2019
    struct EdgeMatch {
        static hkUint32 hashKeys(hkUlong a, hkUlong b) {
            hkUlong h;
            if (a < b) h = b * 0x1958e9 ^ a * 0x3442a5;
            else h = a * 0x1958e9 ^ b * 0x3442a5;
            return (hkUint32)h;
        }
        hkUint32 getHash() const { return hashKeys(m_edge.start()->m_key, m_edge.end()->m_key); }
        // An edge with no triangle matches any entry.
        bool operator==(const EdgeMatch& other) const {
            return !other.m_edge.m_triangle || (m_edge.start() == other.m_edge.end() && m_edge.end() == other.m_edge.start());
        }

        hkgpIndexedMeshDefinitions::Edge m_edge;
    };
};

namespace hkGeometryProcessing {

// src: PC_PDB_2019
template <typename T, typename ALLOCATOR>
class HashTable {
public:
    T* find(const T& value);

    hkArray<hkArray<T, ALLOCATOR>, ALLOCATOR> m_buckets;
    int m_numItems;
};

// src: PC_PDB_2019 0x14197c860
template <typename T, typename ALLOCATOR>
T* HashTable<T, ALLOCATOR>::find(const T& value) {
    hkArray<T, ALLOCATOR>& bucket = m_buckets[value.getHash() % m_buckets.getSize()];
    const int index = bucket.indexOf(value);
    return index == -1 ? 0 : &bucket[index];
}

template hkgpIndexedMesh::EdgeMatch* HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::find(const hkgpIndexedMesh::EdgeMatch&);

}  // namespace hkGeometryProcessing
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpIndexedMesh

// @f4 0x14197c960  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:46
namespace ns_hkGeometryProcessing_HashTable_find_hkgpIndexedMesh_EdgeMatch_int {
struct Triangle
{
    char pad[0x10];
    uint64_t m_vertices[3];
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
    static int Next(int i) { return (9 >> (i * 2)) & 3; }
    uint64_t Start() const { return m_triangle->m_vertices[m_index]; }
    uint64_t End() const { return m_triangle->m_vertices[Next(m_index)]; }
};

struct EdgeMatch
{
    Edge m_edge;
    bool operator==(const EdgeMatch& o) const
    {
        if (!o.m_edge.m_triangle)
            return true;
        return m_edge.Start() == o.m_edge.End() && m_edge.End() == o.m_edge.Start();
    }
};

struct hkArray_hkgpIndexedMesh_EdgeMatch
{
    EdgeMatch* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct HashTable
{
    hkArray_hkgpIndexedMesh_EdgeMatch* m_buckets;
    int m_buckets_m_size;
    int m_buckets_m_capacityAndFlags;
    int m_numItems;
    EdgeMatch* find(int hash, const EdgeMatch& value);
};

EdgeMatch* HashTable::find(int hash, const EdgeMatch& value)
{
    int bucketIndex = (int)((unsigned)hash % (unsigned)m_buckets_m_size);
    hkArray_hkgpIndexedMesh_EdgeMatch& bucket = m_buckets[bucketIndex];
    int index = -1;
    for (int i = 0; i < bucket.m_size; ++i)
    {
        if (bucket.m_data[i] == value)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
        return 0;
    return &bucket.m_data[index];
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpIndexedMesh_EdgeMatch_int

// @f4 0x14197cb60  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_indexOf {
struct Triangle
{
    char pad[0x10];
    uint64_t m_vertices[3];
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
    static int Next(int i) { return (9 >> (i * 2)) & 3; }
    uint64_t Start() const { return m_triangle->m_vertices[m_index]; }
    uint64_t End() const { return m_triangle->m_vertices[Next(m_index)]; }
};

struct EdgeMatch
{
    Edge m_edge;
    bool operator==(const EdgeMatch& o) const
    {
        if (!o.m_edge.m_triangle)
            return true;
        return m_edge.Start() == o.m_edge.End() && m_edge.End() == o.m_edge.Start();
    }
};

struct hkArrayBase_hkgpIndexedMesh_EdgeMatch
{
    EdgeMatch* m_data;
    int m_size;
    int m_capacityAndFlags;
    int indexOf(const EdgeMatch& t, int startIdx, int endIdx) const;
};

int hkArrayBase_hkgpIndexedMesh_EdgeMatch::indexOf(const EdgeMatch& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = m_size;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (m_data[i] == t)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_indexOf

// @f4 0x14197cc20  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:146
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpIndexedMesh {
// Havok geometry-processing types this unit needs, declared where the shared headers leave them out.
typedef int32_t hkInt32;
typedef uint32_t hkUint32;
typedef int64_t hkInt64;
typedef uint64_t hkUint64;

class hkMemoryAllocator;

// The heap allocator instance the mesh arrays reserve through.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

template <typename T, typename Allocator>
struct hkArray
{
	T* m_data;
	hkInt32 m_size;
	hkInt32 m_capacityAndFlags;

	T& operator[](int i) { return m_data[i]; }
	T& back() { return m_data[m_size - 1]; }

	void pushBack(const T& t)
	{
		if (m_size == (m_capacityAndFlags & 0x3fffffff))
		{
			hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, (int)sizeof(T));
		}
		T* element = m_data + m_size;
		m_size = m_size + 1;
		*element = t;
	}
};

namespace hkgpIndexedMeshDefinitions
{
	struct Vertex
	{
		hkUint64 m_next;
		hkUint64 m_prev;
		hkUint64 m_index;              // +0x10, what the vertex is identified by
	};

	struct Triangle
	{
		hkUint64 m_next;
		hkUint64 m_prev;
		Vertex* m_vertices[3];         // +0x10, one pointer per corner
	};

	struct Edge
	{
		Triangle* m_triangle;        // +0x00
		hkInt32 m_index;       // +0x08, the corner the edge leaves from
	};
}

namespace hkgpIndexedMesh
{
	// An edge of a triangle together with the triangle it came from.
	struct EdgeMatch
	{
		hkgpIndexedMeshDefinitions::Edge m_edge;

		// A match pairs an edge with the edge that runs the other way, so the hash of the
		// two end points must not depend on which of them is stored first.
		static hkUint64 getHash(const EdgeMatch& value)
		{
			const hkgpIndexedMeshDefinitions::Edge& edge = value.m_edge;
			const int index = edge.m_index;
			const hkgpIndexedMeshDefinitions::Vertex* vertexA = edge.m_triangle->m_vertices[index];
			const hkgpIndexedMeshDefinitions::Vertex* vertexB =
				edge.m_triangle->m_vertices[(int)(((hkInt64)0x9 >> (2 * index)) & 3)];
			const hkUint64 keyB = vertexB->m_index;
			const hkUint64 keyA = vertexA->m_index;
			if (keyA < keyB)
			{
				return (keyB * 0x1958e9) ^ (keyA * 0x3442a5);
			}
			return (keyA * 0x1958e9) ^ (keyB * 0x3442a5);
		}
	};
}

namespace hkGeometryProcessing
{
	template <typename T, typename Allocator>
	struct HashTable
	{
		hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
		hkInt32 m_numItems;

		T* insert(const T& value);
	};
}

// src: PC_PDB_2019 0x14197cc20
template <typename T, typename Allocator>
T* hkGeometryProcessing::HashTable<T, Allocator>::insert(const T& value)
{
	const hkUint32 hash = (hkUint32)T::getHash(value);
	++m_numItems;
	hkArray<T, Allocator>& bucket = m_buckets[hash % m_buckets.m_size];
	bucket.pushBack(value);
	return &bucket.back();
}

template struct hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpIndexedMesh

// @f4 0x14197cd00  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:57
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpIndexedMesh_EdgeMatch_int {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpIndexedMesh
{
    struct EdgeMatch
    {
        uint64_t unknown000;
        uint64_t unknown008;
    };
}

struct hkArray_hkgpIndexedMesh_EdgeMatch
{
    hkgpIndexedMesh::EdgeMatch* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct HashTable
{
    hkArray_hkgpIndexedMesh_EdgeMatch* m_buckets_m_data;
    uint32_t m_buckets_m_size;
    uint8_t unknown00c[4];
    uint32_t m_numItems;
    hkgpIndexedMesh::EdgeMatch* insert(int key, const hkgpIndexedMesh::EdgeMatch& value);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

hkgpIndexedMesh::EdgeMatch* HashTable::insert(int hash, const hkgpIndexedMesh::EdgeMatch& value)
{
    m_numItems++;
    int32_t index = static_cast<uint32_t>(hash) % m_buckets_m_size;
    hkArray_hkgpIndexedMesh_EdgeMatch* bucket = m_buckets_m_data + index;
    if (bucket->m_size == (bucket->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, bucket, 0x10);
    hkgpIndexedMesh::EdgeMatch* entry = bucket->m_data + bucket->m_size;
    bucket->m_size++;
    entry->unknown000 = value.unknown000;
    entry->unknown008 = value.unknown008;
    return bucket->m_data + (bucket->m_size - 1);
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpIndexedMesh_EdgeMatch_int

// @f4 0x14197ce50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_Triangle {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_Triangle

// @f4 0x14197ceb0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_Vertex {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_Vertex

// @f4 0x14197cf10  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Edge {
struct Edge
{
    uint64_t m_triangle;
    uint64_t unknown008;
};

struct hkArray_hkgpIndexedMeshDefinitions_Edge
{
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, hkArray_hkgpIndexedMeshDefinitions_Edge* array, int entrySize);

void hkArray_pushBack_hkgpIndexedMeshDefinitions_Edge(hkArray_hkgpIndexedMeshDefinitions_Edge* array, const Edge* e)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Edge));
    Edge* entry = array->m_data + array->m_size;
    if (entry != nullptr)
    {
        entry->m_triangle = e->m_triangle;
        entry->unknown008 = e->unknown008;
    }
    array->m_size++;
}
}   // namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Edge

// @f4 0x14197cf90  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:149
namespace ns_hkGeometryProcessing_HashTable_remove_hkgpIndexedMesh {
// src: PC_PDB_2019 0x14197cf90
struct hkgpIndexedMeshDefinitions {
    struct Vertex { void* m_next; void* m_prev; unsigned __int64 m_index; };
    struct Triangle { void* m_next; void* m_prev; Vertex* m_vertices[3]; };
    struct Edge { Triangle* m_triangle; int m_index; };
};
struct hkgpIndexedMesh {
    struct EdgeMatch {
        hkgpIndexedMeshDefinitions::Edge m_edge;
        unsigned __int64 getHash() const {
            unsigned __int64 a = m_edge.m_triangle->m_vertices[(9LL >> (2 * m_edge.m_index)) & 3]->m_index;
            unsigned __int64 b = m_edge.m_triangle->m_vertices[m_edge.m_index]->m_index;
            if (b < a) return a * 0x1958e9 ^ b * 0x3442a5; return b * 0x1958e9 ^ a * 0x3442a5;
        }
        bool operator==(const EdgeMatch& other) const {
            return !other.m_edge.m_triangle || (m_edge.m_triangle->m_vertices[m_edge.m_index] == other.m_edge.m_triangle->m_vertices[(9LL >> (2 * other.m_edge.m_index)) & 3] && m_edge.m_triangle->m_vertices[(9LL >> (2 * m_edge.m_index)) & 3] == other.m_edge.m_triangle->m_vertices[other.m_edge.m_index]);
        }
    };
};
struct hkGeometryProcessing {
    template<class VALUE, class ALLOCATOR> class HashTable {
    public:
        hkArray<hkArray<VALUE, ALLOCATOR>, ALLOCATOR> m_buckets;
        int m_numItems;
        void remove(const VALUE& value);
    };
};
// src: PC_PDB_2019 0x14197cf90
template<> void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(const hkgpIndexedMesh::EdgeMatch& value) {
    unsigned int hash = (unsigned int)value.getHash();
    --m_numItems;
    hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>& values = m_buckets[hash % m_buckets.getSize()];
    const int index = values.indexOf(value);
    if (index >= 0) values.removeAt(values.indexOf(value));
}


}   // namespace ns_hkGeometryProcessing_HashTable_remove_hkgpIndexedMesh

// @f4 0x14197d160  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:66
namespace ns_hkGeometryProcessing_HashTable_remove_hkgpIndexedMesh_EdgeMatch_int {
// hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int, const EdgeMatch&)
// src: PC_PDB_2019 0x14197d160 (function and parameter names)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl (HashTable, remove)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions, EdgeMatch)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (hkgpTopology::Edge: canBind, start, end)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl, Topology/hkgpTopology.h,
//      AbstractMesh/hkgpAbstractMesh.h (every line used from those files reads the same; hkgpIndexedMesh.h is only in the 2013.2.0 SDK)

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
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

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

        /// check if this edge can be bound to another
        __forceinline bool canBind(const Edge& edge) const { return ((!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()))); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
    };
};

struct hkGeometryProcessing
{
    /// A simple hash table providing fast value lookup
    template <typename ItemType, typename ContainerAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        /// lookup a bucket given an hash
        __forceinline hkArray<ItemType, ContainerAlloc>& lookupBucket(int hash) { return (m_buckets[((unsigned)hash) % m_buckets.getSize()]); }

        /// remove an item given an hash and a value
        void remove(int hash, const ItemType& value);

    public:
        hkArray<hkArray<ItemType, ContainerAlloc>, ContainerAlloc> m_buckets;
        int m_numItems;
    };
};

class hkgpIndexedMesh
{
public:
    typedef hkgpIndexedMeshDefinitions::Edge Edge;

    // Edge matching
    struct EdgeMatch
    {
        __forceinline bool operator==(const EdgeMatch& other) const { return (m_edge.canBind(other.m_edge)); }
        Edge m_edge;
    };
};

template <>
void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int hash, const hkgpIndexedMesh::EdgeMatch& value)
{
    --m_numItems;
    hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index >= 0)
        values.removeAt(values.indexOf(value));
}
}   // namespace ns_hkGeometryProcessing_HashTable_remove_hkgpIndexedMesh_EdgeMatch_int

// @f4 0x14197d3a0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:31
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeTriangle {
namespace hkgpIndexedMeshDefinitions
{
struct Vertex;
}

namespace hkgpIndexedMeshInternals
{

struct DefaultEdgeCollapseInterface
{
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Vertex* vertex);
};

// src: PC_PDB_2019 0x14197d3a0
void DefaultEdgeCollapseInterface::removeTriangle(hkgpIndexedMeshDefinitions::Vertex* vertex)
{
}

} // namespace hkgpIndexedMeshInternals
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeTriangle

// @f4 0x14197d3b0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:30
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeVertex {
namespace hkgpIndexedMeshDefinitions {
// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Vertex), 32 bytes
struct Vertex {
    uint8_t m_data[32];
};
}

namespace hkgpIndexedMeshInternals {
// src: PC_PDB_2019 (DefaultEdgeCollapseInterface), 8 bytes
class DefaultEdgeCollapseInterface {
public:
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* apVertex);
};
}

// The default collapse interface keeps no vertex state.
// src: PC_PDB_2019 0x14197d3b0
void hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::removeVertex(hkgpIndexedMeshDefinitions::Vertex* apVertex)
{
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeVertex

// @f4 0x14197d3c0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkgpIndexedMeshDefinitions {
struct LocalHashSlot;
struct LocalHashTable;
struct HashSlot;
struct HashTable;

struct hkResult
{
    uint32_t m_enum;
};

struct hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

hkResult* hkArray_reserve_hkgpIndexedMeshDefinitions(hkArray_hkgpIndexedMeshDefinitions_Triangle_ptr* table, hkResult* slot, int size)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>((HashSlot*)slot), &hkContainerHeapAllocator_s_alloc, reinterpret_cast<LocalHashTable*>((HashTable*)table), size, 8);
    }
    else
    {
        slot->m_enum = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkgpIndexedMeshDefinitions

// @f4 0x14197d440  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkgpIndexedMeshDefinitions {


class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkgpIndexedMeshDefinitions { struct Triangle; };



template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkResult reserveExactly(int size);
};

// src: PC_PDB_2019 0x14197d440
template <>
hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (this->getCapacity() < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(void*));
    return hkResult(HK_SUCCESS);
}
}   // namespace ns_hkArray_reserveExactly_hkgpIndexedMeshDefinitions

// @f4 0x14197d4a0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:24
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_numItems;

    void hkGeometryProcessing_HashTable_setBucketsCount_hkgpIndexedMesh(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount_hkgpIndexedMesh(int numBuckets) {
    m_buckets.clear();
    m_numItems = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}

// @f4 0x14197d640  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkgpIndexedMesh {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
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
    // src: PC_PDB_2019 0x14197d640
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpIndexedMesh
{
public:
    // A 16-byte edge match record.
    struct EdgeMatch
    {
        uint64_t unk00;
        uint64_t unk08;
    };
};

template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkgpIndexedMesh

// @f4 0x14197d810  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:29
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_validTriangleSet {
namespace hkgpIndexedMeshDefinitions {
// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Vertex), 32 bytes
struct Vertex {
    uint8_t m_data[32];
};

// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Triangle)
struct Triangle {
    uint8_t m_data[16];
};
}


namespace hkgpIndexedMeshInternals {
// src: PC_PDB_2019 (DefaultEdgeCollapseInterface), 8 bytes
class DefaultEdgeCollapseInterface {
public:
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles,
                                  const hkgpIndexedMeshDefinitions::Vertex* apVertexA,
                                  const hkgpIndexedMeshDefinitions::Vertex* apVertexB);
};
}

// Any triangle set is acceptable to the default interface.
// src: PC_PDB_2019 0x14197d810
bool hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles,
                                                                              const hkgpIndexedMeshDefinitions::Vertex* apVertexA,
                                                                              const hkgpIndexedMeshDefinitions::Vertex* apVertexB)
{
    return true;
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_validTriangleSet

// @f4 0x14197d820  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:106
namespace ns_hkgpAbstractMeshDefinitions_Triangle_vertex {
// src: PC_PDB_2019 0x14197d820

struct VertexBase
{
    int unk00;
    int unk04;
};

struct Vertex : VertexBase
{
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle
{
    __int64 m_next;
    __int64 m_prev;
    Vertex* m_vertices[1];
    Vertex* vertex(int i) const;
};

Vertex* Triangle::vertex(int i) const
{
    return m_vertices[i];
}
}   // namespace ns_hkgpAbstractMeshDefinitions_Triangle_vertex
