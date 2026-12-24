// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141949910
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpMesh_simplify {
// The SSE constants are shared within this Havok unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const hkSimdFloat32 g_vectorfConstants_35_m128_f32_0; // Float epsilon, broadcast to four lanes.

struct hkgpMeshBase
{
    struct MeshVertex
    {
        MeshVertex* m_next;
        MeshVertex* m_previous;
        char m_geometryPrefix[0x10];
        hkVector4f m_position;
        char m_attributes[0x24];
        int m_tag;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        MeshVertex* m_vertices[3];
        // Each link packs the adjacent triangle pointer and its edge index in the low two bits.
        hkUlong m_links[3];
    };

    struct Edge;
};

namespace hkgpTopology
{
template<class MeshBase, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef typename MeshBase::Edge MeshEdge;

    Edge() {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong packed)
    {
        m_index = int(packed) & 3;
        m_triangle = linkedTriangle(packed);
    }

    // Two bits per edge encode the cycles 1, 2, 0 and 2, 0, 1.
    static hkLong nextIndex(int index) { return (hkLong(9) >> (index * 2)) & 3; }
    static int nextLinkIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    VertexHandle end() const { return m_triangle->m_vertices[nextIndex(m_index)]; }
    hkUlong link() const { return m_triangle->m_links[m_index]; }
    MeshEdge next() const { return MeshEdge(m_triangle, nextLinkIndex(m_index)); }
    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    Triangle* adjacentTriangle() const { return linkedTriangle(link()); }
    bool isValid() const { return m_triangle != 0; }

    MeshEdge inverse() const { return MeshEdge(link()); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        hkUlong neighbor = link();
        return MeshEdge(linkedTriangle(neighbor), nextLinkIndex(int(neighbor & 3)));
    }

    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    template<class Operation>
    __forceinline void applyFan(Operation& operation) const
    {
        const MeshEdge first(m_triangle, m_index);
        MeshEdge edge = first;
        do
        {
            operation(edge);
            const MeshEdge next = edge.nextAroundStart();
            edge = next;
            if (!next.isValid() || next.key() == first.key())
                break;
        } while (true);

        if (!edge.isValid())
        {
            for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
            {
                operation(edge);
            }
        }
    }

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*> Base;

    Edge() {}
    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong packed) : Base(packed) {}
};

class hkgpMesh : public hkReferencedObject
{
public:
    struct SimplifyConfig
    {
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_maxAreaChange;
    };

    void simplify(const SimplifyConfig& config);
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);
    void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
    int removeOrphanVertices();
    void invalidateConvexHull();
    void setVerticesTag(int tag);

private:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;
    typedef hkgpMeshBase::MeshVertex Vertex;

    struct FanEdgeCollector
    {
        __forceinline void operator()(const Edge& edge)
        {
            m_edges.pushBack(edge);
        }

        __forceinline void setVerticesTag(int tag) const
        {
            for (int i = 0; i < m_edges.getSize(); ++i)
                m_edges[i].end()->m_tag = tag;
        }

        hkInplaceArray<Edge, 16> m_edges;
    };

    struct CollapseMetric
    {
        __forceinline void operator()(Edge edge)
        {
            Triangle* triangle = edge.m_triangle;
            m_oldArea.add(triangleArea2(triangle));
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            hkSimdFloat32 newArea = triangleArea2(triangle);
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(g_vectorfConstants_35_m128_f32_0))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
        }

        static __forceinline hkSimdFloat32 triangleArea2(const Triangle* triangle)
        {
            hkVector4f sideA, sideB, normal;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            return normal.length<3>();
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };

    Vertex* m_lastVertex;
    Vertex* m_vertices;
    int m_vertexCount;
    Triangle* m_lastTriangle;
    Triangle* m_triangles;
};

static_assert(sizeof(hkgpMeshBase::Edge) == 0x10, "edge layout");
static_assert(offsetof(hkgpMeshBase::Triangle, m_links) == 0x28, "triangle link layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_position) == 0x20, "vertex position layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_tag) == 0x54, "vertex tag layout");
static_assert(sizeof(hkgpMesh::SimplifyConfig) == 0x20, "simplify configuration layout");

