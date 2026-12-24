// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419789d0
namespace ns_hkgpIndexedMesh_collapseEdge_hkgpIndexedMesh {
struct hkgpIndexedMeshDefinitions {
    struct Triangle;
    struct Edge {
        hkUint64 a;
        hkUint64 b;
    };
};

class hkgpIndexedMesh {
public:
    struct IEdgeCollapse;

    void getBothRings(hkgpIndexedMeshDefinitions::Edge edge, hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& rings) const;
    void collapseEdge(const hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& rings, hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb);

    void collapseEdge(hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb);
};

void hkgpIndexedMesh::collapseEdge(hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb) {
    hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle*, 64> rings;
    getBothRings(edge, rings);
    collapseEdge(rings, edge, outEdge, cb);
}
}   // namespace ns_hkgpIndexedMesh_collapseEdge_hkgpIndexedMesh

// @f4 0x141979d50
namespace ns_hkgpIndexedMesh_generateStrips {
namespace hkgpTopology {
template <class E, class V, class T, class P> struct Edge {
    T *m_triangle;
    unsigned m_index;
    Edge(T *triangle, unsigned index) : m_triangle(triangle), m_index(index) {}
};
} // namespace hkgpTopology
namespace hkGeometryProcessing {
template <class T, int Capacity, class Allocator> struct PoolAllocator {
    struct Pool;
    Pool *m_firstPool;
};
} // namespace hkGeometryProcessing
namespace hkgpAbstractMeshDefinitions {
template <class T, class Base, class Allocator> struct List {
    struct Item : Base {
        T *m_next, *m_prev;
    };
    Allocator m_allocator;
    T *m_used;
    int m_numUsed;
    unsigned m_uid;
};
template <class T, class Base>
struct Vertex
    : List<T, Base, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>>::Item {};
template <class T, class Base, class V>
struct Triangle
    : List<T, Base, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>>::Item {
    V m_vertices[3];
    hkUlong m_links[3];
};
} // namespace hkgpAbstractMeshDefinitions
namespace hkgpIndexedMeshDefinitions {
struct VertexBase {};
struct BaseTriangle {};
struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase> {
    hkUlong m_index;
    int m_lidx, m_numRefs;
};
struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex *> {
    hkUlong m_index;
    int m_set, m_material, m_flags, m_lidx;
    enum { InStrip = 16 };
};
struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
    Edge(Triangle *triangle = 0, unsigned index = 0)
        : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    // Each pair of bits selects a corner in the triangle.
    Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (2 * m_index)) & 3]; }
    static const Edge &nullEdge();
};
} // namespace hkgpIndexedMeshDefinitions
using namespace hkgpIndexedMeshDefinitions;
extern Edge hkgpTopology_Edge_e_4;
extern unsigned hkgpTopology_Edge_local_static_guard_4;
inline const Edge &Edge::nullEdge() {
    if (!(hkgpTopology_Edge_local_static_guard_4 & 1)) {
        hkgpTopology_Edge_local_static_guard_4 |= 1;
        hkgpTopology_Edge_e_4.m_triangle = 0;
        hkgpTopology_Edge_e_4.m_index = 0;
    }
    return hkgpTopology_Edge_e_4;
}
template <class E, class V, class T, class A> class hkgpAbstractMesh : public hkReferencedObject {
  protected:
    typedef hkGeometryProcessing::PoolAllocator<V, 32, A> VertexPool;
    typedef hkGeometryProcessing::PoolAllocator<T, 32, A> TrianglePool;
    typedef typename hkgpAbstractMeshDefinitions::List<V, VertexBase, VertexPool>::Item VertexItem;
    typedef typename hkgpAbstractMeshDefinitions::List<T, BaseTriangle, TrianglePool>::Item
        TriangleItem;
    hkgpAbstractMeshDefinitions::List<V, VertexItem, VertexPool> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, TriangleItem, TrianglePool> m_triangles;
};
class hkgpIndexedMesh : public hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> {
  public:
    struct StripConfig {
        int m_minLength, m_maxLength, m_searchPasses;
    };
    struct SortByAscendingReferences {};
    void growStrip(Edge, hkArray<Edge> &, const StripConfig &) const;
    void generateStrips(hkArray<hkArray<int>> &, hkArray<int> &, hkArray<int> &,
                        const StripConfig &) const;
};
namespace hkAlgorithm {
template <class T, class Compare> void quickSortRecursive(T *, int, int, Compare);
template <class T, class Compare> inline void quickSort(T *data, int size, Compare compare) {
    if (size > 1)
        quickSortRecursive(data, 0, size - 1, compare);
}
} // namespace hkAlgorithm

// src: PC_PDB_2019 0x141979d50
void hkgpIndexedMesh::generateStrips(hkArray<hkArray<int>> &strips, hkArray<int> &leftOvers,
                                     hkArray<int> &map, const StripConfig &config) const {
    strips.clearAndDeallocate();
    leftOvers.clearAndDeallocate();
    if (!m_triangles.m_numUsed)
        return;
    hkArray<Triangle *> sortedTriangles;
    sortedTriangles.reserveExactly(m_triangles.m_numUsed);
    for (Triangle *triangle = m_triangles.m_used; triangle; triangle = triangle->m_next) {
        triangle->m_flags &= ~Triangle::InStrip;
        sortedTriangles.pushBackUnchecked(triangle);
    }
    hkAlgorithm::quickSort(sortedTriangles.begin(), sortedTriangles.getSize(),
                           SortByAscendingReferences());
    hkArray<Edge> strip;
    for (;;) {
        int bestLength = config.m_minLength;
        Edge bestEdge = Edge::nullEdge();
        int passes = 0;
        for (int i = 0; i < sortedTriangles.getSize(); ++i) {
            Triangle *triangle = sortedTriangles[i];
            if (!(triangle->m_flags & Triangle::InStrip)) {
                for (int j = 0; j < 3; ++j) {
                    Edge edge(triangle, j);
                    growStrip(edge, strip, config);
                    int length = strip.getSize() + 2;
                    for (int k = 0; k < strip.getSize(); ++k)
                        strip[k].m_triangle->m_flags &= ~Triangle::InStrip;
                    if (length >= bestLength) {
                        bestLength = length;
                        bestEdge = edge;
                    }
                }
                if (bestEdge.m_triangle && ++passes > config.m_searchPasses)
                    break;
            } else {
                sortedTriangles.removeAtAndCopy(i--);
            }
        }
        if (!bestEdge.m_triangle)
            break;
        hkArray<int> &indices = strips.expandOne();
        growStrip(bestEdge, strip, config);
        indices.pushBack(int(strip[0].start()->m_index));
        for (int i = 0; i < strip.getSize(); ++i) {
            if (i & 1)
                indices.pushBack(int(strip[i].start()->m_index));
            else
                indices.pushBack(int(strip[i].end()->m_index));
            map.pushBack(int(strip[i].m_triangle->m_index));
        }
        indices.pushBack(int(strip.back().apex()->m_index));
    }
    for (int i = 0; i < sortedTriangles.getSize(); ++i) {
        leftOvers.pushBack(int(sortedTriangles[i]->m_vertices[0]->m_index));
        leftOvers.pushBack(int(sortedTriangles[i]->m_vertices[1]->m_index));
        leftOvers.pushBack(int(sortedTriangles[i]->m_vertices[2]->m_index));
        map.pushBack(int(sortedTriangles[i]->m_index));
    }
}
}   // namespace ns_hkgpIndexedMesh_generateStrips
