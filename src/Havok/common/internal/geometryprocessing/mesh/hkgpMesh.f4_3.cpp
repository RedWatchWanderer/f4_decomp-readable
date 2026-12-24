// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419474c0
namespace ns_hkgpMesh_Location_Region_hasCommonSuperset {
// src: PC_PDB_2019 0x1419474c0

// An array whose initial buffer comes from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkgpMeshBase
{
    typedef hkUlong Uid;

    struct Triangle
    {
        __forceinline Uid& link(int i) { return m_links[i]; }

        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        void* m_vertices[3];   // 10
        Uid m_links[3];        // 28
    };

    // A triangle side: the triangle and the side index (0-2), packed in a Uid as pointer plus index.
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned int i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(Uid uid)
        {
            m_index = static_cast<unsigned int>(uid & 3);
            m_triangle = reinterpret_cast<Triangle*>(uid & ~(Uid)3);
        }

        __forceinline static int prev(int i) { return (0x12 >> (i << 1)) & 3; }
        __forceinline Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        __forceinline Triangle* triangle() const { return m_triangle; }
        __forceinline bool isValid() const { return m_triangle != 0; }
        __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }
        __forceinline Edge prev() const { return Edge(m_triangle, prev(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }

        Triangle* m_triangle;   // 00
        unsigned int m_index;   // 08
    };
};

class hkgpMesh
{
public:
    struct Location
    {
        struct Region
        {
            enum eType
            {
                NONE,       // src: reasoned
                TRIANGLE,   // src: reasoned
                EDGE,       // src: reasoned
                VERTEX      // src: reasoned
            };

            static unsigned int hasCommonSuperset(const Region* const* regions, int numRegions);