// src: PC_PDB_2019 0x141949910
void hkgpMesh::simplify(const SimplifyConfig& config)
{
    bool changed;
    do
    {
        Triangle* triangle = m_triangles;
        changed = false;
        while (triangle)
        {
            Triangle* nextTriangle = triangle->m_next;
            for (int i = 0; i < 3; ++i)
            {
                const Edge edge(triangle, i);
                const Edge inverse = edge.inverse();
                if (!edge.adjacentTriangle())
                    continue;

                CollapseMetric metric;
                metric.m_mesh = this;
                metric.m_position = edge.end()->m_position;
                metric.m_oldArea = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
                metric.m_newArea = metric.m_oldArea;
                metric.m_minNormalDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                edge.applyFan(metric);

                if (metric.m_minNormalDot.isLess(config.m_minNormalDot))
                    continue;
                hkSimdFloat32 areaChange;
                areaChange.setAbs(metric.m_oldArea - metric.m_newArea);
                if (areaChange.isGreater(config.m_maxAreaChange))
                    continue;

                // Keep boundary vertices intact: the start vertex must have a closed fan.
                FanEdgeCollector startFan;
                edge.applyFan(startFan);
                bool closed = true;
                const int edgeCount = startFan.m_edges.getSize();
                for (hkLong j = 0; j < edgeCount; ++j)
                {
                    const Edge& spoke = startFan.m_edges.begin()[j];
                    if (!spoke.adjacentTriangle() || !spoke.next().adjacentTriangle())
                    {
                        closed = false;
                        break;
                    }
                }
                if (!closed)
                    continue;

                FanEdgeCollector endFan;
                inverse.applyFan(endFan);
                // A tag of three identifies a neighbor common to the two endpoint fans.
                startFan.setVerticesTag(0);
                endFan.setVerticesTag(0);
                for (int j = 0; j < startFan.m_edges.getSize(); ++j)
                    ++startFan.m_edges[j].end()->m_tag;
                for (int j = 0; j < endFan.m_edges.getSize(); ++j)
                    endFan.m_edges[j].end()->m_tag += 2;

                int sharedVertices = 0;
                const int startFanSize = startFan.m_edges.getSize();
                for (int j = 0; j < startFanSize; ++j)
                {
                    if (startFan.m_edges[j].end()->m_tag == 3)
                        ++sharedVertices;
                }
                if (sharedVertices == 2)
                {
                    // Both triangles incident to this edge are about to be removed.
                    if (nextTriangle == triangle || nextTriangle == inverse.m_triangle)
                        nextTriangle = edge.next().adjacentTriangle();
                    collapseEdge(edge, false);
                    changed = true;
                    break;
                }
            }
            triangle = nextTriangle;
        }
    } while (changed);

    removeOrphanVertices();
    invalidateConvexHull();
    setVerticesTag(-1);
}
}   // namespace ns_hkgpMesh_simplify
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14194ab40
namespace ns_hkgpMesh_clone {
extern void *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(void *);
extern void *hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle(void *, void *);
namespace hkgpMeshBase {
struct VertexPool;
struct MeshVertex;
struct BaseVertex {
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
  BaseVertex &operator=(const BaseVertex &v) {
    v.m_source.store<4, HK_IO_BYTE_ALIGNED>(&m_source(0));
    v.m_position.store<4, HK_IO_BYTE_ALIGNED>(&m_position(0));
    v.m_normal.store<4, HK_IO_BYTE_ALIGNED>(&m_normal(0));
    v.m_data.store<4, HK_IO_BYTE_ALIGNED>(&m_data(0));
    m_refs = v.m_refs;
    m_tag = v.m_tag;
    return *this;
  }
};
struct ListNode {
  MeshVertex *next, *previous;
};
struct MeshVertex : ListNode {
  BaseVertex payload;
  VertexPool *owner;
};
struct VertexPool {
  char storage[0xe00];
  MeshVertex *freeList;
  void *next, *previous;
  int count;
};
struct VertexList {
  VertexPool *pool;
  MeshVertex *head;
  int size;
  __forceinline MeshVertex *allocate(const MeshVertex &v) {
    VertexPool *p = pool;
    if (!p || !p->freeList)
      p = static_cast<VertexPool *>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(this));
    if (p) {
      MeshVertex *n = p->freeList;
      p->freeList = n->next;
      n->owner = p;
      ++p->count;
      n->payload = v.payload;
      n->previous = 0;
      n->next = head;
      if (head)
        head->previous = n;
      ++size;
      head = n;
      return n;
    }
    return 0;
  }
};
struct Triangle {
  Triangle *next, *previous;
  MeshVertex *vertices[3];
  hkUlong links[3];
};
struct Edge {
  Triangle *triangle;
  unsigned index;

  Edge(Triangle *t = 0, int i = 0) : triangle(t), index(i) {}
  explicit Edge(hkUlong tag) {
    index = unsigned(tag) & 3;
    triangle = reinterpret_cast<Triangle *>(tag & ~hkUlong(3));
  }
  bool isBound() const {
    return (triangle->links[int(index)] & ~hkUlong(3)) != 0;
  }
  hkUlong tag() const { return hkUlong(triangle) + unsigned(index); }
  void bind(const Edge &other) const {
    triangle->links[int(index)] = other.tag();
    if (other.triangle)
      other.triangle->links[int(other.index)] = tag();
  }
};
struct TriangleList {
  void *pool;
  Triangle *head;
  int size;
};
} // namespace hkgpMeshBase
using namespace hkgpMeshBase;
extern unsigned hkgpTopology_Edge_local_static_guard_2;
extern Edge hkgpTopology_Edge_e_2;
class hkgpMesh : public hkReferencedObject {
  VertexList m_vertices;
  TriangleList m_triangles;
  void *m_iconvexoverlap;
  char meshData[0x50];

public:
  static void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  hkgpMesh();
  hkgpMesh *clone() const;
};
// src: PC_PDB_2019 0x14194ab40
hkgpMesh *hkgpMesh::clone() const {
  hkgpMesh *copy = new hkgpMesh;
  hkPointerMap<MeshVertex *, MeshVertex *> vertices;
  copy->m_iconvexoverlap = m_iconvexoverlap;
  for (MeshVertex *v = m_vertices.head; v; v = v->next) {
    vertices.insert(v, copy->m_vertices.allocate(*v));
  }
  hkPointerMap<hkUlong, hkUlong> edges;
  for (Triangle *t = m_triangles.head; t; t = t->next) {
    Triangle *n = static_cast<Triangle *>(hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle(&copy->m_triangles, t));
    for (int i = 0; i < 3; ++i)
      n->vertices[i] = vertices.getWithDefault(t->vertices[i], 0);
    for (int i = 0; i < 3; ++i) {
      Edge src(t, i), dst(n, i);
      if (!(t->links[int(src.index)] & ~hkUlong(3))) {
        if (!(hkgpTopology_Edge_local_static_guard_2 & 1)) {
          hkgpTopology_Edge_local_static_guard_2 |= 1;
          hkgpTopology_Edge_e_2.triangle = 0;
          hkgpTopology_Edge_e_2.index = 0;
        }
        dst.bind(hkgpTopology_Edge_e_2);
      } else {
        Edge other(t->links[int(src.index)]);
        Edge match(edges.getWithDefault(other.tag(), 0));
        if (match.triangle) {
          dst.bind(match);
          edges.remove(src.tag());
        } else
          edges.insert(src.tag(), dst.tag());
      }
    }
  }
  return copy;
}
}   // namespace ns_hkgpMesh_clone

// @f4 0x14194b100
namespace ns_hkgpMesh_rebuildConvexHull {
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkUint16 m_flags;
        hkReal m_minCosAngle;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_useOriginalPositions;
        bool m_sortInputs;
        bool m_simplify;
        bool m_keepCollinearPoints;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkVector4f* positions, int count, const BuildConfig& config);
    int getDimensions() const;

private:
    struct UserObject;

    class hkgpConvexHullImpl* m_impl;
    void* m_userData;
    UserObject* m_userObject;

public:
    void* operator new(hk_size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }

    void operator delete(void* memory, hk_size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};

class hkgpMesh : public hkReferencedObject
{
public:
    void invalidateConvexHull();
    int fetchPositions(hkArray<hkVector4f>& positions) const;
    bool rebuildConvexHull();

private:
    struct Vertex;
    struct Triangle;