            eType m_type;                  // 00
            hkgpMeshBase::Edge m_feature;  // 08
        };
    };
};

unsigned int hkgpMesh::Location::Region::hasCommonSuperset(const Region* const* regions, int numRegions)
{
    hkLocalArray<hkgpMeshBase::Triangle*> atoms(64);
    for (int i = 0; i < numRegions; ++i)
    {
        hkgpMeshBase::Edge edge = regions[i]->m_feature;
        switch (regions[i]->m_type)
        {
        case TRIANGLE:
            atoms.pushBack(edge.m_triangle);
            break;
        case EDGE:
            atoms.pushBack(edge.m_triangle);
            edge = edge.link();
            if (edge.isValid())
            {
                atoms.pushBack(edge.m_triangle);
            }
            break;
        case VERTEX:
            do
            {
                atoms.pushBack(edge.m_triangle);
                edge = edge.prev().link();
                if (!edge.isValid())
                {
                    break;
                }
            } while (edge != regions[i]->m_feature);
            break;
        }
    }
    for (int i = 0; i < numRegions; ++i)
    {
        if (atoms.indexOf(regions[i]->m_feature.triangle()) == -1)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkgpMesh_Location_Region_hasCommonSuperset

// @f4 0x141947820
namespace ns_hkgpMesh_ctor {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkgpMeshBase {
    struct Edge;
    struct Vertex;
    struct Triangle;
};

template <class Item>
struct hkgpMeshPool {
    struct Block;
    Block* m_blocks;
    Item* m_free;
    int m_numItems;

    hkgpMeshPool() : m_blocks(0), m_free(0), m_numItems(0) {}
};

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual void reset() = 0;

protected:
    hkgpMeshPool<Vertex> m_vertices;
    hkgpMeshPool<Triangle> m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator> {
public:
    class IConvexOverlap;

    hkgpMesh();
    virtual ~hkgpMesh();
    virtual void reset();

private:
    struct TriangleTree {
        struct Node {
            hkAabb m_bounds;
            unsigned char nodeLinks[32];
        };

        hkArray<Node> m_nodes;
        Node* m_root;
        Node* m_free;
        unsigned __int64 m_numLeaves;

        __forceinline TriangleTree() : m_root(0)
        {
            m_nodes._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
            m_root = 0;
            m_numLeaves = 0;
            m_free = 0;
        }

        static void* operator new(hk_size_t size) throw()
        {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            return router->heap().blockAlloc(static_cast<int>(size));
        }
    };

    const IConvexOverlap* m_iconvexoverlap;
    TriangleTree* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

extern const hkgpMesh::IConvexOverlap gIConvexOverlapImpl;

// src: PC_PDB_2019 0x141947820
hkgpMesh::hkgpMesh()
    : m_convexHull(0), m_epsMinEdgeSqLength(1.0e-10f), m_epsMinTwiceTriangleArea(8.660254e-11f)
{
    m_iconvexoverlap = &gIConvexOverlapImpl;
    m_trianglesTree = new TriangleTree;
    reset();
}
}   // namespace ns_hkgpMesh_ctor

// @f4 0x1419535e0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_fixTJunctions {
#define g_vectorfConstants g_vectorfConstants_2

template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct hkgpMeshBase {
  struct Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *tri, int index) : m_triangle(tri), m_index(index) {}
    bool isNaked() const {
      return !(m_triangle->m_links[int(m_index)] & ~hkUlong(3));
    }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *end() const {
      return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3];
    }
    Edge prev() const { return Edge(m_triangle, (18 >> (m_index << 1)) & 3); }
  };
};
namespace hkgpMeshInternals {
struct SimpleCollector {
  hkArray<hkgpMeshBase::Triangle *> m_triangles;
};
} // namespace hkgpMeshInternals
namespace hkcdDynamicTree {
struct DynamicStoragePtr;
template <class Storage> struct Tree {};
} // namespace hkcdDynamicTree
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TrianglesTree;
namespace hkcdTreeQueriesStacks {
template <int N, class Value> struct Dynamic {
  hkLocalArray<Value> m_stack;
  __forceinline Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Options>
struct hkcdTreeQueries {
  template <class Collector> struct AabbOverlapsWithEarlyExitWrapper {
    Collector &m_query;
    int m_continue;
    hkAabb m_aabb;
  };
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Collector>
  static __forceinline void aabbOverlaps(const Tree &tree, const hkAabb &aabb,
                                         Collector &collector) {
    AabbOverlapsWithEarlyExitWrapper<Collector> query = {collector, 1, aabb};
    Stack<N, hkUlong> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
extern const char string_1616[];
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkGeometryProcessing {
public:
  static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &,
                                                      const hkVector4f &,
                                                      const hkVector4f &,
                                                      hkSimdFloat32 &);
};
template <class Item> struct MeshList {
  void *m_allocator;
  Item *m_first;
  int m_size;
};
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
protected:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
};
class hkgpMesh
    : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                              hkgpMeshBase::Triangle,
                              hkContainerHeapAllocator> {
  typedef hkgpMeshBase::Triangle Triangle;
  typedef hkgpMeshBase::Edge Edge;
  typedef hkgpMeshBase::Vertex Vertex;
  const void *m_iconvexoverlap;
  void *m_trianglesTree;
  hkArray<hkVector4f> m_randSamples, m_planes;
  hkArray<Triangle *> m_planeRoots;
  void *m_convexHull;
  bool m_hasErrors, m_hasPerVertexNormals;

public:
  void rebuildTrianglesTree(float);
  Edge splitEdge(Edge, Vertex *, bool);
  void fixBindings();
  void fixTJunctions(float maxDistanceToEdgeR, bool report);
};
// src: PC_PDB_2019 0x1419535e0
void hkgpMesh::fixTJunctions(float maxDistanceToEdgeR, bool report) {
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << string_1616;
    hkError_messageWarning(0xbdc2708e, assertBuf,
                  "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2789);
  }
  hkSimdFloat32 maxDistanceToEdge =
      hkSimdFloat32::fromFloat(maxDistanceToEdgeR);
  hkSimdFloat32 maxDistanceSquared = maxDistanceToEdge * maxDistanceToEdge;
  int numFixed = 0;
  rebuildTrianglesTree(0);
  bool changed;
  do {
    changed = false;
    for (Triangle *tri = m_triangles.m_first; tri; tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        Edge e(tri, i);
        if (e.isNaked()) {
          const hkVector4f &start = e.start()->m_position;
          hkgpMeshInternals::SimpleCollector triangles;
          hkAabb bounds(start, start);
          bounds.includePoint(e.end()->m_position);
          bounds.expandBy(maxDistanceToEdge + maxDistanceToEdge);
          MeshQueries::aabbOverlaps(
              *static_cast<const TrianglesTree *>(m_trianglesTree), bounds,
              triangles);
          for (int j = 0; j < triangles.m_triangles.getSize() && !changed;
               ++j) {
            Triangle *other = triangles.m_triangles[j];
            if (other != tri) {

              for (int k = 0; k < 3; ++k) {
                Edge otherEdge(other, k);
                if (otherEdge.isNaked() || otherEdge.prev().isNaked()) {
                  Vertex *vertex = other->m_vertices[k];
                  const hkVector4f &p = vertex->m_position;
                  if (p.distanceToSquared(e.start()->m_position)
                          .isGreater(maxDistanceSquared) &&
                      p.distanceToSquared(e.end()->m_position)
                          .isGreater(maxDistanceSquared)) {
                    hkSimdFloat32 toi;
                    hkSimdFloat32 sqDistance =
                        hkGeometryProcessing::squaredDistanceFromPointToLine(
                            p, e.start()->m_position, e.end()->m_position, toi);

                    if (toi.isGreater(
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        toi.isLess(
                            hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        sqDistance.isLessEqual(maxDistanceSquared)) {
                      splitEdge(e, vertex, false);
                      rebuildTrianglesTree(0);
                      changed = true;
                      ++numFixed;
                      break;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } while (changed);
  if (report && numFixed) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "T-Junctions fixed: " << numFixed;
      hkError::messageReport(-1, reportBuf,
                             "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2847);
    }
    fixBindings();
    m_hasPerVertexNormals = false;
  }
}
}   // namespace ns_hkgpMesh_fixTJunctions
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141953b00
namespace ns_hkgpMesh_fixBindings {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  bool canBind(const Edge& b) const {
    return !b.m_triangle || (start() == b.m_triangle->m_vertices[(hkLong(9) >> (b.m_index*2)) & 3] &&
      m_triangle->m_vertices[(hkLong(9) >> (m_index*2)) & 3] == b.start());
  }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
};
class hkgpMesh : public hkgpMeshBase {
  char m_vertexStorage[48];
  Triangle* m_triangles;
  char m_meshState[81];
  bool m_hasPerVertexNormals;
public:
  void fixBindings();
};
// src: PC_PDB_2019 0x141953b00
void hkgpMesh::fixBindings() {
  hkArray<Edge> nakedEdges;
  int numFixed = 0;
  nakedEdges.reserve(1024);
  for (Triangle* tri = m_triangles; tri; tri = tri->m_prev) {
    for (int i = 0; i < 3; ++i) {
      if (!Edge(tri,i).link().m_triangle) nakedEdges.pushBack(Edge(tri,i));
    }
  }
  int count = nakedEdges.getSize();
  for (int i = 0; i < nakedEdges.getSize(); ++i) {
    for (int j = i + 1; j < nakedEdges.getSize(); ++j) {
      Edge& a = nakedEdges[i];
      Edge& b = nakedEdges[j];
      if (a.canBind(b)) {
        a.m_triangle->m_links[int(a.m_index)] = hkUlong(b.m_triangle) + b.m_index;
        if (b.m_triangle) b.m_triangle->m_links[int(b.m_index)] = hkUlong(a.m_triangle) + a.m_index;
        nakedEdges.removeAt(j);
        ++numFixed;
        --i;
        break;
      }
    }
  }
  if (count) {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Naked edges found: " << count << " fixed:" << (numFixed * 2);
    hkError::messageReport(-1,reportBuf,"GeometryProcessing\\Mesh\\hkgpMesh.cpp",2881);
  }
  m_hasPerVertexNormals = false;
}
}   // namespace ns_hkgpMesh_fixBindings