    template <class Element>
    struct List
    {
        Element* m_first;
        Element* m_last;
        int m_size;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    void* m_material;
    void* m_tree;
    hkArray<void*> m_auxiliaryData[3];
    hkgpConvexHull* m_convexHull;
};

// src: PC_PDB_2019 0x14194b100
bool hkgpMesh::rebuildConvexHull()
{
    invalidateConvexHull();
    if (m_vertices.m_size > 3) {
        hkgpConvexHull::BuildConfig config;
        config.m_buildIndices = true;
        config.m_buildMassProperties = true;
        m_convexHull = new hkgpConvexHull;

        hkArray<hkVector4f> positions;
        fetchPositions(positions);
        m_convexHull->build(positions.begin(), positions.getSize(), config);
        if (m_convexHull->getDimensions() != 3) {
            delete m_convexHull;
            m_convexHull = 0;
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkgpMesh_rebuildConvexHull

// @f4 0x14194b7a0
namespace ns_hkgpMesh_appendToGeometry {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh
{
public:
    struct Vertex
    {
        Vertex* m_next;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        Triangle* m_next;
        uint64_t unk08;
        Vertex* m_vertices[3];
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        int m_material;
    };

    void appendToGeometry(hkGeometry& geom, bool flipOrientation) const; // src: PC_PDB_2019 0x14194b7a0

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Vertex* m_vertices;
    int m_numVertices;
    uint32_t unk24;
    uint64_t unk28;
    Triangle* m_triangles;
    int m_numTriangles;
};

// src: PC_PDB_2019 0x14194b7a0
void hkgpMesh::appendToGeometry(hkGeometry& geom, bool flipOrientation) const
{
    if (m_numTriangles > 0)
    {
        const int baseVertexIndex = geom.m_vertices.getSize();
        hkVector4f* vertices = geom.m_vertices.expandBy(m_numVertices);
        hkGeometry::Triangle* triangles = geom.m_triangles.expandBy(m_numTriangles);
        hkPointerMap<const Vertex*, int> indices;
        indices.reserve(m_numVertices + 1);
        for (const Vertex* v = m_vertices; v; v = v->m_next)
        {
            indices.insert(v, indices.getSize() + baseVertexIndex);
            *vertices++ = v->m_position;
        }
        for (const Triangle* t = m_triangles; t; t = t->m_next)
        {
            triangles->m_a = indices.getWithDefault(t->m_vertices[0], -1);
            triangles->m_b = indices.getWithDefault(t->m_vertices[1], -1);
            triangles->m_c = indices.getWithDefault(t->m_vertices[2], -1);
            triangles->m_material = t->m_material;
            if (flipOrientation)
            {
                int tmp = triangles->m_b;
                triangles->m_b = triangles->m_c;
                triangles->m_c = tmp;
            }
            ++triangles;
        }
    }
}
}   // namespace ns_hkgpMesh_appendToGeometry

// @f4 0x14194f000
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_buildPlaneIndices {
#define g_vectorfConstants g_vectorfConstants_2

// src: RTTI hkgpMeshBase template arguments; triangle list and plane layouts from mesh routines.
class hkgpMeshBase
{
public:
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        struct Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
        int m_planeIndex;
        int m_material;
    };

    struct Edge
    {
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkReferencedObject, public hkgpMeshBase
{
public:
    int buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials);
    void fetchAreaSortedTriangles(hkArray<Triangle*>& triangles, bool resetPlaneIndices) const;

private:
    char m_vertexList[0x18];
    struct
    {
        void* m_pool;
        Triangle* m_head;
        int m_size;
    } m_triangles;
    char m_meshState[0x20];
    hkArray<hkVector4f> m_planes;
    hkArray<Triangle*> m_planeTriangles;
};

// src: PC_PDB_2019 0x14194f000
int hkgpMesh::buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials)
{
    m_planes.clear();
    m_planeTriangles.clear();
    if (m_triangles.m_size == 0)
    {
        return 0;
    }

    hkArray<Triangle*> triangles;
    fetchAreaSortedTriangles(triangles, true);
    hkArray<Edge> pending;
    const hkSimdFloat32 minNormalDot = hkSimdFloat32::fromFloat(normalThreshold);
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(distanceThreshold);

    for (int triangleIndex = 0; triangleIndex < triangles.getSize(); ++triangleIndex)
    {
        Triangle* triangle = triangles[triangleIndex];
        if (triangle->m_planeIndex >= 0)
        {
            continue;
        }
        if (triangle->m_plane.isNormalized<3>(1e-4f))
        {
            hkVector4f plane;
            plane.load<4>(&triangle->m_plane(0));
            triangle->m_planeIndex = m_planes.getSize();
            pending.clear();
            const Edge firstEdge(triangle, 0);
            pending.pushBack(firstEdge);
            pending.pushBack(Edge(triangle, 1));
            pending.pushBack(Edge(triangle, 2));
            m_planes.pushBack(plane);
            m_planeTriangles.pushBack(triangle);

            while (pending.getSize() != 0)
            {
                const Edge& edge = pending[pending.getSize() - 1];
                const hkUlong link = edge.m_triangle->m_links[edge.m_index];
                pending.popBack();
                const int neighborEdge = static_cast<int>(link & 3);
                Triangle* neighbor = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                if (neighbor && neighbor->m_planeIndex == -1 &&
                    (!matchMaterials || neighbor->m_material == triangle->m_material))
                {
                    if (plane.dot<3>(neighbor->m_plane).isGreaterEqual(minNormalDot))
                    {
                        hkSimdFloat32 distance;
                        distance.setAbs(plane.getComponent<3>() - neighbor->m_plane.getComponent<3>());
                        if (!distance.isGreater(maxDistance))
                        {
                            neighbor->m_planeIndex = triangle->m_planeIndex;
                            const int edgeShift = 2 * neighborEdge;
                            pending.pushBack(Edge(neighbor, (0x09 >> edgeShift) & 3));
                            pending.pushBack(Edge(neighbor, (0x12 >> edgeShift) & 3));
                        }
                    }
                }
            }
        }
    }
    return m_planes.getSize();
}
}   // namespace ns_hkgpMesh_buildPlaneIndices
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141951510
namespace ns_hkgpMesh_bindEdge {
// src: PC_PDB_2019 mesh types; reasoned names for the linked lists and tagged adjacency.
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        static int nextIndex(int index)
        {
            // Two bits per index encode the successor sequence 1, 2, 0.
            return static_cast<int>((hkLong(9) >> (index << 1)) & 3);
        }

        bool isNaked() const
        {
            return (m_triangle->m_links[m_index] & ~hkUlong(3)) == 0;
        }

        Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex(m_index)];
        }

        void bind(const Edge& other) const
        {
            if (m_triangle)
            {
                m_triangle->m_links[m_index] =
                    reinterpret_cast<hkUlong>(other.m_triangle) + static_cast<hkUint32>(other.m_index);
            }
        }
    };
};

// src: PC_PDB_2019 mesh base; reasoned names for the pool-backed lists.
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
protected:
    virtual ~hkgpAbstractMesh();

    template <class Item>
    struct List
    {
        struct Pool;
        Pool* m_pools;
        Item* m_freeItems;
        Item* m_head;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
};

// src: PC_PDB_2019
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                      hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    bool bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch);
};

// src: PC_PDB_2019 0x141951510
bool hkgpMesh::bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch)
{
    const int sourceIndex = edge.m_index;
    hkgpMeshBase::Triangle* const sourceTriangle = edge.m_triangle;
    const hkBool requireNaked(onlyToNaked);
    if ((sourceTriangle->m_links[sourceIndex] & ~hkUlong(3)) == 0)
    {
        hkgpMeshBase::Vertex* start = sourceTriangle->m_vertices[sourceIndex];
        hkgpMeshBase::Vertex* end = sourceTriangle->m_vertices[hkgpMeshBase::Edge::nextIndex(sourceIndex)];
        hkgpMeshBase::Triangle* triangle = m_triangles.m_head;
        if (triangle)
        {
            do
            {
                int index = 0;
                do
                {
                    const hkgpMeshBase::Edge opposite = {triangle, index};
                    if ((!requireNaked || opposite.isNaked()) && opposite.end() == start && opposite.start() == end)
                    {
                        opposite.bind(edge);
                        edge.bind(opposite);
                        return true;
                    }
                } while (++index < 3);
                triangle = triangle->m_next;
            } while (triangle);
        }
        if (mustMatch)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unmatched edge";
            if (hkError::messageError(0x1fb636c8, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2469))
            {
                __debugbreak();
            }
        }
        return false;
    }
    return true;
}
}   // namespace ns_hkgpMesh_bindEdge

// @f4 0x141955010
namespace ns_hkgpMesh_enumerateTriangleOverlaps {
namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int count, hkAabb& bounds);
}

hkUint32 hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct hkgpMeshBase
{
    struct MeshVertex
    {
        unsigned char m_vertexLinks[0x20];
        hkVector4f m_position;
    };

    struct Triangle
    {
        unsigned char m_triangleLinks[0x10];
        MeshVertex* m_vertices[3];
    };
};

namespace hkgpMeshInternals
{
struct SimpleCollector : hkArray<hkgpMeshBase::Triangle*>
{
};
}

namespace hkcdDynamicTree
{
struct DynamicStoragePtr;
template <typename Storage> struct Tree;
}

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        T* buffer = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = buffer;
        m_localData = buffer;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localData, m_initialCapacity);
    }

private:
    T* m_localData;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
    template <int MinCapacity, typename T>
    struct Dynamic : hkLocalArray<T>
    {
        explicit __forceinline Dynamic(int capacity)
            : hkLocalArray<T>(capacity > MinCapacity ? capacity : MinCapacity)
        {
        }

        __forceinline ~Dynamic() {}
    };
}

template <template <int, typename> class StackPolicy, int StackCapacity, int Options>
struct hkcdTreeQueries
{
    template <typename Collector>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, Collector& collector)
        {
            m_aabb = aabb;
            m_collector = &collector;
            m_continue = 1;
        }

        Collector* m_collector;
        hkBool32 m_continue;
        hkAabb m_aabb;
    };

    template <typename Tree, typename Stack, typename Visitor>
    static void unary(const Tree& tree, Stack& stack, Visitor& visitor);

    template <typename Tree, typename Collector>
    static __forceinline void aabbOverlapsWithEarlyExit(const Tree& tree, const hkAabb& aabb, Collector& collector)
    {
        AabbOverlapsWithEarlyExitWrapper<Collector> visitor(aabb, collector);
        StackPolicy<StackCapacity, hkUint64> stack(StackCapacity);
        unary(tree, stack, visitor);
    }
};

class hkgpMesh
{
public:
    void enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                   hkArray<hkgpMeshBase::Triangle*>& overlaps) const;

private:
    unsigned char m_meshBase[0x48];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>* m_trianglesTree;
};

static inline void copyPosition(const hkVector4f& source, hkVector4f& destination)
{
    const hkQuadFloat32 value = _mm_load_ps(source.getQuad().m128_f32);
    _mm_store_si128(reinterpret_cast<__m128i*>(&destination.getQuad()), _mm_castps_si128(value));
}

// src: PC_PDB_2019 0x141955010
void hkgpMesh::enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                       hkArray<hkgpMeshBase::Triangle*>& overlaps) const
{
    hkVector4f query[3];
    copyPosition(a, query[0]);
    copyPosition(b, query[1]);
    copyPosition(c, query[2]);
    hkAabb bounds;
    hkgpMeshInternals::SimpleCollector candidates;
    hkAabbUtil::calcAabb(query, 3, bounds);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(*m_trianglesTree, bounds,
                                                                                  candidates);

    for (int i = 0; i < candidates.getSize(); ++i) {
        hkVector4f triangle[3];
        copyPosition(candidates[i]->m_vertices[0]->m_position, triangle[0]);
        copyPosition(candidates[i]->m_vertices[1]->m_position, triangle[1]);
        copyPosition(candidates[i]->m_vertices[2]->m_position, triangle[2]);
        if (hkcdIntersectTriangleTriangle(query, triangle)) {
            overlaps.pushBack(candidates[i]);
        }
    }
}
}   // namespace ns_hkgpMesh_enumerateTriangleOverlaps

// @f4 0x1419552b0
namespace ns_hkgpMesh_checkTriangleOverlap {
// hkLocalArray: an hkArray whose first buffer comes from the memory router's
// stack allocator.  // src: PDB 1.10.155
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkgpMeshInternals
{
    // Tests whether a triangle overlaps the mesh's triangle tree.
    struct TriangleOverlap
    {
        int m_found;
        hkVector4f m_vertices[3];
    };
}

// Wraps a query functor so the tree walk stops at the first hit.
template <typename Query>
struct AabbOverlapsWithEarlyExitWrapper
{
    Query* m_query;
    hkBool32 m_continue;
    hkAabb m_aabb;
};

namespace hkAabbUtil
{
    void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabb);
}

extern "C" void hkcdTreeQueries_unary_hkgpMesh_3(const void* tree, void* stack, void* query);

class hkgpMesh
{
public:
    unsigned int checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const;

private:
    unsigned char m_baseClass[0x48];
    const void* m_trianglesTree;   // 0x48
};

// src: PC_PDB_2019 0x1419552b0
unsigned int hkgpMesh::checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const
{
    hkgpMeshInternals::TriangleOverlap overlap;
    hkAabb aabb;
    AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap> query;

    overlap.m_found = 0;
    overlap.m_vertices[0] = a;
    overlap.m_vertices[1] = b;
    overlap.m_vertices[2] = c;
    hkAabbUtil::calcAabb(overlap.m_vertices, 3, aabb);

    query.m_aabb = aabb;
    query.m_query = &overlap;
    query.m_continue = 1;

    const void* trianglesTree = m_trianglesTree;

    {
        hkLocalArray<unsigned __int64> stackInstance(64);
        hkcdTreeQueries_unary_hkgpMesh_3(trianglesTree, &stackInstance, &query);
    }

    return overlap.m_found;
}
}   // namespace ns_hkgpMesh_checkTriangleOverlap

// @f4 0x141955940
namespace ns_hkgpMesh_countFanPlanes {
namespace hkgpTopology
{
    template <typename EdgeType, typename Vertex, typename Triangle, typename Link>
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        bool isValid() const { return m_triangle != 0; }

        Link getPackedLink() const
        {
            return reinterpret_cast<Link>(reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index));
        }

        bool operator==(const EdgeType& other) const
        {
            return getPackedLink() == other.getPackedLink();
        }

        EdgeType getPrev() const { return EdgeType(m_triangle, (0x12 >> (2 * m_index)) & 3); }
        EdgeType getNext() const { return EdgeType(m_triangle, (0x09 >> (2 * m_index)) & 3); }

        EdgeType getLink() const
        {
            const hkUlong link = reinterpret_cast<hkUlong>(m_triangle->m_links[m_index]);
            EdgeType result;
            result.m_index = static_cast<int>(link) & 3;
            result.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
            return result;
        }

        template <typename Policy>
        __forceinline bool applyFan(Policy& policy) const
        {
            const EdgeType start(m_triangle, m_index);
            EdgeType current(start);
            for (;;) {
                if (!policy(current)) {
                    return false;
                }
                current = current.getPrev().getLink();
                if (!current.isValid()) {
                    break;
                }
                if (current == start) {
                    return true;
                }
            }

            for (current = start.getLink().getNext(); current.isValid(); current = current.getLink().getNext()) {
                if (!policy(current)) {
                    return false;
                }
            }
            return true;
        }

        Triangle* m_triangle;
        int m_index;
    };
}

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>(triangle, index) {}
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        Triangle* m_links[3];
        char m_planeData[0x14];
        int m_planeIndex;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& edge)
        {
            m_edges.pushBack(edge);
            return true;
        }

        __forceinline int countPlanes() const
        {
            hkPointerMap<hkUlong, int> planes;
            planes.reserve(16);
            for (int i = 0; i < m_edges.getSize(); ++i) {
                if (!planes.getWithDefault(m_edges[i].m_triangle->m_planeIndex, 0)) {
                    planes.insert(m_edges[i].m_triangle->m_planeIndex, 1);
                }
            }
            return planes.getSize();
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int countFanPlanes(hkgpMeshBase::Edge edge) const;
};

// src: shared mesh symbols (reasoned from the fan collector and plane remapping)
int hkgpMesh::countFanPlanes(hkgpMeshBase::Edge edge) const
{
    FanEdgeCollector fan;
    edge.applyFan(fan);
    return fan.countPlanes();
}
}   // namespace ns_hkgpMesh_countFanPlanes

// @f4 0x141955d50
namespace ns_hkgpMesh_checkEdgeCollapseConvex_hkgpMeshBase_Edge {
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
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, Edge edge) const;
  hkBool checkEdgeCollapseConvex(Edge edge) const;
};
// src: PC_PDB_2019 0x141955d50
hkBool hkgpMesh::checkEdgeCollapseConvex(Edge edge) const {
  FanEdgeCollector fan;
    Edge start(edge.m_triangle, edge.m_index);
    Edge cursor = start;
    do {
      fan(cursor);
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        fan(cursor);
        cursor = cursor.link().next();
      }
    }
  return checkEdgeCollapseConvex(fan, edge);
}
}   // namespace ns_hkgpMesh_checkEdgeCollapseConvex_hkgpMeshBase_Edge

// @f4 0x1419566e0
namespace ns_hkgpMesh_computeQEM {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Vertex {
  Vertex *m_prev;
  Vertex *m_next;
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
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
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]; }
  Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (m_index * 2)) & 3]; }
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  template <class Collector>
  __forceinline bool applyFan(Collector &collector) const {
    Edge start(m_triangle, m_index);
    Edge cursor = start;
    do {
      if (!collector(cursor))
        return false;
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        if (!collector(cursor))
          return false;
        cursor = cursor.link().next();
      }
    }
    return true;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  void computeQEM(Edge e);
};

// src: PC_PDB_2019 0x1419566e0
void hkgpMesh::computeQEM(Edge e) {
  hkSimdFloat32 area, error;
  error.setZero();
  area.setZero();
  FanEdgeCollector fan;
  e.applyFan(fan);
  const auto& edges = fan.m_edges;
  for (int i = 0; i < edges.getSize(); ++i) {
    Edge edge = edges[i];
    const Triangle &tri = *edge.m_triangle;
    hkVector4f a, b, normal;
    a.setSub(tri.m_vertices[1]->m_position, tri.m_vertices[0]->m_position);
    b.setSub(tri.m_vertices[2]->m_position, tri.m_vertices[0]->m_position);
    normal.setCross(a, b);
    area.add(normal.length<3>());
    const hkUlong packed = tri.m_links[int(edge.m_index)];
    if (packed >> 2) {
      const hkVector4f pivot = edge.start()->m_position;
      const hkVector4f coords[2] = {edge.end()->m_position, edge.apex()->m_position};
      hkMatrix3f matrix;
      const Edge neighbor = edge.link();
      const hkVector4f oppositePosition = neighbor.apex()->m_position;
      matrix.getColumn(0).setSub(coords[0], pivot);
      matrix.getColumn(1).setSub(coords[1], pivot);
      matrix.getColumn(2).setSub(oppositePosition, pivot);
      const hkSimdFloat32 vol = hkMatrix3f(matrix).getDeterminant();
      error.addMul(vol, vol);
    }
  }
  e.start()->m_data.setComponent<0>(error / area);
}
}   // namespace ns_hkgpMesh_computeQEM

// @f4 0x1419579c0
namespace ns_hkcdTreeQueries_allPairs_hkgpMesh {
namespace hkcdDynamicTree
{
struct DynamicStoragePtr;

template <class Storage>
struct Tree
{
    struct Node;
    struct NodeContext;
    typedef Node* Slot;
};
}

struct TrianglePairCollector;

template <class Element>
class hkLocalArray : public hkArray<Element>
{
public:
    explicit hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<Element>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    Element* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
template <int Capacity, class Slot>
struct Dynamic : hkLocalArray<Slot>
{
    explicit Dynamic(int depth = 0)
        : hkLocalArray<Slot>(hkMath::max2(depth, Capacity))
    {
    }

    __forceinline ~Dynamic() {}
};
}

template <template <int, class> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class TreeA, class TreeB>
    struct SlotPair
    {
        typename TreeA::Slot m_first;
        typename TreeB::Slot m_second;
    };

    template <class Collector>
    struct AllPairsWrapper
    {
        Collector& m_collector;
    };

    template <class TreeA, class TreeB, class StackType, class Query>
    static void binary(bool selfQuery, const TreeA& first, const TreeB& second, StackType& stack, Query& query,
                       const typename TreeA::NodeContext* firstContext, const typename TreeB::NodeContext* secondContext);

    template <class TreeA, class TreeB, class Collector>
    static void allPairs(const TreeA& first, const TreeB& second, Collector& collector);
};

// src: PC_PDB_2019 0x1419579c0
template <template <int, class> class Stack, int Capacity, int Flags>
template <class TreeA, class TreeB, class Collector>
void hkcdTreeQueries<Stack, Capacity, Flags>::allPairs(const TreeA& first, const TreeB& second, Collector& collector)
{
    AllPairsWrapper<Collector> wrapper = {collector};
    Stack<Capacity, SlotPair<TreeA, TreeB> > stack;
    binary(false, first, second, stack, wrapper, 0, 0);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> Tree;

template void Queries::allPairs<Tree, Tree, TrianglePairCollector>(
    const Tree&, const Tree&, TrianglePairCollector&);
}   // namespace ns_hkcdTreeQueries_allPairs_hkgpMesh

// @f4 0x14195f8e0
namespace ns_hkGeometryProcessing_HashTable_ctor_hkgpMesh {
struct Elem32 {
    char pad[32];
};

struct BucketTable {
    hkArray<hkArray<Elem32>> m_buckets;
    int m_count;

    BucketTable(int numBuckets);
};

BucketTable::BucketTable(int numBuckets) : m_count(0) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_ctor_hkgpMesh

// @f4 0x1419668f0
namespace ns_hkgpAbstractMesh_checkTopology {
struct hkgpAbstractMeshDefinitions
{
    enum Error
    {
        TOPOLOGY_OK,
        UNUSED_VERTEX,
        VERTEX_NOT_IN_MESH,
        TRIANGLE_NOT_IN_MESH,
        DUPLICATE_TRIANGLE,
        EDGE_VERTEX_MISMATCH,
        SELF_LINKED_TRIANGLE,
        DEGENERATE_EDGE
    };

    template <typename T>
    struct List
    {
        struct Pool;
        Pool* m_pool;
        T* m_first;
        int m_size;

        bool contains(const T* item) const
        {
            for (const T* current = m_first; current; current = current->m_next) {
                if (current == item) {
                    return true;
                }
            }
            return false;
        }
    };
};

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Edge(const Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        explicit Edge(hkUlong packed)
        {
            m_index = static_cast<int>(packed) & 3;
            m_triangle = reinterpret_cast<const Triangle*>(packed & ~hkUlong(3));
        }

        Edge link() const { return Edge(m_triangle->m_links[m_index]); }

        const Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        // Each two-bit field selects a triangle corner for the given edge.
        const Vertex* end() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x09) >> shift) & 3];
        }

        const Vertex* apex() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x12) >> shift) & 3];
        }

        const Triangle* m_triangle;
        int m_index;
    };
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
};

template <typename E, typename V, typename T, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject, public hkgpAbstractMeshDefinitions
{
public:
    Error checkTopology(bool checkUnusedVertices) const;

private:
    List<V> m_vertices;
    List<T> m_triangles;
};

// src: PC_PDB_2019 0x1419668f0
template <>
hkgpAbstractMeshDefinitions::Error
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::checkTopology(
    bool checkUnusedVertices) const
{
    typedef hkgpMeshBase::Edge E;
    typedef hkgpMeshBase::Vertex V;
    typedef hkgpMeshBase::Triangle T;
    const T* triangle = m_triangles.m_first;
    hkPointerMap<const V*, const V*, hkContainerHeapAllocator> vertices;
    hkPointerMap<const T*, const T*, hkContainerHeapAllocator> triangles;
    for (; triangle; triangle = triangle->m_next) {
        for (int i = 0; i < 3; ++i) {
            const E edge(triangle, i);
            const E linked = edge.link();
            if (!vertices.hasKey(edge.start())) {
                const V* vertex = edge.start();
                const V* current = m_vertices.m_first;
                while (current && vertex != current) {
                    current = current->m_next;
                }
                if (!current) {
                    return VERTEX_NOT_IN_MESH;
                }
                vertices.insert(vertex, vertex);
            }
            if (edge.start() == edge.end()) {
                return DEGENERATE_EDGE;
            }
            if (linked.m_triangle) {
                if (triangle == linked.m_triangle) {
                    return SELF_LINKED_TRIANGLE;
                }
                if (!triangles.hasKey(linked.m_triangle)) {
                    if (!m_triangles.contains(linked.m_triangle)) {
                        return TRIANGLE_NOT_IN_MESH;
                    }
                    triangles.insert(linked.m_triangle, linked.m_triangle);
                }
                if (edge.start() != linked.end() || linked.start() != edge.end()) {
                    return EDGE_VERTEX_MISMATCH;
                }
                if (edge.apex() == linked.apex()) {
                    return DUPLICATE_TRIANGLE;
                }
            }
        }
    }
    if (checkUnusedVertices && vertices.getSize() != m_vertices.m_size) {
        return UNUSED_VERTEX;
    }
    return TOPOLOGY_OK;
}
}   // namespace ns_hkgpAbstractMesh_checkTopology

// @f4 0x1419685a0
namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable {
struct Elem32 {
    char pad[0x20];
};

struct BucketTable {
    hkArray<hkArray<Elem32> > m_buckets;
    int m_count;

    static void* operator new(hk_size_t sz) {
        return hkContainerHeapAllocator().get(0).blockAlloc((int)sz);
    }

    __forceinline BucketTable(int n) : m_count(0) {
        m_buckets.clear();
        m_count = 0;
        m_buckets.setSize(n);
        for (int i = 0; i < n; ++i) {
            m_buckets[i].clear();
        }
    }
};

struct Holder {
    BucketTable* m_table;
    void hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable();
};

void Holder::hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable() {
    m_table = new BucketTable(0x407);
}
}   // namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable
